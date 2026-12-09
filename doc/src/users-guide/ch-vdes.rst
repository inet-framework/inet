Maritime AIS, ASM and terrestrial VDE
====================================

The maritime VHF Data Exchange System (VDES) model combines Class A AIS
and application-specific messages (ASM) over a shared packet-level VHF
medium. Use :ned:`VdesVessel` for direct-UTC ships and :ned:`VdesBaseStation`
for fixed shore equipment. Give each station a unique MMSI, a mobility
module, and the same UTC epoch. Connect them through a
:ned:`VdesRadioMedium` and provide an anchored geographic coordinate
system. Legacy AIS stations can use the same medium.

Use ``AsmSocket`` to send an ordinary broadcast, a finite or recurring
scheduled broadcast, an addressed message or a geographical multicast.
Mobile designation uses the scenario's ``fixedSchedule`` parameter.
Shore can use that schedule to send fixed traffic and advertise its
FATDMA blocks on the air. A received reservation limits a mobile's
autonomous access. The regular one-minute listen period applies before
autonomous access.

Signal bandwidth is 16 kHz for ASM and 25 kHz for AIS. The medium
integrates flat background noise over each listening band. Functional
ASM reception uses a configurable SNIR threshold. PHY modes account for
information capacity and RF duration. FEC, modulation, scrambler and the
analog effects of co-sited hardware remain abstracted.

The equipment coordinator admits one local transmission at a time.
Known AIS transmit commitments constrain ASM opportunities. When a
new AIS opportunity arises during active ASM RF, the research model
leaves the admitted frame in flight, rejects the overlapping AIS attempt,
and records the conflict. Receive attempts overlapping admitted local
RF follow the configured co-site loss policy. The examples use the
conservative profile and retain these observations when measuring
performance.

The examples/vdes configurations demonstrate mixed AIS/ASM operation,
paired Message 8 and ASM offloading workloads, and a denser traffic case.

Terrestrial VDE
---------------

Enable the optional terrestrial radios with ``enableTer = true`` and set
``utcEpochSeconds`` to a common UTC era at or after 1 January 2000.
Shore stations advertise a terrestrial bulletin board. Ships follow the
decoded service-area map and use the autonomous upper-leg map outside an
active service area. The two bulletin receive chains stay active during
the data-band transition.

Use ``VdeSocket::sendShortData()`` for short messages and
``VdeSocket::sendSegment()`` for an allocated unsigned segment. An
addressed segment may carry up to 65,535 application bytes. Broadcast
segments use one assigned frame with up to 3,006 bytes. A controlled
ship-to-ship segment uses two independent links via shore. The sending
ship receives the first-hop result and shore records the relay outcome.

Set ``shore.terMac.duplex`` to advertise the two-leg terrestrial map.
Enable ``adaptiveMode`` on both participating MACs for functional Link
ID 17 and 19 switching. The radio model accounts for occupied symbols
and uses flat scalar bands and functional SNIR thresholds. Quantitative
mode or receiver comparisons require calibrated error curves.
