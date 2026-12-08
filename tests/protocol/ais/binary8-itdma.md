# Message 8 through a scheduled mobile ITDMA carrier

The [fixture](M13716AisBinary8Itdma.test) drives the bound `AisSocket` on a
moving Class A or Class B SO station. It observes the production MAC's
transmitted reports and the shore receiver's decoded reports and socket
delivery. The source MMSI is 250000001. The 40 zero application octets with
DAC 0 and FI 1 encode to 432 bits and need two slots.

The station moves north at 3 m/s from a position 500 m from the shore
receiver. Class A uses a ten-second position interval and Class B SO uses
30 seconds. The UTC epoch is zero and every run uses seed set 1. Both
stations use the ordinary AIS radios and geographic coordinate system.

```mermaid
flowchart LR
    App[Bound socket on moving vessel] --> MAC[Production AIS MAC]
    MAC --> Radio[Vessel AIS radio]
    Radio --> Medium[AIS radio medium]
    Medium --> Shore[Shore AIS radio and MAC]
    Script[Scripted Message 20 radio] --> Medium
    Shore --> Receiver[Receiving socket]
    MAC -. reportTransmitted .-> Probe[Wire and outcome assertions]
    Shore -. reportReceived .-> Probe
```

After network entry, scripted Message 20 packets block every candidate
except the first in the next position report's selection interval. Each
entry reserves at most five slots. Its source is the same MMSI as the
shore receiver, whose normal Message 4 supplies the position qualification.
The injections finish before report planning. This makes the selected
position slots recur at the nominal interval, so an own allocation can
count down instead of being abandoned as random report selections drift.

The fixture then identifies a SOTDMA report whose transmitted timeout
is one. That field advertises the same slot in the next frame, where its
timeout will be zero. The application submits one simulation tick before
that known occurrence. This uses the production scheduler and the public
communication state. The test does not write the MAC's allocation table.
The nonzero-timeout control starts from timeout two instead. The
default-off scout selects Class A slot 12858 at 342.88 seconds and Class B
SO slot 15996 at 426.56 seconds.

```mermaid
sequenceDiagram
    participant MAC as Vessel MAC
    participant App as Socket application
    participant Shore as Shore receiver
    MAC->>Shore: SOTDMA report with timeout one
    Note over App: Record the same slot in the next frame
    App->>MAC: Two-slot Message 8 one tick before that slot
    MAC->>Shore: Class A Message 3 or Class B SO Message 18 with ITDMA selector
    Note over Shore: Increment targets one same-frequency block, keep is clear
    MAC->>Shore: One continuous two-slot Message 8 burst
    MAC-->>App: Correlated local success
    Shore-->>Shore: Decode and deliver all 40 octets
```

| Variant | Stimulus | Required observation |
|---|---|---|
| 0 | Enable reserved access | The scheduled carrier announces a two-slot block, followed by exactly one same-frequency burst and one success |
| 1 | Disable reserved access on the same timeline | The carrier retains SOTDMA and the application uses RATDMA |
| 2 | Close immediately after the carrier, then bind and submit again | The original burst is absent, close confirms once, and the new request respects the abandoned interval and switching guard |
| 3 | Submit before a report whose timeout remains nonzero | The scheduled report retains SOTDMA and the application uses RATDMA |
| 4 | Change static data immediately after the carrier | Earlier legacy work interrupts the application once and the reserved burst is absent |
| 5 | Spend all 20 RATDMA slots before the carrier | The announced two-slot burst still succeeds |
| 6 | Spend 18 RATDMA slots, send two ITDMA slots, then request two RATDMA slots | The final request still succeeds in the frame because ITDMA spends no RATDMA allowance |
| 7 | Receive an effective Message 22 after the carrier | The channel change interrupts the application once and the old-frequency burst is absent |
| 8 | Reserve only the last constituent of the control's target block | The selected block avoids that slot even though the control block's first slot remains clear |
| 9 | Receive a shore reservation for the carrier after its selection | The old carrier is absent, no application reservation commits and the application can use RATDMA within its original deadline |
| 10 | Apply synthetic report fields that make the ITDMA carrier exceed one slot | The ordinary Message 1 still uses the original slot, followed by RATDMA application access |
| 11 | Probe the receiving station's public RATDMA candidate sets | Both announced slots are excluded, the following slot is eligible, and both slots are eligible one frame later |

Variants 0–9 and 11 run for both mobile profiles. Variant 10 runs for
Class A. The allowance cases choose an
eligible carrier whose phase is at least 1000 slots into its frame. They
start the sequential preload at frame start plus one second. Class A uses
20 or 18 single-slot requests and retains AIS 1 as its next RATDMA channel.
Class B SO uses 18 or 16 single-slot requests followed by one two-slot
request, retaining AIS 2. This gives Class B SO enough time in the carrier's
frame to spend its allowance. Every successful preload is in that frame.

Preloads wait until the scripted Message 20 injections finish after each
position report. They also leave four seconds before the next report's
planning boundary. This keeps their radio sleep period from hiding the
incoming reservations and avoids using an eligible carrier for a preload.
The preload uses FI 2, the application request uses FI 1, and the follow-up
uses FI 3. The close and rebind probe uses FI 4. Every result is checked
against its original request ID.

The carrier assertions decode the 13-bit increment, the span code and the
keep bit. The successful application burst must start at the announced
absolute slot on the same physical frequency and finish within the
original four-second deadline. The receive application verifies every
octet. The cancellation checks require zero original Message 8 bursts.
For Class B SO the static update changes dimensions, which requests an
immediate Message 24 Part B. For Class A it changes the vessel name, which
advances the ordinary static report. The regional command covers the
station's actual position and switches both receive frequencies.

