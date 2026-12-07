# The time from a push to green

Status: **done** on 2026-12-07. The user approved the plan on 2026-11-30, with the merge queue (3.8) instead of a
selection on `master`. All steps of section 4 landed, without step 15, which the user dropped.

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

### 3.3 The opp kinds get pull request jobs (removes the late failures in the queue)

Item 15.2 of the opp_repl plan, for unit, module, queueing, protocol, packet and validation: one
job for each kind with the selection. Then a failure of these kinds shows on the pull request and
not in the merge queue. Step 6A already gave these kinds their aggregate checks in the ruleset, so
step 8 needs no change of the ruleset.

Facts (2026-11-30):

- A group of the merge queue runs the six opp kinds in full, also when it changes only a document.
  The first group, #1533, changed only a plan, and its protocol tests needed 17.5 min.
- A pull request runs no opp test, so a failure of these kinds shows only in the queue, and the
  failed pull request leaves the queue.
- The selection lists the opp tests of a kind at C from their `.test` files, so it can select
  before the build (TR-CI-SELECTION). The validation tests have no records in the weekly map, so
  they keep a list of paths.
- The only map of the opp kinds is the weekly map (`inet-framework/coverage`, now of 505449eb35,
  10790 runs). `master` got 38 more commits on the same day, and about 30 commits each day in the
  last week. An older map selects more tests, because the changes from the map commit to the base
  also count.
- The replay of the opp kinds (opp_repl plan, D12; 16 commits of `master`, each with the map of
  its parent): 7 commits select all tests of each kind; the others select 319 to 649 of about
  1200 protocol tests, because the 306 packetdrill tests are always selected (3.4), and 0 to 377
  of 847 module tests.
- D12 of the opp_repl plan (the user, 2026-11-26): the opp kinds get their records from their full
  run in coverage mode, as the fingerprint tests. In the weekly run, the opp kinds pass in coverage
  mode with the verdicts of the debug mode (protocol: 1173 PASS and 48 expected FAIL), and the
  protocol tests took 22.9 min in coverage mode and 24.5 min in debug mode (one job each).

Design, in three steps:

- 8A: each of the six workflows gets the job `Paths that can change a result`, in the form of the
  fingerprint workflow. The paths: the build (`src`, `Makefile`, the configuration of the build
  and of the features), the NED folders, because a test can load a NED type of each of them, the
  tests of the kind, `python`, `_scripts` and `bin`, and the workflow of the kind. A group without
  such a path passes the kind at once (TR-CI-FULL-RUN already allows it). A pull request still
  gets no opp test. The badges (found on 2026-11-30): the job `Landing` cancelled the push runs of
  the opp and fingerprint tests of the trivial landing of #1533, and a badge of a GitHub workflow
  shows the last run on `master`, a cancelled run as failing, so seven badges of the README were
  red. So on a push the job also reads the files of the push, and for a push with a relevant path it
  asks `master_green.py is-trivial`, as the statistical and chart workflows do. The runs of a
  trivial landing then end green, and `trivial-landing` cancels only the Linux build.
- 8B: the full run moved from the push to the merge queue, so the maps of D12 come from there. The
  full run of a group runs the unit, module, queueing, protocol and packet tests in coverage mode
  with records, and a job `Test map` writes the map of the group commit as the artifact
  `test-map-<kind>`. The queue pushes the commit that it tested, so each landing through the queue
  gives a full map of the new `master`. `get-test-map.sh` also takes the maps of the `merge_group`
  runs whose commit is an ancestor of the base; the map of a group that failed is of a commit that
  never landed, so it is not an ancestor. The push runs keep the debug mode until 6B.
- 8C: the pull request jobs of the five kinds select once, as the fingerprint workflow does (the
  job `Environment and test map`, `--split-count`, the matrix of the used splits), in the
  environment of the map (D9); with the label `full-tests`, they run all tests. The validation
  tests run in full on a pull request that changes one of their paths. Each opp kind names its
  workflow in `test_selection: ci_files` of `inet.opp`, so that a change of another workflow does
  not select all its tests (H6).

The paths of the fingerprint, statistical and chart workflows did not have `.nedfolders` and
`.nedexclusions.default`, which change the NED types that a run can load. So these jobs passed a
pull request or a group that changed only these files without a test. Step 10 adds them.

### 3.4 The tests that are always selected

- Check whether the protocol job on GitHub, which has inet-gpl, gives records of the 306
  packetdrill tests; if not, repair it, because they add several minutes to each protocol job.
- The 2 module tests that start `bin/inet`: their runs give records.
- The step "Selecting the tests" of the statistical and chart jobs prints the true result.

The facts (2026-12-01):

- In the weekly map of 505449eb35, which the coverage workflow makes with inet-gpl, the 306
  packetdrill runs and the 2 module tests that start `bin/inet` (`Ieee80211BlockAckVariant_1`,
  `Lan80211MobilityIndependence_1`) have a profile (552 and 920 source files with functions)
  and a file trace, but no NED types. So their runs did not end normally, and rule 4.3 of
  opp_repl selected these 308 tests for each change. A `%testprog` test starts a program that
  opp_repl does not know, so opp_repl cannot ask its processes for their NED types, and OMNeT++
  takes no option from the environment. opp_repl uses the NED types only in its rules N1 to N3.
- 3 of the 306 runs (expected FAIL) have exit code 2, no end line and no profile.
- The protocol job in coverage mode (a group, step 8B) builds `packetdrill_inet_coverage`: the
  job sets `MODE`, and the Makefile of the inet-gpl packetdrill runner reads it.
- 12 of the last 50 pull request runs of the statistical and chart jobs printed "Selected 0 of
  null". For these kinds, the selection does not know the tests before the build when an `.ini`,
  `.anf` or `.opp` file changed after the map. The test run then selects them: the statistical
  runs of these 6 pull requests ran 945, 2, 2, 945, 3 and 2 tests.

The design:

- opp_repl: the record of a `%testprog` test has `own_program`. Its run ends normally with a
  profile and exit code 0, because only the exit code of the program shows that each of its
  processes ended. The new rule N6 selects such a run for each changed NED file, in place of its
  NED types. Such a run is never the shortest run of R4. The map gets version 4, so an older
  opp_repl does not read a map without N6. The workflows do not change: a group installs the head
  of the opp_repl branch `github_ci`, and a pull request the opp_repl of its map (D9).
- The step "Selecting the tests" of the statistical and chart jobs says, in place of "Selected 0
  of null", that the tests are known only after the build, and why.

### 3.5 The built omnetpp from the cache (removes about 75 to 90 s of setup in each job)

Facts of the first prototype (2026-11-30, runs 46456855180, 46458921504 and 46463016758): an image with the
apt packages of the jobs and a venv with the requirements of omnetpp and opp_repl saves only 10 to 15 s in a
normal job. It removes apt (16 to 32 s, but sometimes 211 to 463 s, and sometimes a failure of a mirror) and
most of the installation of opp_repl (15 s), but the pull takes 23 to 31 s (once 84 s), and the configuration
of omnetpp and `opp_nedtool` (38 to 72 s) stay in each job. The runner of GitHub also has `gawk`, `ping` and
`killall`, and 4 module tests call them (`IPv4_dont_fragment_drop_reason`, `AarfRateControlPerReceiver_1`,
`ExternalProcess_2` and `ExternalProcess_3`); the packages `gawk`, `iputils-ping` and `psmisc` repair all
four in an image.

Facts of the second prototype (2026-12-02, runs 46863368234, 46875026692, 46879132344 and 46885989082 of
`topic/ci-image-prototype`):

- The image also holds `gawk`, `iputils-ping`, `psmisc` and `zstd`, and omnetpp at one commit, configured
  as `configure-omnetpp.sh` does and built in the release, debug and coverage modes without its object
  files, at the path of the runner jobs (`/home/runner/work/inet/inet/omnetpp`). A container job copies
  INET to `/home/runner/work/inet/inet/inet`, so its compile commands are the same as on the runner. The
  image has 2.31 GB, GitHub builds it in 533 s, and a container job pulls it in 23 to 38 s, because each
  job gets a fresh VM.
- A debug test job up to its first test, on the runner: apt 22 to 48 s, the configuration of omnetpp and
  `opp_nedtool` 45 to 78 s, opp_repl 12 to 17 s, the build of omnetpp 5 to 11 s, and the build of INET
  14 to 29 s with the ccache of master (2070 or 2071 hits of 2071), with the restore of the cache about
  130 to 175 s. In the image: the pull, the restore of the cache (5 to 7 s), the copy of INET (0 to 2 s),
  opp_repl (3 to 4 s), and the build of INET in 25 to 48 s with a ccache that a job in the image saved
  (1751 to 1754 hits of 1773): about 56 to 94 s.
- The runner gives a container job the path `/__w` for each path under `/home/runner/work`, also in the
  input `path` of actions/cache, and actions/cache computes the version of a cache from that path: the
  container did not find the cache of master ("Cache not found for version db059d55..." of `/__w/ccache`).
  actions/cache refuses a path with `..`. The relative path `ccache` in the workspace gives the same version
  and the same entries in both kinds of jobs.
- A cache of a runner job gives no hit in the image, also when the container restores it (0 of 1773),
  although both have the same `ccache` (4.12.3-1), `clang-21` (1:21.1.8-6ubuntu1) and `libc6-dev`
  (2.43-2ubuntu2.7) and the same compile commands. The cause is not known; ccache also hashes the time of
  the compiler binary and each included header.
- Without a cache, a container job builds INET in debug mode in 909 to 1870 s on the 4 cores of a runner.

Facts of the cache of a built omnetpp (option 2, 2026-12-02, run 46902878300 of the same branch): the jobs stay
on the runner, and actions/cache holds the omnetpp tree, configured as `configure-omnetpp.sh` does and built
in the release, debug and coverage modes without its object files, in the workspace folder `omnetpp` of the
jobs; its key names the omnetpp commit and the version of the runner image (`ImageOS`, `ImageVersion`).

- The tree has 402 MB; its build took 887 s on the 4 cores of a runner, and its restore takes 3 to 4 s.
- A debug test job up to its first test: the restore of the ccache and of the tree (10 to 11 s), apt (21 to
  24 s, once 591 s), the `setenv` of omnetpp (0 s), opp_repl (12 to 18 s), and the build of INET in 22 to 28 s
  with the ccache of master (1773 of 1773 hits): about 70 to 81 s, against about 147 to 173 s on the runner
  as now in the same run, and 56 to 94 s in the image.
- The measurement stopped after the build of INET. Before the tests, opp_repl runs `make MODE=<mode>` in
  omnetpp when `make -q` fails. In a tree without object files, that make compiled all objects of the mode
  again (from the ccache) and linked the libraries again; a local test job in the CI image showed it. The
  object files of the three modes add 38 MB with zstd: the tree has 1.2 GB, 148 MB with zstd, against
  402 MB, 110 MB with zstd.
- The modes share the tools in `bin`: in the tree of the measurement, the coverage mode was the last, and
  its `opp_nedtool` stayed, because the later make of `nedxml` in release mode found it newer than the
  release libraries.
- opp_repl reads the commit of omnetpp with `git rev-parse HEAD` in the folder `omnetpp`. The header of
  a test map records it, and the selection compares it with the map (rule H5). Each difference of the
  environment selects all tests. The first version of step 7 removed the `.git` of the tree. With that
  tree, each selection selected all tests, and each map of a group had no omnetpp commit, so the job
  `Environment and test map` of each pull request with that map failed. The local test of step 13
  found it on 2026-12-02, while #1564 was in the merge queue, and #1564 left the queue before its
  landing. The local tests of step 7 did not find it: they made the folder with `git archive`, and
  their test job had no map. The `.git` of a checkout with depth 1 has 61 MB, 62 MB with zstd.

Design:

- One tree holds omnetpp built in the coverage, debug and release modes, with the object files, so that
  each make of omnetpp in a job (`build-omnetpp.sh`, the make of `opp_nedtool`, opp_repl) finds it up to
  date. The release mode is the last, so that the tools in `bin` are the release tools: a debug or coverage
  test job with a map uses `opp_nedtool` in release mode for its selection, and each job `Environment and
  test map` needs the release tools. The tree keeps the `.git` of the checkout (depth 1), because opp_repl
  reads the omnetpp commit from it, and the checkout of the job that saves the tree keeps no token in it
  (`persist-credentials: false`).
- Each job that configures and builds omnetpp restores the tree instead, when the cache has it for its
  omnetpp commit and its runner image; else it configures and builds omnetpp as now. The ccache of master
  stays valid, because the jobs stay on the runner. A composite action in the INET checkout restores the
  tree or checks out omnetpp, and `configure-omnetpp.sh` only sources `setenv` for a tree (the marker file
  `.omnetpp-tree`).
- Two jobs keep the checkout of omnetpp. `check-baseline-attribution.yml` runs only for a pull request
  that moves a baseline pin, and it builds INET again for each of its commits, so the restore saves little.
  The job `main` of `Build: Linux` builds omnetpp from its source, so that the ccache of master keeps the
  objects of omnetpp for a job that does not find a tree.
- Only a run on `master` saves a cache (3.1). A new job of `Build: Linux` builds and saves the tree when the
  cache does not have it for the head of `omnetpp-6.x` and the current runner image; else it ends after a
  lookup. `Build: Linux` also runs each night, so that a new head of omnetpp or a new runner image gets its
  tree without a change of INET; the commits of the maps (D9) are earlier heads.
- The cache of the repository is full: the eviction of the entries that no job used for the longest time
  keeps the trees of the current commits (206 MB each with zstd, with the `.git`).
- Open: a cache of the downloads of pip for opp_repl (12 to 18 s on the runner, 3 to 4 s in the image), and
  apt, which stays (7A retries it). If apt still fails, the image of the second prototype stays an option.
  Step 14 (3.14) installs the packages from the cache, because the downloads of apt became slow.

### 3.6 The rest of the setup

The facts of 2026-12-01 come from 8 statistical and 10 chart jobs of pull requests, from the 4
protocol splits of run 46538698085, and from local runs in the CI image on 4 cores.

- The clone of the statistics baseline takes 52 to 64 s. A statistical job of a pull request
  clones in the step "Select the tests", and each split of a group clones in its test step. From
  this machine, a full clone gets 433 MiB in 42.5 s, and its checkout takes 2.4 s. A clone
  without blobs takes 2.4 s, but its checkout then gets the 951 files in 97.9 s. A fetch of only
  the baseline commit takes 55.7 s, because GitHub must make a new pack for it. The cache of the
  repository holds 10.58 GB in 17 entries, which is more than its limit of 10 GB. So an entry of
  434 MB for the clone pushes out ccache entries (3.1). The design: the clone stays a full
  clone, but it starts in the background after the installation of opp_repl, and the step waits
  for it before the first use. In the step "Select the tests", the clone runs during the
  configuration of omnetpp and the compilation of `opp_nedtool`. In the test step, it runs during
  the build of INET (38 to 54 s). The chart baseline takes 12 to 21 s, and the test step of the
  chart job frees disk space before it clones the media repository. So the chart job does not
  change.
- The time before the first test: the step "Select the tests" selects in 1 to 2 s, so the second
  selection in the run is not the cause. A statistical run starts its first test 82 to 117 s
  after the start of its log group, also for 2 tests. A protocol split starts its first test 55
  to 93 s after. In the CI image on 4 local cores, the same phases take 9 s for a protocol split
  (the load of the project, two builds that do nothing, the collection of the tests). For a
  statistical run, they take 22.5 s: two builds of 2.4 and 1.8 s, and 13.2 s for the collection
  of the configs. The log of a job does not show these phases: opp_repl logs only warnings, and
  Python buffers the output of the run, so the first line comes with the first result. The
  design: each run command of the 9 workflows of the required checks logs at the INFO level, with
  an output without a buffer (6 more lines in a protocol split). The next design follows from
  these logs, for example `--no-build`, which the feature tests already use.
- The use of the cores: with the order of the split ids of 4D, the protocol splits use 3.85 to 3.98
  of 4 cores, and each split has a tail of 3 to 6 s. The statistical jobs have a tail of 9 to 14 s,
  and they use 2.86 to 3.24 of 4 cores. Their loss is between the tests, not at the end. In the CI
  image on 4 local cores with 4 workers, all 945 statistical tests use 3.99 of 4 cores (549 s, the
  same results). For 119 tests, the thread and the process scheduler need the same time. So the loss
  occurs only on a runner, where each test is 1.6 to 2.3 times slower. Open: a run by hand with
  `--scheduler process` on a runner shows whether a worker waits for the Python lock outside its
  task. The packetdrill runner only links one executable, in 0.2 s. So the longest tests first and
  `-j $(nproc)` for the packetdrill runner save 14 s or less (3.9).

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

The facts of the test (step 5, 2026-11-30, the repository `inet-framework/merge-queue-test` with one
workflow on `pull_request` and `merge_group` and a ruleset with "Require merge queue"):

- The organization has the free plan, and GitHub accepted the rule and landed queued pull requests.
- The rebase method keeps each commit, its author and its trailers; the committer is the account
  that queued the pull request. The commit that the queue pushes is the commit that it tested.
- The queue runs the workflows of the group commit on `gh-readonly-queue/<branch>/pr-<n>-<sha>`,
  and the required check reports from it. Two groups ran at the same time (`max_entries_to_build`
  2). From the queue to the push took 1 to 4 min, most of it the wait for a runner.
- A textual conflict with an earlier queued pull request makes the pull request `UNMERGEABLE` at
  once. A failed group (two pull requests that pass alone and fail together) removes only its own
  pull request; the pull requests before it land, and it stays open.
