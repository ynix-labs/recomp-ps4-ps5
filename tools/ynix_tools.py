"""Shared helpers for local Ynix diagnostics. No third-party Python dependencies."""
import json
import os
from pathlib import Path
import struct
import subprocess

ROOT = Path(__file__).resolve().parents[1]
TOOL = ROOT / "build" / ("ps4recomp.exe" if os.name == "nt" else "ps4recomp")
REPORTS = ROOT / "tools" / "reports"


def number(value):
    return int(value, 0) if isinstance(value, str) else int(value)


def game_path(platform):
    if platform == "ps4":
        return ROOT / "work/PS4/CUSA47783_Vampire_Survivors/extraction/CUSA47783_decrypted.elf"
    if platform == "limbo":
        return ROOT / "work/limbo/eboot.bin"
    matches = [p for p in (ROOT / "games/examples/ps5").rglob("eboot.bin")
               if "PPSA21703" in str(p)]
    if len(matches) != 1:
        raise ValueError("Expected one PS5 PPSA21703 eboot.bin; pass the ELF path explicitly")
    return matches[0]


def module_path(platform):
    if platform == "ps4":
        root = ROOT / "work/PS4/CUSA47783_Vampire_Survivors/extraction/reference_tool_output"
        matches = sorted(root.rglob("Il2CppUserAssemblies.prx"))
    elif platform == "ps5":
        candidate = game_path("ps5").parent / "Media/Modules/Il2cppUserAssemblies.prx"
        matches = [candidate] if candidate.is_file() else []
    elif platform == "limbo":
        candidate = ROOT / "work/limbo/extract_full/uroot/uroot/sce_module/libc.prx"
        matches = [candidate] if candidate.is_file() else []
    else:
        raise ValueError(f"Unsupported platform: {platform}")
    if len(matches) != 1:
        label = "libc module" if platform == "limbo" else "IL2CPP module"
        raise ValueError(f"Expected one {label} for {platform}, found {len(matches)}")
    return matches[0]


def run_tool(*args):
    p = subprocess.run([str(TOOL), *map(str, args)], cwd=ROOT, capture_output=True,
                       text=True, encoding="utf-8", errors="replace", timeout=300)
    return p


def report(path):
    p = run_tool("--report-json", path)
    if p.returncode:
        raise RuntimeError(p.stderr.strip() or p.stdout.strip() or f"report exit {p.returncode}")
    data = json.loads(p.stdout)
    if data.get("schema") != 1:
        raise ValueError("Unsupported report schema")
    return data


def snapshot(data):
    return {k: data[k] for k in ("schema", "scope", "functions", "instructions",
                                 "unknown", "unknown_groups")}


def save_json(path, data):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")


class Elf:
    """Read file-backed ELF64 little-endian load segments and optional section names."""
    def __init__(self, path):
        self.path = Path(path)
        with self.path.open("rb") as f:
            h = f.read(64)
            if len(h) != 64 or h[:6] != b"\x7fELF\x02\x01":
                raise ValueError("Expected a little-endian ELF64 file")
            phoff, shoff = struct.unpack_from("<QQ", h, 32)
            phsize, phnum, shsize, shnum, shstr = struct.unpack_from("<HHHHH", h, 54)
            self.segments = []
            if phsize < 56 and phnum:
                raise ValueError("Invalid program header size")
            for i in range(phnum):
                f.seek(phoff + i * phsize)
                raw = f.read(56)
                if len(raw) != 56:
                    raise ValueError("Truncated program header")
                kind, flags, off, va, _, filesz, memsz, _ = struct.unpack("<IIQQQQQQ", raw)
                if kind == 1:
                    self.segments.append((va, filesz, off, flags, memsz))
            self.sections = []
            # Some console ELFs retain an unusable section table. Program headers
            # remain sufficient for address inspection.
            file_size = self.path.stat().st_size
            if shoff and shsize >= 64 and 0 < shstr < shnum and shoff + shsize * shnum <= file_size:
                headers = []
                for i in range(shnum):
                    f.seek(shoff + i * shsize)
                    raw = f.read(64)
                    if len(raw) != 64:
                        raise ValueError("Truncated section header")
                    headers.append(struct.unpack("<IIQQQQIIQQ", raw))
                names = headers[shstr]
                f.seek(names[4])
                strings = f.read(names[5])
                for s in headers:
                    end = strings.find(b"\0", s[0])
                    name = strings[s[0]:end].decode("utf-8", "replace") if end >= 0 else ""
                    if s[2] & 2:
                        self.sections.append((s[3], s[5], name))

    def read(self, address, size):
        if size < 0:
            raise ValueError("Negative size")
        for va, filesz, off, flags, _ in self.segments:
            if va <= address < va + filesz:
                count = min(size, va + filesz - address)
                with self.path.open("rb") as f:
                    f.seek(off + address - va)
                    return f.read(count)
        raise ValueError(f"Address {address:#x} is not file-backed")

    def section(self, address):
        return next((name for va, size, name in self.sections if va <= address < va + size), None)



def sample_mnemonic(elf, address):
    """Disassemble one sample when capstone or objdump is available."""
    data = elf.read(address, 15)
    try:
        import capstone
    except ImportError:
        capstone = None
    if capstone:
        ins = next(capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64).disasm(data, address, count=1), None)
        return ins.mnemonic if ins else "?"
    import re
    import shutil
    import tempfile
    if not shutil.which("objdump"):
        return "?"
    with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as f:
        f.write(data)
        name = f.name
    try:
        p = subprocess.run(["objdump", "-D", "-b", "binary", "-m", "i386:x86-64",
                            f"--adjust-vma={address:#x}", name], capture_output=True, text=True)
        for line in p.stdout.splitlines():
            parts = line.split("\t")
            if len(parts) >= 3 and re.match(r"^\s*[0-9a-fA-F]+:$", parts[0]):
                return parts[2].strip().split()[0] if parts[2].strip() else "?"
        return "?"
    finally:
        Path(name).unlink(missing_ok=True)
