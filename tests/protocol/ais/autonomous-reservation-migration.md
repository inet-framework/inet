# Autonomous AIS reservation migration

The [RF migration fixture](M13716AisAutonomousReservationMigration.test)
uses a vessel and a receive-only station on the production AIS radio medium.
The receive station observes the vessel's position reports after VHF decoding.
No application submits traffic in these runs.

| Run | Profile | Stimulus | Nominal cadence (s) | Seed set |
|---|---|---|---|---:|
| 0 | Class A | Slow from 13 m/s to 4 m/s at 140 s | 2 to 10 after the three-minute hold | 1 |
| 1 | Class B SO | Slow from 13 m/s to 8 m/s at 140 s | 5 to 15 after the three-minute hold | 1 |
| 2 | Class B SO | Four busy frames from decoded shore reservation advertisements, followed by recovery after shore shutdown | 15 to 30 while congested | 0 |
| 3 | Class B SO | Slow from 13 m/s to 0.5 m/s at 140 s | 5 to 180 after the three-minute hold | 1 |

The observer reconstructs prior reservations from the decoded SOTDMA
countdowns and offsets in the last frame before the change. It tracks
each reservation by physical frequency and absolute slot. The slowdown
cases start comparing at 320 s. The congestion case begins on the
MAC's transition signal and verifies that the ship received Message 20.

The first three runs require a previously allocated slot used with
nonzero timeout or an ITDMA keep announcement, a zero-timeout and
zero-offset release of an older allocation, and a keep announcement
pointing to a received report on the announcing frequency. The fourth
run requires old allocations to be released and observes the normal
low-rate ITDMA messages with keep clear. The first three runs also
observe the next-frame recurrence of a newly announced slot. Each run verifies its steady
cadence. The receive-only station timestamps bursts independently of the
transmitting MAC's local reservation state.

The parent `5fd799cf50` reached the migration assertion in all four
runs. Each run decoded prior reservations and subsequent position reports
without observing an old retained slot, an obsolete slot release or a
new keep announcement targeting an actual same-channel report.

All four runs passed with the migration implementation. These examples
are absolute slots on the frequency where the observer decoded the report.

| Run | Retained | Released | ITDMA keep announcement and observed target |
|---|---|---|---|
| 0 | AIS 1 slot 12004 | AIS 1 slot 12154 | AIS 2 slot 12388 → 13111 |
| 1 | AIS 2 slot 12143 | AIS 1 slot 12334 | AIS 2 slot 12143 → 13298 |
| 2 | AIS 1 slot 11714 | AIS 1 slot 12883 | AIS 1 slot 11714 → 13967 |
| 3 | | AIS 1 slot 12334 | Ordinary 180-second ITDMA with keep clear |

Runs 0 and 1 finish at 500 s, the congestion run at 750 s and the
transition to low-rate ITDMA at 840 s. The debug parent and implementation
runs are recorded in
`/opt/workspace-opt/inet-ais-migration-rf.yp2CpS`.

Run `M13716AisAutonomousReservationMigration\.test$` using the debug AIS
protocol selector.

The [receiver slot-release fixture](M13716AisSlotRelease.test) checks the
effect of a release on a separate ship. In the added run a scripted peer
sends Message 3 with ITDMA keep at 90 s, then sends a zero-timeout and
zero-offset SOTDMA report in the announced slot. With surrounding slots
still reserved, the corrected receiving ship transmits in the released
AIS 2 slot 9009. The parent chooses slot 9046 despite decoding both
announcements. The SOTDMA-only control chooses slot 9009 on both builds.
Both runs use seed set 0 and stop at 250 s.

[ITU-R M.1371-6 Annex 2, PDF pp. 45–46](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.1371-6-202602-I%21%21PDF-E.pdf#page=45)
