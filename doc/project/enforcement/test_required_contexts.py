#!/usr/bin/env python3
"""Tests of check-required-contexts.sh: each required context of master still reports on a pull request."""

from pathlib import Path
import subprocess
import sys
import tempfile
import textwrap
import unittest

HERE = Path(__file__).resolve().parent
CHECKER = HERE / "check-required-contexts.sh"

MATRIX = """\
name: "Test: fingerprint"
on:
  push:
    branches:
      - master
  pull_request:
    branches:
      - master
jobs:
  fingerprint-tests:
    runs-on: ubuntu-latest
    strategy:
      matrix:
        mode: ["debug", "release"]
        split: [0, 1]
    steps:
      - run: echo test
"""

SINGLE = """\
name: "Check: pull request"
on:
  pull_request_target:
    branches:
      - master
jobs:
  audit:
    name: Mechanical audit
    runs-on: ubuntu-latest
    steps:
      - run: echo audit
  baseline-merge:
    runs-on: ubuntu-latest
    steps:
      - run: |
          gh api "repos/x/y/statuses/$HEAD" -f state=success \\
            -f context="Baseline merge" -f description="ok"
"""

AGGREGATE = """\
name: "Test: statistical"
on:
  pull_request:
    branches:
      - master
  workflow_dispatch:
jobs:
  changes:
    name: Paths that can change a result
    runs-on: ubuntu-latest
    steps:
      - run: echo changes
  tests:
    needs: changes
    runs-on: ubuntu-latest
    strategy:
      matrix:
        split: ${{ fromJSON(needs.changes.outputs.splits) }}
    steps:
      - run: echo test
  result:
    name: Statistical tests
    needs: [changes, tests]
    if: always()
    runs-on: ubuntu-latest
    steps:
      - run: echo result
  test-map:
    needs: tests
    if: always() && (github.event_name == 'push' || github.event_name == 'schedule') && needs.tests.result == 'success'
    runs-on: ubuntu-latest
    steps:
      - run: echo map
  status:
    needs: [changes, tests]
    if: always() && github.event_name == 'workflow_dispatch' && inputs.pull-request != ''
    runs-on: ubuntu-latest
    steps:
      - run: echo status
  report:
    needs: result
    runs-on: ubuntu-latest
    steps:
      - run: echo report
"""

FINGERPRINT = [f"fingerprint-tests ({m}, {s})" for m in ("debug", "release") for s in (0, 1)]
REQUIRED = FINGERPRINT + ["Mechanical audit", "Baseline merge"]


