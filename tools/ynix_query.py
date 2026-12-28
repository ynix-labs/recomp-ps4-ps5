"""Consultas curtas ao código, documentação e C++ gerado do Ynix."""
import hashlib
import os
import argparse
import json
import mmap
from pathlib import Path
import re
import subprocess
import tempfile
import time
import sys

from ynix_tools import ROOT, game_path, module_path, number

GAMES = {
    "ps4": Path("work/PS4/CUSA47783_Vampire_Survivors/build"),
    "ps5": Path("work/PS5/PPSA21703_Vampire_Survivors/build"),
    "limbo": Path("games/build/standalone/Limbo"),
}
SOURCE = ("src", "include", "tests", "tools")
CACHE = ROOT / "build/ynix_function_index.json"
FUNCTION = re.compile(rb"(?m)^void (sub_[0-9a-fA-F]+)\(")


def generated_parts(platform):
    directory = ROOT / GAMES[platform]
    cmake = directory / "CMakeLists.txt"
    if not cmake.exists():
        return []
    # The emitter can leave older, unreferenced parts in the build directory.
    # Only inspect translation units used by the current executable.
    names = set(re.findall(r"\brecompiled_part_\d+\.cpp\b", cmake.read_text(encoding="utf-8-sig")))
    return sorted(directory / name for name in names if (directory / name).is_file())


