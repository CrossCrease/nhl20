"""Compare two local CrossCrease NHL 20 faceoff reports from one match."""
import argparse
from collections import defaultdict
import json
from pathlib import Path
from replay_cpu import load, evaluate


def inspect(path):
    if path.stat().st_size > 4_000_000:
        raise ValueError("Oversized capture")
    doc = json.loads(path.read_text(encoding="utf-8"))
    if doc.get("format") != "faceoff-1" or doc.get("game") != "nhl20":
        raise ValueError("Expected NHL 20 faceoff report")
    print("CPU", ascii(doc.get("model")), "start", ascii(doc.get("startedUtc")),
          "patches", ascii(doc.get("coverage"))[:180])
    clocks = [tuple(map(int, row.split())) for row in doc.get("clock", [])]
    rewinds = [(b[0], a[3], b[3]) for a, b in zip(clocks, clocks[1:])
               if a[1:3] == b[1:3] and b[3] > a[3]]
    print("Clock samples", len(clocks), "increases (ms, previous ticks, new ticks)",
          len(rewinds), rewinds[:6])
    windows = defaultdict(set)
    controls = set()
    for row in doc.get("math", []):
        count, key, site, control, sites, inputs, outputs = row.split()
        controls.add(control)
        if int(count) >= 32 and int(key):
            windows[site, sites, inputs].add(outputs)
    print("Distinct in-match windows", len(windows), "MXCSR/x87", ascii(sorted(controls))[:120])
    if not clocks or not windows:
        print("Incomplete match trace. Use F8 before Online Versus.")
    try:
        table = load(path)
    except ValueError as error:
        print("Replay disabled", error)
        table = None
    return doc, windows, table


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reports", type=Path, nargs=2)
    (a, left, x), (b, right, y) = map(inspect, parser.parse_args().reports)
    for field in ("version", "titleId", "gameVersion", "baseOnly", "selectedEbootSha256",
                  "runtimeSha256", "coverage", "VblankFrequency", "FastShaderMath",
                  "PatchEnabled", "GpuReadbacksMode"):
        if a.get(field) != b.get(field):
            print("Different", field, ascii(a.get(field))[:180], ascii(b.get(field))[:180])
    one, two = a["features"], b["features"]
    for field in sorted(one.keys() | two.keys()):
        if one.get(field) != two.get(field):
            print("CPU difference", ascii(field)[:32], ascii(one.get(field))[:24],
                  ascii(two.get(field))[:24])
    if x and y:
        for index, (op, lo, hi) in enumerate((("RCP", 0, 4096), ("RSQRT", 4096, 12288))):
            diff = [i - lo for i in range(lo, hi) if x[i] != y[i]]
            print(op, len(diff), "different native bins of", hi - lo)
            if diff:
                bits = 0x3f800000 + (diff[0] << 11)
                print(f"Input {bits:08x} gives {evaluate(x, bits)[index]:08x} / "
                      f"{evaluate(y, bits)[index]:08x}")
    common = left.keys() & right.keys()
    different = [k for k in common if left[k] != right[k]]
    print(len(common), "shared site/input fingerprints,", len(different), "output differences")
    for k in sorted(different)[:8]:
        print("Check site, site hash and input hash", ascii(k)[:100])
    print("Samples are asynchronous. Clock increases and hash differences are leads only.")


if __name__ == "__main__":
    main()
