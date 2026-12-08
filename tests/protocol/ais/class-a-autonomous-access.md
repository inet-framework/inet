# Class A autonomous access

C3 adds the vessel clock, slot observations and scheduling. A vessel starts
with empty local state and listens to a transmitting shore station.
The entry test checks the first Message 3 after the one-minute listen period
and observes regular Message 1 and shore delivery. The synchronization test
starts a vessel with a displaced clock and verifies its transmitted
synchronization state and phase.

The rollover case observes a five-slot reservation that crosses the minute
boundary. The range case verifies that nearby vessels protect the same
shore allocations that a distant receiver can treat as free.

[Entry](M13716AisClassAEntry.test) · [Synchronization](M13716AisMobileSynchronization.test) · [Rollover](M13716AisReservationRollover.test) · [Range](M13716AisSlotReuse.test)

The [slot release case](M13716AisSlotRelease.test) fills the next selection
window with recurring SOTDMA reservations announced by a scripted peer.
The peer releases one slot in the following frame. The receiving vessel
transmits in that slot while the other reservations still apply. The
second run first includes an ITDMA keep announcement from the same
peer. The SOTDMA release also clears the kept recurrence in that run.

The [overlapping release case](M13716AisOverlappingSlotRelease.test) adds a
second owner to that slot. When one peer releases its reservation,
the receiving vessel waits for an unreserved slot because the second
owner's reservation is still active.