class RequiredContextsTest(unittest.TestCase):
    def setUp(self):
        self.tempdir = tempfile.TemporaryDirectory()
        self.root = Path(self.tempdir.name)
        self.git("init", "-q")
        self.git("config", "user.email", "test@example.invalid")
        self.git("config", "user.name", "Required Contexts Test")
        self.write(".github/workflows/fingerprint-tests.yml", MATRIX)
        self.write(".github/workflows/check-pull-request.yml", SINGLE)
        self.commit("fixture")
        self.base = self.git("rev-parse", "HEAD").stdout.strip()
        self.required(REQUIRED)

    def tearDown(self):
        self.tempdir.cleanup()

    def git(self, *args):
        return subprocess.run(["git", *args], cwd=self.root, check=True, capture_output=True, text=True)

    def write(self, relative_path, content):
        path = self.root / relative_path
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8")

    def commit(self, message):
        self.git("add", "-A")
        self.git("commit", "-q", "--allow-empty", "-m", message)

    def required(self, contexts):
        self.required_file = self.root.parent / f"{self.root.name}-required.txt"
        self.required_file.write_text("".join(f"{c}\n" for c in contexts), encoding="utf-8")
        self.addCleanup(lambda: self.required_file.unlink(missing_ok=True))

    def change(self, relative_path, old, new):
        path = self.root / relative_path
        text = path.read_text(encoding="utf-8")
        self.assertIn(old, text)
        path.write_text(text.replace(old, new), encoding="utf-8")

    def check(self, *extra):
        return subprocess.run(["bash", str(CHECKER), f"{self.base}..HEAD", "--required-file", str(self.required_file), *extra],
                              cwd=self.root, capture_output=True, text=True)

    def assert_pass(self, result):
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertNotIn("VIOLATION", result.stdout)

    def assert_violation(self, result, text):
        self.assertEqual(result.returncode, 1, result.stdout + result.stderr)
        self.assertIn("VIOLATION", result.stdout)
        self.assertIn(text, result.stdout)

    def test_an_unchanged_series_passes(self):
        self.write("README.txt", "a document\n")
        self.commit("doc: add a document")
        result = self.check()
        self.assert_pass(result)
        self.assertIn("6 required context(s)", result.stdout)

    def test_a_renamed_matrix_job_is_a_violation(self):
        self.change(".github/workflows/fingerprint-tests.yml", "  fingerprint-tests:", "  fingerprints:")
        self.commit("build: rename the job")
        self.assert_violation(self.check(), "renames or removes the required context 'fingerprint-tests (debug, 0)'")

    def test_a_changed_matrix_is_a_violation(self):
        self.change(".github/workflows/fingerprint-tests.yml", "split: [0, 1]", "split: [0]")
        self.commit("build: one split")
        result = self.check()
        self.assert_violation(result, "'fingerprint-tests (debug, 1)'")
        self.assertNotIn("'fingerprint-tests (debug, 0)'", result.stdout)

    def test_a_job_name_with_the_matrix_values_gives_the_same_contexts(self):
        self.change(".github/workflows/fingerprint-tests.yml", "    runs-on: ubuntu-latest\n    strategy:",
                    "    name: fingerprint-tests (${{ matrix.mode }}, ${{ matrix.split }})\n    runs-on: ubuntu-latest\n    strategy:")
        self.commit("build: name the job")
        self.assert_pass(self.check())

    def test_a_removed_workflow_is_a_violation(self):
        self.git("rm", "-q", ".github/workflows/check-pull-request.yml")
        self.commit("build: remove the audit")
        result = self.check()
        self.assert_violation(result, "'Mechanical audit'")
        self.assertIn("'Baseline merge'", result.stdout)

    def test_a_job_that_runs_only_on_a_push_does_not_report_on_a_pull_request(self):
        self.change(".github/workflows/fingerprint-tests.yml", "  pull_request:\n    branches:\n      - master\n", "")
        self.commit("build: test only master")
        self.assert_violation(self.check(), "'fingerprint-tests (release, 1)'")

    def test_a_trigger_for_another_branch_does_not_report_on_a_pull_request_into_master(self):
        self.change(".github/workflows/check-pull-request.yml", "  pull_request_target:\n    branches:\n      - master",
                    "  pull_request_target:\n    branches:\n      - website")
        self.commit("build: audit the website branch")
        self.assert_violation(self.check(), "'Mechanical audit'")

    def test_a_removed_status_context_is_a_violation(self):
        self.change(".github/workflows/check-pull-request.yml", 'context="Baseline merge"', 'context="Baseline landing"')
        self.commit("build: rename the status")
        self.assert_violation(self.check(), "'Baseline merge'")

    def test_a_job_level_if_on_a_matrix_job_is_a_violation(self):
        self.change(".github/workflows/fingerprint-tests.yml", "    runs-on: ubuntu-latest\n    strategy:",
                    "    if: github.event_name == 'push'\n    runs-on: ubuntu-latest\n    strategy:")
        self.commit("build: skip the job")
        self.assert_violation(self.check(), "a skipped job reports under the name without the matrix values")

    def test_a_job_level_if_on_another_job_is_a_note(self):
        self.change(".github/workflows/check-pull-request.yml", "    name: Mechanical audit\n",
                    "    name: Mechanical audit\n    if: github.event_name == 'pull_request_target'\n")
        self.commit("build: audit only pull requests")
        result = self.check()
        self.assert_pass(result)
        self.assertIn("note: the series adds or changes the job-level if: of the required job 'audit'", result.stdout)

    def test_an_unchanged_job_level_if_gives_no_note(self):
        self.change(".github/workflows/check-pull-request.yml", "    name: Mechanical audit\n",
                    "    name: Mechanical audit\n    if: github.event_name == 'pull_request_target'\n")
        self.commit("build: audit only pull requests")
        self.base = self.git("rev-parse", "HEAD").stdout.strip()
        self.write("README.txt", "a document\n")
        self.commit("doc: add a document")
        result = self.check()
        self.assert_pass(result)
        self.assertNotIn("job-level if", result.stdout)

    def test_a_path_filter_is_a_violation(self):
        self.change(".github/workflows/fingerprint-tests.yml", "  pull_request:\n    branches:\n      - master\n",
                    "  pull_request:\n    branches:\n      - master\n    paths:\n      - 'src/**'\n")
        self.commit("build: test only source changes")
        self.assert_violation(self.check(), "a path filter in its pull request trigger")

    def test_a_context_that_nothing_reports_is_a_note(self):
        self.required(REQUIRED + ["An external status"])
        result = self.check()
        self.assert_pass(result)
        self.assertIn("no workflow at the base or at the head reports the required context 'An external status'", result.stdout)

    def test_a_matrix_with_include_gives_a_note_and_no_violation(self):
        self.change(".github/workflows/fingerprint-tests.yml", "        split: [0, 1]\n",
                    "        split: [0, 1]\n        include:\n          - mode: debug\n            split: 2\n")
        self.commit("build: one more split")
        result = self.check()
        self.assert_pass(result)
        self.assertIn("the gate cannot compute the names of the job 'fingerprint-tests'", result.stdout)

    EVENT_MATRIX = """mode: ${{ fromJSON(github.event_name == 'push' && '["coverage", "release"]' || '["debug", "release"]') }}"""

    def test_a_matrix_value_of_the_event_gives_the_names_on_a_pull_request(self):
        self.change(".github/workflows/fingerprint-tests.yml", 'mode: ["debug", "release"]', self.EVENT_MATRIX)
        self.commit("build: coverage on a push")
        result = self.check()
        self.assert_pass(result)
        self.assertIn("still reports on a pull request ==\n  6 required context(s)\n  ok\n", result.stdout)

    def test_a_rename_of_a_job_with_a_matrix_value_of_the_event_is_a_violation(self):
        self.change(".github/workflows/fingerprint-tests.yml", 'mode: ["debug", "release"]', self.EVENT_MATRIX)
        self.commit("build: coverage on a push")
        self.base = self.git("rev-parse", "HEAD").stdout.strip()
        self.change(".github/workflows/fingerprint-tests.yml", "  fingerprint-tests:", "  fingerprints:")
        self.commit("build: rename the job")
        self.assert_violation(self.check(), "'fingerprint-tests (debug, 0)'")

    def test_a_matrix_value_of_a_job_output_gives_a_note(self):
        self.change(".github/workflows/fingerprint-tests.yml", 'mode: ["debug", "release"]',
                    "mode: ${{ fromJSON(needs.environment.outputs.modes) }}")
        self.commit("build: modes from a job")
        result = self.check()
        self.assert_pass(result)
        self.assertIn("the gate cannot compute the names of the job 'fingerprint-tests'", result.stdout)

    def test_the_expressions_follow_the_rules_of_github(self):
        sys.path.insert(0, str(HERE))
        from required_contexts import evaluate, Unknown
        self.assertEqual(evaluate("${{ github.event_name == 'PULL_REQUEST' }}", "pull_request"), True)
        self.assertEqual(evaluate("${{ github.event_name == 'push' && 'a' || 'b' }}", "pull_request"), "b")
        self.assertEqual(evaluate("${{ !(github.event_name != 'push') && 1 }}", "push"), 1)
        self.assertEqual(evaluate("${{ fromJSON('[0, 1]') }}", "push"), [0, 1])
        self.assertEqual(evaluate("${{ 'it''s' }}", "push"), "it's")
        self.assertEqual(evaluate(["debug"], "push"), ["debug"])
        for expression in ("${{ github.ref == 'master' }}", "${{ (1 }}", "${{ fromJSON('[') }}", "${{ 1 2 }}"):
            with self.assertRaises(Unknown, msg=expression):
                evaluate(expression, "push")

    def aggregate_series(self, workflow=AGGREGATE):
        self.write(".github/workflows/statistical-tests.yml", workflow)
        self.commit("build: an aggregate job")
        self.required(REQUIRED + ["Statistical tests"])

    def test_an_aggregate_job_that_needs_each_job_on_a_pull_request_passes(self):
        # test-map and status do not run on a pull request, and report runs after the aggregate job
        self.aggregate_series()
        result = self.check()
        self.assert_pass(result)
        self.assertIn("needs each job of its workflow that runs on a pull request ==\n  ok", result.stdout)

    def test_an_aggregate_job_without_a_job_of_a_pull_request_is_a_violation(self):
        self.aggregate_series(AGGREGATE.replace("    needs: [changes, tests]\n    if: always()\n", "    needs: [tests]\n    if: always()\n"))
        self.assert_violation(self.check(), "the aggregate job 'result' ('Statistical tests') of .github/workflows/statistical-tests.yml "
                                            "does not need the job(s) changes")

    def test_a_job_whose_condition_the_gate_cannot_read_may_run(self):
        self.aggregate_series(AGGREGATE.replace("  report:\n    needs: result\n",
                                                "  report:\n    if: contains(github.event.pull_request.labels.*.name, 'x')\n"))
        self.assert_violation(self.check(), "does not need the job(s) report")

    def test_an_aggregate_job_in_the_readme_list_is_checked_before_the_ruleset_names_it(self):
        self.write(".github/workflows/statistical-tests.yml", AGGREGATE.replace("    needs: [changes, tests]\n    if: always()\n",
                                                                                 "    needs: [changes]\n    if: always()\n"))
        items = "".join(f"- `{c}`\n" for c in REQUIRED + ["Statistical tests"])
        self.write("doc/project/enforcement/README.md", f"# Gates\n\n## Required checks of master\n\n{items}")
        self.commit("build: an aggregate job, listed for the ruleset")
        self.assert_violation(self.check(), "does not need the job(s) tests")

    def test_a_required_job_without_always_is_no_aggregate_job(self):
        self.aggregate_series(AGGREGATE.replace("    needs: [changes, tests]\n    if: always()\n", "    needs: [tests]\n"))
        self.assert_pass(self.check())

    def test_unknown_required_contexts_give_a_note_and_pass(self):
        result = subprocess.run(["bash", str(CHECKER), f"{self.base}..HEAD", "--required-file", str(self.root / "missing.txt")],
                                cwd=self.root, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("note: the required contexts of master are unknown", result.stdout)

    def test_the_readme_list_is_compared_with_the_ruleset(self):
        items = "".join(f"- `{c}`\n" for c in REQUIRED)
        self.write("doc/project/enforcement/README.md", f"# Gates\n\n## Required checks of master\n\n{items}\n## Other\n\n- `x`\n")
        self.commit("doc: list the required checks")
        result = self.check()
        self.assert_pass(result)
        self.assertIn("== TR-REQ-GREEN: the list of the required contexts in doc/project/enforcement/README.md ==\n  ok", result.stdout)
        self.required(REQUIRED[1:] + ["An external status"])
        result = self.check()
        self.assertIn("not listed ['An external status']; listed but not required ['fingerprint-tests (debug, 0)']", result.stdout)

    def behind_master(self, master_change):
        """Make master_change on the master after the fixture, and check out a branch at the fixture."""
        self.git("branch", "topic")
        master_change()
        self.commit("master moves on")
        self.base = self.git("rev-parse", "HEAD").stdout.strip()
        self.git("checkout", "-q", "topic")

    def test_a_branch_behind_master_sees_the_new_jobs_of_master(self):
        self.behind_master(self.add_attribution_workflow)
        self.write("README.txt", "a document\n")
        self.commit("doc: add a document")
        result = self.check()
        self.assert_pass(result)
        self.assertIn("the gate compares the base with the head merged into it", result.stdout)
        self.assertNotIn("no workflow", result.stdout)

    def test_a_branch_behind_master_that_renames_a_job_is_a_violation(self):
        self.behind_master(lambda: self.write("README.txt", "a document\n"))
        self.change(".github/workflows/fingerprint-tests.yml", "  fingerprint-tests:", "  fingerprints:")
        self.commit("build: rename the job")
        self.assert_violation(self.check(), "'fingerprint-tests (debug, 0)'")

    def add_attribution_workflow(self):
        self.write(".github/workflows/attribution.yml",
                   SINGLE.replace("name: Mechanical audit", "name: Attribution runs").replace("baseline-merge:", "unused:")
                         .replace('context="Baseline merge"', 'context="Unused"'))
        self.required(REQUIRED + ["Attribution runs"])

    def test_a_conflict_in_another_file_still_compares_with_the_merge(self):
        self.write("README.txt", "a document\n")
        self.commit("doc: add a document")
        self.base = self.git("rev-parse", "HEAD").stdout.strip()

        def master_change():
            self.add_attribution_workflow()
            self.write("README.txt", "the document of master\n")
        self.behind_master(master_change)
        self.write("README.txt", "the document of the branch\n")
        self.commit("doc: change the document")
        result = self.check()
        self.assert_pass(result)
        self.assertIn("the gate compares the base with the head merged into it", result.stdout)
        self.assertNotIn("no workflow", result.stdout)

    def test_a_conflict_in_a_workflow_compares_the_merge_base_with_the_head(self):
        def master_change():
            self.add_attribution_workflow()
            self.change(".github/workflows/fingerprint-tests.yml", "echo test", "echo master")
        self.behind_master(master_change)
        self.change(".github/workflows/fingerprint-tests.yml", "echo test", "echo topic")
        self.commit("build: change the step")
        result = self.check()
        self.assert_pass(result)
        self.assertIn("without a conflict in .github/workflows/fingerprint-tests.yml", result.stdout)
        self.assertNotIn("no workflow", result.stdout)
        self.assertIn("skipped: the head does not merge into the base", result.stdout)

    def test_a_range_without_dots_is_a_usage_error(self):
        result = subprocess.run(["bash", str(CHECKER), "HEAD"], cwd=self.root, capture_output=True, text=True)
        self.assertEqual(result.returncode, 2)


if __name__ == "__main__":
    unittest.main()
