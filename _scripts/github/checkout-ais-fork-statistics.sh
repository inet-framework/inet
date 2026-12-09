#!/usr/bin/env bash
set -euo pipefail

branch=${1:-inet-ais}
case "$branch" in
    inet-ais|inet-maritime) ;;
    *) printf 'Unsupported statistics branch: %s\n' "$branch" >&2; exit 2 ;;
esac

cd -- "$(dirname -- "$0")/../.."

upstream_statistics=https://github.com/inet-framework/statistics.git
if [[ ! -e statistics ]]; then
    git clone --filter=blob:none --no-checkout "$upstream_statistics" statistics
    if [[ $branch == inet-ais ]]; then
        git -C statistics sparse-checkout set examples/ais
    fi
    git -C statistics checkout --detach refs/remotes/origin/master
elif [[ ! -e statistics/.git ]] ||
     [[ $(git -C statistics remote get-url origin) != "$upstream_statistics" ]] ||
     [[ -n $(git -C statistics status --porcelain) ]]; then
    printf '%s\n' 'Use a clean statistics checkout whose origin is inet-framework/statistics.' >&2
    exit 1
fi

git -C statistics fetch --no-tags https://github.com/mgonzalezlopezudc/statistics.git \
    "refs/heads/$branch:refs/remotes/validation-fork/$branch"
git fetch --no-tags https://github.com/inet-framework/inet.git \
    refs/heads/master:refs/remotes/validation-upstream/master

exec opp_checkout_test_baselines --load . -p inet --target refs/remotes/validation-upstream/master statistical