def function_index(platform, cache=CACHE, parts=None):
    parts = generated_parts(platform) if parts is None else parts
    signature = [(str(p), p.stat().st_size, p.stat().st_mtime_ns) for p in parts]
    try:
        saved = json.loads(cache.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        saved = {}
    entry = saved.get(platform, {})
    if entry.get("signature") == [list(x) for x in signature]:
        return entry["functions"]
    functions = {}
    for p in parts:
        if not p.stat().st_size:
            continue
        with p.open("rb") as f, mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as data:
            for match in FUNCTION.finditer(data):
                end = data.find(b"\n}", match.end())
                if end >= 0:
                    name = match.group(1).decode().lower()
                    if name in functions:
                        raise ValueError(f"Função duplicada em partes ativas: {name}")
                    functions[name] = [str(p), match.start(), end + 2]
    saved[platform] = {"signature": signature, "functions": functions}
    cache.parent.mkdir(parents=True, exist_ok=True)
    cache.write_text(json.dumps(saved, separators=(",", ":")), encoding="utf-8")
    return functions


def function_text(platform, name):
    name = name.lower()
    if name.startswith("0x"):
        name = "sub_" + format(number(name), "x")
    entry = function_index(platform).get(name)
    if not entry:
        raise ValueError(f"Função {name} não encontrada no C++ gerado de {platform}")
    path, start, end = entry
    with open(path, "rb") as f:
        f.seek(start)
        text = f.read(end - start).decode("utf-8", "replace")
    return path, text


def edges(text):
    address = ""
    for line in text.splitlines():
        m = re.search(r"// 0x([0-9A-Fa-f]+):", line)
        if m:
            address = m.group(1).lower()
        jump = re.search(r"goto loc_([0-9a-f]+)", line)
        if jump and address and int(jump.group(1), 16) < int(address, 16):
            yield f"0x{address} -> 0x{jump.group(1)}"
        if "unhandled opcode" in line:
            yield line.strip()


def search_files(area, platform):
    if area == "generated":
        return generated_parts(platform)
    roots = ("docs", "metas") if area == "docs" else SOURCE
    return sorted(p for root in roots for p in (ROOT / root).rglob("*")
                  if p.is_file() and p.suffix.lower() in (".cpp", ".hpp", ".h", ".py", ".md", ".cmake")
                  and "__pycache__" not in p.parts)


def search(area, platform, query, limit):
    found = 0
    for path in search_files(area, platform):
        with path.open(encoding="utf-8", errors="replace") as f:
            for n, line in enumerate(f, 1):
                if query.lower() in line.lower():
                    yield f"{path.relative_to(ROOT)}:{n}: {line.strip()[:220]}"
                    found += 1
                    if found >= limit:
                        return




def generated_fingerprints(directory):
    paths = [directory / "recompiled_main.cpp", directory / "recompiled_functions.hpp",
             directory / "CMakeLists.txt", *directory.glob("recompiled_part_*.cpp")]
    result = {}
    for path in paths:
        if path.is_file():
            stat = path.stat()
            with path.open("rb") as f:
                digest = hashlib.file_digest(f, "sha256").digest()
            result[path] = (digest, stat.st_atime_ns, stat.st_mtime_ns)
    return result


def restore_unchanged_timestamps(fingerprints):
    for path, (digest, atime, mtime) in fingerprints.items():
        if path.is_file():
            with path.open("rb") as f:
                current = hashlib.file_digest(f, "sha256").digest()
            if current == digest:
                os.utime(path, ns=(atime, mtime))

def seed_manifest(platform):
    if platform != "limbo":
        return []
    path = ROOT / "tools/seeds/limbo.txt"
    if not path.is_file():
        return []
    seeds = []
    for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        value = line.split("#", 1)[0].strip()
        if not value:
            continue
        try:
            seeds.append(number(value))
        except ValueError as exc:
            raise ValueError(f"Seed inválida em {path}:{line_number}: {value}") from exc
    return seeds

def early_publication_manifest(platform):
    if platform != "limbo":
        return []
    path = ROOT / "tools/seeds/limbo_early_publications.txt"
    if not path.is_file():
        return []
    publications = []
    for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        values = line.split("#", 1)[0].split()
        if not values:
            continue
        if len(values) != 4:
            raise ValueError(f"Publicação inválida em {path}:{line_number}: esperado callsite, alvo, global e registrador")
        try:
            publications.append(tuple(number(value) for value in values))
        except ValueError as exc:
            raise ValueError(f"Publicação inválida em {path}:{line_number}: {' '.join(values)}") from exc
        if publications[-1][3] >= 16:
            raise ValueError(f"Registrador fora do intervalo em {path}:{line_number}")
    return publications

def early_call_move_manifest(platform):
    if platform != "limbo":
        return []
    path = ROOT / "tools/seeds/limbo_call_moves.txt"
    if not path.is_file():
        return []
    moves = []
    for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        values = line.split("#", 1)[0].split()
        if not values:
            continue
        if len(values) != 3:
            raise ValueError(f"Movimentação inválida em {path}:{line_number}: esperado callsite original, alvo e callsite de destino")
        try:
            moves.append(tuple(number(value) for value in values))
        except ValueError as exc:
            raise ValueError(f"Movimentação inválida em {path}:{line_number}: {' '.join(values)}") from exc
    return moves

def build_game(platform, generate=False, jobs=3, seeds=()):
    directory = ROOT / GAMES[platform]
    directory.mkdir(parents=True, exist_ok=True)
    if generate:
        fingerprints = generated_fingerprints(directory)
        command = [str(ROOT / "build/ps4recomp.exe"), str(game_path(platform))]
        command += ["--module", str(module_path(platform))]
        if platform == "limbo":
            command += ["-o", str(directory), "--name", "Limbo", "--pack-assets",
                        str(ROOT / "work/limbo/extract_full/uroot/uroot")]
        else:
            command += ["-o", str(directory), "--name", "VampireSurvivors" + platform.upper()]
        all_seeds = dict.fromkeys((*seed_manifest(platform), *seeds))
        for seed in all_seeds:
            command += ["--seed", f"0x{seed:x}"]
        for call_site, target, global_address, source_register in early_publication_manifest(platform):
            command += ["--publish-before-call", f"0x{call_site:x}", f"0x{target:x}",
                        f"0x{global_address:x}", f"0x{source_register:x}"]
        for original_callsite, target, before_callsite in early_call_move_manifest(platform):
            command += ["--move-call-before", f"0x{original_callsite:x}", f"0x{target:x}",
                        f"0x{before_callsite:x}"]
        with (directory / "generation.log").open("w", encoding="utf-8") as log:
            result = subprocess.run(command, cwd=ROOT, stdout=log, stderr=subprocess.STDOUT)
        if result.returncode:
            return result.returncode
        restore_unchanged_timestamps(fingerprints)
    build_dir = directory / ("build" if platform == "limbo" else "cmake-mingw")
    with (directory / "build.log").open("w", encoding="utf-8") as log:
        result = subprocess.run(["cmake", "--build", str(build_dir), "-j", str(jobs)],
                                cwd=ROOT, stdout=log, stderr=subprocess.STDOUT)
    return result.returncode


def run_game(platform, seconds):
    directory = ROOT / GAMES[platform]
    exe = (directory / "build/Limbo.exe" if platform == "limbo" else
           directory / "cmake-mingw" / ("VampireSurvivors" + platform.upper() + ".exe"))
    if platform == "limbo":
        env = os.environ.copy()
        env["YNIX_PAUSE_ON_EXIT"] = "0"
        process = subprocess.Popen([str(exe)], cwd=directory, stdout=subprocess.PIPE,
                                   stderr=subprocess.PIPE, text=True, encoding="utf-8",
                                   errors="replace", env=env)
        timed_out = False
        try:
            stdout, stderr = process.communicate(timeout=seconds)
        except subprocess.TimeoutExpired:
            timed_out = True
            process.kill()
            stdout, stderr = process.communicate()
        (directory / "runtime-console.log").write_text(stdout, encoding="utf-8")
        (directory / "runtime-error-console.log").write_text(stderr, encoding="utf-8")
        if stdout:
            sys.stdout.write(stdout)
            sys.stdout.flush()
        if stderr:
            sys.stderr.write(stderr)
            sys.stderr.flush()
        return 124 if timed_out else process.returncode
    with (directory / "runtime.log").open("w", encoding="utf-8") as out, \
         (directory / "runtime-error.log").open("w", encoding="utf-8") as err:
        process = subprocess.Popen([str(exe)], cwd=ROOT, stdout=out, stderr=err)
        try:
            return process.wait(timeout=seconds)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()
            return 124



def trace_game(platform, details=False):
    directory = ROOT / GAMES[platform]
    exe = (directory / "build/Limbo.exe" if platform == "limbo" else
           directory / "cmake-mingw" / ("VampireSurvivors" + platform.upper() + ".exe"))
    script = "set pagination off\n"
    if platform == "limbo":
        script += f'file "{exe.as_posix()}"\n'
        script += "catch throw\nrun\nbt 12\ninfo registers\n" if details else "break __cxa_throw\nrun\nbt 12\n"
        with tempfile.NamedTemporaryFile(mode="w", suffix=".gdb", encoding="ascii", dir=ROOT / "build",
                                         delete=False) as f:
            f.write(script + "quit\n")
            name = Path(f.name)
        try:
            # GDB parses -x paths itself, so pass a relative forward-slash path
            # instead of a Windows absolute path that may contain spaces.
            script_path = Path(os.path.relpath(name, directory)).as_posix()
            result = subprocess.run(["gdb", "-q", "-batch", "-x", script_path], cwd=directory,
                                    capture_output=True, text=True, errors="replace", timeout=60)
            output = result.stdout + result.stderr
            if result.returncode:
                detail = "\n".join(output.splitlines()[-8:])[:600]
                raise RuntimeError(f"GDB falhou ({result.returncode}): {detail}")
            return [line[:250] for line in output.splitlines()
                    if line.strip() and not line.lstrip().startswith(("Reading symbols", "Starting program", "[Thread"))][:120]
        finally:
            name.unlink(missing_ok=True)
    if details:
        context_offset = "0x2b0" if platform == "ps4" else "0x190"
        script += ("catch throw\nrun\nbt 12\nframe 3\ninfo frame\ninfo registers\n"
                   "info symbol $pc\nx/12i $pc-0x30\nx/32gx $rbp-0x40\n"
                   f"set $guest_ctx = *(unsigned long long*)($rbp+{context_offset})\n"
                   "printf \"guest_ctx=%p\\n\", $guest_ctx\n"
                   "x/16gx $guest_ctx\n")
    else:
        script += "break __cxa_throw\nrun\nbt 12\n"
    if not script.endswith("quit\n"):
        script += "quit\n"
    with tempfile.NamedTemporaryFile(mode="w", suffix=".gdb", encoding="ascii", dir=ROOT / "build",
                                     delete=False) as f:
        f.write(script)
        name = Path(f.name)
    try:
        result = subprocess.run(["gdb", "-q", "-batch", "-x", name.relative_to(ROOT).as_posix(), "--args", exe.relative_to(ROOT).as_posix()],
                                cwd=ROOT, capture_output=True, text=True, errors="replace", timeout=60)
        output_lines = (result.stdout + result.stderr).splitlines()
        if details:
            return [line[:250] for line in output_lines if line.strip() and
                    not line.lstrip().startswith(("Reading symbols", "Starting program", "[Thread", "Breakpoint ", "warning:"))][:120]
        lines = [line[:250] for line in output_lines if line.startswith("#")]
        if not lines:
            return ["Sem pilha disponível. " + result.stderr.strip()[:200]]
        return lines[:12]
    finally:
        name.unlink(missing_ok=True)


def sample_game(platform, seconds=3):
    directory = ROOT / GAMES[platform]
    exe = (directory / "build/Limbo.exe" if platform == "limbo" else
           directory / "cmake-mingw" / ("VampireSurvivors" + platform.upper() + ".exe"))
    with tempfile.NamedTemporaryFile(mode="w", suffix=".gdb", encoding="ascii",
                                     dir=ROOT / "build", delete=False) as f:
        f.write("set pagination off\nthread 1\nbt 12\ndetach\nquit\n")
        name = Path(f.name)
    process = None
    try:
        with open(__import__("os").devnull, "wb") as sink:
            process = subprocess.Popen([str(exe)], cwd=directory if platform == "limbo" else ROOT,
                                       stdout=sink, stderr=sink)
            time.sleep(seconds)
            if process.poll() is not None:
                return [f"Processo encerrou com código {process.returncode}. Use trace."]
            result = subprocess.run(["gdb", "-q", "-batch", "-p", str(process.pid),
                                     "-x", name.relative_to(ROOT).as_posix()], cwd=ROOT,
                                    capture_output=True, text=True, errors="replace", timeout=30)
        return [line.strip()[:250] for line in (result.stdout + result.stderr).splitlines()
                if line.strip().startswith("#")][:12] or ["Sem pilha disponível."]
    finally:
        if process is not None and process.poll() is None:
            process.kill()
            process.wait()
        name.unlink(missing_ok=True)

def relocations_at(platform, address):
    command = [str(ROOT / "build/ps4recomp.exe"), "--relocations-at",
               str(game_path(platform)), f"0x{number(address):x}"]
    result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True,
                            encoding="utf-8", errors="replace")
    output = result.stdout + result.stderr
    if output:
        print(output, end="" if output.endswith("\n") else "\n")
    return result.returncode

