"""Inspect bytes and disassembly at a guest virtual address."""
import argparse
import shutil
import subprocess
import tempfile
from pathlib import Path
from ynix_tools import Elf, number, run_tool


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("elf", type=Path)
    p.add_argument("address", type=number)
    p.add_argument("--size", type=int, default=32)
    p.add_argument("--function", action="store_true", help="Find the containing lifted function (full scan)")
    a = p.parse_args()
    elf = Elf(a.elf)
    data = elf.read(a.address, a.size)
    print(f"{a.address:#x} section={elf.section(a.address) or 'unknown'}", flush=True)
    if a.function:
        import json
        result = run_tool("--locate", a.elf, f"{a.address:x}")
        if result.returncode:
            raise RuntimeError(result.stderr)
        found = json.loads(result.stdout)
        print(f"function={found['name']} start={found['start']:#x}" if found else "function=unknown")
    print(data.hex(" "), flush=True)
    try:
        import capstone
    except ImportError:
        capstone = None
    if capstone:
        dis = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
        for ins in dis.disasm(data, a.address):
            print(f"{ins.address:x}: {ins.mnemonic} {ins.op_str}")
    elif shutil.which("objdump"):
        with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as f:
            f.write(data)
            name = f.name
        try:
            subprocess.run(["objdump", "-D", "-b", "binary", "-m", "i386:x86-64",
                            f"--adjust-vma={a.address:#x}", name], check=True)
        finally:
            Path(name).unlink(missing_ok=True)
    else:
        print("Install capstone or objdump for disassembly.")


if __name__ == "__main__":
    main()

