# Class B carrier-sense reports

C6 adds carrier-sense scheduling. The reporting fixture checks that the
first Message 18 follows the one-minute initialization period and carries
the fixed communication state. In the control, each Message 24 pair uses
one channel, Part B follows Part A within one minute, and the next pair
uses the other channel. A second run starts a Message 20 burst one slot
after the first Part A and reserves subsequent slots through its Part B
deadline. The fixture verifies that the ship decodes the reservation on
the Part A channel, skips the blocked Part B, and sends the next complete
pair on that same channel. The control checks the nominal 180 s position
cadence at rest. A third run uses an 8 m/s vessel and checks the nominal
15 s cadence.

The synchronization fixture starts the vessel on a displaced internal
clock. An Annex 2 transmission gives it a new phase, which it still uses
for the first Message 18 about 25 seconds later. The second Message 18
uses the internal phase after the source expires. A decoded Class B CS
peer transmission shifts the third Message 18, and the fourth returns to
the internal phase. The fixture compares transmit timing after removing
the 20-bit RF start offset.

A second fixture emits short bursts that end before the carrier-sense
decision. They cover all ten candidates for the first nominal report.
The next report transmits after the emitter stops.

The threshold fixture raises the background power on one band. The older
minimum ages out while the other band still rejects the same power. A
stronger interferer tests the upper threshold clamp.

[Class B CS reports](M13716AisClassBCsReports.test) · [Synchronization](M13716AisClassBCsSynchronization.test) · [Carrier sensing](M13716AisClassBCsSensing.test) · [Threshold](M13716AisClassBCsThreshold.test)
