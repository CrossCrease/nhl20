"""Compare NHL 20 1.00 slot-zero source histories from paired Windows F8 reports."""
from collections import defaultdict
import struct
from typing import NamedTuple

from native_sync import as_float, round32


class Event(NamedTuple):
    ordinal: int
    site: int
    previous: int
    previous_site: int
    tick: int
    counter: int
    countdown: int
    sides: tuple


def history(doc, windows, label):
    rows = doc.get("goalChanges", [])
    if len(rows) > 2048:
        raise ValueError("Oversized goal-area trace")
    events = defaultdict(dict)
    headers = {}
    for row in rows:
        a, total, index, skipped, n, site, prev, before, tick, counter, countdown, data = row.split()
        a, total, index, skipped = map(int, (a, total, index, skipped))
        raw = struct.unpack(">14I", bytes.fromhex(data))
        e = Event(int(n), int(site, 16), int(prev), int(before, 16), int(tick),
                  int(counter), int(countdown), (raw[:7], raw[7:]))
        if (a not in (1, 2) or not 1 <= total <= 0xffffffff or
                not max(0, total-1024) <= index < total or index in events[a] or
                headers.setdefault(a, (total, skipped)) != (total, skipped) or
                e.tick not in (36000, 35970, 35940, 35910) or not 0 <= e.previous < e.ordinal or
                any(not 1 <= s[0] <= 40 or any(not abs(as_float(v)) <= 32 for v in s[1:])
                    for s in e.sides) or raw[0] == raw[7]):
            raise ValueError("Invalid goal-area record")
        events[a][index] = e
    result = {}
    for a, (total, skipped) in headers.items():
        items = [events[a][i] for i in sorted(events[a])]
        print(label, "goal-area attempt", a, "records", len(items), "of", total,
              "unavailable reads", skipped)
        if a not in windows or len(items) != min(total, 1024):
            print("Missing math window or incomplete goal-area trace.")
            continue
        evicted, _, calls = windows[a]
        last = 0
        for e in items:
            if e.previous < last or e.ordinal > evicted + len(calls):
                raise ValueError("Invalid source observation order")
            if e.ordinal > evicted:
                row = calls[e.ordinal-evicted-1]
                if row[0] != e.site or row[2] != e.tick:
                    raise ValueError("Source event does not match fallback call")
            if e.previous > evicted and calls[e.previous-evicted-1][0] != e.previous_site:
                raise ValueError("Source interval does not match fallback calls")
            last = e.ordinal
        result[a] = items
    return result

def show_change(side, p, q):
    a, b = p.sides[side], q.sides[side]
    print("Side", side, "sync vector", a[0], "first observed source difference")
    for label, e in (("A", p), ("B", q)):
        print(label, "tick", e.tick, "counter", e.counter, "countdown", e.countdown,
              "fallback interval", e.previous, e.ordinal,
              f"+{e.previous_site & 0x7fffffff:x} to +{e.site & 0x7fffffff:x}")
    for i, (x, y) in enumerate(zip(a[1:], b[1:])):
        if x != y:
            print("Position" if i < 3 else "Motion", "XYZ"[i%3],
                  f"{x:08x}/{y:08x}", as_float(x), as_float(y))


def link_native(attempt, events, queue, label):
    entries = [(k[2], row[1]) for k, row in sorted(queue.items())
               if k[:2] == (1, attempt) and row[1] is not None]
    for side in range(2):
        matches = {}
        for e in events:
            s = e.sides[side]
            i = s[0]*3
            for index, words in entries:
                if words[i:i+3] == s[1:4]:
                    matches.setdefault(index, (s[0], e.ordinal))
        if matches:
            index = max(matches)
            vector, ordinal = matches[index]
            print(label, "side", side, "latest exact XYZ match to native entry", index,
                  "vector", vector, "first seen at fallback", ordinal)
        else:
            print(label, "side", side, "no exact native XYZ match")

def steps(events):
    # The first moving tick can be preceded by motion at 20:00.
    anchor = next((e.counter for e in events if e.tick == 35970 and e.countdown == 5), None)
    if anchor is None:
        return {}
    result = {}
    for e in events:
        k = e.counter - anchor
        if k in result and result[k].tick != e.tick:
            return {}
        result[k] = e
    # A display-triggered freeze can split the final update on either peer.
    result.pop(events[-1].counter - anchor, None)
    return result


def integrates(before, after):
    if before[0] != after[0]:
        return False
    return all(round32(as_float(before[i]) + as_float(after[i+3])) == after[i]
               for i in (1, 3))


def compare_goals(a, b, left, right, native):
    x, y = history(a, left, "A"), history(b, right, "B")
    if not x.keys() & y.keys():
        print("No paired goal-area histories.")
    for attempt in sorted(x.keys() & y.keys()):
        print("Goal-area attempt", attempt, "step 0 = 35970 ticks, countdown 5")
        if native:
            link_native(attempt, x[attempt], native[0], "A")
            link_native(attempt, y[attempt], native[1], "B")
        first, second = steps(x[attempt]), steps(y[attempt])
        common = sorted(first.keys() & second.keys())
        if not common or common[0] >= 0:
            print("No common pre-drop baseline. Skipping source comparison.")
            continue
        for side in range(2):
            last = None
            for label, series in (("A", first), ("B", second)):
                moves = [k for k in common if k-1 in series and
                         series[k].sides[side][1:4] != series[k-1].sides[side][1:4]]
                if moves:
                    ok = sum(integrates(series[k-1].sides[side], series[k].sides[side])
                             for k in moves)
                    print(label, "side", side, "first observed movement at step", moves[0],
                          "position additions reproduced", ok, "of", len(moves))
            for k in common:
                p, q = first[k], second[k]
                u, v = p.sides[side], q.sides[side]
                if (p.tick, p.countdown, u[0]) != (q.tick, q.countdown, v[0]):
                    print("Unaligned clock or slot on side", side, "step", k)
                    break
                if u != v:
                    print("Relative step", k, "previous matching step", last)
                    show_change(side, p, q)
                    if last == k-1 and first[last].sides[side][0] == u[0]:
                        for label, series in (("A", first), ("B", second)):
                            prior = series[last].sides[side]
                            now = series[k].sides[side]
                            print(label, "previous X/Z plus motion reproduces position",
                                  integrates(prior, now))
                    break
                last = k
            else:
                print("Side", side, "agrees at", len(common), "shared step ends",
                      common[0], "through", common[-1])
        print("Sampled changes can miss intermediate writes. Sites are observation points.")
