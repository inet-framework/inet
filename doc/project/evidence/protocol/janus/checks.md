# JANUS checks

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [JANUS feature map](features.md)

Use the ANEP-87 initial band. Observe departure and reception at each device. Place interferers so their arrival windows and in-band power can be measured at the device under test.

1. **Baseline and CRC.** Use known version, flags, user class, application type and application data. Compare the 64 information bits against the allocated field positions and independently calculate the CRC on the first 56 bits. Present the valid packet and one with a corrupted CRC. Observe the integrity decision. Checks ANEP87-AV1-BASELINE and ANEP87-AV1-CRC.
2. **Baseline duration.** Send a baseline without wake-up tones or cargo at the baseline chip duration. Measure the 32-chip preamble and 144-chip coded portion. Compare total duration to 176 times 26/4160 s. Checks ANEP87-AV1-TIMING.
3. **Channel observation.** Request ordinary transmission. Measure the initial listening interval and vary in-band power after a steady background. Present windows just below and above 3 dB relative to the background estimate. Observe busy decisions and inhibited departure. Checks ANEP87-AV1-ESTIMATE and ANEP87-AV1-BUSY.
4. **Backoff and shared-band guard.** Follow a busy initial interval with idle and then busy slots. Observe the first eligible transmission time, count each busy slot only once and check that abandonment occurs at C=8. Checks ANEP87-AV1-BACKOFF and ANEP87-AV1-GUARD.
5. **Scheduling.** Present one valid reservation and one valid repeat announcement. Decode the seven-bit selector using the matching annex. Observe that ordinary access treats the announced interval as busy. Checks ANEP87-AV1-SCHEDULE.
6. **Emergency access.** Request an emergency transmission while there is busy in-band energy and the sender is otherwise free. Observe that ordinary channel access does not delay the emergency transmission. Checks ANEP87-AV1-EMERGENCY.
