#!/bin/bash
#
# Selects the runners of the test jobs of a group of the merge queue when the variable MERGE_QUEUE_RUNNER is `both`:
# prints `github` when enough runners of GitHub are free, and `fw`, the self-hosted runners, when they are not (3.26 of
# plan/pending/ci-turnaround.md). GitHub cannot make this choice: a job waits for a runner that has all its labels.
#
# The organization has 20 runners of GitHub, and the jobs of the pull requests share them with the groups. The script
# counts the jobs of the repository that run on such a runner or wait for one, without the jobs of COMMIT, the commit of
# the group itself. With less than 8 free runners, the test jobs go to fw. The jobs of the other repositories of the
# organization are not counted. The count stops when the answer is clear. When a request fails, the answer is
# fw, because the jobs of the pull requests cannot hold back a group there.
#
# Usage: GH_TOKEN=... GITHUB_REPOSITORY=OWNER/NAME select-group-pool.sh COMMIT
#
# The token needs the permission actions: read. The script prints the pool to stdout, and one line that gives the reason
# to stderr. Exit status 0 = the pool is printed; 3 = wrong arguments.

commit=$1
runners=20
min_free=8
if [ -z "$commit" ] || [ -z "$GITHUB_REPOSITORY" ]; then
    echo "usage: GITHUB_REPOSITORY=OWNER/NAME $0 COMMIT" >&2
    exit 3
fi

select_pool() {  # POOL REASON
    echo "$2" >&2
    echo "$1"
    exit 0
}

# the active runs of the other commits; a run that waits for an approval or for its concurrency group has no job on a
# runner
runs=""
for status in in_progress queued; do
    ids=$(gh api "repos/$GITHUB_REPOSITORY/actions/runs?status=$status&per_page=100" \
        --jq ".workflow_runs[] | select(.head_sha != \"$commit\") | .id" 2>/dev/null) \
        || select_pool fw "The active runs cannot be read, so the test jobs run on fw."
    runs+=" $ids"
done

used=0
# a run can change its status between the two requests
for run in $(printf '%s\n' $runs | sort -u); do
    jobs=$(gh api "repos/$GITHUB_REPOSITORY/actions/runs/$run/jobs?per_page=100" \
        --jq '[.jobs[] | select((.status == "in_progress" or .status == "queued") and (.labels | index("self-hosted") | not))] | length' \
        2>/dev/null) \
        || select_pool fw "The jobs of the run $run cannot be read, so the test jobs run on fw."
    used=$((used + jobs))
    if [ $((runners - used)) -lt $min_free ]; then
        select_pool fw "Other jobs use or wait for $used or more of the $runners runners of GitHub, so the test jobs run on fw."
    fi
done
select_pool github "Other jobs use or wait for $used of the $runners runners of GitHub, so the test jobs run on GitHub."
