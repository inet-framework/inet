#!/usr/bin/env bash
#
# TR-EXPECT-NO-LINE over a range of commits: no .test file that a commit adds or changes has a line
# number of a source file in a checked section (%contains, %equals, their not- and -regex forms). It
# reads only git objects, so the pull-request workflow can run it on untrusted content. The work is in
# source_lines.py.
#
# Usage (from the INET repository root):
#   doc/project/enforcement/check-source-lines.sh origin/master..HEAD
#   doc/project/enforcement/check-source-lines.sh --rev HEAD    # all .test files of one commit
#
# Exit status 0 = clean, 1 = violations, 2 = invalid usage.

set -uo pipefail
if [ $# -eq 2 ] && [ "$1" = "--rev" ]; then
  exec python3 "$(dirname "$0")/source_lines.py" check --rev "$2"
fi
if [ $# -ne 1 ] || [ "${1#-}" != "$1" ]; then
  echo "usage: $0 BASE..HEAD | --rev REV" >&2
  exit 2
fi
exec python3 "$(dirname "$0")/source_lines.py" check --range "$1"
