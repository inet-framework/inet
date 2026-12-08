# Retain AIS RATDMA candidates and account for committed reuse

**Revision 6 · 2026-12-08.** Change group `ais-ratdma`. The starting implementation is traced at `9d2e05b801080d17ecd0368a27a19eb72ba04579`, which has the same AIS production source as the originally reviewed revision [`bcd062326e4286a6fa54dcdc8b56fb64a8df7632`](https://github.com/mgonzalezlopezudc/inet/commit/bcd062326e4286a6fa54dcdc8b56fb64a8df7632). The reproduction and changed outcomes are in the [verification record](../../doc/project/evidence/model/ais/results.md#ratdma-and-message-8).

## Current behavior and acceptance

Unannounced Class A and Class B SO static reports and configured shore commands can enter RATDMA from `AisMac::scheduleReport()`. The initial `selectSlot()` call returns the ordered candidates, after supplementing with intentionally reusable opportunities when fewer than four are free. The MAC schedules the first candidate and initializes its probability from the set size. At every attempt, `attemptRandomAccess()` runs the whole selection again over the remaining interval. With initial free candidates 100, 110, 120 and 130 and reusable slot 140, rejection at 100 schedules slot 110. On entry to the attempt at 110 the existing path sees three free candidates and adds 140 before the probability decision. The intended cycle retains 110, 120 and 130 because three candidates plus one rejected attempt still make four.

In the starting implementation, the direct selection branch of `selectSlot()` writes `reusedUntil` using the selected candidate's peers. The RATDMA candidate branch returns slot numbers and its transmit path has no corresponding commitment write. The radio fixture confirmed that a peer could be reused again before expiry. [Verification record](../../doc/project/evidence/model/ais/results.md#ratdma-and-message-8)

Accept the change when ordinary probability rejection retains the remaining candidates, allocation changes remove or replenish candidates only where required, and a successful intentional reuse excludes each relevant peer for one frame. SOTDMA, ITDMA, FATDMA and CSTDMA keep their access algorithms. A later direct selection that consults the shared `reusedUntil` map can now see an earlier RATDMA commitment and choose a different slot. Message 8 will consume the corrected service in a [separate plan](ais-binary8.md).

## Standards interpretation and model conventions

A2-3.3.4.2.1 specifies p-persistent access within a 150-slot selection interval and replenishment when `C + R < 4`. Figure 10 shows `C + R > 4` on its replenishment branch. Follow the prose. `C` counts remaining candidates and `R` counts unsuccessful probability decisions. Candidate loss reduces `C` alone. Rejection reduces `C` and increases `R`. Keep the original search end, including any earlier bound already applied by the caller. A2-4.4.1 requires a one-frame exclusion of a station subjected to intentional reuse. [ITU-R M.1371-6, PDF pp. 33–35 and 57–58](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.1371-6-202602-I%21%21PDF-E.pdf#page=33)

Start with `p = 1 / C` for a nonempty set. Table 14 defines the increment from the candidate count, while Figure 10 lists the probability update before the decrement. Preserve INET's post-removal denominator: after rejection, add `(1 - p) / C` if candidates remain. On entry to an attempt with a single eligible candidate after any replenishment, use probability one and omit the RNG draw. With four initial candidates and no losses, the conditional probabilities are 25%, 50%, 75% and 100%. The corresponding unconditional probabilities are 25%, 37.5%, 28.125% and 9.375%. The rule is independent of slot classification, and the resulting temporal distribution is nonuniform despite A2-3.3.1.2's equal-probability wording. The denominator, final-candidate override and existing slot-classification limitations remain explicit model choices. [ITU-R M.1371-6, PDF pp. 29–30 and 34–35](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.1371-6-202602-I%21%21PDF-E.pdf#page=29)

Uniform sequential selection would use conditional probabilities of 1/4, 1/3, 1/2 and 1. Changing the probability algorithm would require a separate protocol-model decision. The classifier also treats an allocation marked as shore as unavailable even when its source is beyond 120 NM. A2-3.1.6 counts distant reservations as free. The fixtures below use mobile allocations for the distance control.

## Production design

Add concrete `AisRatdmaState.{h,cc}` under [the AIS link layer](../../src/inet/linklayer/ais). Move the RATDMA-specific candidate-cycle state out of `AisMac`. The value owns an ordered vector of unique absolute slots, the fixed end slot, the rejection count and probability. Derive `C` from the vector. The value initializes and clears cycles, removes lost candidates, updates probability on rejection, computes the replenishment deficit and inserts valid supplied candidates. Its production rules can be tested without a radio or scheduler. `AisMac` owns the slot map, peer directory, channel, span, RNG, scheduler and transmission. Use the front of the vector for the next RATDMA event. The existing MAC transmit slot can be set when an opportunity is chosen for transmission.

Extract the single-candidate classification from `selectSlot()`. Reuse it for initial construction, individual eligibility checks and replenishment. Existing consumers keep all initially free candidates and may start below four when supplementation falls short. An eligible candidate survives a priority change elsewhere in the interval. When `4 - C - R` is positive, search for additions strictly after the current slot and within the original end. A retained current-slot candidate can still be attempted if its event is pending. A rejected slot cannot return because it is current or past. Add free slots first, then eligible reuse slots in existing priority and distance order, with chronological ties. Skip slots already retained. Replenishment leaves the current probability intact. If no candidates survive and the search finds none, use the existing unsuccessful completion path. The earlier discovery of exhaustion can move that completion earlier than in the parent.

After a receive event changes an allocation or a peer's reported position, revalidate affected retained candidates on both channels and across the full report span. At an attempt, use the station's current position for distance-dependent eligibility. If its motion has changed those classifications, remove ineligible retained slots before computing the count for the decision. Classify the due slot before the draw and carry its result into final validation in the same event. Keep the existing final transmit guards.

Bound revalidation to the active candidate set and replenish only a deficit. If the earliest candidate changes, move the existing scheduler event to its new slot. If none remain after replenishment, complete unsuccessfully. Receive completions and access decisions keep their existing event priorities.

For example, four initial candidates give `(C, R) = (4, 0)`. One rejection gives `(3, 1)` and needs no addition. Losing a candidate to a received allocation then gives `(2, 1)` and calls for one addition. After adding it and rejecting the next candidate, `(C, R) = (2, 2)` and replenishment is unnecessary. The existing scheduler and retained candidate set establish the cycle's lifetime.

```mermaid
flowchart TD
    Init["Build initial candidate set"] -->|Candidate found| Try["Revalidate earliest candidate"]
    Init -->|Empty| Clear["Clear state and resume ordinary planning"]
    Try -->|Unavailable| Loss["Remove candidate"]
    Try -->|Eligible| Draw{"Probability decision"}
    Draw -->|Rejected| Reject["Remove candidate, increment R and update p"]
    Draw -->|Accepted| Send["Final validation and radio submission"]
    Loss --> Fill["Add up to max(0, 4 - C - R) within the original interval"]
    Reject --> Fill
    Fill -->|Candidate remains| Try
    Fill -->|Exhausted| Clear
    Send -->|Committed| Reuse["Record actual reuse"]
    Send -->|Unsuccessful| Clear
    Reuse --> Clear
```

R03 takes peer identities from the bands classified available in the final candidate. For Rule 1 that is the opposite band. Rule 4 uses a free slot on the selected band and commits no reuse on the unavailable opposite band. Allocations classified free by distance contribute no peer identity.

After `tryTransmit()` succeeds, set each participating peer's expiry to its last reused absolute slot in the burst plus `AIS_SLOTS_PER_FRAME`. For a one-slot burst this is the transmit slot plus 2250. For a two-slot Message 5, use the actual slot occupied by each peer. This anchors the one-frame model interval to the allocation that was reused. During RATDMA lookahead, compare each constituent allocation's slot with that peer's expiry. Slots strictly before expiry are excluded and the expiry slot itself is eligible for reuse. Direct selection keeps its current comparison with the simulation slot. Candidate collection, loss, rejection and failed submission make no commitment.

Use the cancellation boundaries already reached through `schedulePlan()`, `deferReport()`, `transmitReport()`, `updateSynchronization()`, `updateRegion()`, assignment handling and lifecycle handlers. Clear the cycle on completion, exhaustion, a command-channel change, invalidating clock or frequency changes, assignment cancellation, stop or crash. Restart begins with an empty cycle.

## Commit series

### R01 — `doc: add: record AIS RATDMA discrepancies and verification plan`

Pin the actual implementation parent and inventory the matching existing baseline. Run scratch fixtures for the R02 and R03 scenarios on that revision. For R03 use the same event sequence but record the actual initial and later candidate sets, since R02 itself changes their membership. Record the command, mode, seed, decoded announcements, candidate sets, RF observations and outcome in the [AIS model results](../../doc/project/evidence/model/ais/results.md), and update this plan with any fixture corrections. Existing AIS static-report, shore-command and intentional-reuse tests cover related behavior. No existing test identified so far asserts either failing sequence. R01 changes only the plan and evidence ledger. Classify failing comparisons under the [standard-test guide](../../doc/project/guide/derive-tests-from-a-standard.md) before any expected-failure declaration.

### R02 — `ais: fix: retain RATDMA candidate-cycle state`

After R01 reproduces candidate reconstruction, implement candidate state, classification reuse and lifecycle handling in `AisRatdmaState.{h,cc}` and `AisMac.{h,cc}`. Add `tests/protocol/ais/M13716AisRatdmaState.test`, `tests/protocol/ais/M13716AisRatdmaCandidateMaintenance.test` and reviewer document `tests/protocol/ais/ratdma-candidate-maintenance.md`.

- **Production value test.** Use the self-contained C++ fixture pattern in [the payload test](../../tests/protocol/ais/M13716AisPayloadEncoding.test) to exercise the actual type introduced in R02. Initialize four slots and reject three in order. Require `(C,R,p)` to progress from `(4,0,0.25)` through `(3,1,0.50)`, `(2,2,0.75)` and `(1,3,1.00)`. Check the unconditional probabilities above. Lose one or three candidates before rejection and expect one or three additions. Reject one and then lose one and expect one addition. Assert chronological uniqueness, preserved membership when the deficit is zero, fixed interval end, an empty last-candidate-loss case with no division by zero, and cleared state before the next cycle.
- **MAC and radio fixture.** Use a direct-UTC `AisBaseStation` (MMSI 1234500, `utcEpoch=0s`) with `Wgs84AnchoredGeographicCoordinateSystem` anchored at 52° N, 4.5° E and the existing threshold reception setup. Configure a Message 16 due at 132 s on AIS 1 with payload `40004b59103a2ca3a41e0000`. Set the advertised peer positions independently of RF geometry. Use the shore command and scripted ITDMA patterns in [ShoreAssignments](../../tests/protocol/ais/M13716AisShoreAssignments.test) and [IntentionalMobileSlotReuse](../../tests/protocol/ais/M13716AisIntentionalMobileSlotReuse.test).
- **Reservations and stimulus.** On AIS 1, keep slots 4951–4954 free, make slot 4955 reusable and block 4956–5100. Keep AIS 2 free during this interval. Use reusable MMSI 250000001 with a reported position 10 NM away and MMSI 250000002 with unavailable position for the blocked range. Advertise the latter in consecutive blocks of at most five slots. For announcement index `j`, transmit at absolute slot `a = 4700 + 3j`. A block starting at `b` uses ITDMA increment `b - a`, its span code and no keep flag. Confirm the announcement RF and decode, the selected command, the actual interval 4951–5100, initial membership and seed-driven rejection of slot 4951. Use the existing candidate observation and RNG configuration.
- **Parent and R02 comparison.** On entry to the attempt at 4952, require the parent fixture to expose 4955 in the collection and R02 to retain only 4952–4954. Use the existing candidate observation to capture initialization and actual membership changes on the changed path. Cross-check decisions against RF bursts.
- **Candidate loss and scheduler variants.** In a separate run, start with free slots 4951 and 4954–4956, a reusable 4953 and unavailable slots elsewhere in the interval. After rejecting 4951, receive an unavailable-position peer's scripted announcement in slot 4952 that targets 4954. The scripted injection can transmit in 4952 despite the station under test classifying it as unavailable. Confirm reception finishes before 4953. Require one addition, slot 4953, and movement of the existing attempt from 4954 to 4953. Keep the original end and test exhaustion by removing all remaining candidates in a run with no eligible replacement. For cancellation, use a mobile with a confirmed unannounced static-report RATDMA attempt. Deliver an effective Message 22 frequency change and, in a separate run, a synchronization correction to an indirect-UTC station before its next candidate. Verify the old event cannot transmit on the old frequency or clock and observe ordinary replanning. Use the existing [regional change](../../tests/protocol/ais/M13716AisMessage22Regions.test) and [synchronization source](../../tests/protocol/ais/M13716AisSynchronizationSourceSelection.test) fixtures for the control messages.

### R03 — `ais: fix: account for committed RATDMA slot reuse`

After R02, update `AisMac.{h,cc}` to record reuse at successful submission. Add `tests/protocol/ais/M13716AisRatdmaIntentionalReuse.test` and reviewer document `tests/protocol/ais/ratdma-intentional-reuse.md`.

Reuse R02's scripted reservation generator. Configure the first command for 132 s. Make 4951 intentionally reusable, 4952–4954 free and 4955–5100 unavailable on its selection channel. Check the initial collection and use a seed that commits RF at 4951. Use two independent continuations of that setup, one with a second command at 140 s and one at 200 s. In each continuation make the same peer's allocation the only potentially eligible slot by filling the rest of the verified interval with unavailable allocations. Schedule those announcements shortly before each interval and verify the decoded slots and uncontested report calendar. The R02 parent should allow the singleton reuse in both continuations. R03 must refuse access at 140 s and allow reuse at 200 s. Independent runs prevent a second reuse in the 140 s run from shifting the expiry tested at 200 s.

For the expiry boundary, set `shoreSlot=15` from startup. After a confirmed commitment at 4951, the expiry is slot 7201. Configure a second command due at slot 7198 and make the same peer's allocations at 7200 and 7201 the only otherwise eligible candidates. Confirm planning occurs before expiry. R02 should expose both slots. R03 should expose only 7201 and permit its reuse.

The shore phase matters. Two debug Cmdenv runs of `AisHarbor` used the `LocalHarbor` settings, zero vessels, epoch zero, seed 1 and one AIS 1 Message 16 due at 191.946666666667 s (slot 7198). With the default `shoreSlot=0`, the first `candidateCount` observation occurred at slot 7256. With `shoreSlot=15` it occurred at 7197. Repeating both phases with the `AisTrafficDensity` measurement observer confirmed that the default shore sent a fixed Message 20 at 7256. These controls establish the planning time with free slots. The full fixture must also verify the announcements and the commitment at 4951.

Exercise the second slot of a two-slot Message 5 in the same R03 test. Trigger an unannounced Class A static update and confirm a burst starting at slot `s` whose only intentionally reused peer occupies `s + 1`. When the same peer offers later allocations, require exclusion at `s + 2250` and eligibility at `s + 2251`, with other access conditions held equal.

Vary the first transmission while keeping the 140 s opportunity on the selection channel.

| First opportunity at 4951 | Observation at 140 s |
|---|---|
| Choose a seed that rejects 4951 while three later candidates remain. Confirm a later free-slot burst. | The peer can be reused. |
| Place the peer beyond 120 NM, confirm a burst in its distance-classified free slot, then receive a fresh near-position report from it. | The peer can be reused. |
| Move the reusable allocation to AIS 2. Confirm a Rule 1 burst on AIS 1. | The peer on the available opposite band is excluded. |
| Add a second, unavailable-position peer on AIS 2 in the same slot. Confirm a Rule 4 burst on AIS 1. | The opposite band was unavailable and the reusable peer remains eligible. |
| Replace the first command with Message 23 payload `5c004b5910fffffffffffff7fff8000000000000`. Confirm a frame-fit rejection at the selected reuse candidate and no RF burst. | The peer can be reused. |

The Message 23 vector keeps the shore MMSI, specifies north-east coordinates −1 and south-west coordinates −2 in tenths of a minute, and requests default behavior. Its encoded length is 229 bits, one above the existing non-CS one-slot limit.

## Verification

The integrated radio fixture reproduces both original discrepancies and
verifies the corrected result. Its seed-1 runs cover candidate retention
and the one-slot reuse boundary. Follow-up runs cover candidate loss and
replenishment, exhaustion, the two-slot reuse boundary, rejected submission
and re-planning after frequency and clock changes.
See the [executed results](../../doc/project/evidence/model/ais/results.md#ratdma-and-message-8).

Build the matching debug library and execute the explicit selectors associated with the two behavior commits. Run the reproducing cases on each immediate parent where the fixture APIs permit. If an API was introduced by the change, document the dependency and use a behavior-equivalent fixture or targeted negative control. Include the sequences above, parent and changed outcomes, evidence and limits in each reviewer document.

```sh
make -j"$(nproc)" MODE=debug
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716Ais(RatdmaState|RatdmaCandidateMaintenance|ClassAStaticReport|ClassBSoReporting|ShoreAssignments)\.test$'
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716Ais(RatdmaIntentionalReuse|RatdmaCandidateMaintenance|IntentionalMobileSlotReuse|SlotReuse)\.test$'
```

Compare the stored `LowLoadFingerprint` in [the traffic-density showcase](../../showcases/ais/trafficdensity/omnetpp.ini) and the existing [AIS fork statistical selections](../../.github/workflows/statistical-tests.yml) (`ChartedMixedFleet`, `CongestedHarbor`, `GmskReception`, `MixedFleet` and `ShoreControl`, run 0). Check Class A and Class B SO static reporting, configured shore commands and congested traffic for changes in access decisions, and candidate observations for fewer unnecessary reconstructions. Attribute changed timing or congestion to a reproduced candidate or reuse decision. Apply the [baseline procedure](../../doc/project/guide/change-a-baseline.md) before any expectation change. The [project gate procedure](../../doc/project/guide/run-the-gates.md) supplies the broader checks.
