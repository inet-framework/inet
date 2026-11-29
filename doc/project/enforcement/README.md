# Enforcement

> **Kind:** reference · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [architecture.md](../rule/architecture.md), [naming.md](../rule/naming.md), [quality.md](../rule/quality.md), [planning.md](../rule/planning.md), [pull-request.md](../rule/pull-request.md), [release.md](../rule/release.md), [sealing.md](../rule/sealing.md)

The machinery that checks the rules. This document holds two things: the **tier ladder**, which every rule document cites, and the **gate inventory**, which lists the checks that really exist.

A rule that nothing checks is a hope. The goal of [AR-QUAL-ENFORCED](../rule/architecture.md#ar-qual-enforced) is to move every rule as far up the ladder as it can go.

## The tier ladder

Each rule is enforced at the strongest tier available to it. A rule states its own tier, on the last line of its section. This document does not repeat those tiers, because two copies drift.

| Tier | What happens |
| --- | --- |
| **T1** | **Will not build.** The compiler or the NED toolchain rejects it. |
| **T2** | **Fails a CI test.** A fingerprint, unit, module, statistical or validation test breaks. |
| **T3** | **A deterministic check flags it.** A linter, `featuretool`, a build matrix, or a script in this folder reports it in CI. |
| **T4** | **An agent reviewer flags it.** An LLM reviewer, run as a CI gate, judges the diff against the rule. This tier catches the *semantic* violations that no static rule can express: visualization logic in a protocol, a zero-time message used as a procedure call, prose that duplicates a NED declaration. It is what makes the judgment rules enforceable instead of merely hoped for, and it scales in a way human review does not. |
| **T5** | **A human decides.** Genuine design judgment and final sign-off. Is a fidelity level worth adding? Does this read as one system? |

T4 needs its own discipline, and [checklist/general.md](checklist/general.md) states it: **precision over recall**. The reviewer flags only a clear violation, asks a question only for a plausible rule conflict requiring human judgment, and never re-flags a deviation that a ledger already records. A noisy gate gets ignored, and an ignored gate enforces nothing.

## Implementation plan review

The draft [plan procedure](../guide/write-an-implementation-plan.md) includes a [review checklist](../guide/write-an-implementation-plan.md#review-checklist) for agent assessment at T4. Human approval belongs to T5 under [PLR-APPROVAL](../rule/planning.md#plr-approval). The draft [plan rules](../rule/planning.md) state when this process applies.

This is a manual review procedure. No automated gate checks plan approval. A successful document check establishes neither design quality nor human approval.

Current [series requirements](../rule/pull-request.md#pr-series-plan) and [protocol test requirements](../rule/testing.md#tr-plan-protocol) apply to plan content independently of draft approval. T4 review checks future commit entries, explicit test tasks, and reviewer documents with the necessary diagrams. No automated gate verifies these explanations or their technical correctness.

## The gate inventory

One row per check that exists. The table lists **machinery, not intent**, so it cannot drift from the rules: a row disappears when its check is deleted, and coverage is read from the side that can be measured.

| Gate | Tier | Runs | Covers |
| --- | --- | --- | --- |
| the C++ compiler and the NED toolchain | T1 | every build | the contract, composition, chunk, tag, signal, socket, queueing and lifecycle APIs |
| [check-architecture.sh](check-architecture.sh) | T3 | by hand; not yet in CI | `AR-ORG-DOMAINS`, `AR-ORG-VIS-SPLIT`, `AR-COM-SOCKETS`, and the source-level part of `AR-QUAL-DETERMINISM` |
| [check-cpp.sh](check-cpp.sh) | T3 | by hand; not yet in CI | the C++ half of `NR-*` and the bug and modernization rules of `QR-*`, through the root [`.clang-tidy`](../../../.clang-tidy) |
| [check-naming.sh](check-naming.sh) | T3 | by hand; not yet in CI | the path and asset half of `NR-*`: directory names, generated pairs, icon names, workflow names |
| [check-ned-msg-naming.py](check-ned-msg-naming.py) | T3 | by hand; not yet in CI | declaration-level `NR-*`: NED/MSG package and file/type agreement, casing, fields, signals/statistics, and gate names |
| [check-commits.sh](check-commits.sh) | T3 | pull-request CI and by hand | `PR-SPLIT-WHITESPACE`, `PR-SPLIT-MOVE`, `PR-SPLIT-BASELINE`, `PR-SERIES-ORDER`, `PR-SERIES-LINEAR`, `PR-MSG-SUBJECT`, `PR-MSG-FACTS`; notes for `PR-SPLIT-ONE-CHANGE` (through [fingerprint_moves.py](fingerprint_moves.py)), `PR-SPLIT-SIZE`, `PR-MSG-WRAP`, `PR-MSG-SUMMARY` (through [message_opening.py](message_opening.py)) and `PR-MSG-FACTS` |
| [check-pr-description.sh](check-pr-description.sh) | T3 | pull-request CI and by hand | notes for `PR-REQ-STORY` on one pull request description, through [check_pr_description.py](check_pr_description.py) and [message_opening.py](message_opening.py) |
| [check-interfaces.sh](check-interfaces.sh) | T3 | by hand; not yet in CI | the `I<Stem>` promise of `NR-CPP-TYPE` and `AR-ORG-CONTRACT-PURITY`: a C++ interface holds no implementation |
| [check-seals.sh](check-seals.sh) | T3 | by hand; not yet in CI | `SR-FLAG-PLACEMENT`, `SR-FLAG-COVERAGE`, and the generated index of [seal-list.md](../audit/seal-list.md) |
| [check-source-seals.sh](check-source-seals.sh) | T3 | pull-request CI and by hand | source-path `SR-*`: recursive and generated-file seal coverage from [seal-list.md](../audit/seal-list.md) |
| [checklist/general.md](checklist/general.md) | T4 | by an agent, on every change | the semantic project rules listed in the checklist |
| [checklist/ieee80211.md](checklist/ieee80211.md) | T4 | by an agent, on an 802.11 diff | `AR-WLAN-*` |
| the test suites | T2 | GitHub Actions test workflows | `TR-*`, `AR-QUAL-FINGERPRINT`, `AR-QUAL-DETERMINISM` |
| `inet_featuretool` | T3 | the feature workflow | `AR-EXT-FEATURES` |
| [check-series-builds.sh](check-series-builds.sh) | T2 | by hand; minutes per commit | `PR-SERIES-BUILDS` and `TR-CI-EVERY-COMMIT` in full — it compiles every commit of a range. The static gates beside it find a header, a parameter or a state field used early; only a compiler finds a method or a signal used early |
| [check-includes.sh](check-includes.sh) | T3 | pull-request CI and by hand | that every `#include "inet/…"` a commit writes resolves at that commit, or is a header that the build generates — a header that arrives later makes every commit before it fail to compile |
| [check-ned-params.sh](check-ned-params.sh) | T3 | pull-request CI and by hand | that every `par("x")` a commit reads in a C++ file under `src/` is declared by a NED in the tree at that commit — a read ahead of its declaration compiles and cannot run |
| [check-whatsnew.sh](check-whatsnew.sh) | T3 | pull-request CI and by hand | `RR-WHATSNEW-FILE` and `RR-MIGRATE-FILE`: no commit adds or changes an entry in the section of the version in development of `WHATSNEW`, no commit adds a section to the `index.rst` of the migration guide, and each release note file and migration section file that a commit touches has the folder, name and format of [doc/whatsnew/README.md](../../whatsnew/README.md), through [whatsnew.py](whatsnew.py) |
| [check-source-lines.sh](check-source-lines.sh) | T3 | pull-request CI and by hand | [TR-EXPECT-NO-LINE](../rule/testing.md#tr-expect-no-line): no checked section (`%contains`, `%equals`, their `not-` and `-regex` forms) of a `.test` file that a commit adds or changes holds a line number of a C++, MSG or NED file; a line of a file of the test itself is allowed; `--rev` checks all `.test` files of one commit, through [source_lines.py](source_lines.py) |
| [check-classification.sh](check-classification.sh) | T3 | pull-request CI and by hand | `CR-TAG-TRAILER` (a note for a commit authored before 2026-09-11, the day the rule entered the tree), `CR-TAG-FORM`, `CR-TAG-SUBJECT`, `CR-SCOPE-AREA`, `CR-DEPTH-ONE`, `CR-OBL-INERT`, and a note for each mixed direction under `CR-DEPTH-DIRECTION`; it also prints the commit breakdown through [commit_breakdown.py](commit_breakdown.py) |
| [check-baselines.sh](check-baselines.sh) | T3 | pull-request CI and by hand | the fingerprint store, and the statistical and chart baselines, which are in other repositories: `TR-BASELINE-PIN` (a pin trailer, or the `ref` of an older commit, names a full commit hash; the step of a pin moves forward over at most one commit that changes results, from the previous pin of the series or from the base of the baseline branch; and the commit is in the baseline repository), `TR-BASELINE-PROVENANCE` (the record of the baseline commit: the "Baseline changes:" list that [baseline_summary.py](baseline_summary.py) computes, in categories and size classes, with a reason on each line; for the fingerprint store, the list of [fingerprint_moves.py](fingerprint_moves.py) in the INET commit), `TR-BASELINE-PARENT` (each changed result file differs in a value), the form and the size limits of `TR-BASELINE-ATTRIBUTION`, also for a commit that changes fingerprint values, with its reduction after `Reduction:` in the message and one attribution for each INET commit, `PR-REQ-BASELINES` (with `--pr` or `--description-file`: the description names each commit that changes a baseline, with a summary), the pin half of `PR-SPLIT-BASELINE`, of `CR-OBL-BASELINE` and of `CR-OBL-INERT`. A result is a `.sca` file, or an image that a chart of an analysis file exports; a commit with no result, such as documentation media, needs no record; notes for a change above 30 lines and for tests that move in more than one way; through [check_baselines.py](check_baselines.py) and [baseline_pins.py](baseline_pins.py), which also writes new pin trailers into a series after a baseline commit changed (`retrail`), changes a series of the `ref` form into a series with pin trailers (`convert`), and writes new refs into an older series (`rebase`). It gets the baseline commits from the repository that `inet.opp` names at the base of the range, without the file contents that it does not read |
| [check-baseline-attribution.sh](check-baseline-attribution.sh) | T2 | pull-request CI, through [check-baseline-attribution.yml](../../../.github/workflows/check-baseline-attribution.yml), and by hand in a checkout for this purpose such as a copy of the CI job | `TR-BASELINE-ATTRIBUTION` and `TR-BASELINE-PARENT` by a run: for each commit with a pin trailer whose step changes results, or that changes fingerprint values, it runs the moved tests at the parent against the baseline of the parent, at the commit against its own baseline, and with the reduction of the `forward` or `reverse` form; the checkout command gets `--commit` with the commit whose baseline the run uses; a run that selects other tests than the moved tests fails; through [baseline_attribution.py](baseline_attribution.py). It checks out, builds and runs content of the range, so it runs on `pull_request` with a read-only token, never in the trusted pull-request workflow |
| [check-required-contexts.sh](check-required-contexts.sh) | T3 | pull-request CI and by hand | [TR-REQ-REPORTS](../rule/testing.md#tr-req-reports) and [TR-REQ-GREEN](../rule/testing.md#tr-req-green): each required context of the ruleset of `master` still reports on a pull request after the series. A violation for a series that renames or removes a required context, gives a required matrix job a job-level `if:`, or gives the workflow of a required job a path filter; a note for a new job-level `if:` on another required job, for a required context that nothing reports, and for a list below that differs from the ruleset. It computes the context names as GitHub does, with the matrix values, also from a simple expression of the event in a matrix value, and compares `master` with the head merged into `master`; it reads the workflows with PyYAML and the ruleset from `--required-file` or `gh api`, through [required_contexts.py](required_contexts.py) |
| [baseline_masters.py](baseline_masters.py) | T3 | after each push to `master`, through [check-baseline-masters.yml](../../../.github/workflows/check-baseline-masters.yml), and by hand; `check` in the pull-request CI and after each landing | the end of `TR-BASELINE-PIN`: the master branch of each baseline repository holds the baseline of INET `master`. It lands the steps of the cause commits after the newest mark, the oldest first, by a fast-forward when a step starts on the head of `master` and else by a rebase, with the deploy key of its repository, and adds one mark with a line `Baseline-Of:` for each landed cause commit and `Baseline-Pull-Request:` for each rebased pull request head. An overlap stops the landing at that commit and fails the job. It never forces a push. `check COMMIT --base BASE` gives the commit status `Baseline merge`: the baseline branch of each pin trailer has no merge, no file in common with `master` of the baseline repository since its base, and no conflict |
| [check-pull-request.sh](check-pull-request.sh) | T3 | pull-request CI and by hand | no rule of its own: it runs the nine series gates above over the range from the merge base to the head of one pull request (`check-required-contexts.sh` gets the range from `master`), with one exit status and a Markdown report, through [check_pull_request.py](check_pull_request.py) |
| [check-trivial-change.sh](check-trivial-change.sh) | T3 | after each push to a branch other than `master`, through [check-push.yml](../../../.github/workflows/check-push.yml), which marks the required contexts of a trivial change, and by hand | [PR-LAND-TRIVIAL](../rule/pull-request.md#pr-land-trivial): is the change of a branch trivial, so that it can go to `master` with no pull request ([PR-LAND-WAYS](../rule/pull-request.md#pr-land-ways))? Trivial: each changed file is an `.rst` or `.md` document without a seal unit, or a `.cc`, `.h` or `.ned` file with a change of comments only that keeps each line of code on its line; no pin trailer; no sealed source path; and the gates of `check-pull-request.sh` pass, without the description. Its lexer knows C++ strings, character literals, raw strings, digit separators and a line comment that a backslash continues, and NED property values, through [trivial_change.py](trivial_change.py) |
| [master_green.py](master_green.py) | T3 | after each push to `master`, at the end of each workflow of the full run, and at each event of a pull request, through [check-master-green.yml](../../../.github/workflows/check-master-green.yml); in the push check; and by hand | [PR-LAND-WAIT](../rule/pull-request.md#pr-land-wait) and [TR-CI-FULL-RUN](../rule/testing.md#tr-ci-full-run): the commit status `Master green`, green only when the full run of the head of `master` is finished and green. The full run is the newest attempt of the ten workflows `Check: baseline masters`, `Test: unit`, `module`, `queueing`, `protocol`, `packet`, `validation`, `fingerprint`, `statistical` and `chart`, from a push or a `workflow_run`; the job `Test map` (V4, V5) does not count, and a cancelled run is red. It posts on the open pull requests only when the state changes; for a red state it names the commits of omnetpp and opp_repl of the run and of the newest green commit. For a trivial landing, the job `Landing` marks the head with the status `Trivial landing`, cancels its opp tests, fingerprint tests and Linux build, and the statistical and chart tests skip; `Master green` follows the head before the push |

The pull-request [enforcement-tests workflow](../../../.github/workflows/enforcement-tests.yml) runs the checker regressions without privileged credentials. The trusted [sealing workflow](../../../.github/workflows/check-sealing.yml) runs base-branch checker code over the exact pull-request head and routes sealed hits through protected approval. The trusted [pull-request workflow](../../../.github/workflows/check-pull-request.yml) runs the series gates in the same way, through `check-pull-request.sh`, when a pull request to `master` opens, gets a push, or gets a new description; its report is on the run page of the check. The tree gates above — `check-architecture.sh`, `check-cpp.sh`, `check-naming.sh`, `check-ned-msg-naming.py`, `check-interfaces.sh` and `check-seals.sh` — are still by hand; a person must remember to run them, which is the weakest form of every rule they cover. Most of them find old violations on `master`, so in CI they must compare the head with the merge base, and fail only on a new finding.

A pull request without activity gets no event. To audit the pull requests that exist, start the pull-request workflow by hand, with a list of numbers or with `open` for every open pull request to `master`: `gh workflow run check-pull-request.yml -f pull-requests=open`. That run posts a commit status on each head, with a link to the run, and the run page holds every report. Do it again after a gate changes on `master`, because an existing pull request keeps its old result until its next push.

The statistical and chart tests run on each pull request in the same way, but only after a push. To test the pull requests that exist, start each test workflow by hand with the number of one pull request: the run tests the merge of the pull request with `master` and posts the commit status `Test: statistical (sweep)` or `Test: chart (sweep)` on its head. A loop over the open pull requests is the sweep:

```bash
for n in $(gh pr list --repo inet-framework/inet --base master --state open --limit 1000 --json number --jq '.[].number'); do
  gh workflow run statistical-tests.yml --repo inet-framework/inet -f pull-request=$n
  gh workflow run chart-tests.yml --repo inet-framework/inet -f pull-request=$n
done
```

## How to run them

```bash
# from the repository root
doc/project/enforcement/check-architecture.sh              # the whole tree
doc/project/enforcement/check-architecture.sh src/inet/common/packet   # one subtree
doc/project/enforcement/check-cpp.sh src/inet/linklayer/ethernet
doc/project/enforcement/check-naming.sh --base origin/master  # final branch check
doc/project/enforcement/check-naming.sh src/inet/linklayer    # complete subtree audit
python3 doc/project/enforcement/check-ned-msg-naming.py       # working-tree declarations
python3 doc/project/enforcement/check-ned-msg-naming.py --staged
python3 doc/project/enforcement/check-ned-msg-naming.py --base origin/master
doc/project/enforcement/check-commits.sh origin/master..HEAD
doc/project/enforcement/check-pr-description.sh --pr <n> --range origin/master..refs/pr/<n>
doc/project/enforcement/check-pull-request.sh --base origin/master --head refs/pr/<n> --pr <n>  # the nine series gates
doc/project/enforcement/check-baselines.sh origin/master..HEAD          # the pins and the baseline records
doc/project/enforcement/check-required-contexts.sh origin/master..HEAD # each required context still reports
doc/project/enforcement/check-trivial-change.sh --base origin/master   # can the branch go to master with no pull request?
python3 doc/project/enforcement/master_green.py state                # the state of the full run of the head of master
doc/project/enforcement/check-baselines.sh origin/master..HEAD --baseline-repository statistical=statistics --baseline-repository chart=media  # with local clones, before a push
python3 doc/project/enforcement/baseline_summary.py statistics          # the "Baseline changes:" list of the staged baseline change
python3 doc/project/enforcement/fingerprint_moves.py --list <(git show HEAD:tests/fingerprint/store.json) tests/fingerprint/store.json  # the list of the staged fingerprints
python3 doc/project/enforcement/baseline_pins.py retrail origin/master  # write new pin trailers into the series, after a baseline commit changed
python3 doc/project/enforcement/baseline_pins.py convert origin/master  # make a series of the ref form again with pin trailers
python3 doc/project/enforcement/baseline_masters.py check HEAD --base origin/master  # can the baseline branches land with no overlap?
doc/project/enforcement/check-baseline-attribution.sh plan origin/master..HEAD  # the runs that prove each attribution
doc/project/enforcement/check-baseline-attribution.sh run origin/master..HEAD   # do them, only in a checkout for this purpose
python3 doc/project/enforcement/baseline_masters.py origin/master       # does each baseline master hold the baseline of INET master?
doc/project/enforcement/check-interfaces.sh                # every I<Stem> class holds no body
doc/project/enforcement/check-source-seals.sh --diff       # changed source paths against seals
doc/project/enforcement/check-source-seals.sh --base origin/master  # committed branch paths
doc/project/enforcement/check-source-seals.sh --base <base-sha> --head <head-sha>
doc/project/enforcement/check-source-seals.sh src/inet/foo/Foo.cc
doc/project/enforcement/check-seals.sh                    # document flags and generated index
doc/project/enforcement/check-seals.sh --write            # check and rewrite the index
python3 -m unittest discover -s doc/project/enforcement -p 'test_*.py'
```

The NED/MSG checker is diff-focused by default: it checks added, copied, renamed, and untracked files completely, and checks only added lines in modified files. `--staged` reads the index. `--base <ref>` compares the merge base of `<ref>` and `HEAD` with the committed `HEAD` tree; use it for the final branch check. Explicit `.ned`/`.msg` files and directories are scanned completely, and `--scope src/inet/<path>` restricts a diff mode without including sibling subtrees. The naming wrapper selects branch mode for `--base` and a complete recursive declaration scan for an explicit subtree. The source-seal gate defaults to the working-tree diff when no option is supplied; use `--staged` or explicit source paths as needed. Its `--base <ref>` mode checks the committed branch from `merge-base(<ref>, HEAD)` and reads the seal registry from that merge base, so removing a seal inside the branch cannot hide a source change. `--head <ref>` lets trusted base-branch workflow code inspect another exact commit without checking it out. The protected workflow alone adds `--ci-approved` after its required reviewer approves that base/head range; pull-request content must never supply the option. `check-seals.sh` checks document flags, while `check-source-seals.sh` checks paths under `src/inet/`. These gates return `2` for invalid usage or a missing canonical input; do not substitute a skill-package copy when a canonical gate is unavailable.

The repository environment named `sealed-source-change` is part of that fail-closed path. Configure required reviewers, prevent self-review and administrator bypass, and set its environment variable `SEALED_SOURCE_APPROVAL` to `granted`. Without that exact variable the approval job fails even if an unprotected environment was created accidentally. Require `check-sealing.yml` itself through an organization ruleset's **Require workflows to pass before merging** rule, pinned to the trusted base branch. A name-only required status is not the authority, because another pull-request workflow can emit the same job name.

[guide/run-the-gates.md](../guide/run-the-gates.md) says which of them to run before a push, and in which order.

## Required checks of master

The ruleset `master: required checks` of GitHub is the source; this list is its copy for the reader, and `check-required-contexts.sh` gives a note when the two differ. A pull request into `master` can merge only when each of these contexts is green:

- `Mechanical audit`
- `Baseline merge`
- `Attribution runs`
- `statistical-tests (release)`
- `chart-tests (release)`
- `fingerprint-tests (debug, 0)`
- `fingerprint-tests (debug, 1)`
- `fingerprint-tests (debug, 2)`
- `fingerprint-tests (debug, 3)`
- `fingerprint-tests (release, 0)`
- `fingerprint-tests (release, 1)`
- `fingerprint-tests (release, 2)`
- `fingerprint-tests (release, 3)`
- `Enforcement checker tests`
- `Source seal policy`
- `Master green`

The rules for a required job ([TR-REQ-REPORTS](../rule/testing.md#tr-req-reports)):

1. **It reports on each pull request.** Its workflow has no path filter in its pull request trigger. A job with a matrix has no job-level `if:`: GitHub reports a skipped matrix job under the name without the matrix values, so its context never reports. When the job has nothing to test, its steps skip and it reports green. A job-level `if:` on another job must be true for each event of a pull request, because a skipped job counts as passed.
2. **A rename lands with the ruleset.** A change that renames or removes a required job or a required commit status, or changes the matrix of a required job, needs a change of the ruleset by an admin at the same landing. Otherwise each pull request waits for ever.
3. **A new job becomes required after it reports.** It first lands and reports on pull requests; then an admin adds its context.
4. **The gate checks rules 1 and 2.** `check-required-contexts.sh` in the pull-request audit fails a series that breaks them.

## What belongs in this folder

**Only what a gate runs.** Heavy tooling stays in opp_repl, `python/inet/` and `_scripts/`; this folder holds the direct transcription of a numbered rule, plus the small script that reads it.

**No copies.** A tool file that must sit at the repository root sits at the root, and this folder cites it. The clang-tidy configuration is the case that taught the rule: clang-tidy finds its configuration by a walk up from the source file, so a copy staged under `doc/` was never read by anything. It now lives at [`/.clang-tidy`](../../../.clang-tidy) and covers two rule families at once — the C++ names of [naming.md](../rule/naming.md) and the bug and modernization checks of [quality.md](../rule/quality.md).

## Quality-attribute coverage

Which quality attributes each rule group serves, in the ISO/IEC 25010 vocabulary. The table is a review aid: a change that weakens a rule attacks the attributes on its row.

| Rule group | Quality attributes served |
|---|---|
| AR-ORG | Modularity, Analysability, Modifiability |
| AR-MOD | Modularity, Reusability, Modifiability; Fidelity = the performance against accuracy trade-off |
| AR-PKT | Compatibility and Interoperability, Correctness, Performance efficiency |
| AR-COM | Modularity, Extensibility, Interoperability |
| AR-LIFE | Reliability (recoverability), Testability |
| AR-QUEUE | Modularity, Reusability, Extensibility |
| AR-OBS | Analysability, Testability |
| AR-CFG | Configurability, Maintainability |
| AR-EXT | Extensibility, Modularity, Modifiability |
| AR-BUILD | Deployability, Portability, Reproducibility |
| AR-QUAL | Testability, Reliability, Analysability, and the governance dimension |
| NR, QR, DR | Analysability, Maintainability |
| TR | Testability, Reliability |
| PR, RR, SR | Maintainability, and the governance dimension |
