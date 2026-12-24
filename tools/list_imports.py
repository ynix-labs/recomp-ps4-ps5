"""List imported symbols and their resolver mapping status."""
import argparse
from collections import Counter
from pathlib import Path
from ynix_tools import game_path, report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("elf", type=Path, nargs="?", help="ELF explícito. Se omitido, usa o alvo selecionado")
    p.add_argument("--platform", choices=("ps4", "ps5"), default="ps4")
    p.add_argument("--status", choices=("mapped", "placeholder", "missing"))
    p.add_argument("--contains", help="Filtra por trecho de NID, nome ou handler")
    a = p.parse_args()
    rows = report(a.elf or game_path(a.platform))["imports"]
    if a.contains:
        needle = a.contains.casefold()
        rows = [x for x in rows if needle in " ".join(str(x.get(k, "")) for k in ("symbol", "name", "handler")).casefold()]
    print(" ".join(f"{k}={v}" for k, v in sorted(Counter(x["status"] for x in rows).items())))
    for x in rows:
        if not a.status or x["status"] == a.status:
            print(f"{x['status']:11} {x['symbol']} module={x.get('module', '')} name={x['name']} handler={x['handler']}")


if __name__ == "__main__":
    main()

