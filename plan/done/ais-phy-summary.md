# How the calibrated AIS PHY models reception

A shore station can receive some reports from a distant vessel and miss others. Two nearby vessels can transmit at the same time and the shore station may still hear the stronger one. The calibrated physical layer for the Automatic Identification System (AIS) models these outcomes using the strength, timing and length of each radio burst. It covers Class A, Class B SO, Class B CS and shore stations on the existing terrestrial AIS channels. [Implementation plan](ais-phy.md)

## From a ship’s report to a received packet

A vessel’s AIS medium access control (MAC) chooses a channel and a slot, then encodes the report as a burst. The radio medium estimates how much signal reaches each receiver and what noise and other transmissions it encounters. A receiver listens on AIS 1 at 161.975 MHz or AIS 2 at 162.025 MHz. Each modeled station has two receivers and one transmitter.

The calibrated receiver represents the effect of Gaussian minimum shift keying (GMSK), the modulation used by AIS, as a packet-error probability. It considers whether the receiver can lock onto the burst during its 24 training bits and whether it can read the remaining encoded bits. At the end of the burst it makes one reception decision. A successful reception still goes through the MAC’s frame and checksum checks before it becomes a report. [Receiver design](ais-phy.md#design-and-ownership) · [Class diagram](ais-phy.md#class-diagram) · [Interaction diagrams](ais-phy.md#interaction-diagrams)

```mermaid
flowchart TD
    Report["Vessel sends an encoded AIS report"] --> Medium["Radio medium computes received power, noise and interference"]
    Medium --> Train["AIS receiver estimates the chance of locking onto the training bits"]
    Medium --> Data["AIS receiver estimates the chance of reading the remaining bits"]
    Train --> Decision["One reception decision for the burst"]
    Data --> Decision
    Decision -->|Success| Check["MAC checks the frame and checksum"]
    Decision -->|Radio error| Reject["MAC rejects the burst"]
    Check -->|Valid frame| Deliver["One decoded AIS report"]
    Check -->|Invalid frame| Reject
```

## What changes in a harbor simulation

| Situation | What the calibrated mode is designed to show |
| --- | --- |
| A distant vessel sends repeated position reports at the edge of reception. | Some reports can arrive and others can be lost at the same received power. The current mode makes a deterministic decision from its sensitivity and minimum signal-to-noise-and-interference thresholds. |
| A Class A vessel sends a one-slot position report and a two-slot Message 5 with ship and voyage details. | The receiver uses the actual encoded lengths. The longer burst exposes more bits to errors when conditions are otherwise comparable. |
| Two vessels overlap on AIS 1. | A short overlap can be easier to survive than a long one with the same worst signal conditions. An overlap during training can also prevent the receiver from locking onto the report. With unequal received powers, the stronger burst can still get through. |
| One vessel transmits on AIS 1 and another on AIS 2. | The two receivers can deliver reports in parallel. This phase assumes ideal separation between distinct channels. |
| A Class B CS vessel senses a busy candidate slot. | The vessel still uses received radio energy to decide whether to transmit. A burst can occupy the channel even when its report cannot be decoded. |

### A brief overlap and a long overlap on the same channel

Imagine replaying the same wanted report at the same power. A second vessel transmits on the same channel at the same interfering power in both runs. Only the overlap duration changes, and both overlaps begin after training. The calibrated mode accounts for how much of the remaining frame experiences the interference. In the current minimum-SNIR mode, both runs have the same worst signal-to-noise-and-interference ratio.

The timeline shows illustrative times in milliseconds after the wanted burst starts.

```mermaid
---
config:
  gantt:
    leftPadding: 160
---
gantt
    dateFormat HH:mm:ss.SSS
    axisFormat %L
    todayMarker off
    section Wanted report
    RF ramp          :ramp,     00:00:00.000, 00:00:00.001
    Training bits    :training, 00:00:00.001, 00:00:00.004
    Remaining bits   :data,     00:00:00.004, 00:00:00.025
    section Same-channel interference
    Brief overlap    :crit, brief, 00:00:00.010, 00:00:00.013
    Long overlap     :crit, long,  00:00:00.010, 00:00:00.025
```

### Two reports reach shore at once

In this example both signals are strong enough to decode. The shore station can use both reports because it has a receiver tuned to each channel. During its own transmission both receivers pause, then resume listening after the burst. The retuning test verifies that the receiver can decode a complete frame on its new channel after dropping the burst that was in progress. [Radio tests](../../tests/protocol/ais/phy-gmsk-reception.md#production-path-checks)

```mermaid
sequenceDiagram
    participant A as Vessel A
    participant B as Vessel B
    participant R1 as Shore receiver on AIS 1
    participant R2 as Shore receiver on AIS 2
    participant MAC as Shore AIS MAC
    par AIS 1 reception
        A->>R1: Position report on AIS 1
        R1->>MAC: Valid burst with AIS 1 timing
    and AIS 2 reception
        B->>R2: Position report on AIS 2
        R2->>MAC: Valid burst with AIS 2 timing
    end
```

## Where the error probabilities come from

ITU-R M.1371-6 gives receiver performance limits under specified conditions. For example, the nominal sensitivity benchmark allows up to 20% packet errors at −107 dBm. An offline GMSK reference supplied the response across a range of signal strengths, burst lengths and overlaps. The simulated receiver uses tables fitted from those experiments. In a separate set of trials, the largest difference between the fitted and observed packet-error rates across the selected overlap cases was 2.62 percentage points. [Calibration and ITU-R references](ais-phy.md#standards-and-calibration) · [Measured results](../../tests/protocol/ais/phy-gmsk-reception.md#reference-and-fit)

## How users will try it

`MixedFleet` uses threshold reception. `GmskReception` enables calibrated reception for ships and shore in the same harbor. With 75.5 dB of added loss in both runs, a representative Class A report arrived around −114 dBm. The threshold receiver rejected the burst at eligibility and the calibrated receiver delivered it with about a 16.6% modeled packet-error probability. A report missed early in a run can change which slots a vessel sees as occupied, so later traffic can diverge even with matched inputs. [Harbor example](../../examples/ais/README.md#calibrated-gmsk-reception)

The first implementation commit adds and tests the receiver. The second adds the runnable harbor comparison. Calibration and simulation results are pending.
