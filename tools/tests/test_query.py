import sys
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import ynix_query as query
from ynix_query import build_game, edges, early_call_move_manifest, early_publication_manifest, function_index, relocations_at, run_sequential


class QueryTests(unittest.TestCase):
    def test_index_and_edges(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            part = root / "part.cpp"
            part.write_text("void sub_10() {\n // 0x20: jmp\n goto loc_10;\n}\n", encoding="utf-8")
            cache = root / "cache.json"
            index = function_index("ps4", cache, [part])
            self.assertIn("sub_10", index)
            self.assertEqual(list(edges(part.read_text())), ["0x20 -> 0x10"])
            part.write_text("void sub_30() {\n}\n", encoding="utf-8")
            self.assertIn("sub_30", function_index("ps4", cache, [part]))

    def test_build_forwards_repeated_seeds_to_generator(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            calls = []
            manifest = root / "tools/seeds/limbo.txt"
            manifest.parent.mkdir(parents=True)
            manifest.write_text("# previously validated\n0x192d00\n0x1936d0\n0x5cfd10\n0x574950\n0x588770\n0x574aa0\n0x5c87f0\n0x5c8e68\n0x1b920f\n0x1b9580\n0x3b980\n0x1b7980\n0x1b9b50\n0x1b9bf0\n0x1a6480\n0x1a8590\n0x1b93e0\n0x1a8be0\n0x1bb7bd\n0x1b919e\n0x3adf0\n0x48cc0\n0x18aef0\n0x3d8b0\n0x2140b7\n0x3df90\n0x2f45f0\n0x3d360\n0x3d280\n0x3d1a0\n0x3d0d0\n0x1ba6b0\n0x219289\n0x37a1f0\n0x2f45d0\n0x2164ec\n0x39d20\n0x1bbea0\n0x2ea970\n0x1bd200\n0x1bdd70\n0x1bdbd0\n0x1bc960\n0x1bca30\n0x1bcb10\n0x1bd6e0\n0x1be520\n0x1bdd10\n0x1bccd0\n0x1a78c0\n0x1bbde0\n0x1bbdc0\n0x1bd7c0\n0x1a6a50\n0x1bc030\n0x1a6ac0\n0x1bc0c0\n0x1a77f0\n0x1a7800\n0x1bc630\n0x1bc870\n0x1bced0\n0x1bcfc0\n0x1bd0b0\n0x1bcab0\n0x1bcad0\n0x1bd990\n0x1bda80\n0x1a6b80\n0x1be130\n0x1be220\n0x1be310\n0x1be420\n0x1a7810\n0x1be7f0\n0x1a6c20\n0x1a6c40\n0x1a6c50\n0x1be730\n0x1be740\n0x1be600\n0x1be610\n0x1a6e70\n0x1be7a0\n0x1be7b0\n0x1bc450\n0x1beaa0\n0x1beb50\n0x1beb30\n0x1bee90\n0x1bec10\n", encoding="utf-8")
            with manifest.open("a", encoding="utf-8") as seed_file:
                seed_file.write("0x3ab40\n0x3aae0\n0x3a880\n0x3a8c0\n0x3a900\n")
            (manifest.parent / "limbo_early_publications.txt").write_text(
                "0x28a0b 0x46d60 0x516e28 3\n", encoding="utf-8")
            (manifest.parent / "limbo_call_moves.txt").write_text(
                "0x1b0e1 0x2f970 0x28a0b\n", encoding="utf-8")

            def fake_run(args, **kwargs):
                calls.append(args)
                return query.subprocess.CompletedProcess(args, 0, "", "")

            with patch.object(query, "ROOT", root), \
                 patch.object(query, "GAMES", {"limbo": Path("games/build/standalone/Limbo")}), \
                 patch.object(query, "game_path", return_value=root / "eboot.bin"), \
                 patch.object(query, "module_path", return_value=root / "libc.prx"), \
                 patch.object(query.subprocess, "run", side_effect=fake_run):
                self.assertEqual(build_game("limbo", generate=True, jobs=2,
                                            seeds=(0x18BA50, 0x1936D0)), 0)

            self.assertEqual(calls[0][2:4], ["--module", str(root / "libc.prx")])
            self.assertEqual(calls[0][-203:], [
                "--seed", "0x192d00", "--seed", "0x1936d0", "--seed", "0x5cfd10",
                "--seed", "0x574950", "--seed", "0x588770", "--seed", "0x574aa0",
                "--seed", "0x5c87f0",
                "--seed", "0x5c8e68", "--seed", "0x1b920f", "--seed", "0x1b9580",
                "--seed", "0x3b980", "--seed", "0x1b7980", "--seed", "0x1b9b50",
                "--seed", "0x1b9bf0",
                "--seed", "0x1a6480",
                "--seed", "0x1a8590",
                "--seed", "0x1b93e0",
                "--seed", "0x1a8be0",
                "--seed", "0x1bb7bd",
                "--seed", "0x1b919e",
                "--seed", "0x3adf0",
                "--seed", "0x48cc0",
                "--seed", "0x18aef0",
                "--seed", "0x3d8b0",
                "--seed", "0x2140b7",
                "--seed", "0x3df90",
                "--seed", "0x2f45f0",
                "--seed", "0x3d360",
                "--seed", "0x3d280",
                "--seed", "0x3d1a0",
                "--seed", "0x3d0d0",
                "--seed", "0x1ba6b0",
                "--seed", "0x219289",
                "--seed", "0x37a1f0",
                "--seed", "0x2f45d0",
                "--seed", "0x2164ec",
                "--seed", "0x39d20",
                "--seed", "0x1bbea0",
                "--seed", "0x2ea970",
                "--seed", "0x1bd200",
                "--seed", "0x1bdd70",
                "--seed", "0x1bdbd0",
                "--seed", "0x1bc960",
                "--seed", "0x1bca30",
                "--seed", "0x1bcb10",
                "--seed", "0x1bd6e0",
                "--seed", "0x1be520",
                "--seed", "0x1bdd10",
                "--seed", "0x1bccd0",
                "--seed", "0x1a78c0", "--seed", "0x1bbde0", "--seed", "0x1bbdc0",
                "--seed", "0x1bd7c0", "--seed", "0x1a6a50", "--seed", "0x1bc030",
                "--seed", "0x1a6ac0", "--seed", "0x1bc0c0", "--seed", "0x1a77f0",
                "--seed", "0x1a7800", "--seed", "0x1bc630", "--seed", "0x1bc870",
                "--seed", "0x1bced0",
                "--seed", "0x1bcfc0", "--seed", "0x1bd0b0", "--seed", "0x1bcab0",
                "--seed", "0x1bcad0", "--seed", "0x1bd990", "--seed", "0x1bda80",
                "--seed", "0x1a6b80", "--seed", "0x1be130", "--seed", "0x1be220",
                "--seed", "0x1be310", "--seed", "0x1be420", "--seed", "0x1a7810",
                "--seed", "0x1be7f0", "--seed", "0x1a6c20", "--seed", "0x1a6c40",
                "--seed", "0x1a6c50", "--seed", "0x1be730", "--seed", "0x1be740",
                "--seed", "0x1be600", "--seed", "0x1be610", "--seed", "0x1a6e70",
                "--seed", "0x1be7a0", "--seed", "0x1be7b0", "--seed", "0x1bc450",
                "--seed", "0x1beaa0", "--seed", "0x1beb50", "--seed", "0x1beb30",
                "--seed", "0x1bee90", "--seed", "0x1bec10", "--seed", "0x3ab40",
                "--seed", "0x3aae0", "--seed", "0x3a880", "--seed", "0x3a8c0",
                "--seed", "0x3a900",
                "--seed", "0x18ba50",
                "--publish-before-call", "0x28a0b", "0x46d60", "0x516e28", "0x3",
                "--move-call-before", "0x1b0e1", "0x2f970", "0x28a0b"
            ])
            self.assertEqual(calls[1][:2], ["cmake", "--build"])

    def test_reads_limbo_early_publications(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            path = root / "tools/seeds/limbo_early_publications.txt"
            path.parent.mkdir(parents=True)
            path.write_text("# observed reentrant constructor\n0x28a0b 0x46d60 0x516e28 3\n", encoding="utf-8")
            with patch.object(query, "ROOT", root):
                self.assertEqual(early_publication_manifest("limbo"), [(0x28A0B, 0x46D60, 0x516E28, 3)])
                self.assertEqual(early_publication_manifest("ps4"), [])

    def test_reads_limbo_call_moves(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            path = root / "tools/seeds/limbo_call_moves.txt"
            path.parent.mkdir(parents=True)
            path.write_text("# constructor ordered after object publication\n0x1b0e1 0x2f970 0x28a0b\n", encoding="utf-8")
            with patch.object(query, "ROOT", root):
                self.assertEqual(early_call_move_manifest("limbo"), [(0x1B0E1, 0x2F970, 0x28A0B)])
                self.assertEqual(early_call_move_manifest("ps4"), [])

    def test_relocations_query_calls_cli_with_guest_address(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            call = []
            def fake_run(args, **kwargs):
                call.append(args)
                return query.subprocess.CompletedProcess(args, 0, "[Relocation] none\n", "")
            with patch.object(query, "ROOT", root), \
                 patch.object(query, "game_path", return_value=root / "eboot.bin"), \
                 patch.object(query.subprocess, "run", side_effect=fake_run):
                self.assertEqual(relocations_at("limbo", 0x515260), 0)
            self.assertEqual(call[0][-2:], [str(root / "eboot.bin"), "0x515260"])


from ynix_query import log_tail

class RuntimeQueryTests(unittest.TestCase):
    def test_tail_is_bounded(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "log"
            p.write_text("first\n" + "x" * 400 + "\nlast\n", encoding="utf-8")
            lines = log_tail(p, 2)
            self.assertEqual(len(lines[0]), 240)
            self.assertEqual(lines[1], "last")
            self.assertEqual(log_tail(p.parent / "missing"), [])

    def test_platform_operations_run_in_order(self):
        events = []

        def operation(platform):
            events.append(f"start:{platform}")
            events.append(f"end:{platform}")
            return platform

        self.assertEqual(run_sequential(("ps4", "ps5"), operation), ["ps4", "ps5"])
        self.assertEqual(events, ["start:ps4", "end:ps4", "start:ps5", "end:ps5"])

    def test_limbo_trace_uses_relative_gdb_script_from_game_directory(self):
        with tempfile.TemporaryDirectory(prefix="Ynix project with spaces ") as tmp:
            root = Path(tmp)
            directory = root / "games/build/standalone/Limbo"
            (root / "build").mkdir()
            (directory / "build").mkdir(parents=True)
            exe = directory / "build/Limbo.exe"
            exe.write_bytes(b"")

            def fake_run(args, cwd, **kwargs):
                self.assertEqual(Path(cwd), directory)
                script_path = Path(cwd) / args[4]
                script = script_path.read_text(encoding="ascii")
                self.assertIn(f'file "{exe.as_posix()}"', script)
                self.assertIn("break __cxa_throw", script)
                return query.subprocess.CompletedProcess(args, 0, "Breakpoint 1\n", "")

            with patch.object(query, "ROOT", root), \
                 patch.object(query, "GAMES", {"limbo": Path("games/build/standalone/Limbo")}), \
                 patch.object(query.subprocess, "run", side_effect=fake_run):
                lines = query.trace_game("limbo")
            self.assertEqual(lines, ["Breakpoint 1"])

    def test_limbo_trace_reports_gdb_failure(self):
        with tempfile.TemporaryDirectory(prefix="Ynix project with spaces ") as tmp:
            root = Path(tmp)
            directory = root / "games/build/standalone/Limbo"
            (root / "build").mkdir()
            (directory / "build").mkdir(parents=True)
            (directory / "build/Limbo.exe").write_bytes(b"")
            failed = query.subprocess.CompletedProcess([], 1, "", "script not found")
            with patch.object(query, "ROOT", root), \
                 patch.object(query, "GAMES", {"limbo": Path("games/build/standalone/Limbo")}), \
                 patch.object(query.subprocess, "run", return_value=failed):
                with self.assertRaisesRegex(RuntimeError, r"GDB falhou \(1\)"):
                    query.trace_game("limbo")

    def test_limbo_trace_cli_returns_failure_when_gdb_fails(self):
        with tempfile.TemporaryDirectory(prefix="Ynix project with spaces ") as tmp:
            root = Path(tmp)
            directory = root / "games/build/standalone/Limbo"
            (root / "build").mkdir()
            (directory / "build").mkdir(parents=True)
            (directory / "build/Limbo.exe").write_bytes(b"")
            failed = query.subprocess.CompletedProcess([], 1, "", "script not found")
            with patch.object(query, "ROOT", root), \
                 patch.object(query, "GAMES", {"limbo": Path("games/build/standalone/Limbo")}), \
                 patch.object(query.sys, "argv", ["ynix_query.py", "trace", "limbo"]), \
                 patch.object(query.subprocess, "run", return_value=failed):
                self.assertEqual(query.main(), 1)
from ynix_query import generated_fingerprints, restore_unchanged_timestamps

class FingerprintTests(unittest.TestCase):
    def test_preserves_only_unchanged_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            a = root / "recompiled_part_0.cpp"
            b = root / "recompiled_part_1.cpp"
            a.write_text("one")
            b.write_text("two")
            before = generated_fingerprints(root)
            a.write_text("one")
            b.write_text("changed")
            restore_unchanged_timestamps(before)
            self.assertEqual(a.stat().st_mtime_ns, before[a][2])
            self.assertEqual(b.read_text(), "changed")


if __name__ == "__main__":
    unittest.main()
