"""Rank unknown opcode groups in the project's discovered functions."""
import argparse
import json
from pathlib import Path
from ynix_tools import Elf, game_path, report, sample_mnemonic, save_json, snapshot


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("elf", nargs="?", type=Path)
    p.add_argument("--platform", choices=("ps4", "ps5", "both"), default="both")
    p.add_argument("--report", type=Path, help="Read an existing report instead of scanning")
    p.add_argument("--save", type=Path, help="Save a coverage snapshot (one input only)")
    p.add_argument("--top", type=int, default=15)
    p.add_argument("--mnemonics", action="store_true", help="Disassemble a sample per group")
    a = p.parse_args()
    if a.report:
        inputs = [("report", json.loads(a.report.read_text(encoding="utf-8")))]
    elif a.elf:
        inputs = [(str(a.elf), report(a.elf))]
    else:
        platforms = ("ps4", "ps5") if a.platform == "both" else (a.platform,)
        inputs = [(x, report(game_path(x))) for x in platforms]
    if a.save and len(inputs) != 1:
        p.error("--save requires one input")
    for name, data in inputs:
        elf = None
        if a.mnemonics:
            if a.report:
                p.error("--mnemonics requires an ELF input")
            elf = Elf(a.elf or game_path(name))
        print(f"{name}: {data['functions']} functions, {data['unknown']}/{data['instructions']} unknown")
        for row in data["unknown_groups"][:max(0, a.top)]:
            label = " " + sample_mnemonic(elf, row["address"]) if elf else ""
            print(f"  {row['count']:7}  {row['prefix']:18}  {row['address']:#x}{label}")
        if a.save:
            save_json(a.save, snapshot(data))


if __name__ == "__main__":
    main()

