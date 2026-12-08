# Class B self-organizing reports

C5 adds the Class B SO profile to vessel reporting and access. A vessel
starts in a harbor beside an active shore station. Observe the first Message
18 after the listen period and read its Class B unit flag. Observe the two
static report parts and the interval between them. The case covers the
nominal reporting path on the production MAC.

The congestion fixture fills more than half of the two channels with
renewed shore reservations carried by decoded Message 20. It checks every
completed frame's free-slot count and requires the congestion transition on
the fourth consecutive frame below 50% free. After shore shutdown and
reservation expiry, it requires recovery on the fourth consecutive frame
at or above 65% free. It also checks the vessel's transmitted Message 18
spacing before congestion, during congestion, and after recovery.

The debug run uses seed set 0 over 690 simulated seconds. Frames 1–4 each
have 1,782 of 4,500 slots free, and the transition occurs after frame 4.
Frame 5 has 2,455 free slots. Frames 6–9 each have 4,500 free slots,
and recovery occurs after frame 9.

The boundary fixture uses a scripted shore station and verifies the
ship's decoded Message 4 and Message 20 traffic. Two repeating blocks
cover AIS 1 throughout frames 1–4. The control leaves AIS 2 clear and
stays uncongested at exactly 2,250 free slots per frame. One additional
slot per frame on AIS 2 leaves 2,249 free and triggers congestion after
frame 4. A later reservation covers seven of every ten AIS 1 slots for
frames 6–9. The ship recovers after frame 9 at exactly 2,925 free slots
per frame. Both configurations passed in debug mode with seed set 0 over
620 simulated seconds each.

[Class B SO reports](M13716AisClassBSoReporting.test) · [Congestion and cadence](M13716AisClassBSoCongestion.test) · [Exact congestion thresholds](M13716AisClassBSoCongestionThreshold.test) · [Over-the-air reservation migration](autonomous-reservation-migration.md)
