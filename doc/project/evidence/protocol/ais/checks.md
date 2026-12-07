# Terrestrial AIS checks

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [AIS feature map](features.md)

- **Wire.** Present one byte-exact example of each supported layout and a frame with valid HDLC structure and incorrect FCS. Verify the parsed fields and lengths, transmitted octet bit ordering and suppression of the damaged frame.
- **Autonomous.** Start a vessel after other traffic begins. Observe listen-only initialization, the entry message, recurring position reports, cadence changes and the treatment of reservations across a minute boundary.
- **Carrier sense.** Put decodable or undecodable energy into each of the candidate periods. Require a skip while every candidate is busy. Remove the energy and observe the RF start relative to the candidate period.
- **Shore.** Observe a shore station's synchronization and reservation reports. Compare the reservations on each channel and the treatment of a base within and beyond 120 nautical miles.
- **Control.** Send a valid assigned rate and then a regional tuning command. Compare the recipient's transmitted report type, cadence and VHF channel with the applicable command.
- **Synchronization sources.** Advertise UTC and base-derived timing with distinguishable arrival phases. Observe two-report qualification, source priority, loss of qualification, and acquisition of a replacement source.
- **Intentional mobile reuse.** Advertise local allocations on both physical channels. Exercise free slots, all five reuse priorities, range ordering at equal priority, and exclusion of a source after reuse.
- **Group selectors.** Send a group assignment to mixed terrestrial profiles and ship types straddling a geographic region. Observe assignment indications and channel use after successful command reception.
- **Assignment and quiet timers.** Compare first assigned and first subsequent autonomous reports under a rate assignment. Send a second quiet command during an active quiet period and verify the deadline through resumed reporting.
