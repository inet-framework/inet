# Calibrated packet-level AIS reception

`AisRadioPort.receptionModel = "gmsk"` enables the calibrated receiver on
both tunable receive chains. The existing `"threshold"` mode is the default.
GMSK uses the received scalar power, the timing of in-band interference and
the number of encoded bits. The scalar medium treats distinct AIS channels as
independent. If a custom medium filters by range or neighbors, that filtering
can remove a burst before the receiver calculates its probability.

## Reference and fit

The nominal GMSK waveform uses 9,600 bit/s, modulation index 0.5, transmit
BT 0.4 and receive BT 0.5. The 25 kHz listening channel defines the input
noise-power reference. The reference synthesizes independent NRZI, stuffed
HDLC bursts from Message 1, Message 5 and Message 18 vectors. It generates
complex samples at 153,600 samples/s, uses a carrier during the RF ramp,
randomizes carrier phase and fractional sample timing, and adds white
Gaussian input noise and any overlap. The demodulator searches one bit period
around known burst timing, estimates carrier phase from the known training
sequence, and decodes the remaining bits with a coherent sequence detector.
It counts a correct acquisition separately from an exact decoded bitstream.
[ITU-R M.1371-6 Annex 2, §§ A2-1.2.4 and A2-2.1 to A2-2.6, Table 7](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.1371-6-202602-I%21%21PDF-E.pdf#page=14) · [Annex 6, § A6-4.2, Table 36](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.1371-6-202602-I%21%21PDF-E.pdf#page=85)

The original frequency-discriminator pilot measured about 23% PER at
10.5 dB SNR in 384 isolated trials. This exceeded the 9.03 dB joint feasibility
bound of the scalar model for the two nominal benchmarks. The coherent
reference reached 20% at 2.905 dB on the held-out Message 1. Adding noise to
place that point exactly at −107 dBm would raise total input noise from
−117 to −109.905 dBm. At that higher noise level the scalar prediction for
full co-channel overlap was 0.12% PER and the modulated-interferer trial
measured 28.96% PER. The selected model adds 0 W to the medium noise and
meets both nominal limits for the tested reference. Absolute sensitivity
depends on the chosen noise and receiver assumptions.

| Held-out case | Waveform PER | Scalar PER |
| --- | ---: | ---: |
| Isolated at −107 dBm | 0.00% | 0.00% |
| Full overlap at −101 dBm wanted, −111 dBm interferer | 0.84% | 0.012% |
| Short post-training overlap at 6 dB wanted-to-interferer ratio | 0.40% | 0.49% |
| Long post-training overlap at the same ratio | 3.52% | 0.90% |
| Overlap beginning during ramp-up at −113 dBm wanted, −111 dBm interferer | 100.00% | 99.96% |

Each condition uses 2,500 trials. The 95% Wilson half-width is at most 1.96
percentage points. Across the three isolated holdout vectors, the 10%, 20%,
50% and 90% PER crossings agree within 0.21 dB. The Message 18 vector uses
the three-bit Class B CS ramp. The detector had zero false locks in 2,500
noise-only windows. The approximation collapses training to its minimum SNIR
and treats post-training losses as additive in log success. Its agreement was
measured for the listed alignments and powers. Receiver certification and
adjacent-channel RF effects require other evidence.

Run from the repository root with Python, NumPy 2.5.3 and SciPy 1.18.1.
The [reference manifest](gmsk-reference.json) records the seeds, input
vectors, counts, confidence intervals and fitted knots. The
[generator](generate_gmsk_reference.py) writes the [compiled table](../../../src/inet/physicallayer/wireless/ais/AisGmskData.h)
and can also regenerate the header from the manifest with `--reuse`. Reuse
checks the waveform settings, trial schedule, encoded lengths, count bounds,
and sensitivity anchor. It refits the saved observations and recomputes the
holdout results before exporting coefficients. Full regeneration reruns the
waveform trials and reproduces the saved manifest and installed header byte
for byte with the versions above.

```sh
OPENBLAS_NUM_THREADS=1 python3 tests/protocol/ais/generate_gmsk_reference.py \
    --jobs 6 --header src/inet/physicallayer/wireless/ais/AisGmskData.h
```

## Replay a complete calibration manifest

Use a new scratch output directory to inspect candidate coefficients.

```sh
replay_dir="$(mktemp -d)"
python3 tests/protocol/ais/generate_gmsk_reference.py --reuse \
    --manifest tests/protocol/ais/gmsk-reference.json \
    --header "$replay_dir/AisGmskData.h"
cmp "$replay_dir/AisGmskData.h" src/inet/physicallayer/wireless/ais/AisGmskData.h
```

Reuse consumes complete saved reference observations and derived metadata.
The expected waveform settings and trial schedule are defined by
`WAVEFORM_SETTINGS` and `reference_jobs()` in the generator. The input
includes the fit, isolated holdout, interference, noise-only, and
sensitivity anchor records, with `0 <= correct <= acquired <= trials`
for ordinary trial sets. Acquisition means a training lock at the intended
timing. The generator recomputes fit and holdout diagnostics and rejects an
inconsistent manifest before writing the header. Independent fit and
holdout collection and the provenance of the saved observations are
responsibilities of the experimenter.

With Python 3.14.4, NumPy 2.5.5 and SciPy 1.18.1, the command above
generated the checked-in header byte for byte. The candidate SHA-256 was
`9fdc5fd48f4fd298bd73ab4f987b94d896fc437a9c20ab3057800062ef85a67b`.
The following negative control returned status 1 and reported
`Saved fit observations do not match the reference trial schedule`.
The rejected run wrote no candidate header.

```sh
python3 - "$replay_dir/invalid.json" <<'PY'
import json
from pathlib import Path
import sys

reference = Path("tests/protocol/ais/gmsk-reference.json")
report = json.loads(reference.read_text())
report["fit"].pop()
Path(sys.argv[1]).write_text(json.dumps(report))
PY
python3 tests/protocol/ais/generate_gmsk_reference.py --reuse \
    --manifest "$replay_dir/invalid.json" --header "$replay_dir/rejected.h"
```

External PER observations can be compared without changing the model using
the [external comparison workflow](external-gmsk-comparison.md).

## Production-path checks

```mermaid
flowchart LR
    S["Scripted sender or Class B CS vessel"] -->|AIS burst| M["Scalar radio medium"]
    I["Second sender"] -->|Timed overlap| M
    M --> A["AIS 1 receive chain"]
    M --> B["AIS 2 receive chain"]
    A --> C["Receiving AIS MAC"]
    B --> C
    C -->|Valid report| P["Reporting module"]
```

The isolated link compares both modes at −106.9 and −107.1 dBm and checks
GMSK at −107 dBm. One-slot
and two-slot frames below sensitivity at −114.5 dBm give approximately 27.2%
and 51.1% PER. Seeded runs produce both outcomes with one draw per
nontrivial decision. At −135 dBm both frames fail without a draw. A raw
wrong-FCS frame at high power passes the PHY and is rejected by the MAC.
A valid two-slot burst with the opposite training phase passes both the PHY
and MAC.
The fixture checks the transmitted bit lengths, ramp and RF duration,
frequency and 12.5 W power in both modes. [Reception fixture](M13716AisGmskReception.test)

```mermaid
sequenceDiagram
    participant W as Wanted burst
    participant M as Scalar medium
    participant I as Interferer
    participant R as AIS receiver
    W->>M: RF arrival at wanted start
    R->>M: Populate the SNIR cache without deciding
    I->>M: Arrive four bit periods after wanted start
    M-->>R: Account for overlap at completion
    R->>R: Evaluate training from bit 8 and sample PER once
    R->>M: Read the cached outcome again
```

A one-slot or two-slot interferer begins 56 bit periods after wanted
arrival in the data-overlap comparison. The threshold model rejects the
wanted frame in both runs. GMSK gives about 0.49% or 0.90% PER respectively.
The training-overlap check moves the wanted burst from 4.83% to 99.96% PER
after a previously cached clean SNIR. Reading the completed decision again
consumes zero draws. Further controls match the two distinct-band results
with and without overlap, check for finite minimum SNIR during overlap and
infinite maximum and mean SNIR when a burst outlasts both interferers in a
medium with zero background noise, and show that simultaneous bursts spanning local
transmit mode are suppressed on both receive chains. [Interference fixture](M13716AisGmskInterference.test)

```mermaid
sequenceDiagram
    participant S as Scripted shore peer
    participant A as AIS 1 receive chain
    participant B as AIS 2 receive chain
    participant C as Class A MAC
    S->>B: Message 4 at 50 ms
    B->>C: Record the base station
    Note over A: Old-band burst starts at 190 ms
    S->>B: Message 22 starts at 200 ms
    Note over A: New-band burst starts at 205 ms
    B->>C: Deliver command on completion
    C->>A: Retune and abort the old-band burst
    C->>B: Retune the second receive chain
    Note over A: Neither in-flight burst delivers
    A->>C: Deliver the new-band frame sent at 300 ms
```

The retune fixture checks both arrival intervals, the original receive
frequency of Message 22 and the first subsequent report at 156.625 MHz.
Class B CS has ten busy candidates, suppresses the first nominal report and
retains the 20-bit offset on the next clear candidate in both modes. Five-bit
energy pulses cause no GMSK decode or receive RNG draw. A silent station
decodes the Class B Message 18 and measures training starting three bit
periods after RF arrival. [Retune fixture](M13716AisGmskRetune.test) · [Class B CS fixture](M13716AisClassBCsSensing.test) · [Class and interaction diagrams](../../../plan/done/ais-phy.md#class-diagram)

## Harbor runs

Both modes used 480 simulated seconds and seed set 1. The stock runs used
the original node-level RNG grouping and free-space propagation. The weak
runs used module-level grouping and 75.5 dB of extra path loss. Counts below
include all reports decoded at shore. An observation listener recorded
timestamps, channels, MMSIs and transmission IDs without adding a simulation
module or changing the RNG allocation.

| Configuration | Added loss | AIS 1 reports | AIS 2 reports |
| --- | ---: | ---: | ---: |
| Parent and updated `MixedFleet` | 0 dB | 30 | 22 |
| `GmskReception` | 0 dB | 30 | 22 |
| `MixedFleet` | 75.5 dB | 0 | 0 |
| `GmskReception` | 75.5 dB | 22 | 19 |

All 597 traced departures, logical transmissions and decoded reports in
the three stock runs matched. Their recorded scalar and vector data also
matched. In the weak runs, Class A vessel 244001001 sent Message 3 as
transmission 8 on AIS 1 at 60.026666666667 s. Its RF arrival at shore was
60.026671300688 s and the wanted power was 0.00395985 pW, about −114.0 dBm.
The threshold run rejected it at eligibility. GMSK predicted 16.5727% PER
and delivered the report at 60.051046300688 s. Weak-run traffic can diverge
later as the modes observe different reports. [Run commands](../../../examples/ais/README.md#calibrated-gmsk-reception)

## Verification run

The pinned parent was `1e12535f12`. The updated INET built with AIS enabled
in debug and release and built in debug in an isolated worktree with
`Ais`, `AisTests`, `AisExamples` and `AisShowcases` disabled. All 30 AIS
protocol files passed in debug. Controls include VHF framing, parallel
reception, Class B CS thresholds, addressed and regional shore commands, and
station restart. The four focused files passed again with the same seeds.
The project series build check passed all three planned checkpoints in a
scratch worktree.
Scoped architecture, naming and link checks passed. All ten Mermaid
diagrams in the plan, summary and this document rendered. The harbor rejected
invalid reception mode, separate reception parts and ignored interference
when configured incompatibly. No AIS baseline entries were found in the
local fingerprint, statistical and chart test inventories.

```sh
make MODE=debug -j8
make MODE=release -j8
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$'
doc/project/enforcement/check-architecture.sh src/inet/physicallayer/wireless/ais
```
