"""Compare two coverage snapshots."""
import argparse
import json
from pathlib import Path


def delta(before, after):
    if before["schema"] != after["schema"] or before["scope"] != after["scope"]:
        raise ValueError("Incompatible coverage reports")
    return {k: after[k] - before[k] for k in ("functions", "instructions", "unknown")}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("before", type=Path)
    p.add_argument("after", type=Path)
    a = p.parse_args()
    before, after = (json.loads(x.read_text(encoding="utf-8")) for x in (a.before, a.after))
    for key, value in delta(before, after).items():
        print(f"{key}: {value:+d}")
    old = {x["prefix"]: x["count"] for x in before["unknown_groups"]}
    new = {x["prefix"]: x["count"] for x in after["unknown_groups"]}
    for key, change in sorted(((k, new.get(k, 0) - old.get(k, 0)) for k in old.keys() | new.keys()),
                              key=lambda x: (-abs(x[1]), x[0]))[:10]:
        if change:
            print(f"  {key}: {change:+d}")


if __name__ == "__main__":
    main()

