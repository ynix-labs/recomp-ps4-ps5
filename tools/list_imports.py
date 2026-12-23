"""List imported symbols and their resolver mapping status."""
import argparse
from collections import Counter
from pathlib import Path
from ynix_tools import report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("elf", type=Path)
    p.add_argument("--status", choices=("mapped", "placeholder", "missing"))
    a = p.parse_args()
    rows = report(a.elf)["imports"]
    print(" ".join(f"{k}={v}" for k, v in sorted(Counter(x["status"] for x in rows).items())))
    for x in rows:
        if not a.status or x["status"] == a.status:
            print(f"{x['status']:11} {x['symbol']} {x['name']} {x['handler']}")


if __name__ == "__main__":
    main()