The last-slot conflict targets absolute slot 12910 for Class A and 16138
for Class B SO. These are the last slots of the two-slot control bursts.
The scripted one-slot Message 20 is received before carrier planning. The
carrier-blocking variant sends the reservation one slot before the carrier,
after selection and before the original RF start.

The independent Class A fit pair in the plan is also decoded and framed.
Its ordinary Message 1 encodes to 226 bits and fits one slot. The proposed
Message 3 encodes to 229 bits and exceeds the 228-bit encoded-data limit.
Variant 10 separately drives the production fallback. One tick before
the known carrier, it sets navigation status to undefined (15) and the
encoded rate of turn to -117. These fields change the encoded report
without rescheduling it.
The proposed increment-51, two-slot Message 3 encodes to 229 bits. Every
possible ordinary countdown-zero Message 1 in the configured replacement
interval still fits. The wire report at the original carrier slot remains
Message 1, the application succeeds through RATDMA, and both report
parameters are restored one tick after the carrier.

Variant 11 uses the receiver's bound socket to request a short RATDMA
probe after it decodes the application carrier. It inspects the public
`candidateSetEvaluated` snapshot and closes that socket before its first
RF attempt. If the receiver's next legacy planning boundary precedes the
announced block, it retries after that legacy report. Both announced
starts must be absent while the immediately following slot remains a
candidate. A second probe before the corresponding occurrence one frame
later requires both starts to be eligible. The receiver rebinds after
each cancellation, and every probe is stopped before RF submission.

Run the test after building the matching debug model library.

```sh
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' -f 'M13716AisBinary8Itdma\.test$'
```

The first isolated debug execution passed all 20 original runs at 1200 simulated seconds
per run. Its generated artifacts and logs are in
`/tmp/ais-itdma-scout-m62c1fej`. `run-final.log` records the successful
full selection. `run8.log`, `run9.log` and `run10.log` retain the detailed
wire witnesses for the corrected stimuli. The default-off controls keep
the carrier slots at 342.88 s for Class A and 426.56 s for Class B SO.
The Class B SO allowance variants use carrier 1002.693333333333 s.

The legacy-report comparison uses variants 0 and 1 for both profiles,
with seed set 1, the same debug library and 1200 simulated seconds. A
temporary copy of the generated fixture logs each decoded outgoing
position report. One simulation tick after each report and application
outcome, it also reads the scheduled `AIS access` event from the public
future-event set. This observation leaves the MAC's allocation and
calendar state intact.

| Profile | Carrier slot and time | Next legacy `PLAN` after the application burst, both controls | Previously announced opportunities used by both controls |
|---|---|---|---|
| Class A | 12858 at 342.88 s | 352.826666666666 s | AIS 2 slot 13233 at 352.88 s, then AIS 1 slot 13608 at 362.88 s |
| Class B SO | 15996 at 426.56 s | 456.506666666666 s | AIS 2 slot 17121 at 456.56 s |

The matched wakeups equal carrier time plus the ten- or thirty-second
reporting interval, less two slot durations. The next transmitted reports
therefore retain the nominal cadence and the existing commitments. The
wire histories agree before the carrier. Each Class A control transmits
114 position reports through 1200 s, and each Class B SO control transmits
38. Later uncommitted position choices can diverge after different RNG
draws and replacement announcements.

The comparison also enumerates every pre-carrier communication-state
announcement whose target falls after the carrier. Class A subsequently
skips AIS 2 slots 13991 and 14733 and AIS 1 slot 14358 in both controls.
That shared scheduler behavior limits the claim that every earlier wire
announcement is ultimately used. Enabling the application ITDMA path
introduces no additional skipped target in this comparison. Class B SO
uses its sole pre-carrier target after the carrier in both controls.

The isolated comparison artifacts are in
`/opt/workspace-opt/inet-ais-multislot-verification.K7K5Ko/itdma-legacy`.
`legacy-calendar.log` records four successful runs with empty stderr,
and `check-legacy.py` reproduces the matched wakeup and reservation
checks in `legacy-comparison.txt`. The library SHA-256 was
`6a7439acb83bb5cf8281389ad09527cdd9779704ae4dafa7d883cda4754161e9`
before and after the executions. From the isolated generated directory,
the execution command was

```sh
./M13716AisBinary8Itdma_dbg -u Cmdenv -r 0,1,12,13 \
    --check-signals=false \
    -n /home/miguel/workspace/inet-ais/src:.:/home/miguel/workspace/inet-ais/tests/protocol/lib \
    omnetpp.ini _defaults.ini --cmdenv-express-mode=false \
    --cmdenv-event-banners=false --cmdenv-log-level=info
```

The protocol runner passed the final 23 cases in debug mode. The selection
`0..21,23` applies the carrier-fit case to Class A and the allocation-map
case to both mobile profiles. The final rerun is recorded in
`/opt/workspace-opt/inet-ais-multislot-verification.K7K5Ko/final-itdma.log`.

The immediate parent `f08da6e74f61ce24f3d762308001313087156ee1` ran all
23 selected cases in separate processes with seed set 1. The copied
fixture kept the same configuration and printed the actual carrier
communication state and socket outcomes before the assertions. In 16
cases the parent submitted ordinary SOTDMA at the planned carrier slot,
including 342.88 s for Class A and 426.56 s for Class B SO. The reservation
assertion stopped those runs before the later application-slot checks.
The seven passing controls cover default-off access, nonzero countdown,
blocked carriers and the Class A carrier-fit fallback.

The exact command, library and fixture hashes and all parent outcomes are
recorded in `parent-all-runs/m04-parent-all.json` under
`/opt/workspace-opt/inet-ais-multislot-verification.K7K5Ko`.
