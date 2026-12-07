# Packet-level GMSK PHY for terrestrial AIS

**Completed on `inet-ais` at `4b4841ac44` on 2026-12-07.** The maintainer selected packet-level GMSK with calibrated reception and the existing terrestrial AIS scope. The implementation uses the receiver and noise reference selected by the preflight against parent `1e12535f12`. [Original AIS plan](../pending/ais.md) · [Implementation evidence](../../tests/protocol/ais/phy-gmsk-reception.md)

## Objective and acceptance

Give INET users an AIS reception model that estimates packet loss from received power, noise, co-channel overlap and the actual encoded frame length. Use it for existing Class A, Class B SO, Class B CS and shore stations on AIS 1 and AIS 2, including the branch's existing terrestrial channel reassignment. Preserve the deterministic threshold model as the default so existing configurations retain their outcomes and random-number sequence. Opt into the calibrated model in a new example configuration.

The calibrated mode is complete when a reproducible reference supports its packet-error curves, controlled INET tests demonstrate the same reception tradeoffs, and a user can select the mode in the harbor example. Evaluate isolated weak and strong signals, unequal-power overlapping signals, and one- and two-slot frames. Deliver one report when the PHY reception succeeds and the frame passes MAC validation. A PHY error or invalid frame produces zero decoded reports. Preserve simultaneous reception on different tuned channels, suppression during own transmission, retune behavior, Class B CS energy sensing, and current transmit timing and power selection.

This phase covers nominal GMSK over the scalar medium with ideal separation between distinct channels. The runtime keeps the existing scalar RF envelope. Sampled I/Q is used only in the offline reference. RF masks and transients, oscillator offsets, RF blocking and saturation, adjacent-channel rejection, new maritime path loss, satellite channels and Message 27 are outside this phase. The performance claims apply to the calibrated packet-level cases.

## Current production path

| Owner | Current behavior |
| --- | --- |
| `AisMac::tryTransmit` and `AisFrameCodec` | The MAC admits the report against its slot span, builds the NRZI burst, requests frequency, bandwidth and power, and sleeps both local receivers until the end of the transmission. The codec supplies the training sequence, flags, stuffing and FCS. [MAC](../../src/inet/linklayer/ais/AisMac.cc) · [Codec](../../src/inet/linklayer/ais/AisFrameCodec.cc) |
| `AisRadioPort` and `AisTransmitter` | The port has one transmitter and two independently tuned receivers. The transmitter sends a scalar `GenericTransmission` with a profile-dependent ramp of eight or three bit periods followed by the actual encoded length at 9,600 bit/s. The latter already includes the 24 training bits. [Port](../../src/inet/physicallayer/wireless/ais/AisRadioPort.ned) · [Transmitter](../../src/inet/physicallayer/wireless/ais/AisTransmitter.cc) |
| `AisRadioMedium`, `AisTunableRadio` and `AisReceiver` | The scalar medium computes path loss, received power and interference. The receiver checks the tuned band and `-107 dBm` sensitivity, attempts overlapping receptions and uses the inherited default minimum-SNIR threshold of `6 dB`. The tunable radio suspends reception during retuning and publishes the listening change. [Medium](../../src/inet/physicallayer/wireless/ais/AisRadioMedium.ned) · [Tunable radio](../../src/inet/physicallayer/wireless/ais/AisTunableRadio.cc) · [Receiver](../../src/inet/physicallayer/wireless/ais/AisReceiver.cc) |
| `Radio::endReception` and `AisMac::receiveFrame` | The radio obtains a cached decision from the medium. `ReceiverBase` marks a failed reception with the packet bit-error flag. The MAC rejects that flag or an invalid frame through `decodeAisFrame`, then uses a valid reception's start time and input channel for AIS timing and slot observations. The Class B CS power history is computed separately by the MAC from scalar interference and noise. [Radio](../../src/inet/physicallayer/wireless/common/radio/packetlevel/Radio.cc) · [Receiver base](../../src/inet/physicallayer/wireless/common/base/packetlevel/ReceiverBase.cc) · [MAC](../../src/inet/linklayer/ais/AisMac.cc) |

## Standards and calibration

