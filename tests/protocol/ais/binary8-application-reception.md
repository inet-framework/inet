# Message 8 application service and mobile allowance

The [service test](M13716AisBinary8MobileAllowance.test) binds through the
ordinary optional application gates and verifies that a competing socket
gets a bind refusal. Each sender submits a successor after the previous
local confirmation. The receiver verifies the application octet and
alternation across the two physical frequencies. The sender checks that
the RF end calculated from the commitment time is within four seconds
of each accepted request.

Class A and Class B SO send twenty times in one frame. Their next request
is refused with the allowance result, including after closing and rebinding
the socket. A subsequent request succeeds in the next frame. The shore
variant sends twenty-one times in the same frame.

The fixture also transmits a single five-slot Message 8 burst from a
scripted radio. The application checks the decoded length and last octet.
W02 uses the shortest span that fits the received encoded burst under the
existing Annex 2 frame model. Message 8 carries no explicit slot count.

The [arbitration fixture](M13716AisBinary8Arbitration.test) varies the
submission time by one simulation tick on either side of the exact
four-second completion boundary. It checks the candidate window and the RF
end of the selected burst. A static-data update interrupts a pending
broadcast and the ordinary Class A static report subsequently transmits.
A Class B SO receive case counts one occupied slot after a single decoded
broadcast.

The shore cases compare an advertised 64-slot repeating reservation with
an empty configuration. An actual Message 20 is serialized and decoded
to identify its original phase. Slot 7028 remains excluded after frame
rollover and after a matched node restart only when the old advertisement
covers it.

## Receive association and Class B CS delivery

The [application reception fixture](M13716AisBinary8ApplicationReception.test)
sends a valid single-slot broadcast on AIS 1 at 2 s, a corrupted frame at
3 s and the same valid payload on AIS 2 at 4 s. The receiving stations
include Class A, Class B SO, shore, two Class B CS stations, and a vessel
without an application. One Class B CS station uses
`receiveBinaryBroadcasts=true` and the other keeps the default. Every
bound association closes at 3.5 s.

```mermaid
sequenceDiagram
    participant Radio as Scripted VHF radio
    participant MAC as Receiving AIS MACs
    participant Report as Passive report listeners
    participant App as Bound applications
    Radio->>MAC: Valid Message 8 on AIS 1 at 2 s
    MAC->>Report: Decoded Message 8 at each station
    MAC->>App: Delivery to Class A, Class B SO, shore and opted-in Class B CS
    Radio->>MAC: Corrupted Message 8 at 3 s
    App->>MAC: Close associations at 3.5 s
    Radio->>MAC: Valid Message 8 on AIS 2 at 4 s
    MAC->>Report: Decoded Message 8 at each station
```

The socket observers check the MMSI, DAC, FI, data and physical frequency.
Passive listeners require exactly the two valid reports from each station.
The [socket association module test](../../module/AisSocketAssociation_1.test)
exercises the association state machine separately.

## Application FIFO and cancellation

The [lifecycle fixture](M13716AisBinary8Lifecycle.test) uses a ready moored
Class A sender and a bound vessel receiver for the FIFO and close cases.
Both requests are submitted in one application event. The transmitter
checks the two distinct payloads and physical frequencies in order. The
receiver checks the decoded payloads and the sender correlates each
success ID with its local RF submission time.

```mermaid
sequenceDiagram
    participant App as Sending application
    participant MAC as AIS scheduler
    participant RF as Radio and remote receiver
    MAC->>MAC: Select two-slot static-report RATDMA candidates
    App->>MAC: Queue two Message 8 requests
    alt Close queued requests
        App->>MAC: Close before the first legacy attempt
        MAC-->>App: Close confirmation
        MAC->>RF: Scheduled Message 5
    else Keep socket open
        MAC->>RF: Scheduled Message 5 at the same slot
        MAC->>RF: Message 8 for first request on AIS 1
        MAC-->>App: First completion ID
        MAC->>RF: Message 8 for second request on AIS 2
        MAC-->>App: Second completion ID
    end
```

| Run | Stimulus | Observed behavior |
|---:|---|---|
| 0 | Queue two distinguishable broadcasts | Two matching RF submissions, receptions and completions in request order |
| 1–2 | Queue both requests behind a selected Message 5 cycle, then close or keep the socket | Both runs select 150 candidates, retain the first attempt at slot 4951 and send Message 5 on AIS 1 at slot 4970, 132.533333333333 s. Run 1 confirms close and emits zero request outcomes or bursts. Run 2 sends both payloads after Message 5. |
| 3 | Close while an application RATDMA cycle is active | One close confirmation with zero request outcomes or bursts |
| 4 | Close immediately after a successful RF submission | Close confirms at the submission time and the other vessel receives the complete payload afterward |
| 5 | Request access during listening and network entry, then submit invalid DAC, FI and length | Two `AIS_NOT_READY` results and three `AIS_INVALID_DATA` results, each with its request ID and no burst |
| 6 | Request access from an indirect-UTC station | `AIS_UNSUPPORTED` with the request ID and no burst |
| 7 | Submit with no receiving application | Exactly one RF submission and one local success |
| 8 | Queue a shore request at 0.05 s behind legacy work and submit again at 9 s | One expiry for the old request at 9 s and one later RF success for the new request |
| 9 | Receive an addressed Message 16 before the first retained application candidate | `AIS_INTERRUPTED` with zero stale Message 8 bursts. The assigned Message 2 uses slot 4970 on AIS 1. |
| 10–11 | Submit a shore request with three clear candidates before the next legacy boundary, or omit the request | Run 10 refuses access. Both runs send the next Message 4 on AIS 2 at 20 s. |
| 12–13 | Start moving at 30 m/s at 132.995 s, with a request at 132.99 s or a no-request control | Sensing at 133 s interrupts the active request before the first candidate. Both runs send the advanced position report on AIS 2 at slot 5063, 135.013333333333 s. |

The [restart fixture](M13716AisBinary8Restart.test) checks shutdown and
crash while Message 8 work is queued, followed by restart and a fresh
association.

The fixtures use seed set 1. Application reception runs for 5 simulated
seconds. The 14 FIFO, admission and lifecycle runs each cover 142 seconds.
The shared debug protocol runner passed the application reception and
restart files. The final 14-run lifecycle fixture passed in a separate
debug test executable with the same model library and signal-check
setting, with its run log in
`/tmp/ais-w01-lifecycle.AC139H/work/M13716AisBinary8Lifecycle/final.out`.

```sh
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716AisBinary8(ApplicationReception|Lifecycle|Restart)\.test$'
```
