"""Extract the first compiler or linker errors from a build log."""
import argparse
from pathlib import Path
import re

ERROR = re.compile(r"(?:fatal error:|\berror(?: [A-Z]+\d+)?:|undefined reference to|unresolved external symbol)", re.I)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("log", type=Path)
    p.add_argument("--limit", type=int, default=3)
    a = p.parse_args()
    with a.log.open("rb") as f:
        bom = f.read(2)
    encoding = "utf-16" if bom in (b"\xff\xfe", b"\xfe\xff") else "utf-8-sig"
    count = 0
    with a.log.open(encoding=encoding, errors="replace") as f:
        for n, line in enumerate(f, 1):
            if ERROR.search(line):
                print(f"{n}: {line.rstrip()}")
                count += 1
                if count >= max(1, a.limit):
                    break
    return 1 if count else 0


if __name__ == "__main__":
    raise SystemExit(main())