def log_tail(path, count=3):
    if not path.exists():
        return []
    with path.open("rb") as f:
        f.seek(max(0, path.stat().st_size - 8192))
        return [line[:240] for line in f.read().decode("utf-8", "replace").splitlines()[-count:]]


def run_sequential(platforms, operation):
    """Run one platform operation at a time, preserving platform order."""
    return [operation(platform) for platform in platforms]


def selected_platforms(platform):
    """Keep the historical pair meaning of `both`; Limbo is always explicit."""
    return ["ps4", "ps5"] if platform == "both" else [platform]

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("paths")
    relocation_parser = sub.add_parser("relocations")
    relocation_parser.add_argument("platform", choices=GAMES)
    relocation_parser.add_argument("address", type=number)
    for name in ("build", "run", "status", "trace", "sample"):
        p = sub.add_parser(name)
        p.add_argument("platform", choices=(*GAMES, "both"))
        if name == "trace":
            p.add_argument("--details", action="store_true")
        if name == "build":
            p.add_argument("--generate", action="store_true")
            p.add_argument("--jobs", type=int, default=3)
            p.add_argument("--seed", action="append", type=number, default=[],
                           help="Adicionar endereço inicial na geração (repetível; requer --generate)")
        if name == "sample":
            p.add_argument("--seconds", type=int, default=3)
        if name == "run":
            p.add_argument("--seconds", type=int, default=20)

    s = sub.add_parser("search")
    s.add_argument("query")
    s.add_argument("--area", choices=("source", "docs", "generated"), default="source")
    s.add_argument("--platform", choices=GAMES, default="ps4")
    s.add_argument("--limit", type=int, default=15)
    for name in ("function", "edges", "inspect"):
        p = sub.add_parser(name)
        p.add_argument("platform", choices=GAMES)
        p.add_argument("address")
        p.add_argument("--lines", type=int, default=50)
        if name == "function":
            p.add_argument("--from-address", type=number)
            p.add_argument("--to-address", type=number)
            p.add_argument("--summary", action="store_true", help="Mostrar apenas instruções e desvios")
    a = parser.parse_args()
    try:
        if a.command == "paths":
            for platform, path in GAMES.items():
                print(f"{platform} build={ROOT / path} elf={game_path(platform)}")
        elif a.command == "relocations":
            return relocations_at(a.platform, a.address)
        elif a.command in ("build", "run", "status", "trace", "sample"):
            platforms = selected_platforms(a.platform)
            if a.command == "sample":
                if a.seconds < 1:
                    raise ValueError("--seconds deve ser positivo")
                for platform in platforms:
                    print(platform)
                    print("\n".join(sample_game(platform, a.seconds)))
                return 0
            if a.command == "trace":
                for platform in platforms:
                    print(platform)
                    print("\n".join(trace_game(platform, a.details)))
                return 0
            if a.command == "status":
                for platform in platforms:
                    directory = ROOT / GAMES[platform]
                    print(platform)
                    names = (("build.log", "runtime-console.log", "runtime-error-console.log")
                             if platform == "limbo" else
                             ("build.log", "runtime-error.log", "runtime.log"))
                    for name in names:
                        print(f"  {name}: " + " | ".join(log_tail(directory / name)))
                return 0
            if a.command == "build":
                if a.jobs < 1:
                    raise ValueError("--jobs deve ser positivo")
                if a.seed and not a.generate:
                    raise ValueError("--seed requer --generate")
                operation = lambda p: build_game(p, a.generate, a.jobs, a.seed)
            else:
                if a.seconds < 1:
                    raise ValueError("--seconds deve ser positivo")
                operation = lambda p: run_game(p, a.seconds)
            # Keep one game build/runtime active at a time. These generated
            # translation units are large and parallel builds compete for RAM.
            codes = run_sequential(platforms, operation)
            for platform, code in zip(platforms, codes):
                print(f"{platform}: {code}")
            return 0 if all(c == 0 for c in codes) else 1
        elif a.command == "search":
            if a.limit < 1:
                raise ValueError("--limit deve ser positivo")
            for line in search(a.area, a.platform, a.query, a.limit):
                print(line)
        elif a.command == "inspect":
            if a.platform == "limbo":
                path, text = function_text(a.platform, a.address)
                target = number(a.address)
                lines = text.splitlines()
                matched = [i for i, line in enumerate(lines)
                           if (m := re.search(r"// 0x([0-9A-Fa-f]+):", line))
                           and int(m.group(1), 16) == target]
                if not matched:
                    raise ValueError(f"Endereço {a.address} não aparece como instrução no C++ gerado")
                center = matched[0]
                before = max(0, a.lines // 2)
                start = max(0, center - before)
                end = min(len(lines), start + max(1, a.lines))
                start = max(0, end - max(1, a.lines))
                print(f"[C++ gerado] {Path(path).relative_to(ROOT)} — endereço 0x{target:x}")
                print("\n".join(lines[start:end]))
                return 0
            return subprocess.call([sys.executable, str(ROOT / "tools/inspect_addr.py"),
                                    str(game_path(a.platform)), a.address,
                                    "--size", str(min(256, max(1, a.lines)))])
        else:
            path, text = function_text(a.platform, a.address)
            print(Path(path).relative_to(ROOT))
            lines = edges(text) if a.command == "edges" else text.splitlines()
            if a.command == "function":
                original_lines = lines
                def filtered():
                    address = None
                    for line in original_lines:
                        match = re.search(r"// 0x([0-9A-Fa-f]+):", line)
                        if match:
                            address = int(match.group(1), 16)
                        if a.from_address is not None and (address is None or address < a.from_address):
                            continue
                        if a.to_address is not None and address is not None and address > a.to_address:
                            continue
                        if not a.summary or match or "goto loc_" in line or re.search(r"^\s+sub_[0-9a-f]+\(", line):
                            yield line
                lines = filtered()
            import itertools
            for line in itertools.islice(lines, max(1, a.lines)):
                print(line[:300])
        return 0
    except (OSError, ValueError, KeyError, RuntimeError, subprocess.TimeoutExpired) as exc:
        print(f"Erro: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