ITU-R M.1371-6 Annex 2 §§ A2-1.2.4 and A2-2.1 to A2-2.6 and Annex 6 § A6-4.2 specify the terrestrial PHY. The nominal settings are 161.975 MHz and 162.025 MHz in 25 kHz channels, 9,600 bit/s, a 24-bit training sequence, transmit BT 0.4, receive BT 0.5 and modulation index 0.5. BT is the filter bandwidth times the bit period. GMSK follows NRZI. Before NRZI, the Class B CS training sequence starts with zero. Annex 2 permits either starting bit. Use the production convention of starting with zero as a common reference. [Annex 2](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.1371-6-202602-I%21%21PDF-E.pdf#page=14) · [Annex 6](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.1371-6-202602-I%21%21PDF-E.pdf#page=85)

Use the 20% packet error rate (PER) limit at −107 dBm at zero frequency offset as a sensitivity benchmark. For co-channel reception, Table 7 gives 20% PER at a 10 dB wanted-to-unwanted ratio and refers Class B SO to Table 36. Table 36 also applies to Class B CS under § A6-4.2.3 and gives wanted and unwanted powers of −101 dBm and −111 dBm at nominal frequency. Use that power pair as the common simulated co-channel benchmark. The INET fixtures approximate the nominal points at the documented powers, noise and overlap. [Table 7](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.1371-6-202602-I%21%21PDF-E.pdf#page=16) · [Table 36](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.1371-6-202602-I%21%21PDF-E.pdf#page=88)

1. **Generate independent reference observations.** Build NRZI vectors independently of INET. Shape the frequency pulse with transmit BT 0.4 and integrate it into continuous phase at modulation index 0.5. The preflight frequency discriminator exceeded the common feasibility bound. The selected receiver uses a BT 0.5 receive filter, training correlation for timing and carrier phase, and coherent sequence detection using the phase history of the known training bits. Search one bit period for the fractional sample phase at the nominal training onset. If no candidate exceeds the frozen correlation threshold, return no lock. Record the false-lock rate per noise-only window. Count a correct acquisition when the selected training start is within half a bit period of the actual start.

   For each tested SNR save the counts of trials, correct acquisitions and exact post-training bitstream matches after acquisition. Fit with isolated Message 1 and Message 5 bursts across additive white Gaussian noise levels and several stuffed lengths. Use new bit patterns and seeds in the holdout runs. Include a Message 18 with the three-bit Class B CS ramp to check that the same tables apply to both ramp lengths. For co-channel trials synthesize two GMSK bursts, randomize the relative carrier phase and match the INET fixture's receive powers and occupancy intervals, including carrier energy during the ramp. Record the vectors, receiver settings, effective noise bandwidth, sample rate, normalization, arrival offsets, seeds and counts in `tests/protocol/ais/gmsk-reference.json`. Give the regeneration command and dependencies in the C1 reviewer document.
2. **Choose one power reference.** Express calibration ratios against equivalent input noise in the 25 kHz listening channel. At a complex-baseband sample rate `fs` above 25,000 samples/s, represent a 25 kHz noise power `N25` with white noise of total complex sample variance `N25 * fs / 25,000` before receive filtering. Each quadrature has half that variance. Normalize the reference results to wanted input power divided by `N25`, with the same power convention for the calibrated tables and the scalar listening band.

   The installed fixed receiver noise contribution is 0 W. Both nominal benchmarks use the same one-slot Message 1 and the medium's −117 dBm background. The independent waveform check at the exact isolated sensitivity anchor also measures the co-channel result at the resulting higher noise level. See the [normalization evidence](../../tests/protocol/ais/phy-gmsk-reception.md#reference-and-fit).
3. **Check the normalization against both benchmarks.** Let `S` be the linear −107 dBm sensitivity input, `W` and `I` the −101 and −111 dBm co-channel inputs, `B` the −117 dBm background and `q` the fitted one-slot 20% PER crossing as a linear power ratio. A common total noise `N` can meet both modeled PER limits only when `B <= N <= min(S/q, W/q − I)`. For these powers the feasible interval is empty above about 9.03 dB. Anchoring the isolated sensitivity at exactly 20% PER with `N=S/q` also requires `q <= (W − S)/I`, about 8.74 dB, for modeled full overlap. These bounds describe the scalar approximation. The waveform adds a modulated interferer whose effect can differ from white noise at the same power.
4. **Validate against held-out trials.** Freeze the tables, receiver noise and domain bounds using fitting data. For each isolated holdout vector, including Message 18 with the three-bit ramp, compare the modeled and held-out input SNR at PER values of 10%, 20%, 50% and 90%. Bracket each crossing with sampled SNR points and interpolate on the dB axis. Require agreement within 1 dB. For co-channel holdouts compare full overlap at the nominal power pair, short and long data-only overlap at the same powers and arrival start, and interference that overlaps training. Require agreement within five percentage points of held-out PER for each. Use enough trials for a 95% Wilson interval half-width of at most two percentage points per evaluated holdout point. Report both nominal model predictions against the 20% limits and report the holdout uncertainties separately. If a candidate misses the criteria, record the failure and validate any revised fit with fresh holdout seeds and frame vectors. Install coefficients only after the criteria pass. These checks cover the reference and the listed scenarios. Equipment conformity is outside scope.

## Design and ownership

Expose `receptionModel` on `AisRadioPort` and use it as the default for `receiver[*].receiver.receptionModel` on the two receive chains. `AisRadioPort` and a directly configured `AisReceiver` default to `"threshold"` and also accept `"gmsk"`. Diagnose unknown values during initialization. Retain the scalar `GenericTransmission` and use the standard receiver decision and result path. The packet carries the encoded bit count and the transmission carries timing. A fixed stochastic error rate cannot respond to noise or overlap, while the APSK receiver expects an APSK transmission. Keep the calculation local to `AisReceiver` and the fitted values immutable. Store the fitted knots, cutoff and normalization in the manifest alongside the reference counts. Have the offline generator emit the corresponding C++ initializers and check them against the installed tables in C1. The runtime reads the compiled values. [Radio port](../../src/inet/physicallayer/wireless/ais/AisRadioPort.ned) · [Stochastic error model](../../src/inet/physicallayer/wireless/common/errormodel/packetlevel/StochasticErrorModel.cc) · [APSK receiver](../../src/inet/physicallayer/wireless/apsk/packetlevel/ApskReceiver.cc)

1. **Eligibility.** In threshold mode preserve the inherited success method and every existing receiver parameter. In GMSK mode retain scalar band matching and admit matching `GenericTransmission` packets marked with the registered `aisFrame` protocol and with encoded content beyond the 24 training bits. Resolve the protocol identity through `Protocol` during initialization. Compare `PacketProtocolTag` at reception without including the link-layer codec or decoding the payload. Short energy-only pulses remain interference and contribute to Class B CS sensing. Use zero as the scalar analog power cutoff and let the calibrated probability handle the weak-signal boundary. Verify a below-sensitivity signal reaches the receiver and is attempted. The stock AIS medium uses no signal delivery range filter or neighbor cache. Interference still goes through `isInInterferenceRange()`, which in the stock AIS setup uses an unspecified range because its receivers expose no minimum interference power. Keep that setup for calibration. Document that a custom range limit or neighbor cache can remove signals before GMSK evaluates them. The `sensitivity`, `snirThreshold` and `snirThresholdMode` settings control threshold mode. Diagnose `ignoreInterference = true` in GMSK mode. [Protocol registry](../../src/inet/common/Protocol.cc) · [Medium filters](../../src/inet/physicallayer/wireless/common/medium/RadioMedium.cc) · [Medium range calculation](../../src/inet/physicallayer/wireless/common/medium/MediumLimitCache.cc)
2. **Probability.** Use `getDataStartTime()` and `getDataEndTime()` for the encoded interval. It begins after the profile-dependent RF ramp and ends at RF completion under the stock propagation model, which applies the same delay to both ends of a burst. Set the training boundary at `24 / encodedBits` of that interval, rounded once to simulation time. Partition the scalar noise power over the training and post-training intervals and keep only positive-duration intersections. For each piece, divide wanted power by background, interference and fixed receiver noise summed in watts. The burst's own ramp contributes RF interference to other receivers. [Transmitter timing](../../src/inet/physicallayer/wireless/ais/AisTransmitter.cc) · [Scalar noise computation](../../src/inet/physicallayer/wireless/common/analogmodel/scalar/ScalarMediumAnalogModel.cc)

   The training table maps minimum effective SNIR to acquisition probability. Training overlaps with the same minimum SNIR produce the same acquisition estimate. After training, the data table maps effective SNIR to loss per bit, `−log(conditional frame success) / post-training bit count`. Fit a nonincreasing curve across both frame lengths using conditional success counts and regularize endpoint counts to keep the losses finite. Give each post-training piece its share of the `encodedBits − 24` remaining bits, in proportion to its duration. Sum the losses weighted by these bit counts. Whole-burst success is acquisition probability times the exponential of the negative sum. The duration of interference changes the data calculation through those weights.

   Interpolate both tables on the dB axis and hold the nearest fitted value outside each table's domain, except below the acquisition table's low endpoint where acquisition is zero. Extend the reference sweep until that endpoint has a 95% Wilson upper bound of at most 1% on acquisition, then record this cutoff with the coefficients. Clamp weak data intervals to the worst fitted finite loss so a brief overlap does not become an automatic whole-frame failure. The scalar medium accumulates power changes in watts, and subtracting the last finite interferers can leave a small negative roundoff residue. Clamp finite negative scalar noise samples to zero at the GMSK decision boundary before adding receiver noise. Diagnose nonfinite powers or negative wanted power. Zero wanted power gives deterministic failure. Positive wanted power with zero total impairment power throughout the encoded interval gives PHY success. [Scalar power accumulation](../../src/inet/physicallayer/wireless/common/analogmodel/scalar/ScalarMediumAnalogModel.cc)
3. **Decision and result.** Validate GMSK at initialization against scalar receive and medium analog models and whole-burst reception on the parent radio. Override the receiver's success hook and evaluate it on the normal radio path at the end of reception. The start path checks eligibility and consumes no draw. `RadioMedium` invalidates cached interference, noise and SNIR when later transmissions overlap, but retains decisions already made. Tests and diagnostics may therefore inspect eligibility before the end and must defer requests for the cached success decision until completion. Use the receiver's OMNeT++ RNG 0 once for a nontrivial probability. Mark failure when the uniform draw is below PER, with no draw at PER zero or one. Emit one GMSK-only debug log entry when computing the decision. Include the receiver, transmission ID, frequency, wanted power, training start, acquisition probability, predicted PER and outcome. This gives the tests the training boundary used by the calculation and gives the harbor example a model value alongside the actual result. Generic `SnirInd` reports medium statistics and the inherited `ErrorRateInd` is populated only for special SNIR cases. Reuse the existing receive result, bit-error flag and timing. Subsequent cache reads do not sample or log a new decision. The MAC still checks FCS, and radio-mode changes still abort receptions during retuning or own TX. [Decision cache](../../src/inet/physicallayer/wireless/common/medium/RadioMedium.cc) · [Generic receive result](../../src/inet/physicallayer/wireless/common/base/packetlevel/ReceiverBase.cc) · [Radio reception events](../../src/inet/physicallayer/wireless/common/radio/packetlevel/Radio.cc)

```mermaid
flowchart TD
    M["Sending AisMac and AisFrameCodec"] -->|NRZI bits, band and power| T[AisTransmitter]
    T -->|Timed scalar burst| S["RadioMedium with scalar analog model"]
    S -->|Received power and interference| P["AisReceiver evaluates success"]
    P -->|PHY outcome| K["RadioMedium caches the decision"]
    K -->|Received frame result| R[AisTunableRadio]
    R -->|Frame with timing and bit-error flag| D["Receiving AisMac and AisFrameCodec"]
    S -->|Scalar energy history| C["Class B CS sensing in AisMac"]
```

### Class diagram

`AisRadioPort` composes one transmit radio and two receive radios in NED. The class diagram shows the C++ types used by those submodules. C1 adds the mode setting and the GMSK success calculation to the existing receiver path. `AisRadioMedium` uses the common `RadioMedium` C++ class with scalar analog models. [Radio port](../../src/inet/physicallayer/wireless/ais/AisRadioPort.ned) · [Receiver](../../src/inet/physicallayer/wireless/ais/AisReceiver.h) · [Medium configuration](../../src/inet/physicallayer/wireless/ais/AisRadioMedium.ned)

```mermaid
classDiagram
    direction TB
    class AisRadioPort {
        <<NED>>
        receptionModel
    }
    class AisReceiver {
        +setFrequency(Hz)
    }
    class AisTunableRadio {
        +tune(Hz)
    }
    class ICommunicationCache {
        <<interface>>
    }
    AisMac ..> AisRadioPort : exchanges frames through gates
    AisRadioPort *-- "1" Radio : transmit chain
    AisRadioPort *-- "2" AisTunableRadio : receive chains
    Radio <|-- AisTunableRadio
    Radio --> AisTransmitter : AIS transmitter submodule
    AisTunableRadio *-- "1" AisReceiver : receiver submodule
    GenericReceiver <|-- AisReceiver
    SnirReceiverBase <|-- GenericReceiver
    AisTransmitter ..> GenericTransmission : creates
    Radio --> RadioMedium : sends bursts and requests results
    RadioMedium --> ICommunicationCache : stores reception decisions
    AisReceiver ..> ScalarNoise : evaluates in-band impairment
    note for AisReceiver "C1 overrides the success hook for calibrated GMSK"
```

### Interaction diagrams

#### Decide reception after an interferer arrives

A receiver can attempt a burst as soon as it arrives. The success decision waits until the end so a later same-channel transmission can affect the result. The existing radio path passes completed attempts to the MAC with the corresponding bit-error flag. [Radio reception events](../../src/inet/physicallayer/wireless/common/radio/packetlevel/Radio.cc) · [Medium decision cache](../../src/inet/physicallayer/wireless/common/medium/RadioMedium.cc)

```mermaid
sequenceDiagram
    participant M as RadioMedium
    participant R as Receiving AisTunableRadio
    participant P as AisReceiver
    participant D as Receiving AisMac
    participant A as AisReporting
    M-)R: Wanted burst arrives on the tuned channel
    R->>M: isReceptionAttempted(WHOLE)
    M->>P: Check eligibility
    P-->>M: Eligible
    M-->>R: Reception can be attempted
    Note over R,P: Radio schedules the end event.<br/>The RNG is sampled only at completion.
    Note over M: A later co-channel burst is registered.<br/>Invalidate any cached noise and SNIR for the wanted burst.
    R->>M: At burst end, getReceptionDecision(WHOLE)
    M->>P: Evaluate success with the updated interference history
    P->>P: Compute PER. Draw once if PER is between 0 and 1.
    P-->>M: PHY outcome
    M-->>R: Cache and return the decision
    R->>M: receivePacket()
    M->>P: Build the result from the cached decision
    P-->>M: Packet with timing and bit-error flag
    M-->>R: Received packet
    R-)D: Frame with arrival timing and bit-error flag
    alt PHY success and valid frame
        D-)A: Deliver the decoded report
    else PHY error or invalid frame
        D->>D: Reject the frame
    end
```

#### Retune while a burst is in progress

The vessel has already received Message 4 from a nearby shore station. Message 22 arrives on AIS 2 and reassigns the frequency of receive chain A. The diagram follows that chain. The MAC also retunes chain B if the command changes its frequency. Both reception modes follow this sequence. [Regional channel management](../../src/inet/linklayer/ais/AisMac.cc) · [Radio retuning](../../src/inet/physicallayer/wireless/ais/AisTunableRadio.cc)

```mermaid
sequenceDiagram
    participant M as RadioMedium
    participant A as Receive chain A
    participant B as Receive chain B
    participant D as Vessel AisMac
    M-)A: Old-channel burst starts on AIS 1
    M-)B: Shore Message 22 arrives on AIS 2
    Note over M,A: An unrelated burst begins on the new band<br/>while chain A still listens on AIS 1.
    B-)D: Deliver complete Message 22
    D->>A: tune(new frequency)
    A->>A: Enter sleep and abort the old-channel attempt
    A->>A: Set the new frequency in AisReceiver
    A->>M: Emit listeningChanged
    M->>M: Rebuild listening entries for the receive chain
    A->>A: Return to receiver mode
    Note over M,A: The new-band burst already in progress<br/>cannot yield a partial reception.
    M-)A: A complete burst begins on the new band
    A-)D: Deliver the new-band frame after reception
```

## Commit series

### C0 — `ais: document the calibrated PHY design`

**Parent and change.** Record this plan and its [companion summary](ais-phy-summary.md) before the implementation commits refer to the plan in their `Plan:` trailers. Check local links and Mermaid rendering. This documentation commit changes no protocol behavior. [Plan trailers](../../doc/project/rule/pull-request.md#pr-msg-plan)

### C1 — `ais: add calibrated packet-level GMSK reception`

**Depends on C0.** With the default settings, the current receiver attempts an isolated on-channel burst at or above −107 dBm and reports reception success when its minimum SNIR is strictly greater than 6 dB. Immediately below sensitivity it rejects the burst regardless of SNIR. A short and long co-channel overlap at the same minimum SNIR produce the same threshold outcome. Implement the AIS-local probability calculation, port option, calibration data and offline generator. Existing framing, parallel-reception and Class B CS tests exercise the shared paths. New tests are needed for the calibrated power, encoded length and overlap responses.

**Write `tests/protocol/ais/M13716AisGmskReception.test`.** Start idle scripted stations on the nominal bands. Reuse `AisTestSupport.h` and inject Message 1 and Message 5 through `scriptedIn` so they traverse the production MAC, port, medium and receiver. Use the same stationary geometry and `FreeSpacePathLoss` for each run. Keep the scripted MAC's 12.5 W transmit setting and vary `pathLoss.systemLoss` across the power points. Inspect the scalar reception analog model directly to verify wanted power. The generic `SignalPowerInd` can include noise. With −117 dBm background, send isolated bursts 0.1 dB above and below −107 dBm and verify threshold delivery and rejection respectively. In GMSK mode check expected probabilities below, at and above the reference input, including a sub-sensitivity burst with nonzero success probability. Use the actual stuffed lengths in both modes. For the same scripted stimuli, observe `signalDepartureStarted` from the medium. Read the transmission and its scalar analog model to compare RF start, duration, band, power and encoded length in both modes. Check the eight-bit ramp at the GMSK receiver. Include a very weak burst below the training cutoff with deterministic rejection and no RNG draws. Observe the value used by the production success hook at reception end. Map receiver RNG 0 to a dedicated seeded stream. Select fixed seeds whose first draws lie on opposite sides of a documented nontrivial PER, and assert one draw per whole-burst result using `cRNG::getNumbersDrawn()`. Verify exactly one correct report on success and the radio error flag and MAC rejection on failure. The parent lacks intermediate probabilities and length-dependent decoding. [Receiver power indications](../../src/inet/physicallayer/wireless/common/base/packetlevel/ReceiverBase.cc) · [RF departure observation](../../src/inet/physicallayer/wireless/common/radio/packetlevel/Radio.cc)

Use the same numerical check in both GMSK tests. Save the independently evaluated scalar formula's probabilities for the fixture powers, encoded lengths and arrival boundaries. Assert those inputs separately in the fixture, including the effect of simulation time rounding. Allow at most `1e-6` absolute error comparing the runtime PER with the offline scalar prediction for the same inputs. Choose inputs away from exact probability cutoff and table knot boundaries except when exercising a boundary explicitly. The wider held-out tolerances measure how well the scalar formula approximates the waveform reference. They do not measure numerical agreement between the runtime and offline scalar calculations.

For the corrupt-frame control, use a test-only RF emitter with an `AisRadioPort` whose `transmitIn` is unconnected on the outside, as in the Class B CS sensing fixture. Send the NRZI wrong-FCS vector directly to that gate with `PacketProtocolTag`, `SignalBandReq` and `SignalPowerReq`. This exercises `AisTransmitter` without the MAC rebuilding the FCS. Use a high-SNIR burst and a fixed receiver seed that yields PHY success. Require a clear bit-error flag at the radio output, one MAC rejection and no decoded report. [Framing vectors](../../tests/protocol/ais/M13716AisVhfFraming.test) · [Emitter fixture](../../tests/protocol/ais/M13716AisClassBCsSensing.test) · [Transmit tags](../../src/inet/physicallayer/wireless/ais/AisTransmitter.cc)

**Write `tests/protocol/ais/M13716AisGmskInterference.test`.** Use scripted senders, an idle sink and dedicated receiver streams. Use stationary source positions and a shared `FreeSpacePathLoss` setting to realize the manifest's wanted and interfering powers from the scripted MACs' transmit power. Set source send times to produce the specified offsets at the sink, accounting for the path delays. Observe actual arrival boundaries and wanted and unwanted power before comparing probabilities. For the duration comparison, send a two-slot wanted report with a one-slot or two-slot interferer, both starting at the same offset after wanted training. The shorter burst ends during the wanted data interval and the longer covers the rest. Compare threshold outcomes at equal minimum SNIR and check GMSK probabilities and ordering against the saved reference. This comparison uses computed PER because changing which burst ends first can change which draw each burst gets. For nominal full overlap, use an interferer that covers the one-slot wanted frame's training and data. In the capture control use distinct completion times and compare delivery of the stronger report and loss of the weaker report against the known draws in completion order. If either estimate has PER zero or one, exclude that deterministic decision from the draw order.

For the distinct-band control compare isolated and overlapping reception. Use a dedicated stream for each receive chain and start both runs at the same stream positions. Choose valid bursts and fixture seeds that produce one successful reception per band in isolation. Require those same two reports and the same per-burst PER on AIS 1 and AIS 2 in the overlapping run.

In the training-overlap case, use a one-slot wanted frame and a two-slot interferer that starts during the wanted ramp and finishes after the wanted frame. Populate the medium's noise/SNIR cache after the wanted RF arrival and before the interferer starts. Call `getSNIR()` without retaining the returned cache-owned object or querying the success decision. Assert the inspection uses no receiver random number. Choose nontrivial isolated and interfered PER values and a first draw between them. The wanted frame reaches the decision first in both runs. Require lower acquisition probability with the late interferer, delivery in the isolated run and rejection in the interfered run. This would fail if the receiver reused the previously cached interference. At `receptionEnded`, read the cached decision again and check the same outcome and draw count. Use observed arrival times to establish the sequence. Also cover a no-background case with two unequal interferers that end during the wanted burst, so the final data interval has zero medium noise apart from summation roundoff. Check that the modeled loss remains finite and that the interval uses just the fixed receiver noise. [Radio observations](../../src/inet/physicallayer/wireless/common/radio/packetlevel/Radio.cc) · [Medium cache](../../src/inet/physicallayer/wireless/common/medium/RadioMedium.cc)

For the own-transmission case, send a burst on each band that is already being attempted when the sink starts its own transmission and remains in flight after it returns to receiver mode. Send a second pair that starts during the local transmission and also ends after the sink returns to receiver mode. Assert the order using the medium's `getArrival()` times and the receive chains' radio-mode signals. The first pair must emit `receptionStarted`; the second pair must give no reception attempt. Require no completed reception, GMSK success decision or delivery to `AisMac.receiveIn` for any of the four transmissions. A later clean pair must produce one frame per channel with the original RF arrival times.

For command-driven retuning use the separate `M13716AisGmskRetune.test` topology. Give a Class A target a valid position within the region described by the shore command and run during its first-minute listen-only period. First deliver a Message 4 from a scripted shore peer less than 120 nautical miles away. The real MAC must establish that MMSI as a base station before it will act on the peer's regional Message 22. Send Message 22 from the same MMSI on AIS 2 while a wanted report is in flight on AIS 1 and another burst is already in flight on the newly assigned frequency. Reuse the regional command data from the existing shore channel-management test. Use a test-only RF emitter with a free transmit input, as in the corrupt-frame control, for the tagged, valid new-band frames. Check the incoming band of Message 22 from the radio reception's analog model. The MAC can update its channel map handling the command before tagging the decoded report, so the report tag does not establish reception on the old band. Confirm both shore messages reach the MAC. Use `getArrival()` and `listeningChanged` to verify that both stimulus bursts are in flight at retune. The old-band frame must have emitted `receptionStarted` before the switch. Assert that neither burst produces a completed reception, a GMSK success decision or a frame at `AisMac.receiveIn`. Require a complete post-retune report on the new frequency with its RF arrival start time. [Retune and report tagging](../../src/inet/linklayer/ais/AisMac.cc) · [Parallel-reception fixture](../../tests/protocol/ais/M13716AisParallelReception.test) · [Shore channel-management fixture](../../tests/protocol/ais/M13716AisShoreChannelManagement.test)

**Extend `tests/protocol/ais/M13716AisClassBCsSensing.test`.** Select threshold and GMSK with an INI iteration variable and run both with `%extraargs: -r 0..1`. Keep `seed-set = 0`, the MAC on its original RNG stream 0 and the original pulse positions. Under the fixture's default RNG manager, map the AIS receive chains' local RNG 0 to dedicated streams. Observe their counters so MAC draws for candidate selection cannot be attributed to decoding. This network has no decodable synchronization source. Require the same ten busy candidates, suppression of the first nominal report and the subsequent clear candidate transmission with a 20-bit start offset. The five-bit energy pulses must produce neither a decode attempt nor a receiver RNG draw in GMSK mode. Add a silent scripted AIS station to observe the real Class B CS transmitter. Verify the valid Message 18 is delivered in GMSK mode and its training starts three bit periods after RF arrival. The scripted Message 1 fixture checks the corresponding eight-bit offset.

**Write `tests/protocol/ais/phy-gmsk-reception.md` in C1.** Include the standard locators, links to the offline reference generator and evidence for the selected fit, the test topology and timing diagrams for the training, overlap and retune cases, the specific assertions above and results from the parent and implementation. Where new configuration prevents a direct parent run, exercise the threshold control on the parent and use a targeted negative control for the new model. Record diagram rendering and scope the claims to the nominal reference receiver and the tested scalar scenarios.

### C2 — `ais: demonstrate calibrated reception in the harbor example`

**Depends on C1.** Add a `GmskReception` configuration extending `MixedFleet` in `examples/ais/omnetpp.ini`. Enable it for ship and shore receivers and explain how to select it in `examples/ais/README.md`. Run both configurations with the original harbor propagation as a smoke test. The stock geometry puts the 12.5 W Class A link to shore at roughly −39 dBm with free-space loss. For the worked comparison, apply the same `*.radioMedium.pathLoss.systemLoss` override in both modes. Start near 68.4 dB of added loss and verify the actual Class A position report power at shore. Use a matched attenuation with at least one reception in the calibrated transition of 10–90% PER. Prefer an input just above the threshold receiver's sensitivity so both modes attempt it. If the measured transition lies below sensitivity, use a matched input in that range and explain the threshold receiver's eligibility rejection. Document the verified override, duration, seed and selected reception modes. [Harbor network](../../examples/ais/AisHarbor.ned) · [Harbor configuration](../../examples/ais/omnetpp.ini) · [Free-space path-loss settings](../../src/inet/physicallayer/wireless/common/pathloss/FreeSpacePathLoss.ned)

For the weak-link comparison use matched duration, fleet, noise, seed and `--rng-grouping=module` in both configurations. The stock `MixedFleet` uses node grouping, which would otherwise put the MAC and receiver draws on the same stream. Even with per-module streams, missed reports can change later access and synchronization. Match Class A departures to shore arrivals by transmission ID and match decoded reports by MMSI, frequency and indicated arrival time. Enable debug logging for the shore AIS receivers and use their decision records to show the wanted power, predicted PER and outcome of at least one attempted reception in the calibrated transition. Then summarize observed delivery by channel for the selected seed. Count zero-valued `frameRejected` events as MAC receive-side rejections if this metric is included. Discarding a burst before delivery to the MAC produces no such event, and the signal supplies no channel. Keep a separate compatibility run with the unmodified `MixedFleet` RNG and propagation settings. C1 supplies the protocol tests and reviewer document. [Grouped RNG manager](../../src/inet/common/GroupedRngManager.cc) · [Radio observations](../../src/inet/physicallayer/wireless/common/radio/packetlevel/Radio.cc) · [AIS MAC events](../../src/inet/linklayer/ais/AisMac.cc)

## Verification before completion

1. Build INET in debug mode with `Ais`, `AisTests` and `AisExamples` enabled, including their declared dependencies. Use the checkout's [gate guide](../../doc/project/guide/run-the-gates.md). Run each new or extended case with the selector below, then run the complete AIS suite with the same command minus `-f`. Record individual results for the existing `M13716AisVhfFraming`, `M13716AisParallelReception`, `M13716AisClassBCsThreshold`, `M13716AisAddressedShoreChannel`, `M13716AisShoreChannelManagement` and `M13716AisStationRestart` controls. Rerun the calibrated cases with identical seeds to check reproducibility. Use the held-out reference for calibration acceptance and fixed-input protocol fixtures for the production-path assertions. [Feature definitions](../../.oppfeatures)

   ```sh
   opp_run_protocol_tests --load . -p inet -m debug -w '^tests/protocol/ais$' \
     -f 'M13716Ais(GmskReception|GmskInterference|GmskRetune|ClassBCsSensing)\.test$'
   ```

2. Build release with AIS enabled and build a separate configuration with `Ais` and its dependent AIS features disabled to catch unintended compiled dependencies. Run the `MixedFleet` and `GmskReception` comparison specified in C2 with a library that emits debug logs. Rerun `MixedFleet` on the pinned code parent with the same seed and compare report identities, channels and timestamps with the default after C1. In a focused fixture check the RNG counter in threshold mode as well. Run fingerprint, statistical and chart checks selected by the project gates when applicable, reporting changes and causes before proposing any baseline replacement.
3. During C1, run the existing harbor example through initialization in Cmdenv with a misspelled reception mode, with GMSK and `separateReceptionParts` enabled on one receive radio, and with GMSK and `ignoreInterference` enabled on one receiver. Require a diagnostic that identifies the offending setting in each case. Then verify initialization with the default threshold and ordinary whole-burst GMSK settings.
4. Check that the implementation touches unsealed AIS-owned paths and recheck the [seal registry](../../doc/project/audit/seal-list.md) if a shared-code change becomes necessary. Update the [AIS model coverage ledger](../../doc/project/evidence/model/ais/coverage.md) with the calibrated capability and achieved verification in C1. Use the project series check and record exact revisions, build modes and evidence in the reviewer document.

The [implementation evidence](../../tests/protocol/ais/phy-gmsk-reception.md) records the generated coefficients, builds and simulation checks.
