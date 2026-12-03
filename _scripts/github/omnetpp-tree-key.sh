#!/bin/env bash

# This script gives the omnetpp commit of a ref and the key of its built tree in actions/cache (step 7 of
# plan/pending/ci-turnaround.md). The tree holds omnetpp configured and built for the jobs, so its key names the
# omnetpp commit, the version of the runner image, whose packages the build uses, and the hash of the scripts that
# build the tree and of the package list of install-packages.sh (step 16; only its list since step 14A, because the
# rest of that script does not change what the tree is built with). A change of them gives a new tree: until Build: Linux saves it on
# master, the omnetpp action of a job does not find a tree, and the job builds omnetpp with its own scripts.
#
# Usage: omnetpp-tree-key.sh REF
#    REF                    - a commit of omnetpp (40 hex digits) or a branch of omnetpp, for example omnetpp-6.x
#
# It writes the lines commit=<commit> and key=<key> to standard output, and also to $GITHUB_OUTPUT when it is set.
#
# The following environment variables must be set when invoked:
#    ImageOS, ImageVersion  - these are provided by the runner image of GitHub

set -e

if [ $# -ne 1 ]; then
  echo "Usage: $0 REF" >&2
  exit 2
fi
ref=$1
if [[ $ref =~ ^[0-9a-f]{40}$ ]]; then
  commit=$ref
else
  commit=$(git ls-remote https://github.com/omnetpp/omnetpp.git "refs/heads/$ref" | cut -f1)
fi
if [ -z "$commit" ] || [ -z "$ImageOS" ] || [ -z "$ImageVersion" ]; then
  echo "error: no commit for $ref, or no ImageOS and ImageVersion" >&2
  exit 1
fi
folder=$(dirname "${BASH_SOURCE[0]}")
hash=$({ cat "$folder/build-omnetpp-tree.sh" "$folder/configure-omnetpp.sh"; bash "$folder/install-packages.sh" list; } | sha256sum | cut -c1-12)
{
  echo "commit=$commit"
  echo "key=omnetpp-tree-${commit:0:12}-$ImageOS-$ImageVersion-$hash"
} | tee -a "${GITHUB_OUTPUT:-/dev/null}"
