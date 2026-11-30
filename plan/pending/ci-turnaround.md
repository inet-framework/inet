# The time from a push to green

Status: approved by the user on 2026-11-30, with the merge queue (3.8) instead of a selection on
`master`. Step 1 is pull request #1518.

## 1. The problem

A small pull request waits 12 to 45 minutes for its checks, and each landing makes all pull
requests wait 30 to 70 minutes more. The change-based test selection of opp_repl (its
`plan/pending/test-selection.md`) makes the tests of a small change few, but the time now goes to
other things: a build without a cache, the setup of each job, the limit of runners, and the full
run of `master` after each landing. The full run stays, because it keeps accidental errors out of
`master` (the user, 2026-11-30), but it must be fast and it must not stop the next landing. The
goal: a small pull request in a rarely used protocol is green in about 8 minutes, a full run takes
about 15 minutes, and `master` is green at the moment of each landing.

## 2. Facts (measured on 2026-11-30)

| Fact | Source |
| --- | --- |
| The checks of #1499 (aodv, dymo) were green after 26 min, #1508 (TCP) after 45 min, #1516 (queueing, TCP) after 12 min, #1513 (802.11) after 37 min. | check runs of the head commits |
| Each job of #1508 got "Cache not found"; the build of INET took 15 to 30 min, and its tests 1.5 to 18 min. With the cache, the build of #1516 took 8 to 25 s. | job logs |
| The cache of the repository had 9.8 of its 10 GB, and 12 of its 20 entries came from pull requests (0.85 to 1.27 GB each). Only `build-linux.yml` saved on a pull request. | `gh cache list` |
| The statistical job of #1516 needed 9.6 min: 3.9 min of setup (apt 0.5, omnetpp configure and `opp_nedtool` without ccache 1.0, pip 0.3, the clone of the statistics baseline 0.9, a second setup after the ccache restore 0.5), 1.5 min of opp_repl before the first test, and 4.3 min of tests. Its step "Selecting the tests" printed "Selected 0 of null", and then 176 tests ran. | job log |
| The organization has the free plan: 20 concurrent jobs. A pull request starts about 20 jobs: 8 fingerprint jobs, the statistical and chart jobs, the 2 Linux builds and the checks. Some jobs of #1513 waited 14 min for a runner. | `gh api orgs/inet-framework`, check runs |
| On `master`, the opp kinds run all tests on each push: `Test: protocol` ran 1221 tests in 24.5 min (505449eb35) and needed 69 min after the TCP fix (cca7bf83a8). | workflow runs |
| `Master green` is a required check of each pull request. It is green only when the full run of the head of `master` is finished and green (PR-LAND-WAIT, TR-CI-FULL-RUN). So after each landing, each pull request waits for the full run of `master`. | `check-master-green.yml`, `pull-request.md`, `testing.md` |
| The opp kinds have no pull request jobs. The 306 packetdrill tests are always selected locally (no inet-gpl). Nobody checked whether the protocol job on GitHub gives their records. The 2 module tests that start `bin/inet` have no records. | opp_repl plan, phase 5 |

## 3. Design

Each item names the time that it removes.

### 3.1 The ccache (removes 15 to 30 min when the cache is missing)