- GitHub refuses to queue a pull request whose required check failed on the pull request ("Pull
  request has failing required statuses"), and a new push removes a pull request from the queue.

What changes in INET (step 6). The queue waits for the same required checks as a pull request, on
the group commit:

- `Fingerprint tests`, `Statistical tests` and `Chart tests`: their workflows also start on
  `merge_group`. The job `changes` reads the diff of the group (`merge_group.base_sha` to
  `head_sha`); a group that changes no relevant path passes at once. Else the jobs do the full run,
  in splits, with the heads of omnetpp and opp_repl, as the full run of master does now.
- The opp kinds (unit, module, queueing, protocol, packet, validation): each workflow gets an
  aggregate job with a fixed name, which becomes required. On a pull request it passes without a
  test until step 8 gives these kinds their selection; on `merge_group` the workflow does the full
  run in splits.
- `Enforcement checker tests`: also on `merge_group`, because two pull requests can each pass the
  checker tests and fail together.
- `Mechanical audit`, `Baseline merge`, `Source seal policy` and `Attribution runs` judge the pull
  request itself and come from trusted workflows that never run its content. A new workflow on
  `merge_group` reports them as passed, because GitHub queues only a pull request on whose head they
  passed; the trusted workflows do not change.
- `Master green` leaves the ruleset: `master` holds only trees that a full run passed. PR-LAND-WAIT
  and TR-CI-FULL-RUN get the new text: the full run of the group that lands decides, and the queue
  lands only a green group. The full runs on a push to `master` (the opp kinds, the statistical and
  chart runs after the landing job) stop; the update of the maps on a push and the nightly full
  maps stay.
- The ruleset of `master` gets "Require merge queue": the rebase method, `max_entries_to_build` 1,
  up to 4 pull requests in a group, a wait of a few minutes for a group, all groups green, and a
  timeout above the longest full run. An admin changes it at the landing of step 6 (W2).
- A trivial landing (TR-CI-FULL-RUN) stays a direct push of a maintainer with the bypass of the
  ruleset.

If GitHub had refused the queue, the fallback was a landing run that the maintainer starts on the
pull request; the test showed that it is not necessary.

### 3.9 Not chosen

- A selection on `master` instead of the full run, with the full run only at night: an
  accidental error would reach `master` and stay there until the night (the user, 2026-11-30).
- Self-hosted runners for the jobs of a pull request: a pull request from a fork runs code that
  nobody reviewed, so it must not run on our machines. They stay an option for the nightly and
  weekly runs, and the groups of the merge queue use them since step 19 (3.19).
- One build job for each mode and an artifact for the test jobs: with a warm ccache, the build
  takes 8 to 25 s, so an artifact of several hundred MB saves nothing.
- A clone of the statistics baseline without blobs, a fetch of only its commit, or a cache of the
  clone (3.6): the first two are slower than the full clone, and the cache is full.
- The longest tests first in each job, and `-j $(nproc)` for the packetdrill runner (3.6): with
  the split ids of 4D, the tail of a job is 3 to 14 s, and the runner links in 0.2 s.
- A container image for all jobs (3.5): it saves about the same time as the cache of a built omnetpp,
  and it removes apt, but each job pulls the image (23 to 38 s), each job that saves a ccache must run in
  the image (a cache of a runner job gives no hit there), and the change starts with caches that do not
  exist.
- Rule H6 only for the change of the pull request, not for the changes of `master` since the map
  (3.10): a change of a workflow can change what a test uses, so the map of an older commit does
  not show it. With the maps of the groups, these changes are few at the landing.

### 3.10 The maps at the landing, and no run for a push that cannot change a result (step 11)

Facts (2026-12-01, from the jobs of the 922 runs of INET from 00:00 to 14:30 UTC):

- From 09:00 to 14:00 UTC, the jobs waited 8 to 37 min for a runner (the median of each hour), and
  at most 133 min. For most of the day, 20 to 22 jobs ran at the same time: the limit of the
  organization. Pull requests used 60 % of the runner time, and their fingerprint jobs 53 % of
  that.
- A pull request selects with the changes from the map commit to its head, so the changes of
  `master` since the map also count (3.3). Only the push run after a landing writes the
  fingerprint map, and the statistical and chart maps come from their map workflows after the
  landing job. For the landing of bf32ef5f54 at 11:17, the fingerprint map was ready after 52 min,
  the statistical map after 72 min and the chart map after 160 min.
- In that time, the 8 pull requests `topic/gy/*` that selected from 11:53 to 12:09 got the
  fingerprint map of ee4b0f2b0a. Its range held the change of `fingerprint-tests.yml` by #1543
  (8D), so rule H6 selected all 4726 fingerprint tests in each of them: 805 runner minutes in
  about one hour. In their runs before, the same pull requests selected 170 to 276 tests (one of
  them 3880), and with the new map a similar pull request selected 164 tests. The statistical
  tests show the same: from 12:06 to 13:09, 10 pull requests selected all 944 tests because of
  the change of `statistical-test-map.yml`, and 21 to 105 tests before.
- A group of the merge queue already runs all fingerprint tests, in debug and release mode. The
  coverage splits of the full push run of bf32ef5f54 took 14.8 to 21.0 min, and the debug splits
  of the groups 16.3 min (median) and 26.0 min at most. A coverage job of a group restores the
  coverage ccache of `master` (2065 of 2071 hits in the module tests of a group of #1502).
- A run of a group continues after the queue deletes the branch of the group: the queue deleted
  the branch of the first group of #1543 at 10:02:09, and the jobs of that group still started up
  to 10:45:46 and passed, also its jobs `Test map`, which check out INET and download the
  artifacts of the run.
- The runs after a push (the question of the user on 2026-12-01: does a change that cannot break a
  test still start the whole test suite?). The 5 updates of `master` on 2026-12-01 took 168 to 446
  runner minutes after the push. Two of them changed only the workflows of Claude: 186f72e229
  (through the queue) and 6c640b178c (a merge of a pull request outside the queue). The
  fingerprint and opp workflows skipped them (8A), but the statistical and chart runs after the
  landing job and their two map workflows ran in full (168 and 179 runner minutes), because they
  skip only a trivial landing and do not read the files of the push. TR-CI-FULL-RUN already says
  that such a push passes each kind at once. The three landings with a relevant path took 285 to
  446 runner minutes after the push, the second full run after the run of their group, and
  `Check: master green` held a runner for 97 min while it waited (f8c809358f). The queue does not
  wait for these runs, but they use the same 20 runners: the first group of #1502, made at 12:01,
  still waited for runners at 14:00.
- The event `workflow_run` does not give the commit before the push. The activity of the branch
  (`GET /repos/{owner}/{repo}/activity?ref=refs/heads/master`) has an entry for each update of
  `master` (`push`, `pr_merge` or `merge_queue_merge`) with the commits before and after it.

Design:

- The statistical and chart runs after the landing job read the files and the commit messages of
  the push with the new script `_scripts/github/get-push-files.sh`, and they skip a push without a
  path that can change their result, as a group does. The two map workflows skip a push without
  such a path and without a file of rule H6 of their kind (their two workflows and
  `_scripts/github`): the map of the commit before stays valid for such a push, because a
  selection with it selects nothing for the push. When the files are not known, the jobs run as
  before.
- The full run of a group runs the fingerprint debug tests in coverage mode with records, and the
  job `Test map` writes the full map of the group commit after its tests passed, as 8B does for
  the opp kinds. The group also does check V4. The queue pushes the group commit, so each landing
  through the queue has its fingerprint map soon after the landing.
- The statistical and chart map workflows also start for each group and update the map of the
  group commit. After the landing job, they record nothing for a landing through the queue,
  because the run of its group writes the map; they still record for a landing outside the queue.
  The ref of a group names the pull request and the base commit, so a new group of a pull request
  that came back on the same base stops the map run of the old group, as 6C does for the
  fingerprint tests.
- Then 6B can also stop the fingerprint push run, because its last task, the map, moves into the
  group.

### 3.11 The end of the runs after a push (step 6B)

Facts (2026-12-01):

- After a push to `master`, nine test workflows run: the six opp kinds and the fingerprint tests on
  `push`, and the statistical and chart tests after the landing job (`workflow_run`). `Check:
  master green` follows them, and it holds a runner while it waits (97 min for f8c809358f). For
  the three landings with a relevant path on 2026-12-01, these runs took 285 to 446 runner minutes
  each: a second full run of a tree that its group had passed. The queue does not wait for them,
  but they use the same 20 runners (3.10).
- From the start of the queue (2026-11-30 16:58) to 2026-12-01 16:00, `master` got 9 landings
  through the queue, 1 merge of a pull request outside the queue (6c640b178c) and no direct push.
- The queue pushes the commit that its group tested, so the head of `master` carries the check
  runs of its group: the 11 workflows of the group of #1502 are on 48c7d465d9, next to its push
  runs.
- The 9 test badges of the README are badges of GitHub workflows, which show the last completed
  run of the workflow on `master`. Without the push runs, they would stay at the last push run.
  With `?event=merge_group`, a badge shows the last run of any group, also of a group that failed
  or that 6C cancelled, so it can be red while `master` has no defect. The collapsed table of the
  README has shields.io `github/check-runs` badges of the head of `master`, filtered by the name of
  a job: they show the runs of the group of the head ("checks passing" for `Module tests` on
  48c7d465d9), and "no check runs" on a commit without a run of that name.
- The ccache: only `Build: Linux` saves the debug and release ccache, on a push to `master` that
  changes `src` (#1518). The weekly coverage run and split 0 of the fingerprint coverage run on
  `master` (a push or the nightly run) save the coverage ccache. The coverage jobs of a group
  restore it (2065 of 2071 hits in a module job of a group of #1502).
- The statistical and chart runs after the landing job tested `master` against the baselines that
  `Check: baseline masters` had put on `master` of the baseline repositories. A group tests against
  the baseline that its landing will make, because opp_repl rebases the pins of the group locally
  onto the baseline of the newest mark, and `Baseline merge` blocks an overlap, so the landing job
  makes the same result files (TR-BASELINE-PIN). A failed landing job is red on its own, and INET
  `master` then has no baseline for that commit until a maintainer repairs it, also before 6B.
- `master_green.py is-trivial` waits for the job `Landing` of `check-master-green.yml`. After step
  11, the opp and fingerprint workflows call it on a push, and the two map workflows after the
  landing job.
- `Master green` and `master_green.py` appear in 111 places in 20 files outside `plan/`: 13
  workflows, `check-push.yml` among them, the enforcement README, `master_green.py`, its test,
  `test_required_contexts.py`, `run-the-gates.md`, `pull-request.md` and `testing.md`.

Design:

- The test workflows stop after a push: the six opp kinds and the fingerprint tests lose `push`,
  and the statistical and chart tests lose `workflow_run`. Their code for a push goes away: the
  files of a push, `is-trivial`, and the update of the fingerprint map with check V5. The groups
  of the merge queue are the full runs, and the nightly and weekly runs stay.
- `Build: Linux` also builds in coverage mode on a push to `master` that changes `src`, and it
  saves the coverage ccache, so the coverage jobs of the groups keep their hits. The save of split
  0 of the fingerprint push run goes away with that run.
- `Check: master green`, `master_green.py` and its test retire, and `check-push.yml` posts no
  `Master green`. PR-LAND-WAIT and TR-CI-FULL-RUN get the new text: the queue lands only a group
  that passed, so `master` is green at each landing, and a trivial landing does not wait.
- The two map workflows keep their run after the landing job only for a landing outside the
  queue, and they decide only by the paths of the push, without `is-trivial`.
- `Check: baseline masters` stays on each push. Without the runs after it, a difference between
  the baseline that a group tested and the baseline that the landing job made shows in the next
  group that runs the statistical or chart tests.
- The 9 test badges become shields.io `github/check-runs` badges of the aggregate check of each
  kind on `master`: they show the runs of the group that landed the head. After a merge outside
  the queue, they show "no check runs" until the next landing (1 of 10 updates since the start of
  the queue).
- Not chosen: the badge of a workflow with `?event=merge_group` (a failed or cancelled group of a
  pull request makes it red), and push runs that only copy the result of the group (they keep a
  runner and the logic of `Master green`).

### 3.12 Fewer jobs for each update of a pull request (step 12)

Facts (2026-12-02, the head commits of #1546 to #1551):

- One update of a pull request starts 16 to 18 workflow runs with 48 to 55 jobs on a runner, and
  at most 3 to 10 of them run at the same time (46 to 200 runner minutes). 38 to 40 of these jobs
  take less than 1 min, but each of them waits for a runner in the same line as the long jobs,
  and each has the setup of a runner.
- Each of the 9 test kinds (the six opp kinds, and the fingerprint, statistical and chart tests)
  starts at least 4 jobs, also when no test runs: `Paths that can change a result`, `Environment
  and test map` (the validation tests have none), at least one test split, and the aggregate
  check. In #1546, the 9 path jobs took a median of 4 s, the 8 environment jobs 3 s, the 9
  aggregate jobs 3 s, and the 10 test splits 5 s; the other 12 jobs (the checks of the pull
  request, the Linux build and the review) took a median of 27 s.
- Since 4A, only the aggregate checks are required, so the names of the test splits do not matter
  (TR-REQ-REPORTS). A job that a job-level `if:` skips loses its matrix name (F4 of
  `plan/done/required-checks.md`), which matters only for a required name. Each aggregate job
  fails when a job that it needs has a result other than `success`, and a skipped job has the
  result `skipped`; that is why the test jobs have no job-level `if:` now.

Design:

- The test job of each kind gets a job-level `if:`: it runs only when the job `Environment and
  test map` (for the validation tests, the path job) says that the job builds and tests. The
  aggregate job passes when the test job passed, or when it was skipped and that output says that
  no test runs; each other result of each job still fails it.
- The job `Paths that can change a result` of each kind with an environment job becomes the first
  step of that environment job: the job reads the files of the change, and its other steps run only
  for a relevant change. The validation workflow keeps its path job, because it has no environment
  job.
- Expected: up to 17 jobs less for each update of a pull request (8 path jobs, and up to 9 test
  splits without a test), and as many for each group that does not change a kind.

### 3.13 The splits of the statistical and chart tests of a pull request (step 13)

Facts (2026-12-02, the pull request checks of #1564, step 7):

- The checks took 47 min, and each job waited 1.2 min or less for a runner. The longest jobs were
  the statistical job (45.9 min) and the chart job (35.2 min), which are single jobs in a pull
  request, and the slowest fingerprint split (42.5 min).
- #1564 changes files that the CI jobs run, so the selection selects all tests (H6): 236 of 236
  chart tests. In the chart job, the step "Select the tests" took 2.6 min (apt 31 s, the
  configuration of omnetpp 20 s, opp_nedtool 54 s, opp_repl and the packages of the charts 26 s,
  the clone of the media repository 20 s, the selection 5 s), the build of INET 12 s with ccache,
  and the tests 31.5 min.
- A group runs these two kinds in 3 splits by time (4C). The fingerprint, module and protocol
  workflows select once in the job `Environment and test map` and start only the used splits (4B,
  8C). `opp_select_tests --split-count N` gives `splits.used` for each kind with run times in its
  map, also for the statistical and chart kinds, and the run commands take `--split-used` (step 3).
- The statistical and chart workflows kept the selection in the test job (4C), because it needs
  the checkout of their baseline.

Design:

- The job `Environment and test map` of the statistical and chart workflows selects once, as the
  module workflow does: the omnetpp action, the configuration, opp_repl (for the chart tests also
  the packages that draw the charts), the checkout of the baseline, and `opp_select_tests
  --split-count 3`. It gives the matrix of the used splits, `build`, and `split_used`.
- The test job runs only the used splits, each with `--split-count 3 --split-index i`, and with
  `--split-used U` of the selection. Without a selected test, no test job runs. When the selection
  does not know the tests at the merge commit (an `.ini`, `.anf` or `.opp` file changed after the
  map), all 3 splits build and each run selects; a split from the used number on runs no test. A
  group, a run by hand, the label `full-tests` and a missing map run all 3 splits, as now.
- The aggregate job and the job of the commit status read `build` instead of `relevant`.
- Expected: a pull request that selects all tests ends its statistical and chart jobs in about 15
  to 20 min instead of 35 to 46 min. A pull request without a selected test of the kind starts no
  test job of the kind (now one job of about 3 min). A small selection gets about 1 to 1.5 min
  longer: the test job runs apt, opp_repl and the clone of the baseline again on a new runner.

### 3.14 The packages from the cache (step 14)

Facts (2026-12-02 and 2026-12-03, from the logs of the jobs and a local test):

- Each job that builds INET or selects tests installs one list of 25 packages with apt (33 calls in 15
  workflows), and each coverage job installs 2 more (the profile runtime and the LLVM tools). On the
  runner, apt downloads 122 MB for the list. `apt update` downloads 4 to 5 MB in 0 to 1 s.
- The mirror `azure.archive.ubuntu.com` decides the time of the download: 4 s (27.7 MB/s) in a normal
  job, but 14.0 min (145 kB/s), 20.6 min (98.5 kB/s) and 34.3 min (59.3 kB/s) in three jobs of
  2026-12-02. apt did not try again in these jobs: the mirror sent the files slowly, so the retries of
  7A do not help.
- The share of apt in the time of the test jobs grew each day: 4 % on 2026-11-30 (47 jobs, at most
  5.2 min), 8 % on 2026-12-01 (50 jobs, at most 8.6 min), 19 % on the morning of 2026-12-02 (50 jobs, at
  most 21.5 min) and 23 % on its evening (70 jobs, at most 34.7 min). That evening, 12 of the 70 jobs
  needed more than 3 min for apt.
- A group has about 30 jobs, so one slow download often decides the time of the group, and also of the
  checks of a pull request. The group of #1563 needed 37 min: its slowest job, `protocol-tests
  (coverage, 0)`, needed 36.2 min, and 20.6 min of it was the download. #1563 changed only plans and
  the descriptions of protocol tests, and its checks needed 22 min: 14.0 min of it was the download in
  the job `Environment and test map` of the protocol tests. The chart job of #1564 needed 66.6 min, and
  34.3 min of it was the download.
- After the download, the installation takes 17 s (the job of #1563).
- apt installs from a saved snapshot without the network. A local test in `ubuntu:26.04` saved the lists
  and the downloaded files (`-o Dir::State::Lists=… -o Dir::Cache::Archives=…`, `apt-get update`,
  `apt-get install --download-only`). A second container without a network installed the 25 packages
  from the snapshot: 377 files, exit 0, 11 s. The snapshot of the plain image has 358 MB, and its lists
  have 29.6 MB with zstd. The runner already has many of the packages, so its snapshot holds about 122
  MB of files and the lists. The script of the design passed the same test in fresh containers: its
  snapshot with the coverage packages (384 files, 385 MB, 30 s), the installation from it without a
  network (13 s, no download), and the fallback to the mirror after a failed installation from a
  broken snapshot.
- The cache of the repository holds 12.4 GB in 19 entries (2026-12-03), above the limit of 10 GB.
  GitHub removes the entries that no job used for the longest time. The largest entries are the
  ccaches of `master` (782 to 965 MB each, one key for each run).

Design:

- The new composite action `.github/actions/packages` installs the packages of a job with the new
  script `_scripts/github/install-packages.sh`, which holds the package list. The input `coverage` of
  the action adds the 2 packages of the coverage jobs. All jobs install the same list: the job `main`
  of `Build: Linux` and 11 other jobs did not install `jq` or `python3-venv`, which are small.
- The key of the snapshot names the runner image (`ImageOS`, `ImageVersion`) and the hash of the
  package list. When the cache has the snapshot, the action restores it and installs with the lists
  and the files of the snapshot, without `apt-get update` and without a download. When the cache does
  not have it, or the installation from the snapshot fails, the action installs from the mirror as now
  (`apt-get update`, `apt-get install`, the retries of 7A).
- Only `master` saves (3.1). The new job `packages` of `Build: Linux` runs the action with `save:
  true`: it only looks for the snapshot, and when the cache does not have it, it installs the packages
  and the coverage packages with the folder of the snapshot, and saves the folder. The job `omnetpp`
  (step 7) waits for it, and it also runs when the job `packages` fails. The run each night gives a
  new runner image its snapshot.
- The steps of the jobs lose their apt lines, and the action runs as a step before them, with the
  condition of the step. In the environment jobs, the step has the condition of the omnetpp action.
  The installation of `lcov` in `coverage-tests.yml` (one job each week) stays.
- Expected: apt needs about 0.5 min in each job (the restore of about 150 MB and the installation of 17
  s), also when the mirror is slow. The slowest job of the group of #1563 then needs about 16 min
  instead of 36 min, and the checks of #1563 about 9 min instead of 22 min.
- A shorter list for the environment jobs can save only a part of the 17 s, so it is not in this step.
  If the restore from the cache becomes slow, the container image of 3.5 stays an option.

Facts after the landing (2026-12-03, step 14A):

- GitHub ran the jobs on two runner images during a rollout. The run of `Build: Linux` by hand after
  the landing of step 14 ran on 20261129.15.1 and saved only its snapshot. In the group of #1572, 14 of
  33 jobs ran on 20261122.9.1, which had no snapshot, and installed from the mirror; two of them needed
  40.0 and 29.4 min, and the job of 40.0 min was the last job of the group (58.4 min). The 19 jobs on
  20261129.15.1 installed from the snapshot in at most 1.0 min.
- The run of `Build: Linux` by hand after the landing of #1572 ran on 20261122.9.1 and saved its
  snapshot. Only a run on `master` that gets an image saves its snapshot, and a run cannot choose its
  image, so after the next rollout the jobs on the new image again install from the mirror.
- `actions/cache/restore@v5` takes `restore-keys` and restores the newest cache whose key starts with
  such a prefix. Its output `cache-hit` is true only for the exact key, and `cache-matched-key` names
  the restored key, also for a prefix.
- A local test with the script and `HIT=true`: the snapshot of the CI image (5 files) installed in a
  plain `ubuntu:26.04` with the lists of the snapshot, and apt downloaded the 379 files that the
  snapshot did not have (263 s); the snapshot of the plain image installed in the CI image without a
  download (4 s). Two versions of a runner image differ in far fewer packages.
- The key of the omnetpp tree (step 16) holds the hash of the whole `install-packages.sh`, so a change
  of the way of the installation gives a new tree, though the packages stay the same.

Design (step 14A):

- The key of the snapshot becomes `apt-<ImageOS>-<hash of the list>-<ImageVersion>`, and the restore
  takes the prefix `apt-<ImageOS>-<hash of the list>-` as `restore-keys`. A job on an image without
  its own snapshot restores the newest snapshot of another image of the same release and package list,
  and apt downloads only the files that the snapshot does not have; when that fails, the job installs
  from the mirror as before. The installation takes a snapshot when `cache-matched-key` is not empty.
  The job `packages` of `Build: Linux` still saves a snapshot for each image whose exact key is
  missing.
- The key of the omnetpp tree holds the hash of the package list (`install-packages.sh list`), not of
  the whole script.
- After the landing, the old snapshots do not match the new key, and the tree has a new key. One run of
  `Build: Linux` by hand saves a snapshot, which the jobs on all images of the release take, and the
  tree of its image.

Facts (2026-12-04, step 14B):

- The job `Attribution runs` of `check-baseline-attribution.yml` checks out the head of the pull
  request, because it runs the commits of the pull request. GitHub takes the workflow file of a
  `pull_request` run from the merge of the pull request into `master`. Since step 14, the job uses
  `./inet/.github/actions/packages`, that is the action of the head.
- The base of #1401 was b610f9f94d (2026-11-30), and the action came to `master` on 2026-12-03. After a
  reopen on 2026-12-04, the job failed with "Can't find 'action.yml'" (run 47377984084). Only a pull
  request with a commit that changes a baseline gets to the action; the other ones need no run.
- The other test workflows check out the merge ref, so their action and their tree are of one commit.
- The action ran `$GITHUB_WORKSPACE/inet/_scripts/github/install-packages.sh`, so a second checkout of
  only the action is not enough. The build scripts of the head (`build-omnetpp.sh`, `build-inet.sh`)
  have no apt lines.
- On 2026-12-04, 67 of the 100 open pull requests into `master` had no check for at least one required
  context. Their last event came before the 6 opp kinds became required on 2026-12-02, and GitHub
  starts the workflows of a pull request only for an event. This step does not change that: a rebase
  of such a pull request when it is ready to land gives the event and the current actions.

Design (step 14B):

- The job checks out `.github/actions` and `_scripts/github` of the merge, the default ref of the
  event, into the folder `ci` with `sparse-checkout`, only when it runs. It takes the action from
  `./ci/.github/actions/packages`.
- The action runs the script of its own tree through `$GITHUB_ACTION_PATH`. For the other jobs, the
  action and the script are both in `inet`, so nothing changes for them.
- The build scripts stay those of the head, because they build the tree of the head.

### 3.15 No second run of the same tree in the group (step 15)

The user dropped this step on 2026-12-07. The reason is in the entry of step 15 in section 4.

Facts (2026-12-03, from the jobs of #1569 and the ruleset of `master`):

- The ruleset of `master` requires the same 9 aggregate test checks on a pull request and on a group
  (TR-CI-FULL-RUN). The queue rebases the pull request onto `master` (`merge_method` REBASE). When the
  base of the pull request is the head of `master` and the group holds only this pull request, the
  group commit has the same tree as the head of the pull request.
- #1569 changed `_scripts/github/install-packages.sh`, so rule H6 selected all tests of each kind
  (`Selected 4726 of 4726 fingerprint tests`). Its checks ran from 12:31 to 13:07 (36 min, 284 runner
  minutes; the longest job, `chart-tests (release, 1)`, needed 32.8 min). Its group, on the same base
  98e4aba6a6, ran all tests again from 13:09 to the landing at 14:02 (53 min, more than 320 runner
  minutes). The second run of the same tree took 53 of the 91 min from the push to the landing.
- A pull request with a map tests with the omnetpp and opp_repl commits of its map (D9), and a group
  with the heads of the branches. The checks of #1569 used opp_repl 642ede321, and its group 1add703.
  Then the two runs do not test the same environment.
- The full run of a group also writes the map of the group commit from the records of its coverage
  jobs (8B, 3.10). The debug jobs of a pull request run in debug mode, without records. The content of
  a map depends on the tree and the environment of the run, not on the id of the commit.

Design:

- When the checks of a pull request select all tests of a kind, its debug jobs run in coverage mode
  with records, as the jobs of a group do. Coverage mode has all flags of debug mode.
- The environment job of a group compares the tree of the group commit with the tree of the head of
  the pull request (the ref of the group names the pull request), the omnetpp and opp_repl commits of
  the group with those of the last run of the kind on that head, and the selection of that run. When
  the trees and the commits are the same, that run selected all tests and it passed, the group does
  not test the kind: its aggregate check passes at once, and its job `Test map` writes the map of the
  group commit from the records of the run of the pull request.
- Else the group runs the kind in full, as now. A group with more than one pull request, or a pull
  request on an older base, has a different tree.
- The statistical and chart map workflows stay as they are: the queue does not wait for them.
- TR-CI-FULL-RUN gets the text: a passed run of all tests of a kind on the same tree and with the same
  environment in the checks of the pull request counts as the full run of the group.
- Expected: the kinds whose checks ran all tests pass in the group at once, so such a pull request
  lands a few minutes after it enters the queue instead of 35 to 53 min.
- With step 16, a pull request that changes only CI files runs a probe, so step 15 does not apply to
  it without the label `full-tests`. The author then chooses: the probe (about 7 min) and the full run
  in the group, or with the label all tests in the checks (about 36 min) and no second run. Step 15
  then helps mainly the pull requests whose own changes select all tests of a kind. Before the work,
  count them in the checks of the last two weeks.

### 3.16 A probe for a change of the CI files (step 16)

Facts (2026-12-03):

- Rule H6 of opp_repl (`opp_repl/test/test_map/select.py`): a change of a file that matches the
  project field `ci_files` of `inet.opp` (`^_scripts/github/`) selects all tests of each kind. A change
  of a workflow that a kind names in `test_parameters[kind]["test_selection"]["ci_files"]` selects all
  tests of that kind. The other files in `.github/` have the input class `data`, and no run reads them,
  so a change of `.github/actions/omnetpp` or `.github/actions/packages`, which all test jobs run,
  selects no test.
- 26 of the 48 pull requests that landed from 2026-11-26 to 2026-12-03 changed only CI, plan and
  documentation files. 8 of them changed a script in `_scripts/github/` or an action.
- Not each script runs in a test job: `cancel-old-group-runs.py` runs only in
  `check-merge-queue-runs.yml`, `cross-build.sh` only in the macOS and Windows builds,
  `build-omnetpp-tree.sh` only in `Build: Linux`, and `get-push-files.sh` only in the two map
  workflows. #1549 changed `cancel-old-group-runs.py`, `check-merge-queue-runs.yml` and
  `fingerprint-tests.yml`: rule H6 selected all tests of each kind for the script, but only the
  fingerprint workflow runs tests.
- A test job needs about 3 min before its first test: the setup, the packages, the omnetpp tree,
  opp_repl, the build of INET with the ccache, and the selection (the jobs of #1569). The rest of the
  job is the tests: up to 30 min in a chart split and 14 min in a debug fingerprint split.
- A change of a CI file can change what a job does, so the checks of the pull request must run each
  job that uses the file. Few CI changes change a result, and the full run of the group decides the
  results in all cases (TR-CI-FULL-RUN).
- Rule H6 also selects all tests for a pull request whose map is older than a CI change on `master`
  (3.10): on 2026-12-01, 8 pull requests selected all 4726 fingerprint tests in this way (805 runner
  minutes in one hour). During a run of a group, #1570 and #1571 held 17 to 18 of the 20 runners
  (3.15).
- The key of the omnetpp tree of step 7 has only the commit of omnetpp and the runner image
  (`omnetpp-tree-key.sh`). A change of `build-omnetpp-tree.sh`, `configure-omnetpp.sh` or the package
  list does not give a new tree: the jobs of the pull request and of the group restore the tree of
  `master`, so they do not test the change, and the old tree stays until a new head of omnetpp or a new
  runner image.
- Found during the work: none of the 11 path lists (the 8 test workflows, the 2 map workflows and the
  validation workflow) holds `.github/actions/`. So a pull request or a group that changes only an
  action starts no test and no map: the checks skip each kind, and the group passes each kind at once.
- Found during the work: a change of the field `ci_files` of `inet.opp` selects all tests (rule R11),
  and a change of `test_selection` of a kind all tests of that kind (rule E5), but these fields change
  no result.
- The comments of the two map workflows name `fingerprint-tests.yml`, and opp_repl already has a
  `--sample` (the random sample of check V5). So the design calls its selection the probe, and a
  comment line names no file.

Design:

- Rule H6 by use (opp_repl): the CI files of a kind are its workflow files and the files that their
  text names, and again the files that the text of each named file names: the actions
  (`.github/actions/<name>`) and the scripts. A changed CI file selects the kinds that use it. A CI
  file that no workflow of a test kind uses selects no test. A line that starts with `#` names no file.
  The project field `ci_files` of `inet.opp` names the folders of the CI files: `_scripts/github/` and
  `.github/actions/`.
- The probe (opp_repl, `ci_probe` of each kind in `inet.opp`): a changed CI file that the jobs of a
  kind use selects a probe of the kind instead of all its tests. If the change selects no test of the
  kind at C, and C has no test that the map does not know, the probe is the test with the shortest
  time in the map, first among the tests whose runs ended with the exit code 0 (opp_repl 4e56cb9); else the selected tests already run the jobs. One test is enough: each test job of
  a kind runs the same steps (the setup, the build, the run, the comparison and the report), and a job
  with one test uses one split. A kind of all or nothing gets all its tests. The summary of each
  environment job prints the reason of the probe. The label `full-tests` still runs all tests, and a
  group runs all tests, as now.
- The fields that only the selection reads select no test (opp_repl): `ci_files`,
  `test_map_repository`, and `test_selection` of a kind.
- The 11 path lists get `.github/actions/`.
- The key of the omnetpp tree also gets the hash of the files that build the tree:
  `build-omnetpp-tree.sh`, `configure-omnetpp.sh` and `install-packages.sh` (with the package list). A
  pull request that changes one of them misses the tree, and the omnetpp action builds omnetpp with the
  scripts of the pull request. This repairs step 7. After the landing, each job builds omnetpp (about
  1.5 min more) until a run of `Build: Linux` on `master` saves the tree of the new key.
- TR-CI-SELECTION and `doc/test_map.md` of opp_repl get the text of the probe.
- A pull request uses the opp_repl of its map (D9), so the probe applies to a pull request after the
  first group with the new opp_repl. Before the landing of the INET part, `.github/actions/` is not a
  CI file of `inet.opp`, so a change of `omnetpp-tree-key.sh` or `install-packages.sh`, which only the
  actions name, selects no test in a pull request with such a map; its group still runs all tests.
- Expected: the checks of a pull request that changes only CI files need about 7 min instead of 36 min,
  and about 100 runner minutes instead of 284 (#1569). A change of a script that no test job runs
  starts no test job. A pull request with a map that is older than a CI change on `master` runs the
  probe for that change, not all tests.
- Risk: a CI change that changes a result passes the checks of the pull request and fails in the
  group. The queue then removes the pull request, as for a wrong selection. The author of such a change
  (for example of the compiler flags or of the packages) adds the label `full-tests`.

### 3.17 Shorter jobs in the full run of a group (step 17)

Facts (2026-12-03, from the jobs of the 22 groups that landed from 2026-12-01 to 2026-12-03, in
`/var/tmp/claude-coverage-build/p5/anatomy/`):

- From its first job to its last required check, a group took 33 to 84 min, mostly 35 to 55 min, and
  the landing came 0.4 min after that check. The last check was `Fingerprint tests` in 15 groups,
  `Chart tests` in 5, `Protocol tests` in 1 (the slow apt of #1563), and the enforcement tests in the
  group of #1544, which changed no path of a test.
- The job that ended last ran 22 to 40 min: a split of the fingerprint tests in debug or coverage
  mode, or a split of the chart tests. In 8 of the 22 groups, that job or the environment job before it
  first waited 18 to 43 min for a runner, because the checks of other pull requests held the runners (in the group of #1569, the checks of
  #1570 and #1571 held 17 to 18 of the 20 runners). Waiting jobs get a runner only in part in the order
  of their creation (70 % of 2398 pairs of waiting jobs from 13:00 to 14:05 UTC), so a workflow cannot
  give the jobs of a group a priority.
- In the five full groups of #1559, #1561, #1562, #1564 and #1569: the 4 coverage splits of the
  fingerprint tests took 95 to 109 runner minutes (the longest 29 to 40 min), the 3 chart splits 63 to
  97 (24 to 39 min), the 4 coverage splits of the protocol tests 41 to 74 (14 to 30 min; the high
  values with the slow apt of 2026-12-02), the 3 statistical splits 25 to 51, and the 4 release splits
  of the fingerprint tests only 19 to 32 (6 to 10 min). The test jobs of a group used 300 to 400 runner
  minutes, so 20 runners need at least 15 to 20 min for them.
- In a coverage split of the fingerprint tests, the tests take the time: in the group of #1569, 14.5
  to 26.3 min of 464 tests each; the build of INET took 30 s with the ccache, and the upload of the
  records some seconds. The map gives the 4 splits the same weight, but their tests took 2529 to 3546 s
  in total, with 2.2 to 2.9 tests at a time on the 4 vCPUs.
- The split plan of opp_repl with the maps of a296804807: 8 fingerprint splits of 41 min of run time
  each (4 of 82); 6 chart splits of 273 min each (3 of 547); the longest chart test has 110 min, so it
  fits in a split of 6.
- The queue builds one group at a time (`max_entries_to_build` 1): half of the pull requests waited 12
  to 81 min for the group before them (#1561 52 min, #1549 81 min). Two groups at a time would share
  the 20 runners.
- GitHub allows 20 concurrent jobs on the free plan, 40 on Pro, 60 on Team and 500 on Enterprise
  (docs.github.com, Actions limits). On 2026-12-03 the user said that a dedicated server for GitHub
  runners is in progress.

Design:

- The full run of a group and of a scheduled run gives the fingerprint tests in coverage mode 8 splits
  and in release mode 2, and the full run of a group gives the chart tests 6 splits. The environment
  job of the fingerprint tests writes the matrix of the test jobs (the mode, the split and the number
  of splits of each job), the test job has the name `fingerprint-tests (mode, split)` as before, and
  the map job takes the records of the coverage splits of the matrix. The environment job of the chart
  tests writes the number of splits. A pull request and a run by hand keep their splits (4 and 3).
- Expected: the longest coverage split of the fingerprint tests needs about 10 to 16 min instead of
  15 to 30 min (7 to 13 min of tests and about 3 min of setup), and the longest chart split about 12 to
  20 min instead of 20 to 38 min. A group has 5 more test jobs and about 15 more runner minutes. With
  free runners, a group needs about 20 to 30 min instead of 35 to 55 min; while the checks of other
  pull requests hold the runners, a part of the gain becomes wait, until the server for the runners.
- Not in this step: the protocol, statistical and module tests keep their splits (their longest jobs
  took 8 to 14 min with a normal apt). Two groups at a time (`max_entries_to_build` 2) waits for the
  server for the runners.

### 3.18 The chart map in 3 splits (step 18)

Facts (2026-12-03, from the last 40 runs of `chart-test-map.yml` and the map of 98e4aba6a6, in
`/var/tmp/claude-coverage-build/p5/step18/`):

- The `Records` job of the chart map is one job. It took 93 to 173 min in the updates of the groups,
  and 95 and 168 min in the last two scheduled full runs. A pull request selects with the newest map
  that exists, so its chart selection often also covers the changes of some commits before its base.
- In the run of the group of 15:33 UTC (all 4752 simulations), the setup took 2.5 min, the tests 2 h
  38 min and the build tables 1.7 min. The tests need about 0.55 min of wall time for each minute of
  run time in the map.
- opp_repl 9cd0918 and c1a3eac split the chart tests by folder, and a split runs only the simulations
  that its chart tests read, also the simulations of the folders of the inputs of their `.anf` files.
  The map has 236 chart tests in 45 folders and 286 min of run time. The largest folder
  (`fragmentation`, 210 runs of at most 1.5 min) has 110 min.
- By time, 3 splits get 110, 88 and 88 min, 2 splits 143 and 143 min, and 4 splits 110 and 3 × 59
  min. Round-robin by the names of the folders (a split without the run times of a map) gives 3
  splits of 123, 154 and 8 min.
- The writer of the map merges the records of more than one folder, and the id of a run is the SHA-1
  of its key. So a run in two splits (the eager run of the SAT showcase) gives one record.
- An update uses the opp_repl of its map (D9). The maps of 2026-12-03 have opp_repl 642ede321 or
  older, which runs all simulations in each split.

Design:

- The `Records` job of the chart map runs in 3 splits, as the statistical map runs in 2. The
  environment job compares the opp_repl commit of the run with c1a3eac through the compare API of
  GitHub: c1a3eac or a newer commit gets 3 splits. An older commit gets one job, and so does a failure
  of the API.
- A full run takes the run times of a map for its split (`--test-map` without `--changes`): the newest
  map in a run by hand, or the last full map in a scheduled run. Without a map, the split is
  round-robin.
- Split 0 makes the build tables. The heaviest folder goes into split 0, so split 0 has a test
  whenever the selection has one. The job `Test map` takes the records of all splits, and a full run
  needs all of them.
- Expected: the longest split needs about 60 min of tests and 4 min of setup and build tables. So the
  map of a group is ready about 65 min after its start, and not 95 to 175 min after it. A full run
  needs about 8 more runner minutes, and in a small update, splits 1 and 2 do only their setup.
- The first update in 3 splits comes after the first full map with opp_repl c1a3eac or newer. The
  scheduled run at 03:07 UTC writes that map, because opp_repl changed.
- Not in this step: more splits, because the 110 min of `fragmentation` set the limit. A split of the
  `fragmentation` charts needs their runs in more than one split.

### 3.19 The groups on the self-hosted runners of fw (step 19)

Facts (2026-12-03):

- The jobs of the pull requests and of the groups wait for the same 20 runners of the
  organization (section 2). On 2026-12-01, from 12:00 to 15:30 UTC, 8 pull requests that selected
  all fingerprint and statistical tests kept the required checks of a pull request at 114 to 149
  min. On the same day, 9 pull requests landed 5 to 111 min after they entered the queue (median
  44 min, section 4). These numbers do not separate the wait of a group for a runner from its run.
- fw has self-hosted Linux runners for the project, given by the user: the label `fw` for each of
  them, and `fw-large` for the runners that build INET and run tests. Its runners share one ccache,
  mounted at `/home/runner/work/ccache`, the path that the jobs use for their ccache.
- The repository variable `MERGE_QUEUE_RUNNER` is `github` since 2026-12-03.

Design:

- In a run for `merge_group`, each job of the 14 workflows that a group starts takes
  `[self-hosted, linux, fw-large]` when it builds INET or runs tests, and `[self-hosted, linux,
  fw]` otherwise. Each other event keeps `ubuntu-latest`: a pull request, a push, a schedule, a
  run by hand and `pull_request_target`. So no job of a pull request runs on fw (3.9). A group
  holds only pull requests that a person with the role write or more put into the queue after
  their required checks passed on GitHub runners (PR-LAND-WAYS), and the workflows of a pull
  request of a first-time contributor start only after a collaborator approves them.
- `MERGE_QUEUE_RUNNER=github` sends the groups back to `ubuntu-latest`, for example while fw is
  down. Without a runner with the labels, a job of a group waits for one until the timeout of the
  checks of the queue (3.8), and then the group fails and its pull request leaves the queue.
- On fw, the jobs neither restore the ccache from the cache of GitHub nor clear it, because the
  runners of fw share it. No group saves a ccache: only a run on `master` saves one.
- Not verified before the landing: a group on fw, also the package snapshots of 3.14 on the runner
  image of fw. The variable stays `github` at the landing; an admin removes it when the runners of
  fw with these labels are ready, and the first group on fw is the check.

### 3.20 The map runs of a group after its required checks (step 20)

Facts (2026-12-04, from the groups of #1577 and #1579, both on the runners of GitHub, in
`/var/tmp/claude-mq-test/`):

- A group starts about 40 jobs at the same time on the 20 runners of the organization. The statistical
  and chart map workflows (3.10) start with the group: an environment job, then 3 `Records` jobs each.
  These jobs are not required checks, so the queue does not wait for them, but they hold runners that
  the required jobs need.
- In the group of #1579 (all kinds in full), the 6 `Records` jobs, made at 13:46:48, got runners
  before 4 fingerprint splits that were made at 13:46:43. The fingerprint jobs waited 63 min in total
  for a runner. The last required job, the coverage split 5 of the fingerprint tests, waited 9.1 min
  and ran 11.5 min. The longest job of each other kind took 12.7 to 13.3 min. So without the waits,
  the group needs about 14 min, and not 21.5 min.
- In the group of #1577 (a change of TCP), the fingerprint jobs waited 52 min in total, and 8.3 min
  at most. The chart map held 3 runners for 35 to 39 min.
- The map of a group that failed has no use: `get-test-map.sh` takes the map of a group only when its
  commit is an ancestor of the base.
- On fw (step 19), the map jobs take the label `fw-large`, as the required jobs do. The number of
  these runners is not known here, because the API of the runners needs an admin of the organization.

Design:

- In a run for `merge_group`, the environment job of `statistical-test-map.yml` and of
  `chart-test-map.yml` waits in a last step until each required check of the group commit has
  completed. The step reads the required contexts of `master` and the check runs of the commit once a
  minute. When each required check passed, the `Records` jobs start. When one failed, the run records
  nothing, because the group does not land.
- The wait holds one small runner for each of the two workflows (the label `fw` on fw), and not 6
  large ones. The other events do not wait: the run after the landing job, the scheduled run and a run
  by hand.
- The wait stops at the timeout of the checks of the queue (3.8), and the run then records nothing.
- Expected: the required jobs of a group get the 6 runners, so they wait less. Without any wait, a
  full group needs about 14 min. The statistical and chart maps start about 14 min later than now. With step 21, the chart map of a small group is ready about 30 min after the
  start of the group, and not 40 to 60 min after it.
- Not chosen: the event `workflow_run` after the required workflows of the group. That run gets the
  context of `master`, so the choice of the runner, the key of the concurrency (3.10) and the checkout
  of the group commit all change.
- Not in this step: the jobs `Test map` of the fingerprint tests and of the opp kinds. They already run
  after the tests of their own workflow.

### 3.21 The random sample of a map update by time (step 21)

Facts (2026-12-04, script `/var/tmp/claude-mq-test/analysis/r4_v5.py`):

- An update of the statistical or chart map also runs a random sample of the tests that the selection
  does not give (check V5 of opp_repl, `--sample 0.05` in both map workflows). `_add_sample` of
  opp_repl (`test/test_map/select.py`) counts runs: it takes random tests until their runs reach 5 % of
  the runs that no selected test has. A test with more runs than the rest of that part can go into the
  sample as the first test.
- A chart test runs all simulations that its chart reads. In the chart map of 20bfe3ae26, the 236 chart
  tests have 4751 runs and 358 min of run time; one run takes 1 to 190 s, and the 4 charts of
  `ErrorRate.anf` read 2168 runs (47 min).
- In the group of #1579, the sample took the 6 charts of `fragmentation` (210 runs, 8368 s of run
  time). Split 0 of the chart map ran 35 min, split 1 ran 5 min and split 2 ran nothing. The chart map
  was ready at 14:36, 50 min after the start of the group and 28 min after the landing.
- With the chart map of 20bfe3ae26 and no selected test, 300 random seeds give a sample of 99.9 min of
  run time (median), 152.6 min (90th percentile) and 161.5 min at most. A sample of 5 % of the time
  takes 17.9 min. The statistical map (944 runs, 292 min) gives 13.3, 23.2 and 36.1 min by runs, and
  14.6 min by time.
- Step 6a of `test-run-outliers.md` (#1589, opp_repl 18b989c) gives each study of `fragmentation` its
  own `.anf` file, so a chart of `fragmentation` reads 4 to 84 runs. The maps above come from opp_repl
  cd8a1c0, before that change. The charts of `ErrorRate.anf` and `Pathloss.anf` do not change.

Design:

- opp_repl: `_add_sample` counts the time of the runs (`elapsed` in the map), not their number. It
  takes random tests until the time of their runs reaches the part *sample* of the time of the runs that
  no selected test has. It takes no test whose runs need more than the rest of the part, also not as
  the first test. So a heavy chart never goes into the sample of an update; the next full map runs it.
- A map without times (older than opp_repl c480256) keeps the count of runs.
- The text of V5 in `plan/pending/test-selection.md` of opp_repl changes with the code.
- An update uses the opp_repl of its map (D9), so the change applies after the next full map. The
  scheduled run writes one, because opp_repl changed.
- Expected: the sample of a chart update needs about 18 min of run time and not 100 min (median). With
  the speed of split 0 in the group of #1579 (8368 s of run time in 35 min), that is about 5 min of
  tests and not about 25 min.
- Not in this step: the cause of the first update in 3 splits that put all its work in split 0 (step
  18). It stays open.

### 3.22 The cheapest run for the static objects of rule R4 (step 22)

Facts (2026-12-04, script `/var/tmp/claude-mq-test/analysis/r4_v5.py`):

- When a changed header holds a constructor or a destructor that every run of the map uses (a static
  object), rule R4 of opp_repl selects one run: `get_shortest_run` (`test/test_map/select.py`) gives
  the run with the exit code 0, a normal end and the fewest events. The kind then runs each test that
  holds that run.
- A chart test holds all simulations that its chart reads. In the chart map of 20bfe3ae26, the run with
  the fewest events (20) belongs to the 4 charts of `showcases/wireless/pathloss/Pathloss.anf`, which
  hold 1555 runs and 1577 s of run time. The run with the least time of its tests belongs to 2 charts
  of `AutomaticMultipathConfigurationShowcase.anf` (TSN), with 1 run and 2 s.
- In the checks of #1579, the chart map was 17 commits older than the base, and these commits changed
  TCP headers. So R4 selected the 4 charts of `Pathloss.anf`, which took 2:49 min of the 5 min chart
  job.
- In the statistical and fingerprint maps, the run with the fewest events costs 4 s and 2 s, and the
  cheapest run 1 s. So only the chart kind gains.

Design:

- opp_repl: R4 takes the run whose tests need the least time: the sum of `elapsed` of all runs of all
  tests that hold the run. Of the runs with the same time, it takes the run with the fewest events. The
  other conditions of `get_shortest_run` stay: the exit code 0, a normal end, and no own program. A
  map without times keeps the fewest events.
- The text of R4 in `plan/pending/test-selection.md` of opp_repl changes with the code.
- A pull request selects with the opp_repl of its map (D9), so the change applies after the next full
  map.
- Expected: a static object in a changed header selects about 2 s of chart run time and not 26 min. So
  the chart job of such a pull request runs its tests in seconds and not in 2:49 min.

### 3.23 The packetdrill runs that start no simulation (step 23)

Facts (2026-12-04, from the 8 maps of the group of #1579 and from inet-gpl 363e9ea):

- Rule 4.3 of opp_repl selects each run of the map that did not end normally. In the 8 maps, only 3
  runs did not end normally, all in the protocol map: the wrappers of the packetdrill scripts
  `tcp/linux/tcp_user_timeout_user-timeout-probe`, `tcp/packetdrill/user_timeout/user-timeout-probe`
  and `tcp/packetdrill/cubic/cubic-rack-reo-timeout-retrans-failed-incoming-data`. So each pull
  request with a relevant change runs a protocol job for them. In #1579 that job took 2.5 min: 1.8 min
  of setup and 10 s for the 3 tests.
- These 3 are the only packetdrill wrappers with `expected-result: FAIL`. Each of the scripts changes
  a `tc qdisc` in the middle of the script. `adjust_inet_run` of inet-gpl
  (`tests/packetdrill/tcp/tcp.py`) blocks such a script, and `run_inet`
  (`tests/packetdrill/suite.py`) then gives the verdict `INET_UNSUPPORTED_CONFIG` and starts no
  simulation. The README of inet-gpl says the same. After a simulation, `run_inet` never gives this
  verdict.
- So the 3 runs take 0.15 to 0.25 s and write no profile, and `opp_test` ends with the exit code 2 for
  the failed test. `is_normal_end` of opp_repl (`test/test_map/writer.py`) needs a profile, and for a
  test with its own program also the exit code 0, because a crash also writes no profile.
- No code of INET runs in these tests, so no change of INET can change their result. Only a change of
  the script, of inet-gpl or of the wrapper can.
- opp_test reads one word from the output of a test program (`python/omnetpp/test.py` of omnetpp): a
  line `#SKIPPED` or `#SKIPPED: <reason>` makes the result SKIPPED. opp_test looks for no other word, so
  other lines are only output. `inet_run_packetdrill` already prints `#SKIPPED` for the skips of
  `scripts.yaml`.
- The result words of opp_test are PASS, FAIL, ERROR, EXPECTEDFAIL and SKIPPED. Those of opp_repl are
  PASS, FAIL, ERROR, SKIP and CANCEL, and its expected results are PASS, FAIL and ERROR. No word says
  that a run started no simulation.
- POSIX 1003.3 (the word list of DejaGnu) and LLVM lit have the result UNSUPPORTED: the test needs a
  feature that the system under test does not have, so the test did not run.
- The protocol job takes the head of the default branch of inet-gpl (`protocol-tests.yml`).

Design (2026-12-04, after the review of the user: a generic word of the test program, not an output
line in `inet.opp`):

- A test program that decides the result of its test without a simulation prints a line
  `#UNSUPPORTED: <reason>`, in the form of `#SKIPPED`. The word is the same for all projects, so no
  project file names an output line of a test program.
- opp_test does not know the word, so the result does not change. The 3 tests stay
  `expected-result: FAIL`, because their feature is not in INET. They do not become SKIP, as they
  would with `#SKIPPED`.
- opp_repl reads the word from the output of each opp test, not from a project file. The record of
  such a run says that the run started no simulation. Such a run ends normally without a profile, so
  rule 4.3 does not select it. Rule N6 does not select it for a changed NED file either, because the
  run reads no NED file. Its own files still select it (a changed `.test` file, rule E6), and so do the
  CI files (H6) and a change of the environment.
- A run with the word and a profile started a simulation, so the word is wrong. Then opp_repl ignores
  the word, and the usual rules apply.
- inet-gpl: `inet_run_packetdrill` prints the line for the verdict `INET_UNSUPPORTED_CONFIG`, before its
  line `PACKETDRILL <id>: FAIL (...)`.
- INET: no change.
- Not chosen: a pattern of the output line in `inet.opp` (the first design), because then INET must
  know the output format of inet-gpl. Not chosen: a general word for a normal end, for example DONE.
  A program can print it after its simulation crashed, and then the map has a run without records
  that no change of code selects.
- If inet-gpl no longer prints the word, rule 4.3 selects the 3 runs again, as now.
- Order: each part alone changes nothing. opp_repl first, then inet-gpl. Neither part needs a pull
  request of INET.
- The change applies with the first protocol map of a group after both parts, because a group installs
  the head of the opp_repl branch `github_ci` and the head of inet-gpl.
- Expected: a pull request whose change selects no other protocol test has no protocol test job (2.5
  runner minutes). A pull request that selects no test of any kind is green after its environment
  jobs, about 2.5 min sooner.

### 3.24 More splits of the protocol and module tests in a group (step 24)

Facts (2026-12-04, from the full groups of the day and the group of #1589):

- Steps 2a and 6a of `plan/pending/test-run-outliers.md` shortened the fingerprint and chart jobs of a group
  (#1580 and #1589). In the group of #1589, the longest job of each kind took: protocol 13 min (4 splits, 45
  runner minutes), fingerprint 11 min (10 jobs), module 11 min (2 jobs), chart, statistical and unit 8 min. In the
  8 full groups of the day, the 4 protocol splits took 7 to 13 min, and the longest one about 13 min each time.
- In the longest protocol split of the group of #1589, the setup took 2 min, and 316 tests with 40.9 min of test
  time ran in 10.5 min, about 4 at a time. No single test sets the length: the longest one took 81 s.
- A full group has 29 test jobs and about 200 runner minutes, so on the 20 runners of the organization it needs
  about 10 min or more, even with perfect packing.

Design:

- The full run of a group gives the protocol tests 6 splits and the module tests 3 splits; a pull request and a run
  by hand keep 4 and 2. The environment job writes the number of splits (`split_count`), the test job gives it to
  `--split-count`, and the job `Test map` takes the records of all splits, as step 17 does for the chart tests.
- Expected: the longest protocol job about 9 instead of 13 min, the longest module job about 8 instead of 11 min,
  for 3 more jobs and about 6 to 8 more runner minutes. Step 20 starts the map runs of a group after its required
  checks, so the 3 more jobs do not wait for them. The fingerprint jobs (up to 11 min) and the 20 runners then set
  the length of a group, about 10 to 11 min instead of 13.
- Not in this step: the unit job (8 min), which one test sets (`tests/unit/ConvolutionalCoder_1.test`, step 3 of
  `plan/pending/test-run-outliers.md`); more splits wait for the runners of fw (step 19).

### 3.25 The map runs of a group on the runners of GitHub (step 25)

Facts (2026-12-07, from the 14 full groups that passed on the runners of GitHub and the 3 that passed on fw, with
the scripts in `/var/tmp/claude-mq-test/fw/`):

- The groups on fw are slower. On GitHub, a full group took 21.9 min (median, 16.8 to 26.9), its longest job 13.7
  min. On fw, the groups of #1585, #1596 and #1597 took 40.1, 54.7 and 37.2 min, while their longest job took only
  5.3, 4.5 and 5.2 min. A job is 2 to 4 times faster on fw, but the last job waited 32 to 49 min for a runner.
- fw has 4 large runners (`fw-1` to `fw-4`) and 2 small ones (`fw-s1` and `fw-s2`). Each runs one job at a time, with
  about 20 s between two jobs. The large runners have both labels, so they also take the jobs with the label `fw`.
- A full group has 32 test jobs and 6 jobs `Test map` on the large runners. In the group of #1597, they took 92 min,
  and 44 of these min were not test time (about 1.4 min in each test job). The time of the jobs, with the 20 s for
  each, divided by the number of free large runners, gives 38.1, 53.3 and 36.9 min for the three groups.
- The environment jobs of the two map workflows wait for the required checks of the group (3.20) with the label `fw`.
  In the three groups, they blocked 1, 2 and 1 of the 4 large runners for the whole time of the group. So the wait of
  step 20, which frees runners of GitHub, takes large runners on fw. This is a defect of step 20.
- After a landing, the `Records` jobs of the two workflows hold the large runners for about 30 to 40 min, also when the
  next group starts.

Design:

- Each job of `statistical-test-map.yml` and `chart-test-map.yml` runs on `ubuntu-latest`, also for a group. The queue
  does not wait for these workflows.
- The wait for the required checks stays: it keeps the 6 `Records` jobs from the runners of GitHub until the required
  jobs of the group have ended, and a group that fails records nothing.
- Expected: the 4 large runners are free for the required jobs of a group, so a full group on fw takes about 28 min.
  The two waiting jobs hold 2 of the 20 runners of GitHub during a group.

### 3.26 Both pools for a group (step 26)

Facts (2026-12-07):

- A job gets only a runner that has all labels of its `runs-on`. The docs of GitHub describe no form such as "fw, or
  else a runner of GitHub", and a job without a free runner waits. So GitHub cannot choose the pool on demand.
- `runs-on` can use the outputs of an earlier job (the context `needs`), so the environment job of a kind can choose the
  pool of its test jobs.
- The jobs of the groups and of the pull requests share the 20 runners of GitHub, without a priority for the groups. In
  12 of the 15 full groups on GitHub since 2026-12-03, half of the first jobs waited 0.5 min or less; in the other 3,
  the median wait of the first jobs was 1.3 to 3.9 min. The long waits (7 to 15 min) came mostly from the group itself,
  which starts more than 40 jobs. But 3.19 has a day on which pull requests held the runners for hours.
- Estimates for a full group, from the measured times of the 32 test jobs (216 min on GitHub and 89 min on fw), with the
  4 large runners free (step 25):

  | Pool | 20 runners of GitHub free | 8 free | 20 free after a wait of 10 min |
  | --- | --- | --- | --- |
  | GitHub only | 15.9 min | 30.8 min | 25.9 min |
  | fw only, the splits as now | 27.4 min | 27.4 min | 27.4 min |
  | both, with the chart, statistical and protocol tests on fw | 14.4 min | 16.2 min | 23.1 min |

- Of the 1024 ways to divide the 10 kinds between the pools, this one has the best mean over 7 cases of free runners and
  waits. The chart and statistical tests have the longest jobs on GitHub (13.3 and 12.3 min), and they take 4.8 and 4.2
  min on fw. The other kinds have 17 test jobs, which fit into the 20 runners.
- With fewer and larger splits, all test jobs on fw take about 22 min instead of 27.4, because each job has 1.4 min of
  setup.

Design:

- The variable `MERGE_QUEUE_RUNNER` gets the value `both`. `github` sends each job of a group to the runners of GitHub,
  and `fw` to fw, as now, so that one variable moves the groups away from a pool that is down.
- With `both`, the environment jobs and the aggregate jobs of a group run on fw, so that the choice of the pool does not
  wait for a runner of GitHub. The chart, statistical and protocol tests run on fw, and also the packet, queueing and
  validation tests: they take 1.1 to 1.9 min there, the estimate of a group is the same for both places, and so only 3
  workflows need a choice.
- With `both`, the environment job of the fingerprint, module and unit tests chooses the pool of its test jobs (14 jobs on
  GitHub) with `_scripts/github/select-group-pool.sh`. The script counts the jobs of the repository that run on a runner
  of GitHub or wait for one, without the jobs of the group itself. With 8 or more free runners of the 20, the test jobs of
  the kind run on GitHub, else on fw. The jobs of the other repositories of the organization are not counted. When the
  count fails, the test jobs run on fw. The job `Test map` of the kind takes the same pool.
- The number of splits of a full group follows the pool: on fw the chart and the protocol tests get 3 splits instead of
  6, the coverage fingerprint tests 4 instead of 8, the release fingerprint tests 1 instead of 2, and the module tests
  1 instead of 3.
- The choice occurs once, at the start of a group. A pull request that starts at the same time can still take runners,
  and two kinds can choose different pools. The group works in each case; only its time changes.
- All test jobs of a kind take the same pool, so the records of a test map come from one runner image. The maps that the
  groups wrote on fw and on GitHub name the same compiler and the same Python packages (the module and protocol maps of
  f3fad51f97 and 48207b7898), so a pull request can use the map of each pool. The names of the required checks do not
  change.
- Expected: a full group takes about 13 min with 14 or more free runners of GitHub, 16 min with 8, and about 22 min when
  pull requests hold them and all tests run on fw.
- Not chosen: a pool for each single job, with the 12 longest jobs on fw. It saves 1 to 3 min more, but it needs a runner
  for each split, and the records of one map then come from two runner images. Also not chosen: a choice by the free
  runners of fw, because the list of the runners needs an admin of the organization.

### 3.27 Tests for a stacked pull request (step 27)

A stacked pull request has the branch of another pull request as its base. Below, PR1 has the base `master`, and PR2
has the base PR1.

Facts (2026-12-07):

- PR2 gets no tests. The `pull_request` trigger of the 9 test workflows and of `enforcement-tests.yml` has the filter
  `branches: master`. This plan has no reason for the filter. 11 of the 127 open pull requests are stacked.
- When PR1 lands, GitHub deletes its branch and changes the base of PR2 to `master`. This sends only the event `edited`.
  The test workflows, `check-sealing.yml` and `check-baseline-attribution.yml` do not listen to it, so their required
  checks stay at "waiting" until the next push. `check-pull-request.yml` listens to it: for #1536, it started 3 s after
  the base change, and no other workflow started.
- The queue lands PR1 with new hashes, and PR2 still has the old commits of PR1. When PR2 changes the same lines, it
  conflicts with `master` (#1536 after #1535). `git cherry` finds the 8 old commits of #1535 in `master`, so a rebase of
  #1536 drops them.
- The selection needs no change. Its base is the first parent of the merge commit, which is the head of PR1 here. The map
  commit must be an ancestor of that base, and the selection takes all changes since the map commit: PR1 and PR2.
- The baseline checkout of opp_repl uses the merge base with `origin/master`, not the base of the pull request.

The accepted behavior:

| # | Event | What runs | Waits for | Why |
| --- | --- | --- | --- | --- |
| 1 | Push of PR1 | the incremental tests of PR1 | nothing | feedback to the author |
| 2 | Push of PR2 | the incremental tests of PR1 and PR2 together | nothing | feedback to the author |
| 3 | "Merge when ready" on PR1 | nothing | the required checks of PR1 | the queue does a rebase when `master` moved |
| 4 | The queue tests PR1 | the full tests of `master` with PR1 | step 3, and the group before it | they decide the landing |
| 5 | PR1 lands | no tests | the required checks of step 4 | `master` moves to the commit that step 4 tested |
| 6a | The fingerprint and opp maps | the job `Test map`, from the records of step 4 | the tests of its kind in step 4 | later incremental runs select fewer tests |
| 6b | The statistical and chart maps | the selected tests and a sample of 5 % | the required checks of step 4 | as 6a |
| 7 | The base of PR2 becomes `master` | only the checks that compare PR2 with `master` | step 5 | the tests of step 2 still count for the same head |
| 8 | PR2 conflicts with `master` | the incremental tests, after the rebase of the author | the author | PR1 landed with new hashes |
| 9 | "Merge when ready" on PR2 | steps 4 to 6 for PR2 | step 7 or 8, and the group before it | as step 4 |

Nothing waits for a map: until the map of the new `master` is ready, a pull request uses an older map and runs more tests.

Design:

- The 9 test workflows and `enforcement-tests.yml` lose the filter `branches: master` of their `pull_request` trigger.
  GitHub reads the required checks of the head commit, so the results of step 2 count after the base change. The full
  run of the group still decides the landing (TR-CI-FULL-RUN).
- The checks that compare a pull request with its base keep the filter: `Mechanical audit`, `Baseline merge`,
  `Source seal policy` and `Attribution runs`. A result against PR1 must not count for `master`: a person can also change
  the base by hand, before PR1 lands. `check-sealing.yml` and `check-baseline-attribution.yml` get the event type
  `edited`, as `check-pull-request.yml` has it.
- GitHub also sends `edited` for a new title or description, and a job condition cannot filter these events, because a
  skipped required job counts as passed (TR-REQ-REPORTS). So an edit runs the two checks again. They take about 20 s
  each, but a change of a sealed path needs a new approval, and a commit that moves a baseline gets new attribution runs.
- The test workflows do not get `edited`: an edit of the description would stop the running tests and start them again.
- `build-linux.yml` keeps its filter: it is not a required check, and the test jobs build PR2.

Limits:

- GitHub takes the workflow files of a pull request from its merge with its base. So an open stacked pull request gets
  tests only after the branch of its PR1 has this change.
- A push to PR1 sends no event for PR2. The tests of PR2 use the new PR1 only after the next push of PR2.
- A push of a whole stack starts one run for each pull request of the stack, and each run also selects the tests of the
  pull requests below it. Step 27 measures the runner minutes.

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
- [x] 4B. INET: the central selection and the matrix of the used splits in the fingerprint
  workflow, and its badge in `README.md` (3.2): #1522, landed on 2026-11-30 as 7ad0e9e8bc to
  b9a728b2d6.
- [x] 4C. INET: the splits by time for the full runs of the statistical and chart workflows and of
  the opp kinds (3.7). The statistical and chart jobs select only after the checkout of their
  baseline and are single jobs today, so their splits come with their full runs. #1521 (protocol and
  module, landed as b610f9f94d: the slowest protocol split took 13 min instead of one job of 28 min,
  the module splits 7 min instead of 12) and #1522 (statistical and chart, 3 splits).
- [x] 4D. A repair of 4C, in opp_repl a633a3b (on `main` and `github_ci` since 2026-12-01). Each
  split job lists its tests itself, and `get_opp_test_tasks` takes the `.test` files in the order of
  the file system of the runner. The split by count took every fourth test of that list, and the
  split id of each opp test task (and of each statistical task) is the same text, `test`, so the
  order of the list decided. In the group of #1542, the 4 protocol splits wrote 1229 records of only
  1005 tests: 224 tests ran twice, and about 220 tests did not run. The module map of the same group
  was complete. The repair: the split id is the name of the test in the map, else the parameters of
  the task, and the split by count takes the tasks in the order of these ids; the split by time
  breaks a tie of weights with them. Checked: the self tests of opp_repl, and the 1224 protocol
  tests of INET in four orders, one for each split: each test runs once. Then attempt 2 of the
  protocol push run 46538698085 of ee4b0f2b0a ran each of the 1229 tests once (1181 PASS, 48
  expected FAIL); attempt 1 of the same run had run 230 tests twice and 231 tests not at all, 10 of
  them with an expected FAIL. So the overlap hid no failure on `master`. The times of 4C come from
  splits that overlapped.
- [x] 5. The merge queue in a test repository of the organization (3.8): the facts of 3.8,
  2026-11-30, in three rounds.
- [x] 6A. The merge queue in INET (3.8): the required workflows also start on `merge_group`, a
  workflow reports the checks of the pull request for a group, the opp kinds get aggregate checks,
  the push check skips the branches of the queue, and PR-LAND-WAYS, PR-LAND-WAIT and TR-CI-FULL-RUN
  get the new text. At the landing, an admin changes the ruleset: "Require merge queue", the six
  aggregate checks of the opp kinds, and no `Master green` (14 checks). The full runs after a push
  and `Master green` stay as a check of the queue. #1528 landed on 2026-11-30 as 870cbeb30d to
  1f728d0194, after all 14 target checks had reported green on its head. The same day the ruleset
  `master: required checks` (28155693) changed through the API: 14 required checks and the merge
  queue (the rebase method, `max_entries_to_build` 1, up to 4 pull requests in a group, a wait of 5
  min, all groups green, a timeout of 120 min). The copy of the ruleset before the queue can bring
  the old landing back. The first queued pull request is this record of the plan, by the choice of
  the user: it runs the opp kinds in full, the enforcement tests and `Check: merge group`, and the
  fingerprint, statistical and chart workflows pass it at once (no relevant path).
- [x] 6B. The runs after a push stop, and `Master green` retires (3.11). The user chose on
  2026-12-01 to start 6B directly after the landing of step 11, without the days of agreement.
  After step 11, the fingerprint push run has no task that the group does not do (3.10). Checked
  locally, each step with the `run` text of the branch in a fresh workspace: the coverage build of
  `Build: Linux` in the CI image (14 s with the coverage ccache of the local run of 8B, 2070 of
  2071 hits); the path steps of the 9 test workflows for two groups, a pull request and a run by
  hand (36 cases, with the API of GitHub); the steps of the fingerprint job `Environment and test
  map` for a group and a pull request; the step of the push check that marks the required contexts,
  with a stub of `gh`; the 623 enforcement tests; `check-required-contexts.sh`; and each shields.io
  badge of the new README on the head of `master`.
  Landed through the merge queue on 2026-12-02 as #1559 (ddf0ff7c0d, df09f9bf69, 125e57f453, 2b2204778d and 52adbef18c).
- [x] 6C. The runs of the groups that are gone stop. GitHub does not stop the runs of a group of the
  merge queue when the group is gone. The Actions event `merge_group` has only `checks_requested`;
  the event `destroyed` exists only as a webhook. On 2026-12-01 at 15:11 UTC, the new group of #1502
  had 11 runs, and none of them had a runner: the 20 jobs of the limit were 19 jobs of three groups
  that were gone and one map job of `master`. The three groups were the group of #1547 (out of the
  queue at 14:55 with `failed_checks`), the group of #1511 (removed by hand at 15:09) and the first
  group of #1502 (made at 15:09:43, removed by hand at 15:09:48). On the request of the user, 18 runs
  of these groups were cancelled by hand (2 had ended). The first entry of #1502 had left the queue
  at 14:02 with `checks_timed_out` (the limit is 120 min), and the wait for a runner counts in that
  limit. The fingerprint run of the new
  group of #1502 also waited as `pending`: its concurrency group is the branch, and the branch of a
  group names only the pull request and the base, so the old group of #1502 on the same base had the
  same group, and `cancel-in-progress` was true only for a pull request. The repair:
  - The new workflow `Check: merge queue runs` starts when a group starts (`merge_group`) and when a
    pull request leaves the queue (`pull_request_target`, `dequeued`). Its script cancels a run of
    `merge_group` only when GitHub made it before this run, its commit is not the commit of the new
    group, the branch of its group is gone or points to another commit, and its commit is not in
    `master`. A read of the queue through GraphQL is not necessary: GitHub deletes the branch of a
    group that is gone (checked on 2026-12-01: the branches of the three groups above were gone or
    pointed to the new group), and the check of the branch needs only `contents: read`. A landing
    removes its pull request with the reason `merged` (#1533, #1542, #1543); that event starts no
    job, and the runs of a group that landed stay, because they can still run their job `Test
    map`. The job of this workflow also waits for a runner, so it frees the runners only when it
    gets one, but each cancelled run frees all its jobs.
  - The fingerprint workflow cancels the run of the old group with the same branch at once (no
    runner is necessary for a cancel by concurrency).
  - Not chosen: one concurrency group for all runs of the groups with `cancel-in-progress`. A new
    group also starts after a landing, so it would cancel the job `Test map` of the group that
    landed, and it would be wrong with `max_entries_to_build` above 1.
  Landed through the merge queue on 2026-12-01 as #1549 (dae62a7a72, 7b233c6e66 and e91b136d71).
- [x] 7. The built omnetpp from the cache for all jobs (3.5). The prototypes are on the branch
  `topic/ci-image-prototype`: two images with their measurement, and the workflow
  `ci-omnetpp-cache-prototype.yml`, which measures the cache of a built omnetpp. With it, a debug
  test job needs about 70 to 81 s up to its first test instead of 147 to 173 s. It comes after step
  12, and the user chose the cache instead of the image on 2026-12-02. #1564 left the merge queue on
  2026-12-02 before its landing, because its tree had no `.git` (3.5).
  Landed through the merge queue on 2026-12-03 as #1564 (33a9444c6c, 3ce13e4705 and 5a5ece5fff).
- [x] 7A. More tries of apt for each package (3.5). On 2026-12-01, two groups of the merge queue
  failed in the installation of the packages and not in a test, and each failed group removed its
  pull request from the queue: the group of #1502 at 14:27 (a module split) and the group of #1547
  at 14:52 (the queueing split). The runner (Ubuntu 26.04) has three mirrors in its list:
  `us-west-2.ec2.archive.ubuntu.com`, `archive.ubuntu.com` and `security.ubuntu.com`. For each of 5
  packages of `universe`, apt made 4 tries on these mirrors (the default of `Acquire::Retries` is
  3), each try waited up to 30 s, and the installation failed after 8 min 11 s; the error names
  `security.ubuntu.com` only because it is the last mirror. The repair: each `apt update` and
  `apt install` of the workflows (65 calls in 15 workflows) gets `-o Acquire::Retries=10`, so apt
  tries each package for a longer time before the job fails. Checked: the two commands in an
  Ubuntu 26.04 container, and `apt-config` shows the value. The image of step 7 removes the
  installation from most jobs. Commits: `plan: change: more tries of apt for each package` and
  `build: change: apt tries each package more times`. Landed through the merge queue on 2026-12-01
  as #1550 (878f749d08 and d3307120ab); its group and the runs after its push passed with the
  option in all 15 workflows. The 10 apt calls that 8C added get the option in step 9.
- [x] 8A. The job `Paths that can change a result` in the six opp workflows (3.3): a group of the
  merge queue without such a path passes these kinds at once. On a push, these workflows and the
  fingerprint workflow skip the tests of a push without a relevant path and of a trivial landing,
  instead of the cancel by the job `Landing`, which made their badges red. Checked locally: the YAML
  of the seven workflows, `check-required-contexts.sh` with the 14 checks of the ruleset, the 641
  enforcement tests, and two harnesses of the new step with stubs of `gh` and of
  `master_green.py`: 17 cases of groups and pull requests (a plan, a source, a test of one kind,
  the workflow of one kind, another workflow, a page of a showcase, `.nedfolders`, the fingerprint
  store, a rename out of `src`, and 300 and 3000 files), and 16 cases with pushes (a trivial plan,
  another workflow, a source that is trivial or not, a trivial page of a showcase, a unit test, 300
  files), a run by hand and a scheduled run. On 2026-11-30, the seven cancelled push runs of
  358ad2521c ran again, by the choice of the user, so that the badges are green again. #1540
  landed on 2026-11-30 as dfe0c88989 to ec4ead1b0e. Its group changed the workflows, so it ran the
  opp kinds and the fingerprint tests in full: 19 min from the queue to the push, with the
  fingerprint tests (18.7 min) and the protocol tests (13.1 min) as the longest runs.
- [x] 8B. The full run of a group writes the maps of the five opp kinds with records (3.3). For
  a group, the test jobs of the unit, module, queueing, protocol and packet tests run in coverage
  mode with `--test-map-records`, split 0 adds the build tables, and the new job `Test map` writes
  the artifact `test-map-<kind>`; it runs only after tests that passed and is not part of the
  required check. The new job `Environment` selects the commits of omnetpp and opp_repl once for
  all jobs of a run. `get-test-map.sh` also reads the `merge_group` runs. Checked: a harness of
  `get-test-map.sh` with a stub of `gh` (5 cases), the new query on GitHub (the group of #1533),
  `check-required-contexts.sh`, and a local run of the module jobs and of the job `Test map` in
  the CI image, each job in a fresh workspace with the `run` text of the workflow: the two splits
  in coverage mode passed 424 and 423 tests in about 1 min each (with a warm ccache), with 39 and
  36 MB of records, and the job `Test map` wrote in 24 s a map of 847 runs (51 MB), with the run
  time of each run. Landed through the merge queue on 2026-11-30 as #1542 (b8ce29eefa to
  ee4b0f2b0a): 28 min from the queue to the landing (fingerprint 27.3 min, protocol 17.0 min in
  coverage mode, module 14.1 min). In its group, the job `Test map` wrote the maps of the module
  tests (848 runs) and of the protocol tests (1005 runs, see 4D), and it failed for the unit,
  queueing and packet tests (see 8D). Each job `Test map` ended before the landing, so the group
  did not show whether such a job continues after the queue removes the branch of the group. Step
  11 found it: the jobs of a group continue after the queue deletes its branch (3.10).
- [x] 8D. The record folders of the map jobs, a repair of 8B and of the updates of 15.6 of the
  opp_repl plan. `download-artifact` with a pattern extracts each matched artifact into a folder
  of its name, but a single matched artifact into the path itself. So the job `Test map` of the
  unit, queueing and packet tests (always one artifact) found no `test-map-records-0` and failed
  in the group of #1542, and the job `Test map` of a fingerprint push run with the records of only
  split 0 passed without a map (3 of the 10 push runs before 2026-12-01: 46459020368, 46471549320
  and 46511991091), so the pull requests took an older map. The repair: each test job writes its
  records into the folder `test-map-records-<split>`, which the artifact then holds, and the map
  job downloads with `merge-multiple: true`, which gives the same folders for one artifact and for
  more. It changes the five opp workflows, `fingerprint-tests.yml` and `statistical-test-map.yml`.
  Landed through the merge queue on 2026-12-01 as #1543 (653707a00e and bf32ef5f54). A push to
  `master` at 10:02 made the queue build a second group; the queued runs of the first group stayed
  and waited for runners. The second group waited about 30 min for runners, and it landed 1 h 16
  min after its start. In it, the job `Test map` of each of the five kinds passed and wrote the map
  of bf32ef5f54 with opp_repl a42b288 (version 4): unit 157, module 848 and protocol 1231 runs, each
  test once (see 4D). The unit, queueing and packet tests have one artifact of records each. Each
  job `Test map` ended before the landing.
- [x] 8C. The pull request jobs of the opp kinds (3.3). The five kinds with records get the job
  `Environment and test map` of the fingerprint workflow: on a pull request with a relevant path,
  it finds the newest map, selects once in the environment of the map (D9), and gives the test job
  the splits that hold a selected test; with no selected test, the test job reports without a
  build, and with the label `full-tests` or without a map, the jobs run all tests. The test job
  runs with `--changes HEAD --test-map` and, for the splits by time, `--split-used`; it fetches the
  history of INET only then. A pull request with a path of the validation tests runs all of them.
  A new commit of a pull request stops its old run (a concurrency group only for pull requests).
  In `inet.opp`, each opp kind names its workflow (H6). Checked: `check-required-contexts.sh`, and
  a local run in the CI image of a pull request of the module tests, as GitHub tests it (a merge
  commit whose first parent is the commit of the local map of 8B, with a change of
  `PingApp::handleStopOperation`): the job `Environment and test map` selected 7 of 847 tests
  (the map 0 commits older than the base) in 36 s, with 1 of 2 splits by time (38.9 s of run
  time), and the test job ran exactly these 7 tests in debug mode (7 PASS in 29 s), with the
  opp_repl of the map installed from its short commit. Landed through the merge queue on
  2026-12-02 as #1547 (ea64ad351d and a17f1f2593). Its first entry left the queue on 2026-12-01 at
  14:55, because apt could not download 5 packages in the queueing split (7A); the second entry
  came after #1549 and #1550.
- [x] 9. The always-selected tests and the log line (3.4). opp_repl a42b288 (on `main` and
  `github_ci` since 2026-12-01): the runs of `%testprog` tests end normally, and rule N6 selects
  them for a NED change. Checked: the self tests of opp_repl (272), and the selection of the new
  code on a copy of the weekly map of 505449eb35 with these runs (the records are the same), against
  the old code and map: a change of a function body of AODV selects 3 instead of 306 protocol tests
  (the 3 runs without a profile) and 8 instead of 10 module tests; a change of
  `TcpConnection::processTimer` 331 instead of 473 protocol tests (161 packetdrill tests by R2); a
  changed parameter of `Aodv.ned` all 306 packetdrill tests and the 2 module tests by N6, as before
  by 4.3. On GitHub, the first maps of opp_repl a42b288 came from the group of #1543 (bf32ef5f54):
  of the 306 runs of `%testprog` protocol tests, 303 end normally, and so do the 2 module runs. The
  other 3 are expected FAILs with exit code 2, so 4.3 still selects them for each change. INET: the
  line of the statistical and chart jobs, checked with the `run` text of the step and three
  selections (tests not known, some tests, all tests with an environment reason). The apt calls
  of the selection steps of 8C get the retry option of 7A.
  Landed through the merge queue on 2026-12-02 as #1552 (d2551ba1cf, 42c56b44ad and 3fa3fd950f).
- [x] 10. The clone of the statistics baseline during the setup, and the phases of each run in
  the log (3.6). Also the NED folder files in the paths of the fingerprint, statistical and chart
  workflows (3.3). Checked locally in the CI image: the step "Select the tests" took 57 s instead
  of 81 s on 4 cores and gave the same selection; the test step of a group cloned during the build
  of INET and did not wait; the INFO level gives 6 to 11 more lines.
  Landed through the merge queue on 2026-12-02 as #1553 (814318a3fc, 3abc6fd461, 2db0b61f3b and af518cbc97).
- [x] 11. The maps at the landing, and no run for a push that cannot change a result (3.10): the
  statistical and chart runs after the landing job and their map workflows read the files of the
  push, the full run of a group writes the fingerprint map, and the statistical and chart map
  workflows also start for each group. Checked locally, each step with the `run` text of the
  branch in a fresh workspace and the API of GitHub: the path steps of the four workflows after
  the landing job for 5 commits of `master` (the two landings of the Claude workflows skip all
  four, the landing of #1543 runs only the statistical map, the TCP landing f8c809358f runs all
  four; a commit that the activity does not hold runs all four, and a trivial landing skips all
  four); the steps of the job `Environment and test map` of a fingerprint group (a full run of 4
  splits, check V4 with the previous full run 46635060797); the new conditions of the fingerprint
  job `Test map` and of the matrix for each event; and the step "Decide if the run records" of the
  map workflows for the three groups of 2026-12-01 and 4 landings.
  Landed through the merge queue on 2026-12-02 as #1554 (d46d35f2ff, ecc37d14e7, fb8956ccc8 and 7732f3e1a0).
  The group of #1554 (af518cbc97) ran the new workflows: its fingerprint job `Test map` wrote
  `test-map-fingerprint` (11 MB), and the statistical and chart map workflows ran an update for the
  group (runs 46890506176 and 46890505985). The group changed the CI files of the chart kind, so the
  chart update ran all 236 chart tests in coverage mode, in its one job `Records` (2 h 49 min); the
  chart map runs after the landings of 2026-12-02 took 0.5 to 2.5 h each, and the full run each
  night 3 h. These runs are not on the critical path, but each keeps one of the 20 runners.
- [x] 12. Fewer jobs for each update of a pull request (3.12): the test job of each kind runs only
  when it tests, and the path job of each kind with an environment job becomes a step of that job.
  It comes after 6B, by the choice of the user on 2026-12-02. Checked locally, with the `run` text
  of the branch: the rule of the aggregate job of the 9 workflows for 7 cases (a test job that
  passed, failed or was cancelled, a skipped test job with and without a test, a failed earlier
  job); the references of each job to the outputs and the results of other jobs; the paths step
  of the 8 environment jobs for two groups, a pull request and a run by hand, and for the groups
  also the step "Select the tests" (the group of the Claude workflows gives `build=false` in each
  kind); `check-required-contexts.sh` and the 623 enforcement tests.
  Landed through the merge queue on 2026-12-02 as #1561 (2b17a2fb1f, 0efda22c87 and 42c2433176).
- [x] 13. The splits of the statistical and chart tests of a pull request (3.13): the job
  `Environment and test map` selects once, and the test job runs only the used splits. The user
  chose it on 2026-12-02, after the checks of #1564. It comes after step 7. Checked locally, with
  the `run` text of the branch: the step "Select the tests" of both environment jobs in fresh
  workspaces of the CI image, with the maps of 42c2433176, the built tree of step 7 and opp_repl of
  the maps, for three pull requests (all tests after a change of the CI files: 3 of 3 splits; a
  change of one function: 1 statistical and 4 chart tests, 1 split; a change of a file that no run
  uses: no test job) and for its early exits; the arguments of the test command for each split; the
  rule of the aggregate job for 7 cases; the references of each job to the outputs of the
  environment job; the 623 enforcement tests. This test found the missing `.git` of the tree of
  step 7 (3.5).
  Landed through the merge queue on 2026-12-03 as #1567 (f6d9bbfc58, d66e3b5430 and 98e4aba6a6).
- [x] 14. The packages from the cache (3.14): each job installs its packages from a snapshot in the
  cache, which `Build: Linux` saves on `master` for each runner image. The user chose it on
  2026-12-03, after the measurement of the apt downloads. It comes after step 13. Checked locally: the
  script in fresh containers of `ubuntu:26.04` (the snapshot, the installation from it without a
  network, the fallback to the mirror); the step "Run unit tests" of the new `unit-tests.yml` in a fresh
  workspace of the CI image after the installation from a snapshot (3 s, no download, 160 of 160 tests
  passed); the packages and the coverage condition of each removed apt block; the checkout of INET
  before each action step; the 623 enforcement tests.
  Landed through the merge queue on 2026-12-03 as #1569 (97b6202451, 6669b4fc16, 03d87008bc,
  f846407f3d and a296804807). The run of `Build: Linux` by hand after the landing (47122230840) saved
  the snapshot `apt-ubuntu26-20261129.15.1-5e549c054d11` (152 MB) in 37 s. Its job `omnetpp` installed
  from it without a download in 26 s, and saved the tree of the new runner image 20261129.15.1.
- 15. Dropped by the user on 2026-12-07.
  No second run of the same tree in the group (3.15): a group passes a kind at once when the
  checks of the pull request ran all tests of the kind on the same tree and with the same environment,
  and its map comes from their records. The user chose it on 2026-12-03, after the checks and the
  group of #1569. It comes after step 16. Before the work: count the pull requests of the last two
  weeks whose checks ran all tests of a kind with the environment of their group.
  Deferred by the user on 2026-12-04, after the count. From 2026-11-30 to 2026-12-03, 42 pull requests
  landed, and 31 of them through the queue. 32 pairs of a pull request and a kind met all conditions
  (the checks ran all tests of the kind and passed, with the same omnetpp and opp_repl commits and the
  same tree as the group), but only 2 groups would have landed sooner: #1558 (53.9 min to 0) and #1567
  (33.0 min to 0.2), together 87 min. In the other groups, a slower kind still ran. The step would
  have saved about 1100 runner minutes. The conditions failed because of a different tree (26 pairs),
  a different opp_repl commit (23) or both (34); 142 results of older runs have no selection line in
  their logs. Checked on #1558: the same tree (357a4ea59a) and opp_repl (a42b288c6) in its checks and
  its group, and 4726 of 4726 fingerprint tests selected. The data is in
  `/var/tmp/claude-coverage-build/p5/step15/` (outside git). Since step 26, a full group takes 15 to 22 min, so the
  step would save less than in this count.
- [x] 16. A probe for a change of the CI files (3.16): rule H6 by use, the probe in the checks of a
  pull request, the fields of the selection, the actions in the path lists, and the key of the omnetpp
  tree with the hash of its scripts. opp_repl 83c9db9, daece0e and 5185d46 (branch
  `topic/ci-file-selection`) and an INET pull request. The user asked for a better selection of CI
  changes on 2026-12-03 and chose the step after its plan. It comes after step 14. Checked locally: the
  opp_repl self tests (80 selection tests; the failure of `FileTraceLibraryTestCase` is on `main` too);
  `opp_select_tests` with the real maps of a296804807 and `--ignore-environment`, opp_repl 1add703 with
  the `inet.opp` of `master` against the new opp_repl with the `inet.opp` of the branch, for 5 changes
  on a296804807. A change of `.github/actions/packages/action.yml` selected no test before, and now the
  probe: 1 test of the fingerprint, module, unit, packet, queueing, statistical and chart tests each,
  and 3 protocol tests (the runs of rule 4.3, so no probe test). A change of `cancel-old-group-runs.py`
  selected all tests before, and none now. A change of `fingerprint-tests.yml` selected 4726
  fingerprint tests before, and 1 now. A change of a function of `DhcpClient.cc` and of
  `install-packages.sh` selected all tests before, and now the 3 fingerprint tests and the module test
  of the function. The branch selected all tests before, and now 1 fingerprint and 1 module test; the
  statistical and chart tests at C are not known, because `inet.opp` changed, so their splits select
  again after the build, as before. Also checked: the new key from two folders; the summary line for a
  probe, for null and without the key; the 623 enforcement tests.
  Landed through the merge queue on 2026-12-03 as #1572 (ab498fb73a, a33125ef66, 5be011d6b7 and f0aa4f2fec).
  On GitHub, the checks of the first CI pull request after the landing (#1573) failed: the fingerprint
  probe was the half-duplex run of `ethernet-nonstandardspeed.ini` at 5 Gbps, which stops with the
  ERROR that the store expects, so its time is the shortest. As the only selected ingredient of its
  group, opp_repl gave it the expected result of the simulation (DONE), and it was an unexpected
  ERROR; a full run checks it against the store. opp_repl 2a0ae28 (a single fingerprint test checks a
  failed run against the store) and 4e56cb9 (the probe takes first a test whose runs ended with the
  exit code 0) repair it, on `main` and `github_ci` since 2026-12-03. #1573 then ran all fingerprint
  tests with the label `full-tests`.
- [x] 17. Shorter jobs in the full run of a group (3.17): 8 coverage splits and 2 release splits of the
  fingerprint tests, and 6 splits of the chart tests. The user chose it on 2026-12-03, after the
  analysis of 22 groups. It comes after step 16. Checked locally: the matrix of the environment job of
  the fingerprint tests for 4 events and 3 selections (8 and 2 splits only for the full run of a group
  and of a scheduled run, else 4 for both modes), the coverage splits of the map job, the YAML of both
  workflows, the 623 enforcement tests and the gate of the required contexts.
  Found on 2026-12-03 during the checks of #1573: each chart split ran all 4752 simulations of all
  chart tests (about 30 min in the group of #1572) and then only its 79 charts (30 s), because the
  split of opp_repl took single chart tests and not their simulations. So the 3 chart splits of the
  groups and of the pull requests (steps 4C and 13) did not shorten the chart job. opp_repl 9cd0918
  splits the chart tests by folder and runs only the simulations of the folders of a split. The INET
  chart map has 236 chart tests in 45 folders; the largest folder (`fragmentation`) has 110 of the 286
  min of run time, so the longest chart split has that part with 3 or with 6 splits, about 12 instead
  of 30 min. The 6 splits stay: the 3 more jobs cost only their setup.
  Landed through the merge queue on 2026-12-03 as #1573 (c645d88b9a, beafb3dc3c and 4264b27f66).
- [x] 14A. The snapshot of another runner image (3.14): a job on a runner image without its own
  snapshot takes the newest snapshot of another image of the same release and package list, and the
  key of the omnetpp tree holds only the hash of the package list. Proposed on 2026-12-03 after the
  group of #1572, in which 40.0 of 58.4 min were apt on the image without a snapshot; the user asked to
  continue the work while the queue ran. It comes after step 17. Checked locally: the snapshot of each
  of two images installed in the other one with the script (0 downloads in 4 s; 379 downloads of the
  missing files in 263 s, both from the lists of the snapshot); the key and the prefix; the outputs of
  `actions/cache/restore@v5`; the tree key from two folders and after a change of the installation;
  the YAML; the 623 enforcement tests.
  Found on 2026-12-03 in the first group of #1574: chart split 3 failed on the chart "Comparison of
  Eager and SAT" of `showcases/tsn/gatescheduling/sat/SatShowcase.anf` ("The result filter returned
  no data"). The file also reads `../eager/results/Eager-#0.vec`, and the split of opp_repl 9cd0918
  ran only the simulations of the folder of the `.anf` file. opp_repl c1a3eac (pushed with the OK of
  the user) also runs the simulations of the folders of the inputs, and #1574 went into the queue
  again. Without the new snapshot key, the apt of 3 chart splits took 6 to 26 min in that group, one
  time. The 6 chart splits ran 2265, 828, 1565, 44, 36 and 14 simulations, and the longest test
  phase took 10.5 min instead of about 30 min.
  Landed through the merge queue on 2026-12-03 as #1574 (ab3cd68914, 1e73f1c50f and 6ccb90b60f).
- [x] 14B. The actions of the merge in the attribution runs (3.14): the job `Attribution runs` takes
  the action `packages` from the merge of the pull request, not from its head. Proposed on 2026-12-04
  after #1401 failed in this job; the user asked for it on 2026-12-04. Checked locally: in a workspace
  with the head of #1401 before its rebase (060c68f25a) in `inet` and this tree in `ci`, the step
  `key` of the action gives the same key as the action of `master`, also from `inet`; the YAML.
  Landed through the merge queue on 2026-12-04 as #1591 (bf481eaf5f, 4c13790c1c and 4d21b5cb26). The
  new checkout runs only for a pull request with a baseline change, and no such older pull request ran
  the job yet. #1401 landed after a rebase onto `master` (8b271dbfbc), and #1473 after a reopen
  (4bd1159048).
- [x] 18. The chart map in 3 splits (3.18): the `Records` job of `chart-test-map.yml` runs in 3
  splits with opp_repl c1a3eac or newer, and a full run splits by the run times of a map. Proposed on
  2026-12-03 after the chart split of opp_repl 9cd0918; the user asked for it on 2026-12-03, after
  the first group of #1574. It comes after step 14A. Checked locally: the guard with the compare API
  for 5 cases (c1a3eac: 3 splits; 9cd0918, 642ede321, an unknown commit and a skip run: 1); the
  choice of the map for the run times in 4 cases; the loop over the records in the job `Test map` in 7
  cases; the 3 splits of a full run on the INET tree with the map of 98e4aba6a6 (236 chart tests and
  4752 simulations, 110, 88 and 88 min, each chart test in one split); the YAML; the 623 enforcement
  tests.
  Landed through the merge queue on 2026-12-03 as #1575 (a61108243e and b80b8a638b).
  Found on 2026-12-03: a trivial change could not land since the merge queue came on 2026-11-30. The
  ruleset of `master` held both the merge queue and the required checks, and its bypass worked only
  through a pull request, so GitHub refused each direct push ("Changes must be made through the merge
  queue"). With the OK of the user, the ruleset `master: merge queue` (28702012) now holds only the merge
  queue, and maintainers and admins can always bypass it; `master: required checks` (28155693) keeps the
  14 required checks, the protection against a deletion and the linear history, with its bypass only
  through a pull request. The plan commit 26bbb76de9 then landed on the trivial path.
  Checked after the landing (2026-12-04): the scheduled full map (run 47264006474, opp_repl cd8a1c0)
  ran 3 splits of 53, 27 and 65 min, and the map of 7cc0f0fb5c with its 4751 runs was ready 68 min
  after the start, instead of 95 to 168 min with one job. The first update in 3 splits (run
  47317148815, the group of #1571) ran all its work in split 0: 215 chart tests and 216 simulations in
  52 min, while splits 1 and 2 had no test.
  Found on 2026-12-07: with the run times of a map, opp_repl puts the tests into as many splits as their part of the
  total time needs (`get_split_used`). A pull request starts only these splits. The map workflows start all splits and do
  not pass `--split-used`, so split 0 runs a small update alone: up to a third of the total time of the chart tests, and up
  to half for the statistical tests. In the group of #1600, split 0 of the statistical map ran 248 tests in 19.5 min and
  split 1 ran none, and the larger chart update used its 3 splits (23, 28 and 33 min). This makes only the map later: the
  queue does not wait for these workflows. The user chose the repair on 2026-12-07: `--split-used` with the number of all
  splits, in a separate pull request after this plan.
- [x] 19. The groups on the self-hosted runners of fw (3.19). The user chose it on 2026-12-03.
  Checked locally: actionlint on all workflows, no job of the 14 workflows keeps a fixed runner,
  `check-pull-request.sh` and the 623 enforcement tests. A group on fw is not checked yet (3.19).
  The user said on 2026-12-04 that a colleague removes `MERGE_QUEUE_RUNNER` and checks the first group
  on fw at the weekend of 2026-12-05.
  Landed through the merge queue on 2026-12-04 as #1571 (097a194a5f and 50d7d3655e).
  `MERGE_QUEUE_RUNNER` is `fw` since 2026-12-05 17:43 UTC. The first group on fw (#1585, 17:47 UTC)
  failed: each job got a runner with its labels (`fw-1`, `fw-2`, `fw-4`, `fw-s1`), and the packet tests,
  the enforcement tests and the checks of the group passed, but `CompoundQueue_2.test` and
  `CompoundQueue_3.test` ended with exit code 127 of their post-run command `gawk`, which the image of
  fw does not have (19A). Only 2 jobs with the label `fw-large` ran at a time, and the 10 fingerprint
  and 6 protocol jobs got no runner in the 10 min before the group failed. The shared ccache was empty:
  the queueing and the packet job each had 5 hits of 4903 calls.
  Checked: the full groups of #1585 (2026-12-05 21:52 UTC), #1596 and #1597 passed on fw, but they took 37
  to 55 min, and on GitHub 21.9 min (median). Steps 25 and 26 repair this. `MERGE_QUEUE_RUNNER` is `github`
  again since 2026-12-07 09:36 UTC (the decision of the user), until step 26 lands.
- [x] 19A. The jobs install gawk (3.19). Five tests run `gawk` in their post-run command: the queueing
  tests `CompoundQueue_2` and `CompoundQueue_3` and the module tests `AarfRateControlGroupAddressed_1`,
  `AarfRateControlPerReceiver_1` and `IPv4_dont_fragment_drop_reason`. The image of GitHub has it, the
  image of fw does not, and the package list of the jobs (3.14) does not name it. The user chose on
  2026-12-05 to add it to the list. The new list changes the key of the snapshot, so the jobs install
  from the mirror until the nightly run of `Build: Linux` saves the snapshot.
  Landed on 2026-12-05 as 87788a595f, and 10d678dd90 added ping and killall. The three groups that passed
  on fw (step 19) have both commits, and their queueing and module tests passed.
- [x] 20. The map runs of a group after its required checks (3.20). The user chose it on 2026-12-04,
  after the test of the merge queue with #1579. Proposed order: after steps 21, 22 and the opp_repl
  part of step 23, because step 21 makes the map runs short, and then their later start costs less.
  If step 19 is checked by then, its pull request also moves this plan to `plan/done` and changes the
  references to it in `.github/` and `_scripts/github/` (the decision of the user on 2026-12-04).
  Step 19 is not checked yet, so the plan stays in `plan/pending`. The wait is the script
  `_scripts/github/wait-for-required-checks.sh`. Found during the work: a required context can also be
  a commit status (the push check posts the contexts as statuses on master), so the script also reads
  the statuses; the job then needs `checks: read` and `statuses: read`. When the rules or the check runs
  cannot be read (5 times in a row), the run does not wait, so it records as before. Checked locally:
  actionlint on all workflows; the 623 enforcement tests; the script against a group that passed (4d21b5cb26, exit 0), a group
  that was cancelled (5d35cdbb7f, exit 1 with the 4 failed aggregate checks), a commit of a trivial
  push with statuses only (2ed2b76024, exit 0), a commit without checks (the timeout, exit 2), an
  unknown commit and an unknown repository (no wait, exit 0); and the step of both workflows in a fresh
  workspace for the first two commits (no output, and `run=skip`).
  Landed through the merge queue on 2026-12-04 as #1592 (7625a01c2d and 48207b7898). Its own group
  already had the wait: in both map runs, the step waited from 21:16 to 21:34 ("Each required check of
  48207b7898 passed after 18 min of wait"), and the `Records` jobs started at 21:34:47 and 21:34:55,
  after the landing at 21:34:38. So the token of the job reads the check runs. The group took 18.5 min
  (21:16:04 to 21:34:38), with 58 jobs on the runners of GitHub (`MERGE_QUEUE_RUNNER` is still set): the
  jobs waited 116.5 min in total and 8.4 min at most, and the critical path was `chart-tests (release,
  0)`, which waited 6.6 min and ran 11.2 min. The 2 waiting environment jobs held 2 small runners.
- [x] 21. opp_repl: the random sample of a map update by time (3.21). The user chose it on 2026-12-04.
  Pushed to `main` and `github_ci` of opp_repl on 2026-12-04 as 71c89d9. A run without a time counts as
  the median time of the runs. Checked: the opp_repl self tests (186), a new self test that fails with the
  old code, and 300 seeds on the chart map of 20bfe3ae26 without a selected test: each sample is 17.9 min
  of run time (about 123 charts), before 99.9 min (median) and 161.5 min at most. It applies after the
  next full map of each kind (D9).
  Checked after the full chart map of 2026-12-06: the chart update of #1599, which changed only CI files and this plan,
  ran 144 chart tests and 50 simulations in 4.7 min on one runner (run 47808395198).
- [x] 22. opp_repl: the cheapest run for the static objects of rule R4 (3.22). The user chose it on
  2026-12-04. Pushed to `main` and `github_ci` of opp_repl on 2026-12-04 as 7f1a14f. The name stays
  "shortest run", which now means the least time of its tests; a run without a time counts as the median
  time. Checked: the self tests (187), a new self test that fails with the old code, and the chart map of
  20bfe3ae26: R4 gives the run of 2 charts of `AutomaticMultipathConfigurationShowcase.anf` with 1 run and
  2.3 s, before the 4 charts of `Pathloss.anf` with 1555 runs. It applies after the next full map (D9).
  Checked in the same update as step 21: it ran the 2 charts of `AutomaticMultipathConfigurationShowcase.anf` and no
  chart of `Pathloss.anf`.
- [x] 23. The packetdrill runs that start no simulation (3.23): first opp_repl, then inet-gpl. The user
  chose it on 2026-12-04, and on the same day chose the generic word `#UNSUPPORTED` of the test program
  in place of an output line in `inet.opp`. Pushed on 2026-12-04: opp_repl 36c9cc4 (`main` and
  `github_ci`) and inet-gpl 1381fb0 (`master`). The record field is `unsupported` (the reason), and the
  map keeps it, so the rebuilt record of an update also ends normally. Check V5 compares the reason.
  Checked: the self tests (189); `inet-one` and `opp_test` on the wrapper of
  `tcp/linux/tcp_user_timeout_user-timeout-probe` with the changed inet-gpl: FAIL with exit code 2 as
  before, and opp_repl reads the reason from `test.out` and gives a normal end. Checked in the first
  protocol map of a group after both pushes, the group of #1592 (48207b7898, opp_repl 36c9cc4): no run of
  the 1262 runs ended abnormally, and the 3 runs have the reason in `unsupported`, `normal_end` true and
  exit code 2. The chart map of the same group was update 8 of the full map of 7cc0f0fb5c with opp_repl
  cd8a1c0, so it still took the sample by runs (split 0 ran 52.5 min): steps 21 and 22 apply with the
  next full map, which the scheduled run at 03:07 UTC writes because opp_repl changed.
- [x] 24. More splits of the protocol and module tests in a group (3.24): 6 protocol splits and 3 module splits in
  the full run of a group. The user chose it on 2026-12-04, after the measurement of the group of #1589. Checked
  locally: the step `Select the tests` of both workflows for 6 cases (a group: 6 and 3 splits; a pull request without
  a relevant path, without a map, and with a map and a selection by count or by time, and a run by hand: 4 and 2
  splits, and `--split-count` of the selection); the loop of the job `Test map` over the records of 6 and 3 splits,
  and its error for a missing split; the YAML; the 623 enforcement tests.
  Landed through the merge queue on 2026-12-04 as #1590 (227231091f, 135b19adc9 and f698208b4e). In its
  group (16:42 to 16:52), the 6 protocol splits took 6.9 to 10.0 min and the 3 module splits 5.5 to 8.2
  min, before the 13 and 11 min of the group of #1589. The fingerprint, chart and statistical tests
  selected no test in this group, because #1590 changed no path of theirs.
- [x] 25. The map runs of a group on the runners of GitHub (3.25). The user chose it on 2026-12-07, after the
  measurement of the groups on fw. Checked locally: actionlint on all workflows; no job of the two map workflows has a
  label of fw; the enforcement tests.
  Landed through the merge queue on 2026-12-07 as #1598 (e1e91a87c0, a28041ed04 and 7fa7fc6235). In its own group, the
  environment jobs and the `Records` jobs of both map workflows ran on runners of GitHub, and the `Records` jobs started
  after the landing.
- [x] 26. Both pools for a group (3.26). The user chose it on 2026-12-07. It needs step 25, and the variable
  `MERGE_QUEUE_RUNNER` becomes `both` after the landing. Found during the work: the packet, queueing and validation tests
  can stay on fw without a longer group, so only the fingerprint, module and unit workflows have the choice. Checked
  locally: actionlint on all workflows; the steps that select the pool and the splits of the 5 workflows, taken from the
  YAML, for a group with each value of the variable, for a pull request, a run by hand and a scheduled run; the script
  with a fake `gh` for 1, 12, 14 and 15 used runners and for an error of the API, and against the live repository (6 s);
  the enforcement tests.
  Landed through the merge queue on 2026-12-07 as #1599 (6031c50b68, 24ce4938a6, 9e01d12076 and d9b2a60cd2), and
  `MERGE_QUEUE_RUNNER` is `both` since 11:38 UTC. The first two full groups after that show both choices:
  - #1536 (2639556544, 11:44 to 11:59): 14.8 min. Other jobs used 9, 2 and 1 of the 20 runners of GitHub when the module,
    fingerprint and unit tests chose, so all three ran on GitHub, and none of their test jobs waited for a runner. The last
    fingerprint and protocol tests, on GitHub and on fw, ended within 1 min.
  - #1600 (95aebe9b7d, 12:03 to 12:25): 21.7 min. The module and unit tests ran on GitHub. Then the jobs of a pull request
    took all runners of GitHub, and 14 more jobs waited for one, so the fingerprint tests ran on fw.

  Both times agree with the estimates of 3.26 (13 to 16 min, and about 22 min). Before, a full group took 21.9 min on
  GitHub (median of 14 groups), and 37 to 62 min on fw (4 groups).
- [x] 27. Tests for a stacked pull request (3.27). The user chose the behavior on 2026-12-07. Checked locally: actionlint;
  the enforcement tests; the selection on the merge commit of the stacked #1532 (0 of 160 unit tests, 9 of 1261 protocol
  tests and 90 of 4726 fingerprint tests, with the new tests of the pull request below it); the baseline checkout on the
  merge commit of the stacked #1537 (the pins of the whole stack).
  Landed through the merge queue on 2026-12-07 as #1600 (a18cc0c6eb and 95aebe9b7d), 22 min after the queue step.
  Checked on GitHub with a pair of small pull requests, #1601 (PR1) and #1602 (PR2):
  - PR2 got the 9 test workflows and the enforcement tests 5 s after the push. They passed in 12 min. The change of a CI
    script selected the probe of each kind; the chart tests selected 45 of 236, because their map was older than #1536.
  - PR1 landed at 12:43:14 UTC, and the base of PR2 became `master` 2 s later. After 3 s more, the audit, sealing and
    attribution checks of PR2 started, and no test started again. After 34 s, GitHub said that PR2 can merge, without a
    push.
  - At 12:44, `master` got a change next to the lines of PR1, and PR2 got a conflict, because it still had the old commit of
    PR1. A rebase dropped this commit without a conflict (row 8 of the table).

After each step: measure again the time to green of a small pull request and of `master`, and
write the numbers here.

Measured on 2026-12-01, from the events of the merge queue and the check runs of the pull
requests: 9 pull requests landed with one entry each, 5 to 111 min after they entered the queue
(median 44 min), and #1502 needed 4 entries and 265 min (a timeout of its checks, apt, a removal
by hand). The required checks of a pull request took 12 to 57 min with free runners, and 114 to
149 min from 12:00 to 15:30 UTC, when 8 pull requests selected all fingerprint and statistical
tests with old maps (3.10). The fingerprint tests were the last check of 5 of 9 pull requests.

Measured on 2026-12-03, from the 58 pull requests that landed from 2026-11-23 to 2026-12-02 (from
the first run of the last head to the end of its last run, with the runs again): before the merge
queue, the checks of 35 pull requests were green after 33 min (median), and a maintainer merged by
hand. With the merge queue, the checks of 23 pull requests were green after 41.5 min (median), and
each pull request needed 5 to 128 min from the queue to the landing (median 52 min). So the time from
a push to the landing grew by the run of the group. The slow downloads of apt (3.14) and the single
statistical and chart jobs of a pull request (3.13) are the largest causes.

Measured on 2026-12-03 for #1569 (step 14), which changed only CI files: its checks ran all tests
(rule H6) from 12:31 to 13:07 (36 min, 284 runner minutes), and its group ran all tests again from 13:09
to the landing at 14:02 (53 min, more than 320 runner minutes). The jobs of the group waited 7 to 22
min for a runner, because the checks of #1570 and #1571 held 17 to 18 of the 20 runners. So the time
from the push to the landing was 91 min (3.15, 3.16).

Measured on 2026-12-03 for #1572 (step 16): its checks ran all tests (its map named opp_repl 1add703)
from 14:55 to 15:32 (37 min, 312 runner minutes), and its group from 15:33 to the landing at 16:32
(58.4 min). The last job of the group, a coverage split of the fingerprint tests, spent 40.0 min in
apt on the runner image without a snapshot and 13.1 min in its tests (step 14A). So the time from the
push to the landing was 96 min.

Measured on 2026-12-04 for #1579 (a log text in 3 handlers that no test runs, the test of the merge
queue): its checks took 13.2 min, from 12:59 to 13:12. Six kinds selected no test, the protocol kind
selected 3 (rule 4.3: their map runs did not end normally) and the chart kind 4 (rule R4, 3.22). The
aggregate jobs of the chart and protocol tests waited 6.5 and 8.4 min for a runner, so without the
waits the checks were green after about 7 min. The group ran from 13:46 to the landing at 14:07:54
(21.5 min, 3.20), and the chart map of the group was ready at 14:36 (3.21). The measurements and the
list of the other savings are in `/var/tmp/claude-mq-test/enhancements.md`.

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

### Step 6A

None of these commits changes a protocol, a model or a test. Each workflow change is checked
locally by its YAML and, where it has new shell logic, by a harness with a stub of `gh`; GitHub
runs the new `merge_group` paths only after the ruleset has the queue, so the first group after
the landing is their check on GitHub.

- **CT-6A-1** `plan: change: the facts of the merge queue, the design of step 6, and the use of the
  cores`. Files: `plan/pending/ci-turnaround.md`.
- **CT-6A-2** `build: change: the push check skips the branches of the merge queue`. Purpose: for a
  trivial change, the push check marks the required contexts green on the pushed commit; on the
  commit of a group, that would let the group land without its checks. Files: `check-push.yml`.
- **CT-6A-3** `build: add: a workflow reports the checks of the pull request for a merge group`.
  Purpose: `Mechanical audit`, `Baseline merge`, `Source seal policy` and `Attribution runs` judge
  the pull request itself in trusted workflows that never run its content; GitHub queues only a
  pull request on whose head they passed (round 3 of step 5), so the new workflow reports them as
  passed for the group. Files: `check-merge-group.yml`.
- **CT-6A-4** `build: change: the enforcement checker tests also run for a merge group`. Purpose:
  two pull requests can each pass the checker tests and fail together. Files:
  `enforcement-tests.yml`.
- **CT-6A-5** `build: change: the fingerprint, statistical and chart workflows run all tests for a
  merge group`. Purpose: the full run of these kinds before the push. Files: the three workflows
  (the trigger, and the files and commit messages of the group from the compare API in the job
  `changes`). Check: a harness of the new step with a stub of `gh` on a group with a document
  change, a source change, only a pin trailer and 300 files, and on a pull request.
- **CT-6A-6** `build: change: the opp kinds have aggregate checks and run all tests for a merge
  group`. Purpose: the full run of the six opp kinds before the push, with a required name for each
  kind. Files: the six workflows (`pull_request` without a test until step 8, `merge_group` with
  the full run, the aggregate job). Check: `check-required-contexts.sh` with the 14 checks of the
  new ruleset passes, also its check of the needs of the aggregate jobs.
- **CT-6A-7** `doc: change: a landing goes through the merge queue`. Purpose: the rules that
  describe the landing. Files: `pull-request.md` (PR-LAND-WAYS, PR-LAND-WAIT), `testing.md`
  (TR-CI-FULL-RUN), the list of the required checks in `doc/project/enforcement/README.md`, and
  `run-the-gates.md`. Check: the 641 enforcement tests, `check-seals.sh`, and
  `check-required-contexts.sh` with the new ruleset finds no difference to the README list.

A doc-only group still runs the six opp kinds in full, because they have no job `changes` yet;
step 8A gives them one.

### Step 6C

None of these commits changes a protocol, a model or a test.

- **CT-6C-1** `plan: change: the runs of the groups that are gone stop`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-6C-2** `build: add: a workflow cancels the runs of the groups that left the merge queue`.
  Purpose: the runs of a group that is gone free their runners for the current group. Files:
  `check-merge-queue-runs.yml`, `_scripts/github/cancel-old-group-runs.py`. Check: a harness with
  a fake of GitHub (each reason to keep a run, a run to cancel, a cancel that fails, a dry run, a
  list that fails) and with a stub of `gh` (404, another error, pages, the cancel call), and a dry
  run against GitHub with the group of #1502 (it keeps all 8 unfinished runs).
- **CT-6C-3** `build: fix: a new group of the same pull request cancels the fingerprint run of the
  old group`. Purpose: the fingerprint run of the new group does not wait for the run of a group
  that is gone. Files: `fingerprint-tests.yml`.

### Step 8A

None of these commits changes a protocol, a model or a test.

- **CT-8A-1** `plan: change: the facts and the design of step 8`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-8A-2** `build: change: a merge group without a relevant path passes the opp kinds at once`.
  Purpose: a group that changes only documents or plans does not wait for the full run of the six
  opp kinds. Files: the six workflows (the job `Paths that can change a result`, its need in the
  test job and in the aggregate job, the steps and the splits of the test job). Check: the YAML,
  `check-required-contexts.sh` with the 14 checks of the ruleset, and the harness of 8A.
- **CT-8A-3** `build: change: the opp and fingerprint tests skip a push that cannot change a
  result`. Purpose: the push runs of a trivial landing end green instead of cancelled, so that the
  badges stay green. Files: the job `changes` of the six opp workflows and of the fingerprint
  workflow (the files of a push and `is-trivial`), the step `Find the last full map` of the
  fingerprint workflow, `master_green.py` and its test (only the Linux build is cancelled),
  `check-master-green.yml`, the enforcement README and TR-CI-FULL-RUN. Check: the 641 enforcement
  tests and both harnesses of 8A.

### Step 8B

None of these commits changes a protocol, a model or a test.

- **CT-8B-1** `plan: change: the commits of step 8B`. Files: `plan/pending/ci-turnaround.md`.
- **CT-8B-2** `build: change: the search for a test map also takes the maps of the merge queue`.
  Purpose: the newest map of a kind can come from the run of a group. Files: `_scripts/github/get-test-map.sh`
  (the `merge_group` runs, sorted with the runs of master by their id). Check: the harness of
  `get-test-map.sh` and the query on GitHub.
- **CT-8B-3** `build: change: the full run of a group writes the maps of the opp kinds`. Purpose: a
  map of the unit, module, queueing, protocol and packet tests at each landing, for the pull
  request jobs of 8C (D12). Files: the five workflows (the job `Environment`, the coverage mode,
  the records and the build tables of a group, the job `Test map`, the needs of the aggregate
  job), TR-CI-SELECTION and TR-CI-FULL-RUN. Check: `check-required-contexts.sh` and the local run
  of the module jobs and of the job `Test map` in the CI image.

### Step 8D

None of these commits changes a protocol, a model or a test. The opp_repl commit a633a3b (4D)
is on the opp_repl branches `main` and `github_ci` since 2026-12-01.

- **CT-8D-1** `plan: change: the repair of the record folders of the map jobs`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-8D-2** `build: fix: a map job finds the records of a single split`. Purpose: the job
  `Test map` writes a map also when only one artifact of records exists. Files: the five opp
  workflows, `fingerprint-tests.yml`, `statistical-test-map.yml`. Check: a local run of the unit
  and module jobs in the CI image, with the `run` text of the workflow.

### Step 8C

None of these commits changes a protocol, a model or a test.

- **CT-8C-1** `plan: change: the commits of step 8C`. Files: `plan/pending/ci-turnaround.md`.
- **CT-8C-2** `build: change: a pull request runs the selected opp tests`. Purpose: a failure of
  the opp kinds shows on the pull request and not in the merge queue. Files: the six opp
  workflows (the job `Environment and test map`, the matrix of the used splits, the selection
  options of the run command, the concurrency group of a pull request, the validation tests on a
  pull request), `inet.opp` (`test_selection: ci_files` of each opp kind) and TR-CI-SELECTION.
  Check: `check-required-contexts.sh` and the local run of a pull request of the module tests.

### Step 9

None of these commits changes a protocol, a model or a test. The opp_repl commit a42b288 is on
the opp_repl branches `main` and `github_ci` since 2026-12-01.

- **CT-9-1** `plan: change: the commits of step 9`. Files: `plan/pending/ci-turnaround.md`.
- **CT-9-2** `build: change: the statistical and chart jobs print the true result of the
  selection`. Purpose: a job whose selection does not know its tests before the build says so,
  in place of "Selected 0 of null". Files: `statistical-tests.yml`, `chart-tests.yml`. Check:
  the `run` text of the step with three selections.
- **CT-9-3** `build: fix: the selection steps of the opp tests try each apt package more times`.
  Purpose: the 10 apt calls that 8C added get the retry option of 7A. Files: the five opp
  workflows. Check: no `sudo apt update` or `sudo apt install` without the option.

### Step 10

None of these commits changes a protocol, a model or a test.

- **CT-10-1** `plan: change: the facts and the commits of step 10`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-10-2** `build: change: the statistical job clones its baseline during the setup`.
  Purpose: about 1 min less in each statistical job that runs tests. Files:
  `statistical-tests.yml`. Check: a local run of the step "Select the tests", the old and the new
  text, in the CI image on 4 cores, and the test step of a group in a fresh workspace.
- **CT-10-3** `build: change: the log of a test run shows its phases`. Purpose: the facts for the
  time before the first test. Files: the 9 workflows of the required checks. Check: the local
  protocol split with the INFO level in the CI image.
- **CT-10-4** `build: fix: a change of the NED folders runs the fingerprint, statistical and chart
  tests`. Purpose: a change of `.nedfolders` or `.nedexclusions.default` can change the result of
  these tests, as of the opp kinds. Files: `fingerprint-tests.yml`, `statistical-tests.yml`,
  `chart-tests.yml`. Check: the patterns of the step with these files, the old and the new text.

### Step 11

None of these commits changes a protocol, a model or a test.

- **CT-11-1** `plan: change: the facts and the design of step 11`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-11-2** `build: fix: the statistical and chart runs after a landing skip a push that cannot
  change a result`. Purpose: a push such as a change of the Claude workflows takes no runner for
  the statistical and chart tests and their maps (TR-CI-FULL-RUN). Files: the new
  `_scripts/github/get-push-files.sh`, `statistical-tests.yml`, `chart-tests.yml`,
  `statistical-test-map.yml`, `chart-test-map.yml`. Check: the path steps of the four workflows
  for 5 commits of `master`.
- **CT-11-3** `build: change: the full run of a group writes the fingerprint map`. Purpose: a
  pull request selects with the map of the new `master` soon after each landing. Files:
  `fingerprint-tests.yml`, TR-CI-SELECTION and TR-CI-FULL-RUN. Check: the steps of the job
  `Environment and test map` of a group, and the conditions for each event.
- **CT-11-4** `build: change: the statistical and chart maps come from the merge queue`. Purpose:
  the statistical and chart maps start with the group, not after the landing. Files:
  `statistical-test-map.yml`, `chart-test-map.yml`, `get-push-files.sh` (the type of the
  update), TR-CI-FULL-RUN. Check: the step "Decide if the run records" for three groups and 4
  landings.

### Step 6B

None of these commits changes a protocol, a model or a test.

- **CT-6B-1** `plan: change: the facts and the design of step 6B`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-6B-2** `build: change: the Linux build saves the coverage ccache`. Purpose: the coverage
  jobs of the groups keep a warm ccache when the fingerprint push run stops. Files:
  `build-linux.yml`.
- **CT-6B-3** `build: change: the test workflows no longer run after a push to master`. Purpose:
  no second full run after each landing (285 to 446 runner minutes). Files: the six opp
  workflows, `fingerprint-tests.yml`, `statistical-tests.yml`, `chart-tests.yml`, the two map
  workflows (no `is-trivial`), TR-CI-SELECTION and `run-the-gates.md`.
- **CT-6B-4** `build: change: Master green retires`. Purpose: `master` is green at each landing
  through the queue, so no status waits for a full run after the push. Files:
  `check-master-green.yml`, `master_green.py`, `test_master_green.py`, `check-push.yml`,
  `test_required_contexts.py`, the enforcement README, `run-the-gates.md`, PR-LAND-WAIT and
  TR-CI-FULL-RUN.
- **CT-6B-5** `doc: change: the test badges show the group of the head of master`. Purpose: a
  badge that changes after each landing without a push run. Files: `README.md`.

### Step 12

None of these commits changes a protocol, a model or a test.

- **CT-12-1** `plan: change: the facts and the design of step 12`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-12-2** `build: change: a test job that has no test takes no runner`. Purpose: the test
  split of a kind without a selected test or without a relevant path does not wait for a runner.
  Files: the 9 test workflows (the job-level `if:` of the test job, the rule of the aggregate job).
  Check: the conditions and the rule of the aggregate job for a test, no test, and a failed or
  cancelled job.
- **CT-12-3** `build: change: the environment job of each kind reads the paths of the change`.
  Purpose: 8 jobs less for each update of a pull request and for each group. Files: the 8
  workflows with an environment job, and the texts that name the path job. Check: the path steps
  for the groups and the pull requests of 3.10 and 3.11, with the `run` text of the branch.

### Step 7

None of these commits changes a protocol, a model or a test.

- **CT-7-1** `plan: change: the facts and the design of step 7`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-7-2** `build: change: the Linux build saves the built omnetpp`. Purpose: the cache has the tree for
  the head of omnetpp and the current runner image. Files: `build-linux.yml` (a job that builds and saves
  the tree when the cache does not have it, a run each night). Check: the `run` text of the steps in a
  fresh workspace, and a run by hand on GitHub.
- **CT-7-3** `build: change: the jobs restore the built omnetpp`. Purpose: about 75 to 90 s less in each
  job that builds INET. Files: the jobs that configure and build omnetpp (the key from the omnetpp commit
  and the runner image, the restore of the tree, the fallback to the configuration and the build), the
  composite action that does it, and the script that configures omnetpp. Check: each changed job in a fresh workspace, with and
  without a tree, and a run by hand on GitHub.

### Step 13

None of these commits changes a protocol, a model or a test.

- **CT-13-1** `plan: change: the facts and the design of step 13`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-13-2** `build: change: the statistical jobs of a pull request run in the splits of the selection`.
  Purpose: a pull request that selects many statistical tests runs them in up to 3 splits, and one
  without a selected test starts no test job. Files: `statistical-tests.yml`. Check: the step "Select
  the tests" of the environment job in a fresh workspace, for a selection of all tests, of some tests
  and of no test; the conditions of the jobs.
- **CT-13-3** `build: change: the chart jobs of a pull request run in the splits of the selection`.
  Purpose: as CT-13-2, for the chart tests. Files: `chart-tests.yml`. Check: as CT-13-2.

### Step 14

None of these commits changes a protocol, a model or a test.

- **CT-14-1** `plan: change: the facts and the design of step 14`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-14-2** `build: change: the Linux build saves the packages of the jobs`. Purpose: the cache has
  the snapshot of the packages for the current runner image. Files: the composite action
  `.github/actions/packages`, the script `_scripts/github/install-packages.sh`, and `build-linux.yml`
  (the new job `packages` saves the snapshot, and the job `omnetpp` installs from it). Check: the
  script in fresh containers of the runner image, with and without a snapshot, and with a snapshot but
  without a network; a run by hand on GitHub.
- **CT-14-3** `build: change: the jobs of the opp kinds install the packages from the cache`. Purpose:
  no download of packages in the jobs of the fingerprint, module, packet, protocol, queueing, unit and
  validation tests. Files: these 7 workflows. Check: each changed job in a fresh workspace, with and
  without a snapshot.
- **CT-14-4** `build: change: the statistical and chart jobs install the packages from the cache`.
  Purpose: as CT-14-3, for the statistical and chart tests and their maps. Files:
  `statistical-tests.yml`, `chart-tests.yml`, `statistical-test-map.yml`, `chart-test-map.yml`. Check:
  as CT-14-3.
- **CT-14-5** `build: change: the other jobs install the packages from the cache`. Purpose: as
  CT-14-3, for the job `main` of `Build: Linux`, the baseline attribution, the coverage tests and the
  feature tests. Files: `build-linux.yml`, `check-baseline-attribution.yml`, `coverage-tests.yml`,
  `feature-tests.yml`. Check: as CT-14-3; the feature tests run only on GitHub.

### Step 16

None of these commits changes a protocol, a model or a test. Before the pull request: the push of
opp_repl 83c9db9, daece0e and 5185d46 to `main` and `github_ci`.

- **CT-16-1** `plan: change: the facts and the design of steps 15 and 16`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-16-2** `build: fix: a change of an action of the jobs runs their tests`. Purpose: a pull request
  or a group that changes only an action tests the kinds that use it. Files: the 8 test workflows, the
  2 map workflows and `validation-tests.yml`. Check: the path lists; the enforcement tests.
- **CT-16-3** `build: fix: the key of the omnetpp tree names the scripts that build the tree`. Purpose:
  a change of these scripts gives a new tree. Files: `_scripts/github/omnetpp-tree-key.sh`. Check: the
  key from two folders; after the landing, a run of `Build: Linux` on `master` by hand saves the tree of
  the new key.
- **CT-16-4** `build: change: a change of a CI file selects a probe of the jobs that use it`. Purpose:
  the checks of a CI change run a probe of the kinds that use the changed file. Files: `inet.opp`, the 8
  test workflows (the summary line), `doc/project/rule/testing.md` (TR-CI-SELECTION). Check: the local
  selection of step 16.

### Step 17

None of these commits changes a protocol, a model or a test.

- **CT-17-1** `plan: change: the facts and the design of step 17`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-17-2** `build: change: the full fingerprint run of a group has 8 coverage splits and 2 release
  splits`. Purpose: the longest fingerprint job of a group is about half as long. Files:
  `fingerprint-tests.yml`. Check: the matrix for each event and selection; the coverage splits of the
  map job; the first group after the landing writes a map from 8 records.
- **CT-17-3** `build: change: the full chart run of a group has 6 splits`. Purpose: the longest chart job
  of a group is about half as long. Files: `chart-tests.yml`. Check: the split count for each event;
  the first group after the landing.

### Step 14A

None of these commits changes a protocol, a model or a test.

- **CT-14A-1** `plan: change: the facts and the design of step 14A`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-14A-2** `build: change: the key of the omnetpp tree holds only the hash of the package list`.
  Purpose: a change of the way of the installation keeps the tree. Files: `install-packages.sh` (the
  command `list`), `omnetpp-tree-key.sh`. Check: the key from two folders, and the same key after a
  change of the installation.
- **CT-14A-3** `build: fix: a job on a runner image without a snapshot takes the snapshot of another
  image`. Purpose: no download from the mirror during a rollout of a runner image. Files:
  `install-packages.sh` (the key and the prefix), `.github/actions/packages/action.yml`. Check: the
  snapshot of each of two images in the other one; after the landing, a run of `Build: Linux` by hand
  and a group whose jobs on both images install from the snapshot.

### Step 14B

None of these commits changes a protocol, a model or a test.

- **CT-14B-1** `plan: change: the facts and the design of step 14B`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-14B-2** `build: fix: the attribution runs take the action packages from the merge of the pull
  request`. Purpose: a pull request whose base is older than the action passes the job. Files:
  `.github/actions/packages/action.yml`, `check-baseline-attribution.yml`. Check: the step `key` in
  both layouts; after the landing, the job on an older pull request with a baseline change.

### Step 18

None of these commits changes a protocol, a model or a test.

- **CT-18-1** `plan: change: the facts and the design of step 18`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-18-2** `build: change: the records job of the chart map runs in 3 splits`. Purpose: the map of
  a group is ready about 65 min after its start instead of 95 to 175 min. Files:
  `chart-test-map.yml`. Check: the number of splits for each opp_repl commit; the map for the run
  times of a full run; the records of all splits in the job `Test map`; after the landing, the first
  full map in 3 splits and the first update in 3 splits.

### Step 19

None of these commits changes a protocol, a model or a test.

- **CT-19-1** `plan: change: the facts and the design of step 19`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-19-2** `build: change: the jobs of a group run on the self-hosted runners of fw`. Purpose: the
  jobs of the pull requests cannot hold back a landing (3.19). Files: the 14 workflows that a group
  starts. Check: actionlint, and the first group on fw after `MERGE_QUEUE_RUNNER` is removed.

### Step 19A

None of these commits changes a protocol, a model or a test.

- **CT-19A-1** `plan: change: the first group on fw, and the facts of step 19A`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-19A-2** `build: fix: the jobs install gawk`. Purpose: the five tests that run `gawk` pass on a
  runner image without it (19A). Files: `_scripts/github/install-packages.sh`. Check: the queueing and
  module tests of the next group on fw.

### Step 20

None of these commits changes a protocol, a model or a test.

- **CT-20-1** `plan: change: the facts and the design of steps 20 to 23`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-20-2** `build: change: the map runs of a group wait for its required checks`. Purpose: the
  required jobs of a group get the runners before the map runs (3.20). Files:
  `statistical-test-map.yml`, `chart-test-map.yml`, `_scripts/github/wait-for-required-checks.sh`. Check: the wait in 4 cases (all required checks
  passed, one failed, the timeout, an event other than `merge_group`); the YAML; the enforcement tests;
  after the landing, the start of the `Records` jobs in the first group.
- **CT-20-3** `plan: change: the plan of the time from a push to green is done`, only if step 19 is
  checked. Files: `plan/pending/ci-turnaround.md` to `plan/done/ci-turnaround.md`, and the references
  to it in `.github/` and `_scripts/github/`. It did not land with step 20; CT-END-2 and CT-END-3 replace it.

### Step 24

None of these commits changes a protocol, a model or a test.

- **CT-24-1** `plan: change: the facts and the design of step 24`. Files: `plan/pending/ci-turnaround.md`.
- **CT-24-2** `build: change: the full protocol run of a group has 6 splits`. Purpose: the longest protocol job of a
  group is about 9 instead of 13 min. Files: `protocol-tests.yml`. Check: the outputs of the selection for each
  event; the records of 6 splits in the job `Test map`; the first group after the landing.
- **CT-24-3** `build: change: the full module run of a group has 3 splits`. Purpose: the longest module job of a group
  is about 8 instead of 11 min. Files: `module-tests.yml`. Check: as for CT-24-2.

### Step 25

None of these commits changes a protocol, a model or a test.

- **CT-25-1** `plan: change: the facts and the design of steps 25 and 26`. Files: `plan/pending/ci-turnaround.md`.
- **CT-25-2** `build: change: the map runs of a group take the runners of GitHub`. Purpose: the large runners of fw are
  free for the required jobs of a group (3.25). Files: `statistical-test-map.yml` and `chart-test-map.yml`. Check:
  actionlint; the enforcement tests; after the landing, the runners of the map jobs in the first group.

### Step 26

None of these commits changes a protocol, a model or a test.

- **CT-26-1** `build: change: the full chart and protocol runs of a group have 3 splits on fw`. Purpose: less setup on the
  4 large runners of fw. Files: `chart-tests.yml` and `protocol-tests.yml`. Check: the splits for each event and each value
  of the variable.
- **CT-26-2** `build: add: a script that selects the runners of the test jobs of a group`. Purpose: one place for the
  choice of the pool (3.26). Files: `_scripts/github/select-group-pool.sh`. Check: free and busy runners of GitHub, and an
  error of the API.
- **CT-26-3** `build: change: a group of the merge queue can use the runners of fw and of GitHub`. Purpose: a full group
  takes about 13 to 16 min with free runners of GitHub, and about 22 min without them. Files: `fingerprint-tests.yml`,
  `module-tests.yml` and `unit-tests.yml`. Check: actionlint; the outputs of the environment job for each pool; after the
  landing, the first groups with `both`.

### Step 27

None of these commits changes a protocol, a model or a test.

- **CT-27-1** `plan: change: the facts and the design of step 27`. Files: `plan/pending/ci-turnaround.md`.
- **CT-27-2** `build: change: a stacked pull request gets the incremental tests`. Purpose: the author of a pull request on
  top of another one sees the test results before the first one lands (3.27). Files: the 9 test workflows,
  `enforcement-tests.yml`, and TR-CI-SELECTION in `doc/project/rule/testing.md`. Check: actionlint; the enforcement
  tests; `check-required-contexts.sh`; the selection for an open stacked pull request.
- **CT-27-3** `build: change: the sealing and attribution checks start when the base becomes master`. Purpose: a stacked
  pull request can enter the queue after the first one landed, without a push. Files: `check-sealing.yml`,
  `check-baseline-attribution.yml`, and TR-REQ-REPORTS in `doc/project/rule/testing.md`. Check: as for CT-27-2.

### The end of the plan

None of these commits changes a protocol, a model or a test.

- **CT-END-1** `plan: change: step 15 is dropped, and the open points of steps 18, 21 and 22`. Files:
  `plan/pending/ci-turnaround.md`.
- **CT-END-2** `plan: location: move the plan of the time from a push to green to done`. Files:
  `plan/pending/ci-turnaround.md` to `plan/done/ci-turnaround.md`.
- **CT-END-3** `build: comment: the references to the CI turnaround plan name its new place`. Purpose: the comments of the
  workflows, actions and scripts name an existing file. Check: each changed line is a comment or the description
  of an action, and only the path in it changes; actionlint; `bash -n` on the scripts. The hash of two scripts is a part of
  the key of the omnetpp tree (3.16), so each job builds omnetpp (about 1.5 min more) until a run of `Build: Linux` on
  `master` saves the new tree. After the landing, a run by hand saves it.
