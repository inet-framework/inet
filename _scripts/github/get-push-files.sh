#!/bin/env bash

# This script writes the files and the commit messages of a push to master, for the jobs that start after the landing
# job (workflow_run) and must decide if the push can change a result (TR-CI-SELECTION of doc/project/rule/testing.md).
# The event workflow_run does not give the commit before the push, so the script takes it from the activity of the
# branch: its entry for a push, a merge of a pull request or a merge of the merge queue has the commits before and
# after the update.
#
# Usage: get-push-files.sh COMMIT FILES MESSAGES [TYPE]
#    COMMIT                 - the commit of master after the push (the head_sha of the workflow_run event)
#    FILES                  - the file for the paths of the push, one in each line; a renamed file also gives its old
#                             path
#    MESSAGES               - the file for the commit messages of the push
#    TYPE                   - optional: the file for the type of the update: push, pr_merge (a merge of a pull request
#                             outside the merge queue) or merge_queue_merge (the landing of a group of the merge queue)
#
# The exit code is not 0 if the activity has no entry for the push or if an API call fails. Then the job must count
# the push as relevant.
#
# The following environment variables must be set when invoked:
#    GH_TOKEN               - a token that can read the repository
#    GITHUB_REPOSITORY      - this is provided by GitHub

set -e

if [ $# -ne 3 ] && [ $# -ne 4 ]; then
  echo "Usage: $0 COMMIT FILES MESSAGES [TYPE]" >&2
  exit 2
fi
commit=$1
files=$2
messages=$3
type=${4:-/dev/null}

# the newest 100 updates of master; a job starts some minutes after its push, so its push is one of them
update=$(gh api "repos/$GITHUB_REPOSITORY/activity?ref=refs/heads/master&per_page=100" \
  --jq "map(select(.after == \"$commit\"))[0] // empty | \"\\(.before) \\(.activity_type)\"")
before=${update% *}
if [ -z "$update" ] || [ -z "$before" ]; then
  echo "The activity of master has no update that ends at $commit." >&2
  exit 1
fi
echo "The push of ${commit:0:10} (${update#* }) starts after ${before:0:10}."
echo "${update#* }" > "$type"
compare=$(mktemp)
gh api "repos/$GITHUB_REPOSITORY/compare/$before...$commit" > "$compare"
jq -r '.files[] | .filename, (.previous_filename // empty)' "$compare" > "$files"
jq -r '.commits[].commit.message' "$compare" > "$messages"
rm -f "$compare"
