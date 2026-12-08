# Shore fixed access and synchronization

C7 adds shore scheduling, base reports and reservation announcements. A
station starts on each side of the VHF link. The vessel observes shore
reservations on both channels and verifies the decoded block size and
repeat interval. The clock test disables direct UTC at both stations and
observes the resulting increase in shore report frequency. After the vessel
shuts down at 100 s, the shore keeps the faster cadence through the
three-minute hold and returns to ten-second opportunities.

In the matched seed-0 run, the previous planner chose Message 20 by its
nominal due time and scheduled it at 310.106666666667 s. The next Message 4
after 300 s then started at 320 s. The revised planner compares the actual
fixed opportunities and sends Message 4 at 310 s before the advertisement.
The debug fixture checks both the hold and the regular cadence afterward
over 335 simulated seconds.

[Reservations](M13716AisShoreReservations.test) · [Shore synchronization cadence](M13716AisShoreSynchronization.test)

The [received-station count case](M13716AisReceivedStationCount.test) shuts
down the only vessel while shore keeps reporting. It checks the count encoded
in Message 4 before and after nine minutes have elapsed since the last reception.

The [pending reservation case](M13716AisPendingShoreReservation.test)
announces the same FATDMA block before and after a Class A vessel chooses its
first slot. The vessel avoids the block in both runs. A third run gives it an
explicit Message 16 assignment to a slot in the block and checks that it uses it.

The fourth run changes the late advertisement to six slots while keeping
the sender, offset, arrival time and seed fixed. The receiver decodes the
six-slot field and transmits at slot 2256, within the advertised interval.
The valid five-slot case transmits at 2259. The [configuration check](../../module/AisShoreReservationInvalid_1.test)
also verifies that a shore node rejects a configured six-slot block during
initialization with the reservation count diagnostic.