- A pull request restores the cache of `master` and saves none; only a run on `master` saves
  (#1518). The branch run 46392685583 restored the newest entry of `master` and saved none.
- The coverage ccache: only the weekly run saves it, so the coverage jobs of each push and of the
  map workflows compile all changes since Sunday. Split 0 of the coverage jobs of the fingerprint
  push run also saves it, as the weekly run does. Without the entries of pull requests, the cache
  holds about 5 generations of `master` (1.7 GB each).
- `ccache -s` at the end of each build, so that each log shows the hit rate.

### 3.2 Fewer runners for a small selection (removes the wait for runners)

opp_repl splits by time (the map keeps the time of each run): a split count N, the weight of a
test is the time of its runs in the map (the median without one), the selection uses
`ceil(N × selected weight / weight of all tests)` splits, and the longest test goes first into
the split with the least time. `opp_select_tests --split-count N` writes the number of used
splits, and each split of the run command takes the same assignment. Without a map with times,
the split stays round-robin.

The required names are the obstacle: a split changes a required name (TR-REQ-REPORTS), a job that
a job-level `if:` skips does not report its matrix name (F4 of `required-checks.md`), and the merge
queue (3.8) needs the same required names as a pull request. So each test workflow gets one
aggregate job with a fixed name, which needs all its split jobs, always runs, and fails when a
split failed. Only the aggregate jobs are required, and the splits are free. The job `Environment
and test map` selects once and gives the matrix of the used splits, so a pull request with a
small selection starts 1 fingerprint job for each mode instead of 4, and no job waits idle. One
change of the ruleset replaces the 10 contexts `fingerprint-tests (…)`, `statistical-tests
(release)` and `chart-tests (release)` with the 3 aggregate contexts.

### 3.3 The opp kinds get pull request jobs (removes the late failures on `master`)

Item 15.2 of the opp_repl plan, for unit, module, queueing, protocol, packet and validation: one
job for each kind with the selection, and an admin adds the new contexts to the ruleset (G11).
Then a failure of these kinds shows on the pull request and not after the landing.

### 3.4 The tests that are always selected

- Check whether the protocol job on GitHub, which has inet-gpl, gives records of the 306
  packetdrill tests; if not, repair it, because they add several minutes to each protocol job.
- The 2 module tests that start `bin/inet`: their runs give records.
- The step "Selecting the tests" of the statistical and chart jobs prints the true result.

### 3.5 A container image for the jobs (removes about 2 of the 3.9 min of setup)

An image `ghcr.io/inet-framework/inet-ci:<tag>` holds the apt packages of the jobs, a Python venv
with the requirements of omnetpp and of opp_repl, and omnetpp built at the commit that the test
map names, in the modes release, debug and coverage, with `opp_nedtool` and the scave bindings.
The tag is a hash of the Containerfile and of the omnetpp commit. A workflow of INET builds and
pushes the image when the tag is new. The jobs run in this image with `container:`, and they
still install opp_repl at the commit of the map (D9), which takes seconds when its requirements
are in the image. The same image runs locally with podman, so a local check uses the CI
environment. First a prototype on one job measures the pull time against the time that it saves.

### 3.6 The rest of the setup

- The clone of the statistics baseline (0.9 min in each statistical job): measure a cache of the
  clone, keyed by the baseline commit, against a partial clone.
- The 1.5 min of opp_repl before the first test: the job selects two times (the step and the
  run). The run takes the selection of the step.

### 3.7 The full run in splits of equal time (the full run from 28 to 69 min to about 15 min)

The full run needs about 150 runner-minutes, but a few long single jobs decide its time: the
protocol job runs 1221 tests (24.5 min of tests), the statistical job 18 min, the chart job 17 min
and the module job about 10 min. Only the fingerprint tests run in splits. Each kind of the full
run gets splits whose tests take about the same time, with about 6 min of tests or less in each
job, with the splits by time of 3.2. The statistical and chart workflows get their splits with
their aggregate jobs (3.2). The opp kinds run only on a push, and no required name comes from
them, so their splits need no change of the ruleset; they get aggregate jobs only when the merge
queue needs them as required checks.

### 3.8 The full run before the push: the merge queue (`master` is green at each landing)

The full run now comes after the push: it finds an error after the error is on `master`, and
PR-LAND-WAIT stops the next landing until `master` is green again. With the merge queue of GitHub,
the maintainer adds a pull request to the queue, and the queue does the full run on the exact tree
that will land: `master`, the pull requests before it in the queue, and this pull request. GitHub
pushes the tree only when the full run is green, with the rebase method, so the commits and their
trailers stay as with "Rebase and merge". A failed pull request leaves the queue, and GitHub tests
the pull requests behind it again without it.

- An accidental error never reaches `master`.
- `Master green` is true at the moment of the push, so the next landing does not wait.
- One full run tests a group of 2 to 4 pull requests (the merge limits), and the build
  concurrency stays at 1 or 2, because of the 20 runners.
- The pull requests keep only the selected tests (about 8 min of feedback).
- The push to `master` runs only the update of the map, and nobody waits for it. The nightly full
  run (D14 of the opp_repl plan) stays.

What changes: each required workflow also starts on `merge_group` (without it, the required checks
do not report and the merge fails); PR-LAND-WAIT and TR-CI-FULL-RUN say that the full run of the
tree that lands decides; `Master green`, the landing job of trivial changes and `Baseline merge`
follow; an admin turns on "Require merge queue" in the ruleset of `master`.

Open fact: the GitHub pages do not say if the merge queue is available for a public repository of
an organization on the free plan. A test repository of the organization checks it first, with the
rebase method and one workflow. If GitHub does not give the queue, the fallback is a landing run
that the maintainer starts on the pull request: the full run on its tree, and `Master green`
follows from the same tree. The landings then stay one after the other, at about 15 min each.

### 3.9 Not chosen

- A selection on `master` instead of the full run, with the full run only at night: an
  accidental error would reach `master` and stay there until the night (the user, 2026-11-30).
- Self-hosted runners: a pull request from a fork runs code that nobody reviewed, so it must not
  run on our machines. They stay an option only for the nightly and weekly runs.
- One build job for each mode and an artifact for the test jobs: with a warm ccache, the build
  takes 8 to 25 s, so an artifact of several hundred MB saves nothing.

## 4. Steps

Each step is one pull request (or one opp_repl push), and the user approves each one.

The user chose this order on 2026-11-30: steps 1 to 4 first (no rule change), then the test of
the merge queue, then the merge queue in INET.

- [x] 1. The ccache of pull requests (3.1, first part): #1518, landed on 2026-11-30 as 2f59618e7c.
- [x] 2. The coverage ccache on each push, and `ccache -s` (3.1): #1519, landed on 2026-11-30 as
  19e274e45b to 63ccc25e62.
- [x] 3. opp_repl: the time of each run in the map, the splits by time, and the used splits in
  `opp_select_tests` (3.2): opp_repl c480256 and f26ff84, pushed on 2026-11-30. CI uses it after
  a map with times exists (D9): the first full map after the push. Checked on a map of the 6039
  records of run 46366656851 with two local changes (AODV and TCP): the protocol, module, unit and
  queueing kinds get the same splits in `opp_select_tests` and in the run commands; for the
  fingerprint and smoke kinds the selection counts more weight than the commands have tasks (1383
  s against 745 s for TCP). So the run commands take `--split-used U` from the selection, and all
  tests go into the started splits. The AODV change selects 99 fingerprint tests (1 split), 36
  smoke tests, 10 module tests and the 306 packetdrill tests of the protocol kind (3.4).
- [x] 4A. INET: one aggregate job in each of the fingerprint, statistical and chart workflows,
  and then one change of the ruleset by an admin: the 3 aggregate checks replace the 10 checks
  `fingerprint-tests (…)`, `statistical-tests (release)` and `chart-tests (release)` (3.2). The
  matrices stay, so the old checks still report until the ruleset changes, and nothing waits.
  #1520 landed on 2026-11-30 as da3e356826 to bc3e379396, and the three checks reported green on
  it. The same day the ruleset `master: required checks` (28155693) changed through the API: the
  3 aggregate checks replace the 10 old ones, so it has 9 checks, all from GitHub Actions, and
  `check-required-contexts.sh` finds no difference to the README list.
- [ ] 4B. INET: the central selection and the matrix of the used splits in the fingerprint
  workflow, and its badge in `README.md` (3.2).
- [ ] 4C. INET: the splits by time for the full runs of the statistical and chart workflows and of
  the opp kinds (3.7). The statistical and chart jobs select only after the checkout of their
  baseline and are single jobs today, so their splits come with their full runs.
- [ ] 5. The merge queue in a test repository of the organization (3.8, the open fact).
- [ ] 6. The merge queue in INET, with the new text of PR-LAND-WAIT and TR-CI-FULL-RUN (3.8).
- [ ] 7. The container image: the prototype and its measurement, then all jobs (3.5).
- [ ] 8. The pull request jobs of the opp kinds (3.3), with the ruleset change of an admin.
- [ ] 9. The always-selected tests and the log line (3.4).
- [ ] 10. The baseline clone and the double selection (3.6).

After each step: measure again the time to green of a small pull request and of `master`, and
write the numbers here.

## 5. Commits

Each step gets its commit entries before its pull request. None of these commits changes a
protocol, a model or a test, so protocol tests and a protocol reviewer document do not apply.

### Step 1 (#1518)

- **CT-1** `build: fix: only master saves the ccache of the Linux build`. Purpose: the master
  entries stay in the cache (3.1). Files: `build-linux.yml`. Expected: a pull request restores the
  newest master entry and saves none. Check: the branch run 46392685583 restored
  `native-…-ccache-46391834379`, skipped the save, and left no entry of the branch.

### Step 2

- **CT-2a** `plan: add: the time from a push to green`. Purpose: this plan. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-2b** `build: change: each build shows its ccache statistics`. Depends on nothing. Purpose:
  each log shows the hits and misses of its build, so a missing or cold cache shows at once.
  Files: `_scripts/github/build-omnetpp.sh` (zero the counters before the build of omnetpp),
  `_scripts/github/build-inet.sh` (show them after the build of INET). Expected: a group "ccache
  statistics" after "Compiling inet" in each job that uses these scripts. Check: locally, an
  empty cache gives 1 miss for a new compilation and then 0 after `--zero-stats`; on the pull
  request, the logs of its build jobs show the group.
- **CT-2c** `build: change: each push saves the coverage ccache of master`. Depends on CT-2b (the
  counter of misses). Purpose: the coverage jobs of each push and of the map workflows restore a
  cache of the newest master, and not the cache of the last Sunday (3.1). Files:
  `fingerprint-tests.yml`. Expected: split 0 of the coverage jobs of a run on master saves
  `native-coverage-ccache-<run id>` when its build had a miss; a run of a pull request or without
  a miss saves none. Check: the YAML and the shell lines locally; the save step is skipped on the
  pull request; after the landing, the first push with a change in `src/` saves an entry (to be
  written here).

### Step 4A

- **CT-4A-1** `plan: change: the aggregate checks, and the splits by time of opp_repl`. Purpose:
  the design of 3.2 and 3.7 with the aggregate jobs, steps 1 and 3 done, and these entries.
  Files: `plan/pending/ci-turnaround.md`.
- **CT-4A-2** `build: change: each test workflow with a required check has one aggregate job`.
  Depends on nothing. Purpose: a required name that does not depend on the matrix of the test
  jobs (3.2). Files: `fingerprint-tests.yml`, `statistical-tests.yml`, `chart-tests.yml` (the job
  `result` with the names `Fingerprint tests`, `Statistical tests` and `Chart tests`), and the
  list of the required checks in `doc/project/enforcement/README.md`. Expected: each run of the
  three workflows reports its aggregate check, which passes only when the jobs `changes`,
  `environment` and the test job passed; the old checks still report. Check: locally, the step
  passes only for three times `success` and fails for `failure`, `skipped` and `cancelled`;
  `check-required-contexts.sh` passes (the 16 required contexts still report); on the pull
  request, the three new checks report. After the landing, an admin changes the ruleset, and
  `check-required-contexts.sh` then finds no difference to the README list.
- **CT-4A-3** `doc: change: the required-context gate checks the needs of an aggregate job`.
  Depends on CT-4A-2 (the aggregate jobs that it checks). Purpose: a test job that a later change
  adds to a workflow, but not to the `needs` of the aggregate job, would not block the landing
  when it fails; the gate finds it. Files: `doc/project/rule/testing.md` (the aggregate job in
  TR-REQ-REPORTS), `doc/project/enforcement/required_contexts.py` (a partial evaluation of a
  job-level `if:` with three values, and the check), `test_required_contexts.py`, and the
  inventory row in `doc/project/enforcement/README.md`. Expected: a violation when a required
  aggregate job (no matrix, `always()` in its `if:`) does not need a job of its workflow that can
  run on a pull request; a job whose `if:` is false for each pull request event (the job
  `test-map`, the job `status`) or that needs the aggregate job does not count; the gate also
  checks the names of the README list. Check: 5 new tests (a pass, a missing job, an `if:` that
  the gate cannot read, a job of the README list before the ruleset names it, a required job
  without `always()`), the 641 enforcement tests, and the gate passes on the three workflows.

### Step 4B

- **CT-4B-1** `plan: change: the entries of step 4B`. Files: `plan/pending/ci-turnaround.md`.
- **CT-4B-2** `build: change: the fingerprint workflow selects once and starts only the splits with
  a selected test`. Depends on 4A (the required check `Fingerprint tests`) and on opp_repl
  f26ff84 (`--split-count`, `--split-used`) in the map. Purpose: a small selection takes 1 runner
  for each mode instead of 4, and no split job selects for itself (3.2). Files:
  `fingerprint-tests.yml` (the step `Select the tests` moves into the job `Environment and test
  map`, which gives the outputs `splits`, `build` and `split_used`; the matrix value `split` comes
  from `splits`; the split job only installs its tools, and its run takes `--split-used`),
  `README.md` (one badge for `Fingerprint tests` instead of the 8 badges of the splits, which the
  push runs with their modes coverage and release never had). Expected: with a map of run times,
  the matrix holds the used splits of `opp_select_tests --split-count 4`; with an old opp_repl or a
  map without times, the splits by count (at most the number of selected tests); an unknown test
  list, a full run or a run without a map, all 4 splits; an empty selection or no relevant path,
  split 0 without a build. Check: a harness runs the decision part of the step with a stub of
  `opp_select_tests` on six cases from two real selections of the map of 6039 records (TCP: 445
  tests, 1 used split; an empty selection) and four cases made from them (3 used splits, an old
  opp_repl with 445 and with 2 tests, an unknown test list); each case gives the expected matrix.
  Order: 4B lands only after the admin changed the ruleset of 4A; with the old ruleset, a small
  selection runs split 0 only, and each pull request waits for the old names of the other splits
  (the gate only gives a note, because it cannot compute the names of this matrix).
  On GitHub: the pull request itself runs the full fingerprint tests (the change of the workflow
  selects all of them, H6), so all 4 splits; a later pull request with a small change shows the
  smaller matrix.

### Step 4C

The full runs on master take the time of their longest single job: the protocol job (1221 tests,
24.5 min of tests), the statistical job (945 tests, 18 min), the chart job (17 min) and the module
job (about 10 min). In the opp kinds, the outer task list holds single tests, not suites (1221
protocol and 847 module tasks), so a round-robin split is already balanced: the 4 protocol slices
have 306, 305, 305 and 305 tests with 37 packetdrill wrappers each, and the 2 module slices 424 and
423. The splits by time would need the weekly map in each job, and that map is not published yet,
so these splits are by count; the splits by time can follow when the map exists. The description
of an opp task is only `test`, so the split by time breaks equal weights of opp tests by the list
position; a better id (the path of the `.test` file) is a later refinement of opp_repl.

- **CT-4C-1** `plan: change: the entries of step 4C`. Files: `plan/pending/ci-turnaround.md`.
- **CT-4C-2** `build: change: the full runs of the protocol and module tests run in splits`: #1521.
  Depends on nothing: these jobs run only on a push, and no required check comes from them.
  Purpose: the run of master no longer waits for one job of 1221 protocol tests (3.7). Files:
  `protocol-tests.yml` (4 splits), `module-tests.yml` (2 splits), and their badges in `README.md`.
  Expected: each split runs `--split-count N --split-index i`; `Master green` reads the result of
  the workflow, so it does not change. Check: the slices above, computed locally from the task
  lists of the run commands; on GitHub, the first push after the landing.
- **CT-4C-3** `build: change: the full runs of the statistical and chart tests run in 3 splits`.
  Depends on 4A and on the change of its ruleset: the job of a pull request becomes
  `statistical-tests (release, 0)` and `chart-tests (release, 0)`. Purpose: the runs of master and
  the runs by hand take the time of one third of the tests (3.7). Files: `statistical-tests.yml`,
  `chart-tests.yml` (a matrix value `split`, `[0]` for a pull request and `[0, 1, 2]` else; the
  split options for a full run; one result artifact for each split). Expected: a pull request runs
  its selection in one job as before; the run after the landing job and a run by hand run 3 jobs.
  Check: `check-required-contexts.sh` with the required contexts of the new ruleset passes, and the
  aggregate jobs still need each job; on GitHub, the first run of master after the landing.
