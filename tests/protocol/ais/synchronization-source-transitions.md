# AIS synchronization source transitions

The [source selection](M13716AisSynchronizationSourceSelection.test) and
[source loss](M13716AisSynchronizationSourceLoss.test) fixtures send
Message 4, Class A Message 1 and Class B SO Message 18 bursts to an
underway Class A vessel with direct UTC disabled. They check state bits,
departure phase, report spacing and outgoing SOTDMA slot numbers.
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

Runs 0–3 check UTC-indirect precedence, higher received-station count,
lower-MMSI tie breaking and qualification ahead of a higher unqualified
count. The remaining selection runs use scripted mobile peers with
distinct 2 ms and 10 ms phases, and verify the resulting Class A reports
on the production MAC and radio path.

| Runs | Condition | Expected observation |
|---|---|---|
| 4–6 | Two state-3 Class A candidates with unequal or equal counts, then a case with only one report from the higher-count peer | The higher count wins among qualified sources. Lower MMSI breaks the tie. One reception leaves the higher count unqualified. |
| 7, 15 | A qualified state-2 Class A or Class B SO relay and a qualified higher-count Class A state-3 mobile | The relay's 10 ms phase wins. The receiver reports state 3. |
| 8 | Higher-count Class B SO state-3 peer paired with a qualified Class A mobile | The Class A peer's 2 ms phase wins. |
| 9 | State-3 mobile reports around 70 and 90 s, then lower-count replacement reports around 130 and 140 s | The ship initially acquires the first phase. It holds that phase after losing qualification and switches when the replacement qualifies. |
| 14 | A selected state-2 relay reports state 1 before an eligible state-3 replacement qualifies | The ship switches to the replacement's phase even though its advertised count is lower. |
| 16 | A Class A mobile reports a station count, then sends slot number 100 in a timeout-2 SOTDMA submessage | The ship uses the mobile's phase and reports state 3. At least two outgoing slot-number submessages agree with slot 100 advanced by elapsed slots modulo 2,250. |

```mermaid
sequenceDiagram
    participant A as Class A mobile
    participant S as Vessel with no UTC
    participant B as Second mobile source
    A->>S: Two position reports at the 2 ms phase
    S->>S: Apply the qualified source phase
    B->>S: Position reports at the 10 ms phase
    alt Higher-priority qualified source
        S->>S: Switch to 10 ms
    else Lower-priority or unqualified source
        S->>S: Retain 2 ms
    end
```

In runs 10–13 a lone weak contender reports state 3 at 72 s to request
semaphore support. Runs 11–13 also introduce a higher-count station at
70 s. Only the state-3 Class A contender in run 12 can prevent the
receiving vessel from electing itself. The Class B SO state-3 peer
in run 11 and the Class A state-2 relay in run 13 cannot win a mobile
semaphore election. The vessel runs at nominal 2 s spacing while
qualified and through the three-minute hold after qualification lapses.
The assertions allow slot-selection jitter and distinguish this cadence
from the ordinary nominal 10 s spacing. Runs 10, 11 and 13 check the
80–100 s and 260–285 s fast windows and the 306–344 s ordinary window.
The ordinary-cadence check excludes zero-timeout, zero-offset releases of
obsolete reservations and allows the selection interval around each nominal
slot during the migration.

```mermaid
sequenceDiagram
    participant P as Scripted peer
    participant S as Class A vessel
    P->>S: State-3 report at 72 s
    S->>S: Elect local semaphore and use 2 s nominal cadence
    Note over S: Request ages out after 40 s
    Note over S: Three-minute semaphore hold
    S->>S: Return to 10 s nominal cadence
```

The source ordering and mobile eligibility rules are from ITU-R
M.1371-6 Annex 2 §§ A2-3.1.1.3–A2-3.1.1.4,
A2-3.1.3.3.2 and A2-3.1.3.4.3, Tables 9 and 10.
[ITU-R M.1371-6](https://www.itu.int/rec/R-REC-M.1371-6-202602-I/en)

Run the debug controls from the INET checkout.

```sh
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716Ais(SynchronizationSourceSelection|SynchronizationSourceLoss)\.test$'
```

The original branch tip `efae686b6d` passed eight and failed two of
the initial ten runs. After adding cadence and source-demotion controls,
the complete 17-run fixture was compared with the debug library at
`f08da6e74f`. Its source selection, report interval, timing and peer
observation functions match `efae686b6d` byte for byte. The comparison
uses no binary broadcast application. Ten controls passed, including the
slot-number witness. Runs 7, 8,
14 and 15 failed on the reported phase. Runs 10, 11 and 13 failed the
report spacing check. At 310.11 s the old model still reported a 2.19 s
gap in run 10, where the qualification hold had expired.

The reworked debug fixture passed all 17 runs. It uses seed set 0 and runs
for 111, 161 or 345 s depending on the case. Run 10 returned to ordinary
spacing of 10.96 and 10.03 s at the two checked departures after release.
The artifacts in
`/opt/workspace-opt/inet-ais-sync.l6ti7U` include the initial control,
the final fixture's source-equivalent control, the loaded library path
and the implementation's departure and cadence traces.
