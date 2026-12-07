#!/bin/bash
#
# Waits until each required check of master has completed on COMMIT, the commit of a group of the merge queue.
# The map workflows (statistical-test-map.yml, chart-test-map.yml) start their Records jobs only after it: a group
# lands only when its required checks pass, so its map is of use only then, and the Records jobs would hold large
# runners that the required jobs of the group need (3.20 of plan/done/ci-turnaround.md).
#
# Once a minute, the script reads the check runs and the commit statuses of COMMIT. A required context passes when
# its newest check run completed with success, skipped or neutral, and it fails when that run completed with another
# conclusion. A context without a check run takes its commit status: success passes, failure and error fail. A
# context without either waits. In a group, each required context is a check run now; the statuses keep the wait
# correct if a workflow posts one as a status, as the push check does on master. The required contexts come from the
# rules of master. When they cannot be read, the script does not wait, so the map runs as before. When the check
# runs of COMMIT cannot be read, it tries again in the next minute, and after 5 failed reads in a row it stops the wait
# in the same way. A failed read of the statuses counts as no status. The token needs the permissions contents: read,
# checks: read and statuses: read.
#
# Usage: GH_TOKEN=... GITHUB_REPOSITORY=OWNER/NAME wait-for-required-checks.sh COMMIT [TIMEOUT_MINUTES]
#
# TIMEOUT_MINUTES is 120 by default, the timeout of the checks of the merge queue. The script prints one line that
# gives the result. Exit status 0 = each required check passed, or the rules cannot be read; 1 = a required check
# failed; 2 = the timeout came first; 3 = wrong arguments.

commit=$1
timeout=${2:-120}
interval=${WAIT_INTERVAL_SECONDS:-60}
if [ -z "$commit" ] || [ -z "$GITHUB_REPOSITORY" ]; then
    echo "usage: GITHUB_REPOSITORY=OWNER/NAME $0 COMMIT [TIMEOUT_MINUTES]" >&2
    exit 3
fi

required=""
for attempt in 1 2 3; do
    required=$(gh api "repos/$GITHUB_REPOSITORY/rules/branches/master" \
        --jq '.[] | select(.type == "required_status_checks") | .parameters.required_status_checks[].context' 2>/dev/null) \
        && [ -n "$required" ] && break
    required=""
    sleep 10
done
if [ -z "$required" ]; then
    echo "The required checks of master cannot be read, so the run does not wait for them."
    exit 0
fi

start=$(date +%s)
read_failures=0
while true; do
    # one line for each check run: name, id, status, conclusion; one line for each commit status: context, state (the
    # combined status gives the newest status of each context); a check run with a conclusion has completed, also when
    # its status is still in_progress (GitHub gave this for a check of the group of #1603, and the group landed)
    if runs=$(gh api --paginate "repos/$GITHUB_REPOSITORY/commits/$commit/check-runs?per_page=100" \
            --jq '.check_runs[] | [.name, .id, (if .conclusion then "completed" else .status end), (.conclusion // "")] | @tsv' 2>/dev/null); then
        read_failures=0
        statuses=$(gh api "repos/$GITHUB_REPOSITORY/commits/$commit/status" \
            --jq '.statuses[] | [.context, .state] | @tsv' 2>/dev/null) || statuses=""
        failed="" waiting=""
        while IFS= read -r context; do
            # the newest check run of the context, else its commit status
            state=$(awk -F'\t' -v c="$context" '$1 == c && $2 + 0 > id { id = $2 + 0; s = $3 "/" $4 } END { print s }' <<< "$runs")
            if [ -z "$state" ]; then
                state=$(awk -F'\t' -v c="$context" '$1 == c { s = "status/" $2 } END { print s }' <<< "$statuses")
            fi
            case "$state" in
                completed/success|completed/skipped|completed/neutral|status/success) ;;
                completed/*|status/failure|status/error) failed+="${failed:+, }$context (${state#*/})" ;;
                *) waiting+="${waiting:+, }$context" ;;
            esac
        done <<< "$required"
        if [ -n "$failed" ]; then
            echo "A required check of ${commit:0:10} failed: $failed."
            exit 1
        fi
        if [ -z "$waiting" ]; then
            echo "Each required check of ${commit:0:10} passed after $(( ($(date +%s) - start) / 60 )) min of wait."
            exit 0
        fi
    else
        read_failures=$((read_failures + 1))
        if [ $read_failures -ge 5 ]; then
            echo "The check runs of ${commit:0:10} cannot be read, so the run does not wait for them."
            exit 0
        fi
    fi
    if [ $(( $(date +%s) - start )) -ge $(( timeout * 60 )) ]; then
        echo "The required checks of ${commit:0:10} did not end in $timeout min; they wait for: ${waiting:-the check runs}."
        exit 2
    fi
    sleep "$interval"
done
