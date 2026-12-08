# AIS Message 8 broadcast service

**Revision 11 · 2026-12-08 · Complete.** W01 in the [AIS roadmap](ais-roadmap.md), prepared against `9d2e05b801080d17ecd0368a27a19eb72ba04579`. The verification section records the fixture coverage in the implementation.

## Scope and current behavior

An application should be able to bind locally, submit an immediate single-slot Message 8 broadcast, correlate its local terminal outcome and receive eligible broadcasts. W01 enables transmission for ready direct-UTC Class A, Class B SO and shore stations. Class B CS reception is optional and its transmission is disabled, following Table 42. A successful outcome marks local submission to the radio. The broadcast produces no VHF acknowledgement or automatic retry. W01 models RATDMA access only. Multi-slot receive interpretation and delivery are planned for W02. Other transmit access modes require separate scope.

The current [payload decoder](../../src/inet/linklayer/ais/AisMessageSerializer.cc) has no type 8 dispatch. The [frame codec](../../src/inet/linklayer/ais/AisFrameCodec.cc) accepts an encoded envelope of 128–512 bits before validating training, flags, stuffing, FCS and payload. The [MAC](../../src/inet/linklayer/ais/AisMac.cc) receives through `receiveIn[]`, updates peer state in `observe()` and forwards valid payloads on `reportOut`. Its scripted path admits one slot for every supported message except Message 5. The ordinary scheduler owns autonomous and configured transmissions. Existing [payload](../../tests/protocol/ais/M13716AisPayloadEncoding.test), [framing](../../tests/protocol/ais/M13716AisVhfFraming.test) and [shore command](../../tests/protocol/ais/M13716AisShoreAssignments.test) cases supply fixture patterns. None currently demonstrates a Message 8 service.

| Requirement | Source |
|---|---|
| Fields, variable length and equipment restrictions | A7-3.6, Tables 42 and 55–56 |
| Application identifier, DAC and FI | A4-2.1, Table 23 |
| Octet grouping, bit order and framing | A2-3.2.2, A2-3.3.7 |
| Priority 4, RATDMA default, four seconds and mobile allowance | A2-3.3.1.2, A2-3.3.4.2.1, A2-4.2.3, A2-5.2.1, Table 44 and notes 2 and 10 |
| Broadcast acknowledgement behavior and default channel use | A2-5.3.2, A2-4.1.2 |

