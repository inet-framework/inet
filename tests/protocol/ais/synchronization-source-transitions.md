# AIS synchronization source transitions

The [source selection](M13716AisSynchronizationSourceSelection.test) and
[source loss](M13716AisSynchronizationSourceLoss.test) fixtures send actual
Message 4 bursts to an underway Class A vessel with direct UTC disabled.
They check the state bits and the departure phase of its position reports.
The timing comparisons use decoded arrival starts, which include propagation
delay, and compare the phase within a slot.

The Message 4 communication state carries the two-bit synchronization state
at bits 18–17, SOTDMA timeout 3 at bits 16–14, and received-station count
in the low 14 bits. The two base MMSIs are 1234500 and 1234501. Base counts
are 10 and 20 for unequal counts, 20 and 20 for the tie, and 20 and 30
for the qualified versus unqualified case. The UTC priority case adds
MMSI 1234502 with synchronization state 0 and count 1. The source report
phases are 2, 10, and 16 ms. The tests use ITU-R M.1371-6 Annex 2
§§ A2-3.1.1.2–A2-3.1.1.4.

```mermaid
sequenceDiagram
    participant A as First base
    participant V as Class A vessel
    participant B as Replacement base
    A->>V: First state-2 report around 70 s
    Note over V: One report leaves base unqualified
    A->>V: Second state-2 report around 90 s
    Note over V: Position reports use first base phase
    Note over V: Qualification lapses 40 s after first reception
    B->>V: Reports around 130 s and 140 s
    Note over V: Position reports use replacement phase
```

The selection runs check UTC-indirect precedence, higher received-station
count, lower-MMSI tie breaking, and qualification ahead of a higher
unqualified count. Mobile-semaphore selection remains outside these fixtures.
