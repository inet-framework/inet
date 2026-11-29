# No source line numbers in the checks of opp tests

**Status:** done; C4 moves this file to `plan/done`. Written 2026-11-29 on `topic/tests-no-source-lines`, after the user approved the design of the opp_repl plan `test-selection.md` (phase 5, "R3 for the opp kinds").

## Goal

The change-based test selection of opp_repl (`doc/test_map.md`) selected the opp tests of each function below a hunk that moves lines, because `__LINE__` changes (its rule R3). For a commit that only adds a comment to `Ipv4.cc`, that was 296 module tests and 654 protocol tests. opp_repl d696bd3 removes R3, so a change that only moves lines selects no test. That is correct only while no opp test checks a source line number.

The facts at a3947d6101:

- No opp test checks a source line number. Of the 2302 `.test` files below `tests/unit`, `tests/module`, `tests/queueing` and `tests/protocol`, with 4688 sections `%contains`, `%contains-regex`, `%not-contains` and `%not-contains-regex`, no section has `<file>.<cc|h|msg|ned>:<digits>`, "at line", "ASSERT", "does not hold" or `__LINE__`. 29 files name a source line in their description or in a comment, which no test checks.
- `__LINE__` reaches an output only through a failed assertion (the `ASSERT` of omnetpp, `DEBUG_CMP` of `DebugDefs.h`, `CHK`), through 3 `EV_DEBUG` lines of `SctpAssociationUtil.cc` ("at line N", with no file name), and through the debug function `memp_malloc_fn` of lwip. `EV_LOC` has no user. No `cmdenv-log-prefix` of INET has the directive `%i` (the source line).

So the series adds a rule, `TR-EXPECT-NO-LINE`, and a gate that keeps it true. No protocol code changes, so no protocol test and no reviewer document apply (TR-PLAN-PROTOCOL).

## The rule and the gate

- The rule: a checked section of a `.test` file (`%contains`, `%not-contains`, `%equals`, `%not-equals`, and their `-regex` forms, as `python/omnetpp/test.py` of omnetpp reads them) holds no line of a C++, MSG or NED file: `<name>.<cc|cpp|c|h|hpp|msg|ned>:<digit>`, also in a regular expression (`\.cc:\d`, `\.cc:[0-9]`), and "at line <digit>". A line of a file of the test itself (the value of `%file` or `%inifile`) is allowed, because a change of that file is a change of the `.test` file, which the selection selects (rule E6).
- The gate `check-source-lines.sh BASE..HEAD` checks each `.test` file that a commit of the range adds or changes, at that commit. `--rev REV` checks all `.test` files of one commit. It reads only git objects, so the trusted pull-request workflow can run it on the content of a pull request. The work is in `source_lines.py`.

## Commits

### C1 — the plan

- **Subject:** `plan: add: no source line numbers in the checks of opp tests`
- **Purpose:** this file.
- **Depends on:** nothing.
- **Component, files:** `plan/pending/tests-no-source-lines.md`.
- **Expected behavior:** none; a document.
- **Verification:** `check-pull-request.sh` over the series.

### C2 — the rule and the gate

- **Subject:** `doc: add: a test rule and a gate against source line numbers in the checks of opp tests`
- **Purpose:** the rule `TR-EXPECT-NO-LINE` in the section "Recorded expectations" of `doc/project/rule/testing.md`, with its row in the index, and the gate that finds a violation.
- **Depends on:** C1.
- **Component, files:** `doc/project/rule/testing.md`, `doc/project/enforcement/source_lines.py`, `doc/project/enforcement/check-source-lines.sh`, `doc/project/enforcement/test_source_lines.py`, the gate inventory in `doc/project/enforcement/README.md` ("by hand"), and the generated seal index in `doc/project/audit/seal-list.md` (one more rule of `testing.md`).
- **Expected behavior:** `check-source-lines.sh --rev HEAD` is clean on `master`; a `.test` file with `Foo.cc:12` or `Foo\.cc:[0-9]+` in a checked section is a violation; the same text in `%description`, in a `%#` comment, or for a file of the test itself is not.
- **Verification:** `python3 -m unittest discover -s doc/project/enforcement -p 'test_*.py'`; `check-source-lines.sh --rev HEAD`; `check-seals.sh`.

### C3 — the gate in the pull-request audit

- **Subject:** `doc: change: the pull-request audit runs the gate of source line numbers`
- **Purpose:** each pull request runs the gate, so that the rule stays true without a person who remembers it.
- **Depends on:** C2.
- **Component, files:** the list of series gates in `doc/project/enforcement/check_pull_request.py`, its tests, the inventory row and the count of the series gates in `doc/project/enforcement/README.md`, the enforcement line of the rule in `testing.md`, and `doc/project/guide/run-the-gates.md`.
- **Expected behavior:** `check-pull-request.sh` runs one more gate, and its report has one more row.
- **Verification:** the regression tests; `check-pull-request.sh --base origin/master --head HEAD` over the series.

### C4 — the plan to done

- **Subject:** `plan: location: move the plan for no source line numbers in the checks of opp tests to done`
- **Purpose:** the plan is complete. The move is its own commit, with no change of the file (PR-SPLIT-MOVE).
- **Depends on:** C3.
- **Component, files:** `plan/pending/tests-no-source-lines.md` to `plan/done/tests-no-source-lines.md`.
- **Expected behavior:** none.
- **Verification:** `check-pull-request.sh` over the series.

## Steps

1. [x] C1, the plan.
2. [x] C2, the rule and the gate. On `master` (a3947d6101) the gate reads 2351 `.test` files with 4840 checked sections in 0.3 s and finds no violation.
3. [x] C3, the gate in the pull-request audit. The guide `review-a-pull-request.md` also gets the gate `check-required-contexts.sh` in its list, which it did not name.
4. [x] C4, the plan to done.