[ITU-R M.1371-6, February 2026](https://www.itu.int/rec/R-REC-M.1371-6-202602-I/en)

## Design and service contract

### Payload and reception

Add a typed AIS chunk using the existing serializer registry, dissector and printer. The wire fields are the 6-bit ID, 2-bit repeat indicator, 30-bit source MMSI, 2 spare bits set to zero on transmission, 10-bit DAC, 6-bit FI and trailing application octets. The fixed prefix is 56 bits. The generic payload codec accepts 56–1008 bits on octet boundaries, allowing up to 119 application octets. Validate field widths and require the decoder to consume exactly the supplied payload. Receive and generic serialization preserve the 10-bit DAC value for inspection. Local origination accepts DAC 0–999 and FI 0–63, consistent with A4-2.1 reserving DAC 1000–1023. This is a range check. The application supplies an appropriate DAC/FI pair and complete wire octets, including any padding required by its data format.

Table 56 recommends at most 12 binary data octets for one slot, including the two DAC/FI octets. That leaves 10 application octets under its sizing guidance. A2-5.2.1 permits using the actual stuffing requirement within the intended slot count. Use the existing encoder and `fitsAisSlots()` for admission. The Annex 2 model allows up to 228 encoded bits in one 256-bit slot after its 8-bit ramp and 20-bit end guard.

A 56-bit payload has a 112-bit encoded base length before stuffing. C03 lowers the preliminary frame-length check to 112 bits and keeps the 512-bit ceiling and the existing integrity and typed-payload checks. Under the supported layouts, only Message 8 can pass below the former 128-bit minimum. On reception, use the actual received encoded length for the same Annex 2 fit check. Message 8 has no slot-count field. Decodable bursts exceeding one-slot fit remain available on `reportOut`.

For eligible single-slot Message 8 reception, update peer frequency and last-heard information and record the current slot for Annex 2 stations, using the existing arrival-to-slot conversion and physical-frequency key. Preserve position, position-report time and sync state. Message 8 carries no communications state and creates no future allocation. This observation can affect station counts and future candidate selection in scenarios with Message 8 traffic. Class B CS retains its existing peer-directory behavior and carrier-sense policy. Its C08 application delivery is disabled by default and configurable independently of Annex 2 processing.

### Application association and node composition

Add a local `AisSocket` using [SocketBase](../../src/inet/common/socket/SocketBase.h) for its identifier, gate and message tags. Only an `UNBOUND` socket can issue a bind. It enters `BINDING` until the MAC accepts it or returns a refusal. The MAC retains one accepted socket ID. If a second socket requests a bind, address the refusal to that socket and return it to `UNBOUND`. The first socket stays `BOUND`. Bind and close use the base send path and existing AIS protocol identity. Tag each reply with `SocketInd` for its recipient so `belongsToSocket()` can dispatch it.

Public `isOpen()` is true in `BOUND`. Use the base flag to satisfy `SocketBase::sendOut()` when sending control and data. Override the generic send operation so it cannot bypass AIS admission. The AIS-specific operation rejects submission synchronously when unbound, binding or closing. In `BOUND`, it returns a request ID that increases over the socket's lifetime. Each accepted submission receives one correlated local outcome unless close or whole-node shutdown terminates it. The caller supplies DAC, FI and data. The MAC supplies the local MMSI and repeat indicator zero. The serializer owns the spare bits.

Add scalar `appIn` and `appOut` gates to `AisMac`. Branch directly on `appIn` in `handleMessageWhenUp()` before the existing radio receive fallback. Add an optional `IApp` submodule to [AisVessel](../../src/inet/node/ais/AisVessel.ned) and [AisBaseStation](../../src/inet/node/ais/AisBaseStation.ned) with `hasApp = default(false)`. Connect `app.socketOut` to `mac.appIn` and `mac.appOut` to `app.socketIn` when enabled. Select the application type through its NED `typename`. This contract covers the direct connections in these node types. The existing scripted, receive, radio and report gates retain their roles. [IApp.ned](../../src/inet/applications/contract/IApp.ned)

An explicit close of a bound socket enters `CLOSING`. The MAC checks the socket ID and removes that association's queued requests. If its request owns the active RATDMA cycle, cancel its scheduler event, clear the cycle and resume ordinary planning. If a static report or shore command owns the cycle, it keeps its candidates and scheduled attempt. Release the association before sending the close confirmation. Earlier indications may arrive before that confirmation, which terminates all remaining requests and returns the socket to `UNBOUND`. A committed RF burst runs to completion, and the MAC retains station access history, including spent mobile allowance.

On whole-node stop or crash, clear the MAC association and transient requests in its existing handlers. Reset the application's socket locally on shutdown, including when `destroy()` is used during a whole-node crash, and bind again on restart. Only explicit close uses the asynchronous confirmation handshake.

```mermaid
sequenceDiagram
    participant App as Application
    participant Socket as AisSocket
    participant MAC as AisMac
    App->>Socket: close()
    Socket->>MAC: Close request
    MAC->>MAC: Cancel pending requests and release association
    MAC-->>Socket: Close confirmation
    Socket-->>App: Closed callback
```

### Application access and timing

At submission, store `dueTime = simTime()`. Check the association, supported profile, direct UTC and operational state. For a mobile require readiness, a successfully sent first position report, completion of the current entry phase and absence of quiet time. Check these conditions again before a queued request enters access and before commitment. Establish source identity. Check DAC, FI and the 119-octet payload limit before encoding, then check actual one-slot fit. Enqueue eligible requests in FIFO order subject to the mobile allowance below. Return a correlated local refusal for invalid input, expiration or unsuccessful access. Remove expired FIFO entries on new submissions and existing scheduler events. The four-second bound governs RF completion. A negative indication can arrive later when no relevant event runs sooner.

Anchor the nominal 150-slot selection interval at submission, from `slotAt(dueTime) + 1` through `slotAt(dueTime) + 150`. Planning after a wait searches only its unelapsed portion. The effective opportunities also have to finish by the next protected planning boundary, respect already allocated own opportunities and satisfy

`atSlot(s) + aisBitTime(8) + aisBitTime(encodedBitLength) <= dueTime + 4 s`.

Use `simtime_t` and the [production transmitter's](../../src/inet/physicallayer/wireless/ais/AisTransmitter.cc) separate rounding of the 8-bit ramp and the encoded duration. The existing MAC busy interval rounds their sum once and can differ by one tick. The completion limit uses modeled RF end and is a conservative W01 interpretation of the four-second rule. A request at 132 s with epoch zero has a nominal interval of 4951–5100 and an RF completion deadline of 136 s.

| Slot | RF start in seconds, rounded for display | Timing eligibility |
|---|---:|---|
| 4950 | 132.000000 | Current slot, outside the nominal interval |
| 4951 | 132.026667 | Potentially eligible |
| 5099 | 135.973333 | Potentially eligible |
| 5100 | 136.000000 | Any burst would end after the deadline |

Advance a waiting `PLAN` event when a new request can be considered sooner. At this extra wakeup, use C07's read-only calculation to find when legacy planning becomes actionable, including its advance before the nominal report due time. Run the ordinary report planner with its timing updates and reservation consumption when legacy work is actionable. If it is still early, try the FIFO head. After a terminal outcome, reconsider the next head at the next legal opportunity or restore the legacy wakeup when the queue is empty. Require at least four initial candidates whose RF ends by both the deadline and the planning boundary. Preserve own allocated slots, the opposite-channel switching guard and already scheduled legacy events, including shore commands. Reuse the [RATDMA correction](ais-ratdma.md) and the existing scheduler.

Recheck the boundary and access conditions after relevant updates and at the final attempt. Mobile sensing calls `updateTiming()` and `updateRegion()`. Also reconsider the boundary immediately after the `staticDataChanged` callback advances a Class A static report or requests a Class B SO Part B update, because that callback normally advances a waiting `PLAN` event immediately. Keep the existing assignment and retune cancellation paths. Abort an active request if an earlier boundary rules out a retained candidate or control handling cancels access. Clear the cycle, emit its negative outcome and restore the ordinary planning wakeup. A later boundary does not extend an active cycle.

The recommendation services equal-priority messages in FIFO order. W01's FIFO covers local Message 8 requests. It gives precedence to legacy work, including same-priority static reports. Arbitration protects committed opportunities and planning boundaries known before application commitment. A new demand that arrives during an application burst follows the ordinary MAC busy handling. Application attempts can also change the slot selected by a later uncommitted report through RNG draws, and received Message 8 traffic can change the observed slot map. W01 declines an initialization with fewer than four eligible candidates and omits the optional Class B SO current-slot alternative. The [RATDMA plan](ais-ratdma.md#standards-interpretation-and-model-conventions) documents the shared probability conventions.

In normal dual-channel operation, alternate successful Message 8 transmissions, starting on AIS 1. Failed requests and single-channel operation leave the next dual-channel choice intact. Honor the active transmit mode and tuned frequencies, and keep the existing autonomous report channel state. W01 uses the same alternation for shore as a model choice. This models A2-4.1.2's non-periodic message rule within the local service. The existing channel policy for configured shore commands remains in place.

For each transmitting mobile, retain the last frame in which a Message 8 was committed and its count across both channels. A candidate is ineligible when the count for its absolute AIS frame has reached 20. At admission, refuse for allowance only if every frame reachable within the request's time bound has exhausted its allowance. Recheck the actual transmit slot and update the count only after successful commitment. A request near rollover can use next-frame candidates if the other conditions hold. Closing and rebinding the socket leave the station count intact. A restarted mobile listens for one frame before it can transmit, so its old count has aged out. Other message types covered by the recommendation's combined allowance are outside W01. Shore has no mobile allowance.

```mermaid
sequenceDiagram
    participant App as AIS application
    participant MAC as AisMac
    participant VDL as VHF medium
    App->>MAC: Bind through AisSocket
    MAC-->>App: Confirm local association
    App->>MAC: Immediate Message 8 request with local ID
    MAC->>MAC: Admission and RATDMA within protected timing
    alt Successful submission
        MAC->>VDL: Single-slot Message 8 burst
        MAC-->>App: Local success for request ID
    else Admission or access failure
        MAC-->>App: Negative outcome for request ID
    end
```

## C01 through C04 codec and observation

### C01 — `doc: add: plan the AIS Message 8 broadcast service`

Pin the source and record existing AIS evidence and the expected impact of the series in this plan and the [model evidence ledger](../../doc/project/evidence/model/ais/results.md). Verify the documentation links and identify the test baseline. This commit changes no protocol behavior.

### C02 — `ais: add: encode and decode Message 8 payloads`

Depends on C01. Add the typed binary broadcast chunk in `AisMessage.msg` and its registry entry, dispatch and field coding in `AisMessageSerializer.cc`. The current [dissector](../../src/inet/linklayer/ais/AisProtocolDissector.cc) already calls the generic decoder, and the [printer](../../src/inet/linklayer/ais/AisProtocolPrinter.cc) reads the common ID and MMSI. Verify both through their existing entry points.

Add `tests/protocol/ais/M13716AisBinary8Payload.test` and `tests/protocol/ais/binary8-payload.md`. Decode independently assembled octets and compare every field and the payload length. The parent rejects type 8. Encode a **fresh** typed chunk from the expected fields and compare its bytes with an independent vector. An unmodified decoded `FieldsChunk` can replay its cached input. Include nonzero receive spares, confirm decoding accepts them and require zero spare bits in the freshly originated equivalent. Cover the 56-bit prefix, asymmetric DAC/FI/data, high 30-bit MMSI, nonzero repeat, empty and maximum application data, truncation below the prefix, non-octet input and an overlength payload. Verify packet dissection and printed identity. [FieldsChunkSerializer.cc](../../src/inet/common/packet/serializer/FieldsChunkSerializer.cc)

### C03 — `ais: fix: accept short valid Message 8 VHF frames`

Depends on C02. Adjust the lower framing check in `AisFrameCodec.cc` to allow a valid short typed payload after the existing VHF integrity checks. Add `tests/protocol/ais/M13716AisBinary8ShortFrame.test` and `tests/protocol/ais/binary8-short-frame.md`. Build an independent NRZI vector from payload `203b9aca040001`, FCS `0xe224` and zero stuffed bits. The 112-bit frame must recover ID 8, MMSI 250000001, DAC 0, FI 1 and empty application data. The C02 parent accepts the logical payload and rejects the frame at the 128-bit minimum. Mutate the FCS and flag, truncate the frame, mark it with RF error and supply unsupported and malformed short payloads with valid FCS. Require rejection in each case. Run the existing VHF framing cases and confirm the encoded ceiling remains 512 bits. C04 supplies receive-path evidence.

### C04 — `ais: add: observe single-slot Message 8 broadcasts`

Depends on C03. Change `AisMac.{h,cc}` at `receiveFrame()` and `observe()` to apply the single-slot policy. Add `tests/protocol/ais/M13716AisBinary8Observation.test` and `tests/protocol/ais/binary8-observation.md`. Seed a peer's position and synchronization with a position report, then receive its single-slot Message 8 on the other frequency. Require passive output and updated last-heard information while preserving the position, position-report time and sync. Include an unknown peer and a Class B CS carrier-sense control.

To observe the current-slot write, use a Class B SO receiver and two scripted transmitters. Occupy the same slot on AIS 1 with a decoded position report and transmit Message 8 on AIS 2. Compare with a run omitting only Message 8. With both receptions confirmed, `knownOccupiedSlotCount` for that frame must increase by one. Repeat the pair with the target AIS 2 slot already reserved by a decoded ITDMA announcement. The expected increase is now zero because both observations refer to the same slot and frequency. Check subsequent frame counts against their matched controls with other traffic held fixed. The C03 parent provides passive output but no increase in either pair. A two-slot scripted transmission belongs to W02.

## C07 Scheduler preparation

### C07 — `ais: refactor: share the next autonomous planning calculation`

Depends on R02 and C01. Extract only the next legacy action and its planning boundary from `AisMac.{h,cc}`. Read the first unelapsed retiring slot without erasing entries during inspection. Keep timing updates, pruning, reservation consumption and RNG at their original decision points. C09 reads the boundary when deciding whether there is time for access. Compare the parent's event order, report choice, channel, slot, reservation consumption and RNG-sensitive results using the existing AIS protocol suite and the change-selected regression set. This refactor has no new protocol behavior and uses existing tests.

## C08 Socket binding and reception

### C08 — `ais: add: bind applications and deliver Message 8 broadcasts`

Depends on C04 and can run before C07. Add `AisSocket.{h,cc}` and `AisServiceRequest.msg` in the AIS link layer. Update `AisMac.{h,cc,ned}`, `AisVessel.ned` and `AisBaseStation.ned` with the local association, optional composition and receive delivery. Put the default-off Class B CS receive option on the MAC. Supply the submission entry point so association checks run at this stage. A bound submission receives a correlated unsupported-transmission outcome without entering the scheduler.

Add `tests/module/AisSocketAssociation_1.test`, `tests/protocol/ais/M13716AisBinary8ApplicationReception.test` and `tests/protocol/ais/binary8-application-reception.md`. The module case uses the ordinary gates to verify submission rejection while unbound or binding, acceptance of bind confirmation, preservation of the accepted association on a second bind attempt, refusal while closing, and termination by close confirmation. Confirm a bound submission is refused with its own request ID and starts no access attempt. In the protocol case, script a valid single-slot transmission received by ordinary Class A, Class B SO and shore stations with bound applications. Require an indication containing the expected MMSI, DAC, FI, data and actual receive frequency, with passive output still available. Compare Class B CS opt-in and default, no application, failed decoding, and a valid burst after close. The C04 parent offers passive output without an application association. C08 adds local delivery before transmission activation.

## C09 through C12 transmission and examples

### C09 — `ais: add: transmit single-slot Class A Message 8 requests`

Depends on R03, C07 and C08. Extend the request and outcome handling in `AisSocket.{h,cc}` and `AisServiceRequest.msg` as required, and add the FIFO, admission, deadline, allowance and RATDMA arbitration to `AisMac.{h,cc}`. This is the first application consumer of the corrected RATDMA. The parent offers bind and delivery but no application-originated RF. Use [the R02 fixture patterns](ais-ratdma.md#commit-series) and the existing radio taps. Add the four protocol cases below and `tests/protocol/ais/binary8-class-a-transmission.md`.

| Proposed test under `tests/protocol/ais/` | Stimulus and required observation after C09 |
|---|---|
| `M13716AisBinary8ClassAAccess.test` | Bind an operational direct-UTC Class A transmitter with MMSI 250000001 and known free slots. Check data, origin MMSI, repeat zero and a matching outcome against the actual burst. Send another request to verify channel alternation. In boundary runs, control three earlier eligible slots and a fourth target slot. Choose the submission time from the target RF end minus 4 s, then vary it by one simulation tick. Verify the first three slots are rejected with a fixed seed in the accepting variants. Assert the target is eligible at or before the limit and is excluded when late or when starting at the deadline. With DAC 0 and FI 1, compare 14 zero data octets (224 encoded bits) with 14 all-ones octets (246 bits). Only the former fits. Check out-of-range DAC and FI, listen-only and entry refusal, indirect UTC and Class B CS submission. With no receiving application, observe no VHF acknowledgement or automatic retry. |
| `M13716AisBinary8Arbitration.test` | Request access during waiting `PLAN` and separately during a committed report event. Verify early consultation only in the first case and the same previously committed slot in the second. Limit the effective set before the boundary to three slots and require refusal. During separate active attempts, change motion to advance position reporting and change a Class A static-data parameter between sensing events. Require cancellation by the planning time observed in a stimulus-matched control, then observe the legacy report in an eligible opportunity. Compare exact report slots where the fixture fixes the legacy slot. Deliver a valid regional retune or assignment during another attempt and require no stale application transmission. Keep one request queued behind legacy work past its deadline, submit another request and require one expiration outcome for the old request. |
| `M13716AisBinary8MobileAllowance.test` | Use a stationary, direct-UTC Class A vessel with moored navigation status and confirmed 180-second reporting cadence. Start at 132 s with an otherwise free interval and submit on each preceding terminal indication. Require twenty legal sends in the 120–180 s AIS frame and an allowance-specific refusal for an otherwise eligible request whose deadline is still before 180 s. Rebind and confirm the exhausted allowance remains. Submit again just before rollover and require at least four next-frame candidates, a send on or after 180 s and the new frame's allowance to start at one after commitment. A run with fewer than twenty successful sends leaves the allowance boundary unverified. |
| `M13716AisBinary8Lifecycle.test` | Close with an active application cycle and queued requests. Require aggregate cancellation and no old-association outcomes after confirmation. Repeat with the requests queued behind an active static-report RATDMA cycle. Compare its surviving candidates, next attempt and transmitted report with a same-seed run in which the socket stays open. Close after an application RF commitment in a separate run and observe the existing burst finish. Stop or crash the node with queued work, restart it, and verify a fresh association and absence of stale transmissions. The mobile listens for one frame after restart, so its old allowance has aged out. |

In the Class A access case, submit two distinguishable payloads before either has a terminal outcome. Match RF order and the two local success IDs to submission order. Also submit 120 application octets and require a correlated refusal with no RF. For the arbitration case that refuses three initial candidates, compare the next legacy report against a no-request run with the same stimulus and seed. Refusal before the first probability draw gives a deterministic control for the early planning wakeup.

### C10 — `ais: add: enable Class B SO Message 8 RATDMA access`

Depends on C09. Enable Class B SO in `AisMac.{h,cc}` only when W01 can initialize at least four eligible candidates before the effective boundary. For initialization and replenishment, use the existing free-on-both-channels class, including allocations classified free by the distance rule. This implements the Class B SO free-candidate requirement without applying the shared intentional-reuse supplementation or entering the current-slot alternative. Preserve autonomous Class B SO position behavior.

Add `tests/protocol/ais/M13716AisBinary8ClassBSoAccess.test` and `tests/protocol/ais/binary8-class-b-so-access.md`. On the C09 parent all Class B SO application submissions fail profile admission. On C10, bind a stationary initialized direct-UTC station and confirm its first position report, completed entry phase and nominal 180-second cadence. Submit at 132 s and verify AIS 1, nominal slots 4951–5100, effective end 5099 and the absence of competing own opportunities in those slots. On AIS 1 make 4951–4953 free and block 4955–5099 using 29 five-slot blocks starting at 4955, 4960 through 5095. Keep AIS 2 free. Announce blocks through the R02 ITDMA generator at slots `4700 + 3j`, using the same peer identities and checking every announcement's reception. Vary slot 4954 as follows.

| Slot 4954 | Class A control | Class B SO after C10 |
|---|---|---|
| Free | Four eligible candidates | Four eligible candidates and one permitted burst |
| Intentionally reusable | Four after supplementation | Three, with an access refusal |
| Unavailable | Restricted attempt refused | Restricted attempt refused |
| Allocated but distance-classified free | Eligible | Eligible |
| Free initially, then blocked by an unavailable-position peer | Replenish with an eligible reuse slot if one is needed | An intentionally reusable replacement remains excluded |

For the loss variant, start with free slots 4951 and 4953–4955, a single reusable slot 4956 and unavailable slots elsewhere in the interval. Use the existing scripted path to deliver an unavailable-position peer's AIS 1 announcement at 4952 allocating 4954 after rejection at 4951. Confirm reception ends before the 4953 attempt. Require Class A to add 4956 and Class B SO to retain only 4953 and 4955 while still applying the retained-cycle rules. Assert actual candidate membership, refusal or RF commitment, and the selected classification. Record the seed and autonomous timing. A mismatch in fixture reception or schedule makes the case inconclusive.

### C11 — `ais: add: enable shore Message 8 RATDMA access`

Depends on C09 and may proceed independently of C10. Enable shore in `AisMac.{h,cc}`. Protect the actual planning boundaries of configured commands and fixed Message 4 and 20 transmissions, including the opposite-channel switching guard at known own transmissions. Check configured FATDMA blocks and still-effective blocks from committed Message 20 advertisements on the candidate frequency. Use the same rule as the receiver. Each offset is relative to the actual transmit slot, and a block starting before the advertisement's lifetime ends reserves its full span. A configured increment need not divide 2250, so interpreting an old advertisement against the current frame can miss a reserved slot. On shore nodes with an application gate connected, retain the advertised absolute starts, periods, spans and expiry. Drop each record after its last covered slot, while processing ordinary planning. The records remain effective across a restart of the same direct-UTC station. Keep this check in the application RATDMA path and reuse the existing reservation fields. Shore has no mobile allowance.

Add `tests/protocol/ais/M13716AisBinary8ShoreAccess.test` and `tests/protocol/ais/binary8-shore-access.md`. Configure a direct-UTC shore station with fixed report opportunities and free gaps, bind and submit a fitting broadcast. The parent refuses the profile. Require C11 to send in an eligible gap with the same fixed-report slots as a run without requests. In a blocked variant, leave three otherwise free candidates before the next fixed-report planning boundary and make the potential fourth part of an advertised FATDMA block. Use a configured increment of 64 so a reservation advertised before a frame boundary has a different phase from one advertised afterward. Derive the target from an actual decoded Message 20 and compare candidate sets after rollover. Repeat with a restart while the advertisement is valid, using a control with the same restart. Require refusal and the same fixed schedule as the corresponding control. After expiry, verify an otherwise eligible slot in the old phase can be used if no other reservation covers it. In a separate workload with enough legal opportunities, reuse C09's sequential submissions and require a twenty-first successful shore send in the same frame.

### C12 — `examples: add: demonstrate AIS Message 8 broadcasts`

Depends on C10 and C11. Add `src/inet/applications/ais/AisBinaryBroadcastApp.{h,cc,ned}` implementing `IApp` and a `BinaryBroadcast` configuration in `examples/ais/omnetpp.ini` with instructions in `examples/ais/README.md`. Use DAC 0 for test data. Bind at startup and configure the mobile's first send after both bind confirmation and completion of network entry. Give the shore sender a separate send time. An ordinary receiving application checks the decoded data from both stations. Include a receiver without an application as a passive control. Record the seed, duration, actual channel, sender, local outcome and autonomous report activity. Update the AIS user documentation and applicable release note. Model behavior tests are owned by C02–C11.

## Verification and dependencies

The [mobile allowance fixture](../../tests/protocol/ais/M13716AisBinary8MobileAllowance.test)
covers the socket, allowance and multi-slot delivery. The
[arbitration fixture](../../tests/protocol/ais/M13716AisBinary8Arbitration.test)
checks tick-exact deadlines, preemption, current-slot occupancy and advertised
shore reservations after rollover and restart. The
[verification record](../../doc/project/evidence/model/ais/results.md#ratdma-and-message-8)
lists the executed checks.

The [socket association module test](../../tests/module/AisSocketAssociation_1.test)
exercises the ordinary application gates and Class B CS submission refusal.
The [restart fixture](../../tests/protocol/ais/M13716AisBinary8Restart.test)
checks active and queued requests across shutdown and crash, including
fresh binding and refusal during the restarted vessel's listen period.
The [application reception and lifecycle fixtures](../../tests/protocol/ais/binary8-application-reception.md)
check Class B CS opt-in, passive reception after close, FIFO ordering,
in-flight RF completion, queued expiration, and cancellation on motion
and assignment changes. The [Class B SO access fixture](../../tests/protocol/ais/binary8-class-b-so-access.md)
compares its single-slot candidate policy with Class A, including a
distance-classified free allocation and late loss of a free candidate.
The [shore access fixtures](../../tests/protocol/ais/binary8-shore-access.md)
check live reservation exclusion and three-candidate refusal in separate
controlled runs. The expired reservation case witnesses transmission in the
old phase and checks exact fixed-report timing against a no-request control.
The [acceptance follow-up](../../doc/project/evidence/model/ais/results.md#ais-plan-acceptance-follow-up)
lists the final builds and regressions.

Build the debug library after changes to compiled source or message definitions. Use the [protocol test runner](../../tests/protocol/lib/AUTHORING.md#10-running-tests) with the applicable basenames. For example, C09's selection is

```sh
make -j"$(nproc)" MODE=debug
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716AisBinary8(ClassAAccess|Arbitration|MobileAllowance|Lifecycle)\.test$'
```

For C02, C03, C04, C08, C10 and C11 use the corresponding suffixes `Payload`, `ShortFrame`, `Observation`, `ApplicationReception`, `ClassBSoAccess` and `ShoreAccess`. Run the C08 module case with `opp_run_module_tests --load . -p inet -m debug -f 'AisSocketAssociation_1\.test$'`. Compare each behavior commit with its immediate parent. Where a new API prevents the same fixture from building on the parent, record the missing API and use a behavior-equivalent fixture or negative control. Keep the scenario, witness events, expected before and after results, and execution evidence in the named reviewer document for each behavior commit.

Run the full AIS protocol suite and the change-selected regressions under the [project gates](../../doc/project/guide/run-the-gates.md). Use the existing AIS recorded configurations listed in the [RATDMA verification](ais-ratdma.md#verification) as controls for legacy traffic. No change to their expectations is predicted from W01 with the optional application absent. Build in debug and release and check the feature-disabled configuration before publication. Any expectation changes follow the [baseline procedure](../../doc/project/guide/change-a-baseline.md).

```mermaid
flowchart TD
    C01 --> C02 --> C03 --> C04 --> C08 --> C09
    C01 --> C07
    R01 --> R02 --> R03 --> C09
    R02 --> C07 --> C09
    C09 --> C10 --> C12
    C09 --> C11 --> C12
```

C05 and C06 moved to R02 and R03. See the implementation evidence above for the executed Message 8 cases.
