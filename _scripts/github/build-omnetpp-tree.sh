#!/bin/env bash

# This script builds the tree of omnetpp that the jobs restore from actions/cache (step 7 of
# plan/pending/ci-turnaround.md): omnetpp configured as configure-omnetpp.sh does and built in the coverage, debug and
# release modes, with the object files, so that each make of omnetpp in a job finds it up to date. The release mode is
# the last, because the modes share the tools in bin, and the selection needs the release opp_nedtool. The script
# writes the marker file .omnetpp-tree, by which configure-omnetpp.sh knows a built tree. Run it after the installation
# of the packages of the jobs and of the coverage tools.
#
# The following environment variables must be set when invoked:
#    OMNETPP_COMMIT         - the commit of the checkout of omnetpp, for the marker file
#    GITHUB_WORKSPACE       - this is provided by GitHub; the checkout of omnetpp is in its folder omnetpp

set -e

[ -n "$OMNETPP_COMMIT" ] || { echo "error: no OMNETPP_COMMIT" >&2; exit 1; }
unset MODE
source "$(dirname "${BASH_SOURCE[0]}")/configure-omnetpp.sh"
for mode in coverage debug release; do
  echo "::group::Compiling omnetpp in $mode mode"
  make -C $GITHUB_WORKSPACE/omnetpp MODE=$mode -j $(nproc) base
  echo "::endgroup::"
done
# the tree keeps the .git of the checkout: opp_repl reads the omnetpp commit with git, for the selection (rule H5) and
# for the header of a test map
echo "commit=$OMNETPP_COMMIT" > $GITHUB_WORKSPACE/omnetpp/.omnetpp-tree
echo "modes=coverage debug release" >> $GITHUB_WORKSPACE/omnetpp/.omnetpp-tree
du -sh $GITHUB_WORKSPACE/omnetpp
