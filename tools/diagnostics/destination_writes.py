"""CrossCrease NHL 20 1.00 paired opening destination trace."""

from collections import defaultdict
import math
import struct

from native_sync import as_float, round32


# Each mask bit denotes one observed site. A skipped branch is not a zero operand.
STAGES = (
    (("source +220", 3), ("adjusted reference", 3), ("object position", 3)),
    (("minimum operand A", 1), ("minimum operand B", 1)),
    (("reference candidate", 3),),
    (("mix A", 3), ("mix B", 3), ("mix weights", 3)),
    (("mixed point", 3),),
    (("blend A", 3), ("blend B", 3), ("weight", 1), ("complement", 1)),
    (("point supplied", 3), ("reference supplied", 3)),
    (("point +490", 3), ("reference +4B0", 3), ("difference", 3)),
    (("unit direction", 3), ("length squared", 1)),
    (("distance input", 1), ("factor", 1)),
    (("scaled distance", 1), ("lower limit", 1), ("upper limit", 1), ("cap", 1)),
    (("distance used", 1), ("direction used", 3)),
    (("offset", 3),),
    (("projected X", 1), ("bounded Z", 1)),
    (("assembled X", 1),),
    (("destination", 3),),
    (("amplitude", 1), ("amplitude factor", 1), ("residue", 1)),
    (("log input", 1), ("phase", 1)),
    (("radius", 1),),
    (("angular factor", 1),),
    (("sample", 1),),
    (("scaled sample", 1), ("threshold input", 1)),
    (("lateral store", 1),),
    (("lateral minimum", 1), ("lateral input", 1)),
    (("limit table index", 1), ("lateral limit in inches", 1)),
)


def read_targets(doc):
    rows = doc.get("destinationWrites", [])
    if len(rows) > 64:
        raise ValueError("Oversized destination trace")
    counts = {}
    groups = defaultdict(dict)
    for row in rows:
        a, s, n, i, counter, flags, data = row.split()
        a, s, n, i, counter = map(int, (a, s, n, i, counter))
        mask = int(flags, 16)
        key = a, s
        if (a not in (1, 2) or s not in (0, 1) or not 0 <= i < n <= 16 or
                counts.setdefault(key, n) != n or i in groups[key] or
                not 0 <= counter <= 0xffffffff or not 0 <= mask <= 0x1ffffff or
                mask & 0x8080 != 0x8080 or len(data) != 696):
            raise ValueError("Invalid destination trace")
        words = struct.unpack(">87I", bytes.fromhex(data))
        if any(not abs(as_float(v)) <= 65536 for v in words):
            raise ValueError("Invalid destination value")
        if mask & 64 and words[34:40] != words[40:46]:
            raise ValueError("Mismatched destination source")
        groups[key][i] = (counter, mask, words)
    return {key: list(rows.values()) for key, rows in groups.items()
            if len(rows) == counts[key]}


def reference_errors(mask, words):
    f = lambda n: as_float(round32(n))
    v = list(map(as_float, words))
    checks = [(46+i, v[40+i]-v[43+i]) for i in range(3)]
    if mask & 0x30000 == 0x30000:
        checks.append((75, f(v[74]+1)/179))
    if mask & 0x1c0000 == 0x1c0000:
        checks.append((79, v[77]*v[78]))
    if mask & 0x310000 == 0x310000:
        checks.append((80, f(v[72]*f(0.0254))*v[79]))
    if mask & 0x1000002 == 0x1000002:
        checks.append((10, v[86]*f(0.0254)))
    if mask & 0x800002 == 0x800002:
        checks.append((9, max(v[83], v[84])))
    if mask & 0x60 == 0x60:
        checks.extend((34+i, f(v[29+i]*v[32])+f(v[26+i]*v[33])) for i in range(3))
    d = v[46:49]
    square = f(f(f(d[0]*d[0])+f(d[1]*d[1]))+f(d[2]*d[2]))
    if mask & 256:
        checks.append((52, square))
        length = f(math.sqrt(square))
        if length > 2**-16:
            checks.extend((49+i, x*f(1/length)) for i, x in enumerate(d))
    if mask & 0x600 == 0x600:
        checks.append((55, v[53]*v[54]))
    if mask & 0xc00 == 0xc00:
        checks.append((59, min(v[58], v[57], max(v[55], v[56]))))
    if mask & 0x1800 == 0x1800:
        checks.extend((63+i, v[59]*v[60+i]) for i in range(3))
    if mask & 0x3000 == 0x3000:
        checks.append((66, v[43]+v[63]))
    return [i for i, value in checks if round32(value) != words[i]]


def compare_targets(groups, key, counters, headings):
    if not groups:
        return
    pair = []
    for doc, counter, heading in zip(groups, counters, headings):
        candidates = [(mask, w) for k, mask, w in doc.get(key, [])
                      if k == counter and w[69:72] == heading[:3]]
        if len(candidates) != 1:
            print("No unique paired destination write at first movement")
            return
        pair.append(candidates[0])
    (m, x), (n, y) = pair
    print("Paired destination masks", f"{m:07x}/{n:07x}", "reference mismatches",
          reference_errors(m, x), reference_errors(n, y))
    if m != n:
        print("Different stages captured. Comparing only shared stages.")
    changes = 0
    # Compare in execution order, including the optional lateral adjustment.
    for bit in (0, *range(16, 23), 24, 23, *range(1, 16)):
        index = sum(count for fields in STAGES[:bit] for _, count in fields)
        for name, count in STAGES[bit]:
            for i in range(count):
                if (m & n) & (1 << bit) and x[index] != y[index]:
                    a, b = as_float(x[index]), as_float(y[index])
                    print("First observed target difference" if not changes else "Also differs",
                          name, "XYZ"[i] if count == 3 else "", f"{x[index]:08x}/{y[index]:08x}",
                          a, b, "delta A-B", a-b)
                    changes += 1
                index += 1
    if not changes:
        print("Shared destination fields agree. Unobserved inputs remain unknown.")
