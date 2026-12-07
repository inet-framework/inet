# Shore fixed access and synchronization

C7 adds shore scheduling, base reports and reservation announcements. A
station starts on each side of the VHF link. The vessel observes shore
reservations on both channels and verifies the decoded block size and
repeat interval. The clock test disables the vessel's direct UTC and
observes the resulting increase in shore report frequency.

[Reservations](M13716AisShoreReservations.test) · [Higher reporting cadence](M13716AisShoreSynchronization.test)

The [pending reservation case](M13716AisPendingShoreReservation.test)
announces the same FATDMA block before and after a Class A vessel chooses its
first slot. The vessel avoids the block in both runs. A third run gives it an
explicit Message 16 assignment to a slot in the block and checks that it uses it.
