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
  # the built tree from actions/cache (step 7 of plan/done/ci-turnaround.md): configured and built with its object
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
# The coverage mode adds its flags to those of the debug mode, so -O1 replaces the -O0 of the debug mode: the test maps
# need the functions that a run enters, and the asserts, but not the slow code. With -O1, clang makes an empty destructor
# an alias of the destructor of the base class, and the alias has no counter; -mno-constructor-aliases keeps it, and the
# driver takes this flag only with -Xclang. The linker needs only the two flags of the profile.
CFLAGS_COVERAGE="-O1 -Xclang -mno-constructor-aliases -fprofile-instr-generate -fcoverage-mapping" \
LDFLAGS_COVERAGE="-fprofile-instr-generate -fcoverage-mapping" \
  ./configure WITH_LIBXML=yes WITH_QTENV=no WITH_OSG=yes WITH_OSGEARTH=no
echo "::endgroup::"

echo "::group::Installing the omnetpp tools"
# make copies opp_featuretool, opp_makemake and the other tools of src/utils into bin/, which
# configure-inet.sh needs before the compile; the copy does not depend on the mode, and a job without
# MODE, for example the job test-map, uses release
make MODE=${MODE:-release} utils
echo "::endgroup::"
