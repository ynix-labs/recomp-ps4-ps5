"""Compare a short guest instruction sequence with a supplied C++ result snapshot."""
import argparse
import json
from pathlib import Path
import sys
from ynix_tools import Elf, number


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("elf", type=Path)
    p.add_argument("address", type=number)
    p.add_argument("--size", type=int, default=15, help="Maximum bytes to map from the ELF")
    p.add_argument("--steps", type=int, default=1)
    p.add_argument("--state", type=Path, required=True,
                   help="JSON with input registers, optional memory and expected result")
    a = p.parse_args()
    if not 1 <= a.size <= 4096 or a.steps < 1:
        p.error("size must be 1..4096 and steps must be positive")
    try:
        from unicorn import Uc, UC_ARCH_X86, UC_MODE_64, UcError
        import unicorn.x86_const as x86
    except ImportError:
        print("Optional dependency missing: python -m pip install unicorn", file=sys.stderr)
        return 2
    state = json.loads(a.state.read_text(encoding="utf-8"))
    uc = Uc(UC_ARCH_X86, UC_MODE_64)
    pages = set()

    def map_bytes(address, data):
        if not data:
            return
        first, last = address & ~4095, (address + len(data) - 1) & ~4095
        for page in range(first, last + 4096, 4096):
            if page not in pages:
                uc.mem_map(page, 4096)
                pages.add(page)
        uc.mem_write(address, data)

    def reg_id(name):
        name = name.upper()
        if name == "RFLAGS":
            name = "EFLAGS"
        reg = getattr(x86, "UC_X86_REG_" + name, None)
        if reg is None:
            raise ValueError(f"Unknown register: {name}")
        return reg

    try:
        code = Elf(a.elf).read(a.address, a.size)
        map_bytes(a.address, code)
        for block in state.get("memory", []):
            map_bytes(number(block["address"]), bytes.fromhex(block["hex"]))
        for name, value in state.get("registers", {}).items():
            uc.reg_write(reg_id(name), number(value))
        uc.emu_start(a.address, a.address + len(code), count=a.steps)
        expected = state.get("expected", {})
        actual = {name: uc.reg_read(reg_id(name)) for name in expected.get("registers", {})}
        errors = []
        for name, value in expected.get("registers", {}).items():
            if actual[name] != number(value):
                errors.append(f"{name}: got {actual[name]:#x}, expected {number(value):#x}")
        for block in expected.get("memory", []):
            wanted = bytes.fromhex(block["hex"])
            got = bytes(uc.mem_read(number(block["address"]), len(wanted)))
            if got != wanted:
                errors.append(f"memory {block['address']}: got {got.hex()}, expected {wanted.hex()}")
        print(json.dumps({"registers": {k: hex(v) for k, v in actual.items()}, "errors": errors}))
        if not expected.get("registers") and not expected.get("memory"):
            print("No expected snapshot supplied; comparison was not performed.", file=sys.stderr)
            return 2
        return 1 if errors else 0
    except (UcError, ValueError, KeyError) as exc:
        print(f"Emulation failed: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())

