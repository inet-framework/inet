# INET AIS development roadmap

**Revision 7 · 2026-12-08 · Complete.** Scope is the `inet-ais` branch of `mgonzalezlopezudc/inet`, with INET `9d2e05b801080d17ecd0368a27a19eb72ba04579` as the starting point. The plans use [ITU-R M.1371-6, February 2026](https://www.itu.int/rec/R-REC-M.1371-6-202602-I/en). Deferred scope carries forward from the [terrestrial AIS plan](../pending/ais.md).

## Starting point

At the starting revision, INET modeled terrestrial Class A, Class B SO, Class B CS and shore stations on a shared VHF medium. The model included autonomous reports, configured shore controls, local slot observations and intentional reuse. Message 8 support was added by W01. The [implementation guide](../../doc/src/users-guide/ais-implementation.md), [coverage ledger](../../doc/project/evidence/model/ais/coverage.md) and [verification results](../../doc/project/evidence/model/ais/results.md) describe the implemented profile and its evidence.

## Delivery order

| Work | Scope | Completion evidence | Dependencies |
|---|---|---|---|
| RATDMA prerequisite | Reproduce and correct candidate-cycle reconstruction and the missing intentional-reuse commitment for existing consumers. | Run the controlled parent fixtures, verify the corrected candidate history and timed reuse exclusion, and compare affected existing tests. | Independent of Message 8. [R01–R03](ais-ratdma.md#commit-series) |
| W01 codec and reception | Encode and decode Message 8, handle short valid VHF frames, observe eligible single-slot traffic and deliver it to a locally bound application. | Independent payload and framing vectors, followed by observation, association and receive-path tests. | Can proceed during the RATDMA investigation. [C01–C04](ais-binary8.md#c01-through-c04-codec-and-observation), [C08](ais-binary8.md#c08-socket-binding-and-reception) |
| W01 single-slot transmission | Reuse the MAC scheduler and corrected RATDMA. Activate Class A first, then Class B SO and shore independently. Demonstrate broadcast through an optional `IApp`. | Actual RF commitment, preserved autonomous reports, timing and allowance boundaries, per-profile access controls and reproducible examples. | Scheduler preparation can follow R02. Activation requires R03 and the receive-side service. [C07](ais-binary8.md#c07-scheduler-preparation), [C09–C12](ais-binary8.md#c09-through-c12-transmission-and-examples) |
| W02 multi-slot reception | Decode and deliver Message 8 broadcasts that fit up to five Annex 2 slots. Infer the minimum occupied span from the actual stuffed frame length. | Receive a five-slot RF burst and check the delivered payload. Check the medium duration limit and preserve the original decoder ceiling for other message types. | Follows W01. [Separate multi-slot transmission and access plan](ais-multislot-transmission.md) |

```mermaid
flowchart LR
    Ratdma["RATDMA investigation and corrections"] --> Tx["W01 single-slot transmission"]
    Rx["W01 codec and reception"] --> Tx
    Tx --> Examples["W01 broadcast examples"]
    Examples --> Multi["W02 multi-slot receive handling"]
```

W01 provides single-slot application reception, including optional Class B CS reception, and single-slot RATDMA transmission for direct-UTC Class A, Class B SO and shore. Its local success indication reports radio submission. The [Message 8 service contract](ais-binary8.md#application-access-and-timing) defines the transmission limits and the legacy traffic it protects.

The [terrestrial AIS plan](../pending/ais.md#what-users-will-be-able-to-simulate) records other deferred capabilities, including satellite AIS, Aids to Navigation, repeaters, safety and addressed application exchanges, and a hardware presentation interface. Those items have no scheduled delivery order.

## Review and implementation gates

The RATDMA investigation and the Message 8 codec and receive series can be reviewed independently.

| Work | Review or execution state |
|---|---|
| R01 | Reproduced both discrepancies with seed-1 RF fixtures. |
| R02–R03 | Verified retained membership, candidate exhaustion, failed submission and the one-frame exclusion for one- and two-slot reports. |
| C02–C03 | Verified independent payload and VHF vectors, including fresh serialization and a 112-bit frame. |
| C04 and C08 | Verified bound delivery, Class B CS opt-in, passive delivery after close and current-slot occupancy after reception. |
| C09–C11 | Verified FIFO and lifecycle, the mobile allowance and rollover, a twenty-first send on shore, the RF deadline boundary, interruption by legacy traffic and profile-specific candidate selection. Shore reservation checks include rollover, restart and expiry. |
| C12 and W02 | Verified the mobile and shore example and actual five-slot delivery. Checked the legacy framing limit with an oversized stuffed Message 5. |

Use the [draft planning procedure](../../doc/project/guide/write-an-implementation-plan.md) and its [planning rules](../../doc/project/rule/planning.md) for reviewing these plans. The current [commit series](../../doc/project/rule/pull-request.md#pr-series-plan) and [protocol test requirements](../../doc/project/rule/testing.md#tr-plan-protocol) apply independently. Apply the [architecture rules](../../doc/project/rule/architecture.md), the [minimal-design rule](../../doc/project/rule/quality.md#qr-design-minimal) and the [verification gates](../../doc/project/guide/run-the-gates.md) during implementation. Runtime evidence requires matching INET builds and recorded test results.

## Implementation evidence

The [verification record](../../doc/project/evidence/model/ais/results.md#ratdma-and-message-8)
records the initial delivery. The [acceptance follow-up](../../doc/project/evidence/model/ais/results.md#ais-plan-acceptance-follow-up)
records the final scoped regressions and the new radio and association tests.
