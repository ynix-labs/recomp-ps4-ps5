"""Print a C++ byte fixture at an address. The requested size is explicit."""
import argparse
from pathlib import Path
from ynix_tools import Elf, number


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("elf", type=Path)
    p.add_argument("address", type=number)
    p.add_argument("--size", type=int, default=16)
    a = p.parse_args()
    if not 1 <= a.size <= 4096:
        p.error("--size must be between 1 and 4096")
    data = Elf(a.elf).read(a.address, a.size)
    print(f"// Guest bytes at {a.address:#x}; verify instruction boundaries before testing.")
    print("const uint8_t code[] = {" + ", ".join(f"0x{x:02X}" for x in data) + "};")


if __name__ == "__main__":
    main()

