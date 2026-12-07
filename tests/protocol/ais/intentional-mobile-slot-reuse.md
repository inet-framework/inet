# Intentional mobile slot reuse

The [reuse fixture](M13716AisIntentionalMobileSlotReuse.test) sends valid
Message 3 bursts using the scripted station and checks the target MAC's
borrowed candidate-set observations. The ITDMA offset is the target slot
minus the transmit slot, beginning at slot 2100 and spaced three slots
apart. The span code is zero for a single slot, and retain is clear.
Usable positions identify peers within 120 NM. Unavailable positions
make the corresponding allocations ineligible for reuse.

| Candidate interval modification | Expected slots and priorities |
| --- | --- |
| Two free slots and all five reuse classes present | 2251 (0), 2252 (0), 2253 (1), 2254 (2) |
| Block the selected band at 2253 | 2251 (0), 2252 (0), 2254 (2), 2255 (3) |
| Block the selected band at 2253–2254 | 2251 (0), 2252 (0), 2255 (3), 2256 (4) |
| Block the selected band at 2253–2256 | 2251 (0), 2252 (0), 2257 (5) |
| Three free slots and same-priority allocations at about 10 and 30 NM | 2251 (0), 2252 (0), 2253 (0), 2255 (2, farther peer) |

The underway variant allocates the report window and its subsequent ITDMA
reservation window to one decoded source. It checks that an initial
priority-2 selection produces a transmitted report and that the reservation
request then excludes the same source while its reuse restriction applies.

These are checks of M.1371-6 Annex 2 §§ A2-3.1.6, A2-3.3.1.2, and
A2-4.4.1. The [shore reservation case](M13716AisSlotReuse.test) covers
distance-dependent protection of Message 20 reservations.
