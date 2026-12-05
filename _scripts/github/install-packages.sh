#!/bin/env bash

# This script installs the Ubuntu packages of the CI jobs (step 14 of plan/pending/ci-turnaround.md). The download from
# the mirror of the runner was slow at times (up to 34 min for 122 MB), so a job installs from a snapshot of the lists
# and the downloaded files of apt in actions/cache. The job packages of Build: Linux saves the snapshot on master for
# each runner image. A job on a runner image without a snapshot takes the newest snapshot of another image of the same
# Ubuntu release with the same package list, and apt downloads only the files that it does not have (step 14A). Without
# a snapshot, or when the installation from it fails, the job installs from the mirror.
#
# Usage: install-packages.sh key | list | install | snapshot
#    key                    - writes the lines key=<key> of the snapshot of the runner image and prefix=<prefix> of the
#                             snapshots of the other images to standard output, and also to $GITHUB_OUTPUT when it is
#                             set
#    list                   - writes the package list to standard output; the key of the omnetpp tree holds its hash
#    install                - installs the packages: from the snapshot when HIT is true, else from the mirror
#    snapshot               - installs the packages from the mirror with the lists and the downloaded files of apt in
#                             the folder of the snapshot, and makes the folder ready for actions/cache
#
# The following environment variables must be set when invoked:
#    ImageOS, ImageVersion  - these are provided by the runner image of GitHub (key)
#    SNAPSHOT               - the folder of the snapshot (install, snapshot)
#    COVERAGE               - true to also install the profile runtime of the compiler and the LLVM tools of its version
#    HIT                    - true when actions/cache restored a snapshot, of this runner image or of another one
#                             (install)

set -e

# the packages of the jobs; a change of the list changes the key
PACKAGES="git wget curl ca-certificates make ccache clang lld gdb bison flex perl doxygen graphviz libxml2-dev zlib1g-dev
libavcodec-dev libavformat-dev libavutil-dev libswresample-dev libz3-dev libopenscenegraph-dev python3 python3-venv jq gawk iputils-ping psmisc"

apt_install() {  # apt options: installs the packages, and the coverage packages when COVERAGE is true
  # shellcheck disable=SC2086
  sudo apt-get "$@" install -y --no-install-recommends $PACKAGES || return 1
  if [ "$COVERAGE" = true ]; then
    local llvm_version
    llvm_version=$(clang -dumpversion | cut -d. -f1)
    sudo apt-get "$@" install -y --no-install-recommends "libclang-rt-$llvm_version-dev" "llvm-$llvm_version" || return 1
  fi
}

snapshot=(-o "Dir::State::Lists=$SNAPSHOT/lists" -o "Dir::Cache::Archives=$SNAPSHOT/archives")

case $1 in
  key)
    if [ -z "$ImageOS" ] || [ -z "$ImageVersion" ]; then
      echo "error: no ImageOS and ImageVersion" >&2
      exit 1
    fi
    hash=$(echo $PACKAGES | sha256sum | cut -c1-12)
    # the version of the image comes last, so that the prefix finds the snapshots of the other images of the release
    {
      echo "key=apt-$ImageOS-$hash-$ImageVersion"
      echo "prefix=apt-$ImageOS-$hash-"
    } | tee -a "${GITHUB_OUTPUT:-/dev/null}"
    ;;
  list)
    echo $PACKAGES
    ;;
  install)
    echo "::group::Installing packages"
    if [ "$HIT" = true ] && apt_install "${snapshot[@]}"; then
      echo "The packages came from the snapshot."
    else
      if [ "$HIT" = true ]; then
        echo "The installation from the snapshot failed, so the packages come from the mirror."
      fi
      sudo apt-get -o Acquire::Retries=10 update
      apt_install -o Acquire::Retries=10
    fi
    echo "::endgroup::"
    ;;
  snapshot)
    echo "::group::Installing packages and their snapshot"
    mkdir -p "$SNAPSHOT/lists/partial" "$SNAPSHOT/archives/partial"
    sudo apt-get "${snapshot[@]}" -o Acquire::Retries=10 update
    apt_install "${snapshot[@]}" -o Acquire::Retries=10 -o APT::Keep-Downloaded-Packages=true
    # actions/cache reads the folder as the user of the job, so the lock files and the partial files of apt stay out
    sudo rm -rf "$SNAPSHOT/lists/lock" "$SNAPSHOT/archives/lock" "$SNAPSHOT"/lists/partial/* "$SNAPSHOT"/archives/partial/*
    sudo chown -R "$(id -u):$(id -g)" "$SNAPSHOT"
    echo "The snapshot has $(find "$SNAPSHOT/archives" -name '*.deb' | wc -l) files of packages, $(du -sh "$SNAPSHOT" | cut -f1) in all."
    echo "::endgroup::"
    ;;
  *)
    echo "Usage: $0 key | list | install | snapshot" >&2
    exit 2
    ;;
esac
