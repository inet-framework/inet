#!/bin/env bash

# This script runs the build job of GitHub Actions Workflows.
#
# The following environment variables must be set when invoked:
#    MODE                   - "debug", "release" or "coverage"
#
#    GITHUB_WORKSPACE       - this is provided by GitHub, most likely has
#                             the value "/home/runner/work/inet/inet"

source "$(dirname "${BASH_SOURCE[0]}")/configure-inet.sh"

echo "::group::Compiling inet"
make MODE=$MODE -j $(nproc)
echo "::endgroup::"

# the hits and misses since build-omnetpp.sh: a miss is a compilation that the cache of the job did not have
echo "::group::ccache statistics"
ccache --show-stats
echo "::endgroup::"
