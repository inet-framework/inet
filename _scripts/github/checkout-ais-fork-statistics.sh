#!/usr/bin/env bash
set -euo pipefail

cd -- "$(dirname -- "$0")/../.."

upstream_statistics=https://github.com/inet-framework/statistics.git
if [[ ! -e statistics ]]; then
    git clone --filter=blob:none --no-checkout "$upstream_statistics" statistics
    git -C statistics sparse-checkout set examples/ais
    git -C statistics checkout --detach refs/remotes/origin/master
elif [[ ! -e statistics/.git ]] ||
     [[ $(git -C statistics remote get-url origin) != "$upstream_statistics" ]] ||
     [[ -n $(git -C statistics status --porcelain) ]]; then
    printf '%s\n' 'Use a clean statistics checkout whose origin is inet-framework/statistics.' >&2
    exit 1
fi

git -C statistics fetch --no-tags https://github.com/mgonzalezlopezudc/statistics.git \
    refs/heads/inet-ais:refs/remotes/ais-fork/inet-ais
git fetch --no-tags https://github.com/inet-framework/inet.git \
    refs/heads/master:refs/remotes/ais-upstream/master

exec opp_checkout_test_baselines --load . -p inet --target refs/remotes/ais-upstream/master statistical
