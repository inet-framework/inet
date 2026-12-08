# Message 8 shore FATDMA access

The [FATDMA protocol fixture](M13716AisBinary8Fatdma.test) drives a bound
application socket on a direct-UTC shore station with MMSI 250000001. A Class A
vessel 500 m away binds a receiving socket. Both stations use the ordinary AIS
MAC, radio and reporting modules. The seed set is 1 and the simulated duration
is 255 s. All application data octets are zero, with DAC 0 and FI 1.

```mermaid
flowchart LR
    App[Shore application] --> Socket[AisSocket]
    Socket --> Mac[Shore AIS MAC]
    Mac --> Radio[Shore AIS radio]
    Radio --> Medium[AIS radio medium]
    Medium --> Vessel[Class A vessel radio and MAC]
    Vessel --> Receiver[Receiving AisSocket]
    Script[Scripted late allocation] --> Medium
```

The sender serializes and decodes each actual Message 20 report. It records
the physical frequency, absolute first slot, repeat period, lifetime and span
of every entry. The witness marks whether a Message 4 had already been
submitted when the advertisement was sent. The positive cases require an
extra entry covering the burst's exact start and complete span. Built-in
report and refresh entries must leave the span clear.

The RF witness requires one burst, its exact encoded length, the smallest
fitting span, completion within four seconds, and a correlated success at
the transmit time. The vessel checks the received RF duration and all
application octets. Together the sender and receiver witness one continuous
burst through the production application, MAC and radio.

```mermaid
sequenceDiagram
    participant Shore as Shore MAC
    participant App as Shore application
    participant Vessel as Class A vessel
    Shore->>Vessel: Message 4
    Shore->>Vessel: Message 20 with configured extra block
    App->>Shore: Submit Message 8 at 132 s
    Shore->>Shore: Select live occurrence at absolute slot 5032
    Shore->>Vessel: One four- or five-slot RF burst
    Shore-->>App: Correlated success
    Vessel->>Vessel: Decode RF and deliver application data
```

| Run | Stimulus | Required observation |
|---:|---|---|
| 0 | 100 data octets, reserved access enabled | 912 encoded bits, four slots, start 5032 on AIS 1 |
| 1 | 119 data octets, reserved access enabled | 1065 encoded bits, five slots, start 5032 on AIS 1 |
| 2–3 | Matched four- and five-slot requests with reserved access disabled | `AIS_FRAME_TOO_LONG`, no burst |
| 4 | Request at 0.05 s before a qualifying advertisement and before the first fixed report | Legacy work holds the request beyond its deadline, `AIS_EXPIRED`, no burst |
| 5 | Four-slot request with a three-slot extra block | `AIS_NO_ACCESS`, no burst |
| 6 | Five-slot block advertised only on AIS 2 | `AIS_NO_ACCESS` for the first AIS 1 request |
| 7 | Adjacent two-slot blocks | `AIS_NO_ACCESS` for a four-slot request |
| 8 | Extra block overlaps the built-in report phase | `AIS_NO_ACCESS`, no burst |
| 9 | Repeated refreshes of one occurrence | Success and at least two qualified advertisements supporting slot 5032 |
| 10 | Five-slot request at 187.3 s, period 64 | Success at old-phase slot 7028 after frame rollover |
| 11 | Same old phase with shore shutdown at 179.5 s, startup at 179.75 s and socket rebind at 185 s | Success at 7028 using retained advertisement history |
| 12 | Two-slot request with no configured extra block | Successful RATDMA fallback |
| 13 | Five-slot request at 180.2 s, zero increment | Success at slot 6782 from a one-block-per-frame advertisement |
| 14 | Two-slot FATDMA request followed by an unavailable-position peer's ITDMA allocation of slot 5032 | The reserved occurrence is invalidated and RATDMA can complete within the original deadline |
| 15 | Four-slot request with the same late conflict | `AIS_NO_ACCESS`, no burst |
| 16 | Short-lifetime period-64 block, restart with an empty extra-block configuration, request at 187.3 s | Retained old advertisement still grants slot 7028 |
| 17 | Same restart and cleared configuration, request at 246.8 s after every old extra block expires | `AIS_NO_ACCESS`, no burst |
| 18 | One-slot RATDMA request immediately after a phase-25 advertisement expires, while its last block still covers two future slots | Both covered starts are absent and the first start after the block remains eligible |
| 19 | Same restart, clock, request and legacy work with no extra advertisement | Both starts are present, isolating the retained extra block's protection |

The period-64 runs distinguish absolute advertisement phase from interpreting
the configuration against the current frame. The old phase has residue 52
modulo 64 at slot 7028, while frame 3's local phase has residue 62. The test
derives its supporting records from the actual serialized advertisement.
The 187.3 s request is later than the older frame-0 and frame-1 opportunities
at slots 7008 and 7018. It therefore isolates the frame-2 phase at 7028.

Runs 16–17 stop the shore node at 179.5 s, clear its extra-block configuration
at 179.6 s and restart it at 179.75 s. These two runs disable the parameter
mutability check to permit the test's stopped-node reconfiguration. Runs 18–19
use the same configuration clear and restart at 189.75 s to leave a legacy
planning window around the expiry check. The live
advertisement records survive the restart while subsequent advertisements
contain only the built-in entries. The negative run checks that all witnessed
old extra records have expired before submitting. Production parameter
mutability is unchanged by this fixture.

