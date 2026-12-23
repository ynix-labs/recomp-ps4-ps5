import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from ynix_tools import Elf, number, snapshot
from diff_coverage import delta
from gatekeeper import coverage


class ToolTests(unittest.TestCase):
    def test_elf_without_valid_sections(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "test.elf"
            data = bytearray(128)
            data[:6] = b"\x7fELF\x02\x01"
            struct.pack_into("<QQ", data, 32, 64, 9999)
            struct.pack_into("<HHHHH", data, 54, 56, 1, 64, 2, 1)
            struct.pack_into("<IIQQQQQQ", data, 64, 1, 5, 120, 0x1000, 0, 8, 8, 4096)
            data[120:128] = b"\x90\xc3abcdef"
            path.write_bytes(data)
            elf = Elf(path)
            self.assertEqual(elf.read(0x1000, 2), b"\x90\xc3")
            self.assertIsNone(elf.section(0x1000))
            with self.assertRaises(ValueError):
                elf.read(0x2000, 1)

    def test_report_delta(self):
        before = dict(schema=1, scope="discovered_lifted_functions", functions=2,
                      instructions=10, unknown=2, unknown_groups=[], imports=[])
        after = dict(before, functions=3, instructions=12, unknown=1)
        self.assertNotIn("imports", snapshot(before))
        self.assertEqual(delta(before, after), dict(functions=1, instructions=2, unknown=-1))
        self.assertAlmostEqual(coverage(before), 80)
        with self.assertRaises(ValueError):
            delta(before, dict(after, schema=2))
        self.assertEqual(number("0x10"), 16)


if __name__ == "__main__":
    unittest.main()

