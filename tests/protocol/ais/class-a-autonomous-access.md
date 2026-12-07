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
