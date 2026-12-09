Maritime AIS and ASM
====================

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
