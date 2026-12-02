#!/bin/env bash

# This script configures omnetpp for a job of GitHub Actions Workflows, without the compile, so that a
# test job can select its tests before it builds (TR-CI-SELECTION of doc/project/rule/testing.md).
# build-omnetpp.sh sources it, and then compiles. A built tree from actions/cache (the marker file
# .omnetpp-tree) needs only its environment. Source it: it ends with return for a built tree.
#
# The following environment variables must be set when invoked:
#    MODE                   - must be "debug" or "release"
#
#    GITHUB_WORKSPACE       - this is provided by GitHub, most likely has
#                             the value "/home/runner/work/inet/inet"

echo "::group::Configuring ccache"
export PATH=/usr/lib/ccache:$PATH
export CCACHE_DIR=/home/runner/work/ccache
echo "::endgroup::"

if [ -f $GITHUB_WORKSPACE/omnetpp/.omnetpp-tree ]; then
  # the built tree from actions/cache (step 7 of plan/pending/ci-turnaround.md): configured and built with its object
  # files, it needs only its environment, and each make of omnetpp then finds it up to date
  echo "::group::Running omnetpp setenv"
  cd $GITHUB_WORKSPACE/omnetpp
  . setenv -f
  echo "::endgroup::"
  echo "The built omnetpp of commit $(sed -n 's/^commit=//p' .omnetpp-tree) comes from the cache."
  return 0
fi

echo "::group::Running omnetpp setenv"
cd $GITHUB_WORKSPACE/omnetpp
cp configure.user.dist configure.user
. setenv -f
echo "::endgroup::"

echo "::group::Configuring omnetpp"
./configure WITH_LIBXML=yes WITH_QTENV=no WITH_OSG=yes WITH_OSGEARTH=no
echo "::endgroup::"

echo "::group::Installing the omnetpp tools"
# make copies opp_featuretool, opp_makemake and the other tools of src/utils into bin/, which
# configure-inet.sh needs before the compile; the copy does not depend on the mode, and a job without
# MODE, for example the job test-map, uses release
make MODE=${MODE:-release} utils
echo "::endgroup::"