Runs 18–19 derive their times from the last pre-shutdown AIS 1 Message 20,
actually transmitted in slot 6629. Its one-minute lifetime ends at slot 8879.
With configured phase 25, period 64 and span five, the final occurrence starts
at 8877 and covers through 8881. The request arrives at 236.774333333333 s,
after expiry but before slots 8880 and 8881. Both starts are absent from the
retained-advertisement run and present in the no-extra-advertisement control.
Slot 8882 is eligible in both. The guarded run sends at 236.853333333333 s
in slot 8882, and the control sends at 236.8 s in slot 8880. Reserved access
is disabled and the current extra-block configuration is empty in both runs.

```mermaid
sequenceDiagram
    participant Ad as Decoded old Message 20
    participant MAC as Shore MAC
    participant App as Application
    Ad->>MAC: Final occurrence starts at 8877, span five
    MAC->>MAC: Advertisement lifetime ends at 8879
    App->>MAC: Submit after expiry
    MAC->>MAC: Exclude covered starts 8880 and 8881
    MAC->>MAC: Keep 8882 eligible
    MAC-->>App: Success in slot 8882
```

Run the selected fixture with the matching debug build.

```sh
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' -f 'M13716AisBinary8Fatdma\.test$'
```

All 20 runs passed in a manual debug executable run on 2026-12-08 with
configuration `General`, seed set 1, the generated fixture executable and
the implementation worktree's debug INET library. The manual command used
`-r 0..19 --check-signals=false --cmdenv-express-mode=false
--cmdenv-event-banners=false`. Its output is `/tmp/ais-fatdma-final-all.out`
and stderr is `/tmp/ais-fatdma-final-all.err`. The complete protocol runner
subsequently passed this file and all 45 other AIS protocol files. The
recorded selection is `complete-protocol.json` in the verification
artifact directory below.

The legacy timing comparison reran the matched four-slot cases 0 and 2
and five-slot cases 1 and 3 with the same debug INET library, configuration
`General`, seed set 1 and 255 s duration. A signal listener encoded and
decoded each actual shore Message 4 and Message 20, then recorded its
message ID, absolute start slot, frequency and RF start time. Each pair
produced identical sequences of 36 submitted legacy reports, comprising
21 Message 4 reports and 15 Message 20 reports. The first legacy report
was Message 4 at slot 375 on AIS 1 at 10 s. The last was Message 4 at slot
9375 on AIS 1 at 250 s. Both comparisons include the reports after the
application request at 132 s and after the FATDMA burst at slot 5032.

The first application difference is admission. With reserved access
enabled, the request waits for the advertised occurrence and submits one
burst at slot 5032. With the option disabled, the same request returns
`AIS_FRAME_TOO_LONG` at 132 s. Across both matched pairs, the application
outcome leaves the observed legacy transmission slots and frequencies
identical. This deterministic seed-1 comparison covers the four- and
five-slot control scenarios.

The timing probe used an isolated generated executable with one added
listener print in `receiveSignal()`. Its command was
`./M13716AisBinary8Fatdma_dbg -u Cmdenv -r 0..3 --check-signals=false
-n /home/miguel/workspace/inet-ais/src:.:/home/miguel/workspace/inet-ais/tests/protocol/lib
omnetpp.ini _defaults.ini --cmdenv-express-mode=false
--cmdenv-event-banners=false --cmdenv-log-level=info`.
All four cases passed and stderr was empty. The library SHA-256 was
`6a7439acb83bb5cf8281389ad09527cdd9779704ae4dafa7d883cda4754161e9`.
The probe source, INI, build log, raw output, extracted slot CSV and
comparison JSON are retained in
`/opt/workspace-opt/inet-ais-multislot-verification.K7K5Ko/fatdma-legacy`.

The standalone M03 debug build passed the nine selected Message 8,
RATDMA and shore reservation protocol files, including all 20 FATDMA runs.
The command and results are recorded in
`/opt/workspace-opt/inet-ais-multislot-series.4PBTRK/stage03-protocol.log`
and `stage03-protocol.json`.

The immediate parent `1f0b090f7572fccc96b1221f2ab18c0a6da3ea43` ran all
20 cases as separate processes with seed set 1. Its copied fixture omitted
the new `preferReservedBroadcastAccess` setting and printed the actual
socket result before the usual assertions. The four-slot positive stimulus
was refused with `AIS_FRAME_TOO_LONG` at 132 s. Runs 2, 3, 12, 14, 18 and
19 passed both revisions. Those controls cover default-off size refusal,
two-slot RATDMA and protection of a block's tail after advertisement expiry.
In the other 14 runs, the parent's size refusal precedes the reservation
selection or expiry outcome that the implementation cases assert.

The exact command, library and fixture hashes and all parent outcomes are
recorded in `parent-all-runs/m03-parent-all.json` under
`/opt/workspace-opt/inet-ais-multislot-verification.K7K5Ko`.
