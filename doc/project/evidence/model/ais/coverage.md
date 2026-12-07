# Terrestrial AIS model coverage

> **Kind:** ledger · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [AIS feature map](../../protocol/ais/features.md), [Results](results.md)

| Claim | Protocol evidence |
| --- | --- |
| Exact payload layouts | Independent Annex 7 byte vectors, typed decoding, serialization and packet filtering. [Payload encoding](../../../../../tests/protocol/ais/payload-encoding.md) |
| VHF framing and parallel reception | Independent NRZI and FCS vectors, clean and corrupt links, distinct-channel delivery and overlapping same-channel loss. [VHF framing](../../../../../tests/protocol/ais/vhf-framing.md) |
| Calibrated packet-level GMSK reception | Independent waveform calibration, weak and overlapping links, Class B CS ramp and sensing, own-transmission suppression, and command-driven retuning. [GMSK reception](../../../../../tests/protocol/ais/phy-gmsk-reception.md) |
| Class A position reports and slot protection | Entry, clock synchronization, reservation rollover and comparison of near and far shore reservations. [Autonomous access](../../../../../tests/protocol/ais/class-a-autonomous-access.md) |
| Class A cadence and static messages | Anchored cadence, extended ITDMA offset, two-slot static delivery, a voyage-data update, and startup and daily manufacturer identification. [Class A reporting](../../../../../tests/protocol/ais/class-a-reporting.md) |
| Class B SO | Position report flags, static pair and congestion cadence changes. [Class B SO](../../../../../tests/protocol/ais/class-b-so.md) |
| Class B CS | Fixed state and static pair, busy candidates, past bursts, per-band minimum and threshold clamp. [Class B CS](../../../../../tests/protocol/ais/class-b-cs.md) |
| Shore synchronization and reservations | Two-channel advertisements and a switch to the faster synchronization cadence. [Fixed access](../../../../../tests/protocol/ais/shore-fixed-access.md) |
| Shore control and lifecycle | Rate assignment and expiry, regional frequency change, Message 22 region precedence, replacement and expiry, and restart. [Shore control](../../../../../tests/protocol/ais/shore-control.md) |
| Synchronization source changes | [UTC priority, qualification, source loss and replacement](../../../../../tests/protocol/ais/synchronization-source-transitions.md) |
| Intentional mobile reuse | [Five priorities, distance ordering and previously reused source](../../../../../tests/protocol/ais/intentional-mobile-slot-reuse.md) |
| Terrestrial group selection | [Geographic, profile and ship-type selectors](../../../../../tests/protocol/ais/group-assignment-selectors.md) |
| Assignment and quiet timers | [Assignment expiry and repeated quiet commands](../../../../../tests/protocol/ais/assignment-timer-interactions.md) |

The cases establish the listed behavior in controlled scalar-radio scenarios.
Mobile-semaphore selection and other Annex 2 transitions outside the source
fixtures remain explicit verification debt. The model uses scalar RF and
spherical proximity calculations with scenario-supplied geographic positions.

The received-station count excludes observations outside its time window.
The MAC's peer and recent-reuse maps have no independent age-based cleanup
policy. The fixed populations in the maritime scalability workloads bound
the observed identities. The effect of population churn on retained memory
has not been measured.
