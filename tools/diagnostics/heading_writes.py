"""Validate and compare NHL 20 1.00 F8 opening heading writes."""

from collections import defaultdict
import math
import struct

from destination_writes import compare_targets
from native_sync import as_float, round32


# CCD7 H wire order, displayed in instruction order below.
FIELDS = (
    ("destination", 0, 3), ("origin", 3, 3), ("previous motion", 6, 3),
    ("limit A", 35, 1), ("limit B", 36, 1), ("difference", 9, 3),
    ("numerator", 12, 1), ("denominator", 13, 1), ("scale", 37, 1),
    ("scaled vector", 14, 3), ("correction", 17, 3), ("applied change", 20, 3),
    ("candidate", 23, 3), ("speed cap", 26, 1), ("setter input", 27, 3),
    ("effective input", 32, 3), ("absolute X/Z ratio", 30, 1), ("heading", 31, 1),
)


def read_writes(doc):
    records = doc.get("headingWrites", [])
    if len(records) > 64:
        raise ValueError("Oversized heading trace")
    groups = defaultdict(dict)
    counts = {}
    for row in records:
        attempt, side, count, index, counter, data = row.split()
        a, s, n, i, k = map(int, (attempt, side, count, index, counter))
        key = a, s
        if (a not in (1, 2) or s not in (0, 1) or not 0 <= i < n <= 16 or
                counts.setdefault(key, n) != n or i in groups[key] or
                not 0 <= k <= 0xffffffff or len(data) != 304):
            raise ValueError("Invalid heading trace")
        words = struct.unpack(">38I", bytes.fromhex(data))
        if any(not abs(as_float(v)) <= 65536 for j, v in enumerate(words) if j != 30):
            raise ValueError("Invalid heading operand")
        groups[key][i] = (k, words)
    return {key: [items[i] for i in range(len(items))]
            for key, items in groups.items() if len(items) == counts[key]}


def check_math(words):
    v = list(map(as_float, words))
    checks = []
    for i in range(3):
        checks.extend(((9+i, v[i]-v[3+i]), (14+i, v[9+i]*v[37]),
                       (17+i, v[14+i]-v[6+i])))
    if v[13]:
        checks.append((37, v[12]/v[13]))
    if v[34]:
        checks.append((30, abs(v[32]/v[34])))
    return [j for j, value in checks if abs(value) > 3.40282347e38 or round32(value) != words[j]]


def linked_writes(rows, series, side):
    by_counter = defaultdict(list)
    for counter, words in rows:
        by_counter[counter].append(words)
    result = {}
    for k, event in series.items():
        prev = series.get(k-1)
        if not prev or not event.direction or prev.sides[side][0] != event.sides[side][0]:
            continue
        candidates = [w for w in by_counter[event.counter]
                      if w[3:9] == prev.sides[side][1:7] and w[31] == event.direction[side][2]]
        if len(candidates) == 1:
            result[k] = candidates[0]
    return result


def compare_writes(writes, attempt, side, first, second, common, targets=None):
    if not writes:
        return
    pairs = []
    for label, records, series in zip("AB", writes, (first, second)):
        rows = records.get((attempt, side), [])
        linked = linked_writes(rows, series, side)
        print(label, "side", side, "heading writer linked", len(linked), "of", len(rows))
        pairs.append(linked)
    left, right = pairs
    for k in common:
        a, b = first[k], second[k]
        if (a.tick, a.countdown, a.sides[side][0]) != (b.tick, b.countdown, b.sides[side][0]):
            break
        if not any(as_float(v) for e in (a, b) for v in e.sides[side][4::2]):
            continue
        if k not in left or k not in right:
            print("No unique paired writer for first movement at step", k)
            return
        x, y = left[k], right[k]
        compare_targets(targets, (attempt, side), (a.counter, b.counter), (x, y))
        for label, words in (("A", x), ("B", y)):
            errors = check_math(words)
            x_input, _, z_input = map(as_float, words[32:35])
            residual = math.remainder(math.atan2(x_input, z_input) - as_float(words[31]), math.tau)
            print(label, "writer step", k, "destination", *map(as_float, words[:3]),
                  "input", *map(as_float, words[27:30]), "reference mismatches", errors,
                  "atan2 residual degrees", math.degrees(residual))
        different = False
        for name, start, count in FIELDS:
            for j in range(start, start+count):
                if x[j] != y[j]:
                    print("First writer difference" if not different else "Also differs",
                          name, "XYZ"[j-start] if count == 3 else "",
                          f"{x[j]:08x}/{y[j]:08x}", as_float(x[j]), as_float(y[j]))
                    different = True
        if not different:
            print("All paired writer fields agree at first movement step", k)
        return
    print("No aligned movement for heading writer comparison")
