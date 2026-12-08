# The speed tests on the self-hosted runners of fw

## 1. The problem

No test sees a change that makes INET slower. INET has speed tests for this, but their workflow is disabled since
2024-11-28 (dec1b3fb74): the tests read the instruction counter of the CPU, and the runners of GitHub do not have it.
The runners of fw are machines of the project, so the rights for the counter can be set there.

The aim: each night, the speed tests of `master` run on fw, and a commit that changes the number of instructions of a
showcase by more than 3 % gives a failed run.

## 2. Facts (2026-12-07)

**The measurement.** `src/inet/common/SimulationCpuUsageMeasurer.cc` registers the option `--measure-cpu-usage`. It
counts the user-space instructions and cycles with `perf_event_open`, from the network initialization to the end of
the finish. `opp_run_speed_tests` of opp_repl compares the number of instructions with `tests/speed/store.json`, with a
limit of 10 %.

**The stability.** All 212 showcase simulations (run 0 of each config) in release mode, two passes, on a machine with
32 CPUs and 32 simulations at a time. One pass takes 45 s and 423 s of CPU time.

| Number | Median difference | Largest | Runs with more than 10 % |
|---|---|---|---|
| instructions | 0.000 % | 0.07 % | 0 |
| cycles | 5.6 % | 54 % | 58 |
| CPU time | 5.5 % | 52 % | 62 |

So the test needs no isolated CPU, no fixed frequency and no high priority, and other jobs on the machine do not
disturb it.

**The compiler.** In the CI image (ubuntu 26.04, clang 21), with all features, there are 222 runs, and two records differ
by at most 0.29 %. Against clang 23 on the same machine, the median difference is 0.5 %, but 9 of the 212 common runs
differ by more than 5 %, and `showcases/mobility/spatial` Spiral by 21 %.

**The stored baseline.** `tests/speed/store.json` has 208 entries of 2024-11. None of the 184 entries that can be
compared is within 10 %, 26 runs have no entry, 2 runs have an entry without numbers, and 22 entries are of runs that do
not exist now.

**The rights in a container.** Tested with rootless podman and the CI image:

| Start of the container | `perf_event_open` |
|---|---|
| default | not permitted: the default seccomp profile blocks it |
| `--cap-add=PERFMON` | not permitted |
| a copy of the default seccomp profile that also permits `perf_event_open` | works, also for a user without rights |
| `--security-opt seccomp=unconfined` | works, but it permits all system calls |

The sysctl `kernel.perf_event_paranoid` of the host also has an effect. It was 1 in these tests; the man page says that
2 is enough for a user-space measurement. The container cannot change it, because `/proc/sys` is read-only there. So the
line `echo 0 | sudo tee /proc/sys/kernel/perf_event_paranoid` of the old workflow has no use on fw.

**fw (2026-12-08).** fw is a real machine with Ubuntu 26.04, 16 cores and 32 threads. Each job runs in a new rootless
podman container, and the repository `omnetpp/fw-runner` holds its configuration. The sysctl was 4, and the containers
had the default seccomp profile, so both refused the counter.

## 3. Design

- **The workflow.** `speed-tests.yml` replaces `speed-tests.yml.disabled`. It runs each night on `master`
  (`37 3 * * *`, after the other nightly runs start) and by hand, with one job on `[self-hosted, linux, fw-large]`. The
  job uses the same steps as the statistical job: the cached omnetpp tree, the package snapshot, the shared ccache and
  opp_repl `github_ci`. A run in a fork does nothing.
- **The mode** is release, for the test and for the update, in `inet.opp`. The cached omnetpp tree has no profile mode,
  and release is the mode in which users run long simulations.
- **Not a required check.** Only jobs of `master` and of a group run on fw, never a job of a pull request (3.19 of
  `plan/done/ci-turnaround.md`). An author would see a failed speed test only in the merge queue, with no way to
  repeat it on GitHub. A nightly run has some commits to examine, and `bisect_speed_tests` of opp_repl finds the one.
- **The first step of the job checks the counter**, so that a runner without the rights gives one clear error and not
  212 failed simulations.
- **A run without an entry is an error.** A new showcase fails the next nightly run until a commit adds its entry. So
  the set stays complete.
- **The baseline** stays in `tests/speed/store.json`, and the run only tests: no step updates the file. The numbers
  depend on the compiler and on the libraries, so they come from the CI image, not from the system of a developer.

Not chosen:

- A job in each group of the merge queue. It takes one of the large runners in each landing, for a change that occurs
  seldom.
- A comparison of two builds, the commit and its parent, without a stored baseline. It needs two builds, and it does not
  see a slow growth over many commits.
- CPU time or cycles. They need a machine without other work, see section 2.

## 4. Steps

- [x] 1. The documentation. The general rules for repeatable measurements and the container settings are in
  `doc/speed_tests.md` of opp_repl (b9c2e7a on `main`). The INET part is #1611.
- [x] 2. The repairs of opp_repl, tested with the 212 showcases. On `main` and `github_ci` since 2026-12-07.
  - 33c7e1c: a run without an entry is an error of that run. Before, it stopped the whole command.
  - 275f3c6: the update stores nothing for a failed simulation. Before, it stored PASS without numbers.
  - b8a9dbb: a run has one entry, also after a new `sim_time_limit`, and KEEP does not change it.
  - 8cafd4f: the update builds the selected mode and uses the defaults of `inet.opp`. Before, it built profile and
    debug.
- [x] 3. The settings of fw: `setup.sh` of `omnetpp/fw-runner` sets `kernel.perf_event_paranoid` to 2, and it gives the
  runners the default seccomp profile with `perf_event_open` permitted (e59b161). On fw since 2026-12-08. Checked with
  `_scripts/github/check-instruction-counter.py` in a runner container.
- [x] 4. The result file of `opp_run_speed_tests --result-file` has the measured and the stored numbers, so that the runs
  on fw can be compared (opp_repl 0fae3a4, on `main` and `github_ci`).
- [x] 5. The baseline, recorded in the CI image, and the mode in `inet.opp`. Landed on 2026-12-08 with #1613
  (12ceb8b38a): 222 simulations, recorded at 966bec217b. Two records in the image differ by 0.008 % at most.
- [x] 6. The workflow and the badge in `README.md`. Landed with #1613 (1c7815c23f). No text of `doc/project/` names the
  test workflows one by one, so none changed. Checked with the steps of the job in the CI image: all tests pass, and a
  container without the right to use the counter stops at the first step.
- [x] 7. The first run on fw (2026-12-08, run 48040492846, by hand). The job took 95 s, and all 222 simulations passed.
  The largest difference from the stored numbers was 0.20 %, and the median 0.02 %. So the limit is now 3 %
  (`max_relative_error` in `inet.opp`). It is not smaller, because the commits between two records of the baseline, one
  day apart, changed one simulation by 1.7 %. The update used a fixed limit of 10 %; opp_repl dbdfb41 gives it the limit
  of the test.

Step 6 lands only after step 3, because a nightly run without the rights fails each night.
