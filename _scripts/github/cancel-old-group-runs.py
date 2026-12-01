#!/usr/bin/env python3
"""Cancels the workflow runs of the groups of the merge queue that are gone.

GitHub does not stop the runs of a group of the merge queue when the group is gone: when its pull
request leaves the queue (a failed check, a timeout, a removal by hand), or when the queue makes a
new group for the same pull request (after a landing past the queue, or after a removal and a new
entry). These runs hold runners of the limit of the organization, and the runs of the current
group wait for them. The workflow `Check: merge queue runs` runs this script when a group starts
and when a pull request leaves the queue.

The script lists the runs of the event merge_group that are not finished. It cancels a run only
when each of these is true:

  - the branch of the run is the branch of a group of the queue of BRANCH
    (gh-readonly-queue/BRANCH/pr-...);
  - the run is not the run of this script (--run-id), and its commit is not --keep (the commit of
    the group that started this script);
  - GitHub made the run before the run of this script, so a group that the queue made after the
    event stays;
  - the group is gone: its branch does not exist, or it points to another commit;
  - the commit of the run is not in BRANCH: a group that landed can still run its job `Test map`.

When a fact cannot be read, the script keeps the run. It reads GitHub through `gh api`, with the
token in GH_TOKEN, and needs the permissions actions:write and contents:read.

Usage:
  python3 _scripts/github/cancel-old-group-runs.py --repository OWNER/NAME --branch master
      --run-id ID --keep SHA [--dry-run]

Exit status 0 = done, 2 = the runs cannot be listed.
"""
import argparse
import json
import subprocess
import sys

UNFINISHED = ("queued", "in_progress", "waiting", "pending", "requested")


class NotFound(Exception):
    pass


class GitHub:
    def __init__(self, repository):
        self.repository = repository

    def call(self, path, method="GET"):
        command = ["gh", "api", "-X", method, f"repos/{self.repository}/{path}"]
        out = subprocess.run(command, capture_output=True, text=True)
        if out.returncode != 0:
            if "HTTP 404" in out.stderr:
                raise NotFound(path)
            raise RuntimeError(f"gh api {method} {path}: {out.stderr.strip()}")
        return json.loads(out.stdout) if out.stdout.strip() else None

    def run(self, run_id):
        return self.call(f"actions/runs/{run_id}")

    def unfinished_runs(self):
        runs = {}
        for status in UNFINISHED:
            page = 1
            while True:
                found = self.call(f"actions/runs?event=merge_group&status={status}&per_page=100&page={page}")
                for run in found["workflow_runs"]:
                    runs[run["id"]] = run
                if len(found["workflow_runs"]) < 100:
                    break
                page += 1
        return sorted(runs.values(), key=lambda run: run["id"])

    def branch_head(self, branch):
        """The commit of the branch, or None when the branch does not exist."""
        try:
            return self.call(f"git/ref/heads/{branch}")["object"]["sha"]
        except NotFound:
            return None

    def contains(self, branch, sha):
        """True when the commit is in the branch."""
        return self.call(f"compare/{sha}...{branch}")["status"] in ("ahead", "identical")

    def cancel(self, run_id):
        self.call(f"actions/runs/{run_id}/cancel", method="POST")


def decide(github, run, branch, own, keep):
    """The reason to keep the run, or None to cancel it."""
    if not run["head_branch"].startswith(f"gh-readonly-queue/{branch}/"):
        return "not a group of the queue of " + branch
    if run["id"] == own["id"]:
        return "the run of this script"
    if run["head_sha"] == keep:
        return "the group that started this script"
    if run["created_at"] >= own["created_at"]:
        return "made after the run of this script"
    try:
        head = github.branch_head(run["head_branch"])
        if head == run["head_sha"]:
            return "the group is in the queue"
        if github.contains(branch, run["head_sha"]):
            return f"the group landed in {branch}"
    except RuntimeError as error:
        return f"cannot read the group: {error}"
    return None


def main(argv=None, github=None, out=sys.stdout):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--repository", required=True)
    parser.add_argument("--branch", default="master")
    parser.add_argument("--run-id", type=int, required=True)
    parser.add_argument("--keep", required=True)
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args(argv)
    github = github or GitHub(args.repository)
    try:
        own = github.run(args.run_id)
        runs = github.unfinished_runs()
    except RuntimeError as error:
        print(f"ERROR: {error}", file=out)
        return 2
    cancelled = 0
    for run in runs:
        name = f"{run['id']} {run['name']} ({run['status']}, {run['created_at']}, {run['head_branch']} {run['head_sha'][:10]})"
        reason = decide(github, run, args.branch, own, args.keep)
        if reason:
            print(f"keep {name}: {reason}", file=out)
            continue
        if args.dry_run:
            print(f"would cancel {name}", file=out)
        else:
            try:
                github.cancel(run["id"])
            except RuntimeError as error:
                # a run that ended after the list
                print(f"cannot cancel {name}: {error}", file=out)
                continue
            print(f"cancel {name}", file=out)
        cancelled += 1
    print(f"{cancelled} of {len(runs)} unfinished runs of merge_group {'to cancel' if args.dry_run else 'cancelled'}", file=out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
