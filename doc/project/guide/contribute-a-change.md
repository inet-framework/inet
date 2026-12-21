# Contribute a change

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [architecture.md](../rule/architecture.md), [quality.md](../rule/quality.md), [planning.md](../rule/planning.md), [testing.md](../rule/testing.md), [pull-request.md](../rule/pull-request.md), [sealing.md](../rule/sealing.md)

The nine steps from a task to a merged change. The rules work as a design map, not as a reading assignment: the question is not *does this patch look reasonable?* but **which contracts does this patch touch, what evidence establishes compliance, and what prevents a regression later?**

## 1. Scope

Name what the change touches: the domain, the contracts, the module composition, the packet content, the tags, the configuration surface, the observability, the build feature, and the test coverage. A change whose surface you cannot name is a change you cannot review.

## 2. Seals

If the change is under `src/inet/`, resolve the seals first. A path is sealed if it is listed in [audit/seal-list.md](../audit/seal-list.md) **or** lives under a listed folder. A sealed path needs explicit permission before anything else happens. See [sealing.md](../rule/sealing.md).

## 3. The rules that apply

Read only the sections that apply. [architecture.md](../rule/architecture.md) for the structure, [naming.md](../rule/naming.md) for every new or renamed artifact, [testing.md](../rule/testing.md) for what the change must ship with, and the domain document when the change is inside its subtrees — today [domain/ieee80211.md](../domain/ieee80211.md). Read both exception ledgers, so that a known deviation does not look like a finding.

## 4. The smallest surface

Apply [QR-DESIGN-MINIMAL](../rule/quality.md#qr-design-minimal) to design and code changes, including changes that need no separate plan.

For a task that calls for a plan, use [write-an-implementation-plan.md](write-an-implementation-plan.md) before implementation. The plan rules remain a draft. Their [approval rule](../rule/planning.md#plr-approval) applies when the maintainer accepts the policy or explicitly selects it for the task. The guide covers preparation, review, and approval in that order.

Apply the current [series requirement](../rule/pull-request.md#pr-series-plan) to every future commit in that plan. Apply [TR-PLAN-PROTOCOL](../rule/testing.md#tr-plan-protocol) to explicit protocol test tasks and reviewer documents for applicable commits. These content requirements do not activate the draft approval process.

Establish who owns which state before you edit. Then make the smallest change that satisfies the contracts, the ownership, the observability, the configuration, the determinism and the test rules.

## 5. The mechanisms that already exist

Build through the existing contracts, registries, signals, serializers, lifecycle APIs and feature descriptors before you invent a new mechanism. A new mechanism is a cost that every later model pays. Use [AR-EXT-REUSE](../rule/architecture.md#ar-ext-reuse) to justify any addition.

## 6. Validate in proportion to risk

When compiled INET source or generated-code inputs changed, build a fresh INET library in the mode the tests will load. Then run [enforcement/check-architecture.sh](../enforcement/check-architecture.sh), scoped to the touched subtree for focused work. Map changed paths, symbols and contracts to the directly related cases in the category that matches the claim, and invoke those cases through explicit filters. If no directly related case exists, report the coverage gap; an unfiltered broader suite does not fill it ([TR-FOCUSED-EVIDENCE](../rule/testing.md#tr-focused-evidence)).

Keep the working directory, exact build and test commands, build mode, configurations, runs and seeds, filters, exit statuses and artifact paths. Before a push, add the project-wide gates and both debug and release compilation checks. [run-the-gates.md](run-the-gates.md) gives the focused and before-push sequences without conflating them.

## 7. Reconcile, do not re-litigate

Record only a genuinely new deviation, as an `AV-*` row in [audit/architecture-exceptions.md](../audit/architecture-exceptions.md) or an `NV-*` row in [audit/naming-exceptions.md](../audit/naming-exceptions.md). A deviation that a ledger already holds is known, not a finding. A fingerprint baseline changes only with explicit approval and a reviewable explanation of its exact scope, cause and correctness — see [change-a-baseline.md](change-a-baseline.md). The same holds for a statistical and a chart baseline, which are in other repositories: the same guide says how their pin trailers, their records and their attributions work.

## 8. Submit a reviewable change

Divide the work into commits by concern: each part that can stand alone in a commit of its own, the whitespace and mechanical sweeps apart from the logic, the shared-component change before the model that needs it, the regenerated baselines inside the commit that moves them, and the pin trailer of a baseline in another repository in the message of that commit too. Keep the code that moves a baseline small, give its message the `Baseline changes:` list with a reason on each line, and summarize the baseline changes of the series in a section `Baseline changes` of the description ([change-a-baseline.md](change-a-baseline.md)). Start each message with the answers to the [reviewer's questions](../rule/pull-request.md#the-reviewers-questions), in proportion to the change. Every rule for this step is in [pull-request.md](../rule/pull-request.md).

A trivial change needs no pull request ([PR-LAND-TRIVIAL](../rule/pull-request.md#pr-land-trivial)). A change is trivial when each changed file is an `.rst` or `.md` document without a seal unit, the release notes `WHATSNEW`, or a `.cc`, `.h` or `.ned` file in which only comments change and each line of code stays on its line; when no commit has a pin trailer; when it touches no sealed source path; and when the gates of the audit pass. Push the branch to a branch other than `master`. The job `Push check` decides, and for a trivial change it marks the required checks on the head commit. Then push the same commit to `master`. If `master` moved, rebase the branch and push it again. Each other change goes through a pull request and "Rebase and merge". The commands are in [run-the-gates.md](run-the-gates.md#a-trivial-change).

## 9. Sealing last

Sealing is the terminal state of this pipeline, not a shortcut around it. A complete audit, with every deviation repaired or ledgered, comes before a seal is recorded. See [audit-a-subsystem.md](audit-a-subsystem.md).
