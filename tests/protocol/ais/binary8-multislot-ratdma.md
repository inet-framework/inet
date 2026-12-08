# Multi-slot Message 8 RATDMA

The [protocol fixture](M13716AisBinary8MultiSlotRatdma.test) submits application bytes through a bound `AisSocket` to the production MAC and radio. A receiving Class A application checks the bytes and frequency. A passive radio independently decodes the emitted frame and checks its encoded length and RF duration. All runs use seed set 1, direct UTC and MMSI 250000001 for the sender.

```mermaid
flowchart LR
    App[Bound sender application] --> MAC[Production AisMac]
    MAC --> Radio[AisRadioPort]
    Radio --> Observer[Passive frame capture]
    Radio --> Receiver[Class A receiver and application]
    Peer[Scripted peer radio] --> MAC
```

Runs 0–2 use Class A, Class B SO and shore senders. They transmit 40 zero octets in two slots, 40 all-ones octets in three slots and 70 zero octets in three slots. Each run then refuses 70 all-ones octets because its 784 encoded bits need four slots. The encoded sizes are independent reference values from the implementation plan. The fixture checks one RF burst and one success per accepted request, received bytes, channel alternation and deadline completion.

Runs 3–5 submit a two-slot request one simulation tick before, exactly at, and one tick after the target RF end minus four seconds. They inspect candidate membership at slot 5100, so a persistence draw cannot obscure the inclusive deadline check. Run 6 submits the 14-octet all-ones vector at 132.0266 s. Slot 5100 would finish before the RF deadline but its two-slot allocation extends beyond the nominal 150-slot window. Its start must be absent while slot 5099 remains eligible.

Runs 7–9 transmit real ITDMA peer announcements before the application request. They reserve slot 4952, the last constituent of the two-slot start at 4951. An unknown-position peer excludes that start. The reuse controls additionally block starts after 4955. This leaves three free starts and forces Class A to add a reusable start for initialization. Class B SO has three free starts and returns `AIS_NO_ACCESS`. Run 10 captures a committed shore advertisement of an own AIS 2 block at slot 4953. A two-slot AIS 1 start at 4951 must be excluded by the tail switching guard while a later clear start remains eligible.

```mermaid
sequenceDiagram
    participant Peer as Scripted peer
    participant MAC as Sender MAC
    participant App as Sender application
    participant RF as VHF radios
    Peer->>MAC: ITDMA report reserves slot 4952
    App->>MAC: Two-slot Message 8 request at 132 s
    MAC->>MAC: Evaluate complete spans
    MAC->>RF: One continuous eligible Message 8 burst
    MAC-->>App: Correlated local success
```

Runs 11–12 spend 19 single slots in one mobile frame, then require a two-slot request to return `AIS_ALLOWANCE_EXHAUSTED`. A request at 179 s can use a whole two-slot block in the next frame. Six following three-slot requests bring that frame to 20 slots and another single-slot request must fail. This checks slot charging across both channels. Runs 13–14 isolate the frame-crossing rule with an unused allowance. They exclude a two-slot start in the last slot of the old frame while retaining the whole span starting in the new frame.

Run 15 establishes candidate 4954 before a late peer announcement reserves its last constituent, slot 4955. It requires a refreshed candidate set to remove that start while retaining the clear start at 4953. The announcement starts one microsecond after submission and finishes before the first legal application start.

On 2026-12-08 the implementation debug executable passed all 16 runs, each covering 198 simulated seconds with seed set 1. A second execution with detailed Cmdenv logging also passed all 16. The captured RF frames and receiving application agreed with every successful local submission. Run 15 received its late announcement at 132.024377667820 s, before the first legal application start, and removed the affected retained start.

The standalone M02 debug build passed the eight selected Message 8, RATDMA and shore reservation protocol files, including all 16 runs of this fixture. The command and results are recorded in `/opt/workspace-opt/inet-ais-multislot-series.4PBTRK/stage02-protocol.log` and `stage02-protocol.json`.

| Profile and case | RF start in seconds | RF end in seconds | Absolute start slot | Frequency in MHz | Encoded bits | Local result |
|---|---:|---:|---:|---:|---:|---|
| Class A, two slots | 132.533333333333 | 132.579166666666 | 4970 | 161.975 | 432 | Success |
| Class B SO, two slots | 132.533333333333 | 132.579166666666 | 4970 | 161.975 | 432 | Success |
| Shore, two slots | 132.026666666667 | 132.072500000000 | 4951 | 161.975 | 432 | Success |
| Class A, stuffed three slots | 142.453333333333 | 142.505833333333 | 5342 | 162.025 | 496 | Success |
| Shore, opposite tail guard | 132.133333333333 | 132.179166666666 | 4955 | 161.975 | 432 | Success |
| Class A, reusable constituent | 132.026666666667 | 132.072500000000 | 4951 | 161.975 | 432 | Success |
| Class B SO, same reuse stimulus | — | — | — | — | — | `AIS_NO_ACCESS` |

The immediate parent `641be92111c98521c0c0e92a3bc67ce177952554` was checked out for all 16 controls. Its model and NED inputs match the pinned pre-feature revision byte for byte, so the control reused that debug library. Every case received `AIS_FRAME_TOO_LONG` at its first multi-slot request. Runs 11 and 12 first completed all 19 single-slot preloads. Parent admission stops the later multi-slot RF and scheduling assertions.

The parent ran each case in a separate process with the same topology, seed and stimulus. An added callback print records the refusal before the fixture assertion exits. Both revisions use the checkout's normal NED paths and `--check-signals=false`, matching the harness setting for the candidate-set signal.

The verification artifact directory is `/opt/workspace-opt/inet-ais-multislot-verification.K7K5Ko`. `ratdma-manual.out` and `ratdma-detailed.out` each record all 16 successful implementation runs. `parent-all-runs/m02-parent-all.json` records the exact parent, command, library and fixture hashes, first outcome and assertion for every run. The corresponding `m02-run-*.out` and `.err` files retain the individual results.

Use the protocol runner from the repository root with the matching debug build.

```sh
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' -f 'M13716AisBinary8MultiSlotRatdma\.test$'
```
