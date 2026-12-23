"""Check coverage snapshots and optionally a target before a game build."""
import argparse
import json
import re
import sys
from ynix_tools import REPORTS, game_path, number, report, run_tool


def coverage(data):
    n = data["instructions"]
    return 100.0 * (n - data["unknown"]) / n if n else 0.0


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--target", action="append", default=[], help="Address to recheck, e.g. ps5:0x13A924D")
    p.add_argument("--tolerance", type=float, default=0.0, help="Allowed percentage point decrease")
    a = p.parse_args()
    if a.tolerance < 0:
        p.error("--tolerance must be nonnegative")
    failures = []
    # Fail quickly on an unchanged target before scanning either whole game.
    for target in a.target:
        try:
            platform, raw = target.split(":", 1)
            if platform not in ("ps4", "ps5"):
                raise ValueError("expected ps4 or ps5")
            address = number(raw)
            proc = run_tool("--preflight", game_path(platform), f"{address:x}")
            match = re.search(r"\[Preflight\] (\w+).*address=0x([0-9a-fA-F]+)", proc.stdout)
            if not match or proc.returncode not in (0, 2):
                failures.append(f"{target}: preflight inconclusive")
            elif proc.returncode == 2 and int(match.group(2), 16) == address:
                failures.append(f"{target}: instruction still unknown")
            else:
                print(f"{target}: initial instruction decoded")
        except (ValueError, OSError) as exc:
            failures.append(f"{target}: {exc}")
    if failures:
        for failure in failures:
            print("FAIL", failure)
        return 1
    for platform in ("ps4", "ps5"):
        baseline = REPORTS / f"coverage_{platform}.json"
        if not baseline.exists():
            failures.append(f"{platform}: missing baseline {baseline}")
            continue
        old = json.loads(baseline.read_text(encoding="utf-8"))
        current = report(game_path(platform))
        if (old["schema"], old["scope"]) != (current["schema"], current["scope"]):
            failures.append(f"{platform}: incompatible baseline")
            continue
        change = coverage(current) - coverage(old)
        print(f"{platform}: {coverage(current):.4f}% ({change:+.4f} pp)")
        if change < -a.tolerance - 1e-9:
            failures.append(f"{platform}: coverage decreased")
    for failure in failures:
        print("FAIL", failure)
    return bool(failures)


if __name__ == "__main__":
    sys.exit(main())

