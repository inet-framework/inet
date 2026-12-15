# The build tables of the test maps in the map jobs

## 1. The problem

In a group of the merge queue, split 0 of six test workflows makes the build tables of the test map in its required
test job, after its tests. This takes 1.4 to 2.3 min on the runners of GitHub, and the required check of the workflow
waits for it. In 6 of the 7 full groups from 2026-12-09 to 2026-12-11, the longest required job was the unit tests
or split 0 of the module tests, both with this step (step 7 of `plan/done/test-run-outliers.md`).

The aim: the required jobs do not make the build tables, and each map still gets the same build tables.

## 2. Facts (2026-12-11)

**The workflows.** The jobs `unit-tests`, `module-tests` (split 0), `protocol-tests` (split 0), `packet-tests`,
`queueing-tests` and `fingerprint-tests` (coverage, split 0) run `opp_update_test_map --no-build --no-run` after their
tests in a group (`RECORDS` is true only for `merge_group`). It writes `build-tables.json.gz` into the records of the
split. The job `Test map` of the same workflow downloads the records of all splits and writes the map with
`--build-tables` from these records. The required check of each workflow is its job `result` (for example
`Unit tests`), which needs only `environment` and the test job. The queue does not wait for `Test map`.

**The time of the step** (from the job logs of the groups of #1635, #1639, #1640 and #1641):

| Runner | Jobs | Time of the step |
|---|---|---|
| ubuntu-latest | unit, module split 0, fingerprint coverage split 0 | 84 to 140 s |
| fw | protocol split 0, packet, queueing | 37 to 80 s |

In the group of #1635, the unit job ended at 8.8 min, and its step took 130 s. Split 0 of the module tests ended
2 min after the other two splits.

**The parts of the step** (`make_test_map_build_tables` of opp_repl, measured locally on 4 CPUs in the CI image, with
the coverage build of INET):

| Part | What it reads | Time |
|---|---|---|
| Function table | `llvm-cov export` of the binaries with any profile of the build | 5 s |
| Emitter table | `nm` of the 1773 object files | 13 s |
| Include table | the `.d` files of the build | 2.5 s |
| System include table | `clang -M` of each translation unit, with the options of the build | 52 s |
| NED type table | `opp_nedtool` of the NED files | 1 s |
| All | | 74 s |

**What the step needs.** The coverage build of INET (the binaries, the object files and the `.d` files), the source
tree, the compiler, and a profile: `update_test_map` merges all profiles of the pool of the project
(`coverage/profiles`) and gives the result to `llvm-cov export`. The `Test map` job already checks out INET, restores
the omnetpp tree, installs the packages, and configures omnetpp and INET. It does not build INET. With the ccache of
the coverage build, the build of INET took 22 s in the unit job of the group of #1635.

**The profile changes the function table** (found in the local check of step 1). `llvm-cov export` leaves out a
function if the profile has a record of the same name with another hash (with the merged profiles of the unit tests:
"134 functions have mismatched data"). The libINET build has a record with hash 0 for an inline function of a header
that no INET object file emits, and a unit test program that calls the function gives a record with the real hash.
So the old way lost 9 such INET functions (76090 instead of 76099), for example `inet::crc16_ibm_bitwise` in
`Checksum.h`. An empty profile lists all functions of the build. A record of a run names its functions by name
(`llvm-profdata show --all-functions`), without the hash, so the 9 functions get their runs in the map.

## 3. Design

The `Test map` job makes the build tables:

- Split 0 of the test job no longer runs `opp_update_test_map` in a group. Its records go to the artifact as now.
- The `Test map` job restores the ccache of the coverage build, builds omnetpp and INET in coverage mode
  (`_scripts/github/build-omnetpp.sh` and `build-inet.sh`, as the test job does), puts an empty profile into the
  profile pool (`llvm-profdata-<major version of clang> merge` of an empty text profile), and runs
  `opp_update_test_map` without `--build-tables`. opp_repl then makes the build tables from this build. No opp_repl
  change is necessary.
- The same change in the six workflows. The fingerprint job keeps the order of its test job: `opp_nedtool` in release
  mode first, then the coverage build.

The first version of this design copied the profile of one run of split 0 into the records. It gave the same 76099
functions in the local check, but a run with a record of another hash can lose a function again, so the empty
profile replaced it.

The effect: each required job that made the tables ends 0.6 to 2.3 min earlier; the longest one is then the unit
tests at about 6.6 instead of 8.8 min. Each `Test map` job takes the time of the step and about 1 min more for the
ccache and the build, outside the required checks. So a group uses about 6 to 9 runner minutes more, and its maps are
ready about 2 to 3 min later. The merge of the profiles also becomes shorter: split 0 merged all profiles of its runs,
and the `Test map` job merges one empty profile.

**The check.** The same build, made again from the same ccache, gives the same emitter, include, system include and
NED type tables, and the function table gets the functions that the old way lost. Locally: in a fresh workspace in
the CI image, the steps of the new jobs in their order, and the build tables of both ways compared. On GitHub: the
maps of the first groups after the landing have the tables of the local check, and the selection of the next pull
requests works with them.

### 3.1 Not chosen

- Only the system include table in the `Test map` job (70 % of the time, no build needed): it needs an opp_repl
  change that splits the build tables, and it keeps 25 to 40 s in the required jobs.
- The tables in the background during the tests: the tests use all CPUs of the runner, so the tests become slower.
- One job of a group that makes the tables for all six workflows: the coverage builds of the six workflows are the
  same, so the group makes the same tables six times, but a job of one workflow cannot wait for an artifact of
  another workflow without polling.
- The unit tests in more splits: most of their 4.5 min is the build of 162 test programs; this is a separate change.

## 4. Steps

- [x] 1. The change of the six workflows (3), with the local check of the new `Test map` job and of the tables.
  Done 2026-12-11 (BTM-2). The local check ran in the CI image (`ghci-ci:26.04-coverage2`, clang 21.1.8), with
  omnetpp 58ffac80a2 and opp_repl 693d245, as the groups of 2026-12-11. Each job had its own fresh workspace at the
  path of the runners, and the step texts came from the workflow files and ran under `bash -e`, as on GitHub:
  - the new unit test job: 161 PASS, its records have no build tables;
  - the old way on a copy of the same records (the old block of split 0 and the old map command): the block took
    40 s;
  - the new unit `Test map` step: 64 s with all 2071 compilations from the ccache; the new fingerprint `Test map`
    step, with the records of the unit tests as its split 0: 95 s;
  - the tables of the two new maps are the same. Against the old way, the emitter (27129 functions, compared by
    name), include (1773 translation units), system include and NED type tables (2008 types) are the same, and the
    function table has the 9 lost functions more and no function less. The maps differ only in the files of the 4
    headers of these functions (`Checksum.h`, `CanvasProjection.h`, `PcapngWriter.h`, `Ieee80211ModeSet.h`) and in
    the date of the header;
  - actionlint 1.7.12 (without shellcheck) and the 626 enforcement tests pass.
- [x] 2. The measurement in the first full groups: the length of the required jobs, of the groups and of the
  `Test map` jobs, and the build tables of the new maps.
  Done 2026-12-15 (BTM-5), with the 7 full groups before the landing (#1629 to #1641) and the first 11 full groups after
  it (2026-12-11 to 2026-12-14). A full group is a group whose chart tests ran longer than 3 min. The scripts and the
  data are in `/var/tmp/claude-speed/mcc/`, outside git.

  | Median in minutes | Before | After |
  |---|---|---|
  | `unit-tests` | 6.9 | 4.9 |
  | `module-tests`, split 0 | 7.6 | 4.7 |
  | `module-tests`, the slowest split | 7.6 | 5.8 |
  | `protocol-tests`, split 0 | 4.8 | 4.1 |
  | `packet-tests` | 2.8 | 1.1 |
  | `queueing-tests` | 2.2 | 1.7 |
  | `fingerprint-tests`, coverage split 0 | 6.2 | 4.0 |
  | The group, from its creation to the end of its last required job | 9.8 | 9.0 |
  | The `Test map` jobs of the six workflows together | 7.7 | 18.4 |

  - The groups after the landing take 7.4 to 14.0 min. In the three longest (#1660, #1581 and #1584, 12.2 to 14.0 min),
    all test jobs ran on fw.
  - The group gets shorter by less than its jobs. In 9 of the 11 groups (3 of 7 before), the last test job started 4 to
    9 min after the creation of the group, in 8 of them on one of the 8 runners of fw. The wait for a runner is the new
    limit of a group.
  - The maps: all 78 `Test map` jobs of the 14 groups since the landing that ran passed, and all maps of one commit
    have the same number of functions (76099, 76157 or 76182).
  - In 13 of the 78 maps, the functions of one generated `_m.cc` file differ from the other maps of the same commit. The
    cause is not this change: `opp_msgtool` reads a value that it never set (`ClassInfo::isEditable` of an enum), so
    0.3 to 0.4 % of its runs on a message file with an enum field give another output. The repair is
    omnetpp #1553, which waits for a decision of the OMNeT++ project.

The plan closed on 2026-12-15, after step 2. Its one open point is omnetpp #1553: until an omnetpp with a repair comes
into the CI, the map of a kind can have another function list for one `_m.cc` file now and then.

## 5. Commits

None of these commits changes a test, a model or a baseline.

- **BTM-1** `plan: add: the build tables of the test maps in the map jobs`. Files:
  `plan/pending/build-tables-in-map-jobs.md`.
- **BTM-2** `build: change: the Test map jobs make the build tables of the test maps`. Files:
  `.github/workflows/unit-tests.yml`, `module-tests.yml`, `protocol-tests.yml`, `packet-tests.yml`,
  `queueing-tests.yml` and `fingerprint-tests.yml`. Check: actionlint, the local check of 3, and the enforcement tests.
- **BTM-3** `plan: change: step 1 of the build tables in the map jobs is done`. Files:
  `plan/pending/build-tables-in-map-jobs.md`: step 1, the facts of the local check, and the empty profile.
- **BTM-4** `plan: fix: the lengths of the groups in the plan of the shorter outlier runs`. Files:
  `plan/done/test-run-outliers.md`: the first version of the table of its step 7 also counted the `Test map` jobs.
- **BTM-5** `plan: change: the measurement of the build tables in the map jobs`. Files:
  `plan/pending/build-tables-in-map-jobs.md`: step 2.
- **BTM-6** `plan: location: move the plan of the build tables in the map jobs to done`. Files:
  `plan/done/build-tables-in-map-jobs.md`, with no change of its text.
- **BTM-7** `build: change: the comments of the Test map jobs name the plan in plan/done`. Files: the six workflows of
  BTM-2, only comments.
