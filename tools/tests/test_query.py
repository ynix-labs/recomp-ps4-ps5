import sys
from pathlib import Path
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from ynix_query import edges, function_index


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


if __name__ == "__main__":
    unittest.main()
from unittest.mock import patch
from ynix_query import run_game, log_tail

class RuntimeQueryTests(unittest.TestCase):
    def test_tail_is_bounded(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "log"
            p.write_text("first\n" + "x" * 400 + "\nlast\n", encoding="utf-8")
            lines = log_tail(p, 2)
            self.assertEqual(len(lines[0]), 240)
            self.assertEqual(lines[1], "last")
            self.assertEqual(log_tail(p.parent / "missing"), [])
