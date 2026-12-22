#!/usr/bin/env bash
#
# The export gate for INET -- a T3 fitness function (see AR-QUAL-ENFORCED).
# What a header declares and a source file defines carries INET_API, so that a project
# that uses INET as a library links on Windows. The gate runs on Linux with Clang.
#
# Usage (from the INET repository root, in the environment that builds INET, after 'make makefiles'):
#   doc/project/enforcement/check-exports.sh                      # all of src
#   doc/project/enforcement/check-exports.sh src/inet/queueing    # report one subtree
#   doc/project/enforcement/check-exports.sh -j 8 --mode release
#
# It compiles all of INET into a temporary folder each time, also for one subtree.
# Exit status 0 = clean, 1 = findings, 2 = the gate could not run.
set -uo pipefail
cd "$(dirname "$0")/../../.." || exit 2
exec python3 doc/project/enforcement/check_exports.py "$@"
