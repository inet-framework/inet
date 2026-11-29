#!/usr/bin/env python3
"""TR-EXPECT-NO-LINE: a checked section of an opp test holds no line number of a source file.

A checked section is %contains, %not-contains, %equals or %not-equals, or one of their -regex forms,
as python/omnetpp/test.py of omnetpp reads a .test file. A source line is <name>.<cc|cpp|c|h|hpp|msg|ned>:
and a digit, also in a regular expression (Foo\\.cc:\\d, Foo\\.cc:[0-9]), or "at line" and a digit. The
line of a file of the test itself (the value of %file or %inifile) is allowed, because a change of that
file is a change of the .test file. Rule TR-EXPECT-NO-LINE in doc/project/rule/testing.md says why. The
commands, from the repository root:

  source_lines.py check --range BASE..HEAD
      Check each .test file that a commit of the range adds or changes, at that commit.
  source_lines.py check [--rev REV]
      Check all .test files of one commit (default: HEAD).

Both read only git objects, so the pull-request workflow can run them on untrusted content.

Exit status 0 = clean, 1 = a violation, 2 = invalid usage.
"""

import argparse
import os
import re
import subprocess
import sys

RULE = "TR-EXPECT-NO-LINE"
# the sections that python/omnetpp/test.py compares with an output
CHECKED = re.compile(r"^(not-)?(contains|equals)(-regex)?$")
# the sections that write a file of the test itself
OWN_FILES = {"file", "inifile"}
# a digit, also as a regular expression
DIGIT = r"(?:\d|\\d|\[0-9|\[\[:digit:\]\])"
SOURCE_LINE = re.compile(r"([\w.+-]+?)\\?\.(cc|cpp|c|h|hpp|msg|ned):" + DIGIT)
AT_LINE = re.compile(r"\bat line " + DIGIT)


def git(*args, data=None):
    out = subprocess.run(["git", *args], input=data, capture_output=True)
    if out.returncode != 0:
        raise RuntimeError(f"git {' '.join(args)}: {out.stderr.decode(errors='replace').strip()}")
    return out.stdout


def read_files(rev, paths):
    """{path: text} of the files of one commit, read as git objects with one git process."""
    data = git("cat-file", "--batch", data="".join(f"{rev}:{path}\n" for path in paths).encode())
    texts = {}
    position = 0
    for path in paths:
        end = data.index(b"\n", position)
        header = data[position:end].split()
        position = end + 1
        if header[-1] == b"missing":
            continue
        size = int(header[2])
        texts[path] = data[position:position + size].decode("utf-8", errors="replace")
        position += size + 1
    return texts


def sections(text):
    """(key, value, [(line number, line)]) of each section of a .test file, as python/omnetpp/test.py
    reads them: a line that starts with %# is a comment, %% is a % of the body, and another line that
    starts with % starts a section."""
    found = []
    key, value, body = None, None, []
    for number, line in enumerate(text.splitlines(), 1):
        if line.startswith("%#"):
            continue
        if line.startswith("%%"):
            body.append((number, line[1:]))
        elif line.startswith("%"):
            if key is not None:
                found.append((key, value, body))
            match = re.match(r"^%([^:]*):?(.*?)$", line)
            key, value, body = match.group(1).strip(), match.group(2).strip(), []
        else:
            body.append((number, line))
    if key is not None:
        found.append((key, value, body))
    return found


def violations(text):
    """(line number, section, matched text) of each source line in a checked section of a .test file."""
    parsed = sections(text)
    own = {os.path.basename(value) for key, value, _ in parsed if key in OWN_FILES and value}
    found = []
    for key, _, body in parsed:
        if not CHECKED.match(key):
            continue
        for number, line in body:
            for match in SOURCE_LINE.finditer(line):
                if f"{match.group(1)}.{match.group(2)}" not in own:
                    found.append((number, key, match.group(0)))
            for match in AT_LINE.finditer(line):
                found.append((number, key, match.group(0)))
    return found


def flag(text):
    print(f"  VIOLATION: {text}")


def check_files(rev, paths, label):
    """The number of violations in the .test files of one commit."""
    count = 0
    for path, text in read_files(rev, paths).items():
        for number, key, matched in violations(text):
            flag(f"{label}{path}:{number}: %{key} checks the source line \"{matched}\"")
            count += 1
    return count


def check_rev(rev):
    paths = [path for path in git("ls-tree", "-r", "-z", "--name-only", rev).decode().split("\0") if path.endswith(".test")]
    return check_files(rev, paths, "")


def check_range(commit_range):
    """The violations of the .test files that each commit of the range adds or changes."""
    count = 0
    for sha in git("rev-list", "--reverse", commit_range).decode().split():
        parents = git("rev-list", "--parents", "-n", "1", sha).decode().split()[1:]
        if not parents:
            continue
        changed = git("diff-tree", "-r", "-z", "--name-only", "--no-commit-id", "--diff-filter=ACMR", parents[0], sha).decode().split("\0")
        paths = [path for path in changed if path.endswith(".test")]
        if paths:
            count += check_files(sha, paths, f"{sha[:9]} ")
    return count


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    check = commands.add_parser("check")
    where = check.add_mutually_exclusive_group()
    where.add_argument("--range")
    where.add_argument("--rev", default="HEAD")
    args = parser.parse_args()
    try:
        print(f"== {RULE}: no checked section of an opp test holds a source line number ==")
        count = check_range(args.range) if args.range else check_rev(args.rev)
    except RuntimeError as error:
        print(f"source_lines.py: {error}", file=sys.stderr)
        return 2
    if count:
        print()
        print(f"FAIL: {count} source line(s); see {RULE} in doc/project/rule/testing.md. Check the text of an")
        print("      assertion or of an error without its position.")
        return 1
    print("  ok")
    print()
    print("PASS: no checked section of an opp test holds a source line number.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
