#!/usr/bin/env python3

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import source_lines  # noqa: E402

TOOL = Path(__file__).with_name("source_lines.py").resolve()

CLEAN = """%description:
The model drops the packet (Foo.cc:12 and Bar.h:3 say why).
%file: test.ned
simple Test {}
%inifile: omnetpp.ini
[General]
network = Test
%#--------------------------------------------------------------------------------------------
%# Foo.cc:40 is the line of the check
%contains: stdout
ASSERT: Condition 'x' does not hold
Error in test.ned:2
aaaa:0:65::1
%contains-regex: stdout
Foo\\.cc
"""


class ViolationsTest(unittest.TestCase):
    def test_a_test_without_a_source_line_is_clean(self):
        # a source line in the description and in a comment, a line of a file of the test itself, an
        # IPv6 address, and a file name without a line
        self.assertEqual(source_lines.violations(CLEAN), [])

    def test_a_source_line_in_a_checked_section(self):
        for section, text, matched in (("contains", "at inet/foo/Foo.cc:123", "Foo.cc:1"),
                                       ("not-contains", "Foo.h:7", "Foo.h:7"),
                                       ("contains-regex", "Foo\\.cc:[0-9]+", "Foo\\.cc:[0-9"),
                                       ("not-contains-regex", "Foo\\.msg:\\d+", "Foo\\.msg:\\d"),
                                       ("equals", "Ipv4.ned:40", "Ipv4.ned:4"),
                                       ("contains", "get new path for 10.0.0.1 at line 737", "at line 7")):
            with self.subTest(section=section):
                self.assertEqual(source_lines.violations(f"%{section}: stdout\n{text}\n"), [(2, section, matched)])

    def test_the_sections_as_opp_test_reads_them(self):
        parsed = source_lines.sections("%description:\nx\n%# a comment\n%%contains: y\n%contains: stdout\nz\n")
        self.assertEqual(parsed, [("description", "", [(2, "x"), (4, "%contains: y")]), ("contains", "stdout", [(6, "z")])])


class RangeTest(unittest.TestCase):
    def setUp(self):
        self.tempdir = tempfile.TemporaryDirectory()
        self.root = Path(self.tempdir.name)
        self.git("init", "-q")
        self.git("config", "user.email", "t@example.org")
        self.git("config", "user.name", "t")
        self.commit({"tests/module/A.test": CLEAN, "src/Foo.cc": "int f();\n"})

    def tearDown(self):
        self.tempdir.cleanup()

    def git(self, *args):
        return subprocess.run(["git", *args], cwd=self.root, check=True, capture_output=True, text=True)

    def commit(self, files):
        for path, text in files.items():
            (self.root / path).parent.mkdir(parents=True, exist_ok=True)
            (self.root / path).write_text(text)
        self.git("add", "-A")
        self.git("commit", "-q", "-m", "c")
        return self.git("rev-parse", "HEAD").stdout.strip()

    def run_tool(self, *args):
        return subprocess.run([sys.executable, str(TOOL), *args], cwd=self.root, capture_output=True, text=True)

    def test_a_commit_that_adds_a_source_line(self):
        base = self.git("rev-parse", "HEAD").stdout.strip()
        self.commit({"tests/module/A.test": CLEAN + "%contains: stdout\nat Foo.cc:12\n", "src/Foo.cc": "// a comment\nint f();\n"})
        out = self.run_tool("check", "--range", f"{base}..HEAD")
        self.assertEqual(out.returncode, 1, out.stdout)
        self.assertIn("tests/module/A.test:17: %contains checks the source line \"Foo.cc:1\"", out.stdout)
        # a commit that changes no .test file, and the clean tree of the base
        self.commit({"src/Foo.cc": "int f();\n"})
        self.assertEqual(self.run_tool("check", "--range", "HEAD~1..HEAD").returncode, 0)
        self.assertEqual(self.run_tool("check", "--rev", base).returncode, 0)

    def test_an_invalid_range(self):
        self.assertEqual(self.run_tool("check", "--range", "nothing..HEAD").returncode, 2)


if __name__ == "__main__":
    unittest.main()
