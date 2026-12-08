# External AIS packet recovery comparison

Use the comparator to report packet error rates for known wanted AIS
payloads alongside the bundled packet-level GMSK prediction. The
measurement and model remain independent. Comparison leaves the compiled
tables unchanged.

```sh
python3 tests/protocol/ais/compare_gmsk_observations.py \
    --input experiment.json --output-dir comparison
```

The version 1 input is a JSON object with `schema_version`, `success_criterion`,
`provenance`, and a nonempty `records` array. Use the same criterion and
provenance for all rows. `exact_wanted_payload` means at least one CRC-valid
exact wanted payload per trial. Training lock, any decoded report, and
other outcomes use `training_lock`, `any_decoded_report`, and `other`
and retain their measured rate without a prediction.

| Provenance fields | Meaning |
| --- | --- |
| `receiver`, `tool`, `tool_version`, `experiment`, `trial_set`, `success_definition`, `noise_measurement` | Describe the actual apparatus, trials, observable and measurement point. |
| `source_artifact_sha256`, `seeds` | Exact-byte digest of the original evidence artifact and array of integer RNG seeds. |
| `waveform`, `modulation`, `bits_per_second`, `transmit_bt`, `modulation_index`, `training_bits` | Numeric prediction uses `ais_m1371`, `gmsk`, 9600, 0.4, 0.5 and 24. |
| `sample_rate_hz`, `normalization`, `noise_reference_hz` | Complex sample rate or null. Use `reference_channel` and 25000 for calibrated input, or `unknown` and null otherwise. |

Each record contains a unique `id`, `payload_hex`, `encoded_bits`,
`ramp_bits`, `wanted_dbm`, `noise_dbm`, `trials`, `correct`,
`frequency_offset_hz`, and `channel_model`. An unavailable power is
null. The model requires `awgn` and zero relative frequency offset.
An optional `nominal_snr_db` records the experiment setting. An optional
same-channel `interferer` has `payload_hex`, `ramp_bits`, `offset_bits`
relative to the wanted ramp start (positive means later), and wanted
over interferer power ratio `ci_db`. Use distinct wanted and interfering
payloads when attributing success by bytes.

`comparison.csv` includes the observed failure rate and its Wilson 95%
interval, the model PER and difference when applicable, and a prediction
domain. Unsupported inputs retain the observation and give a reason.
Under overlap, the model can use endpoints outside the fitted grid.
`--max-absolute-per-error` checks the rows whose evaluated intervals
are within the relevant grids. Equality passes. Exceedance or no eligible
rows returns 1 and retains the comparison artifacts. Invalid input
produces no comparison. The manifest includes both input and model
digests.

## Reproduce the AIS-catcher campaign

Use the independent [AIS-catcher v0.71 release](https://github.com/jvde-github/AIS-catcher/releases/tag/v0.71)
at commit `a3cb3bf8f30b462dff58c9b874dd9d932b45406a` and Python with NumPy
and SciPy. Build the receiver in a separate workspace.

```sh
python3 tests/protocol/ais/run_ais_catcher_reference.py \
    --ais-catcher /path/to/AIS-catcher --output-dir receiver-results
```

The campaign reuses the waveform generator at 192 ksample/s and supplies
a separate input file and process to engine v1 for each of 1000 trials per
SNR point. It checks a noiseless trial and a noise-only control first.
The evidence files are `campaign.json`, `experiment.json`, and the
`comparison` directory. The receiver build identity, exact invocation,
controls and source powers are recorded in `campaign.json`.

The nominal SNRs are −2, 2 and 6 dB for a 25 kHz reference channel.
For flat complex sample noise, the pooled sample-domain noise power
multiplied by 25000/192000 is the reference-channel noise power. The
matched model uses that measured SNR relative to −117 dBm. The
receiver's own filter bandwidth can differ. The CLI exposes CRC-validated
VDM output, so its training locks and CRC rejects remain unobserved.
These results compare two receiver implementations using one synthetic
waveform source.

## Reference run

The full campaign used Python 3.14.4, NumPy 2.5.5, SciPy 1.18.1, and
the pinned AIS-catcher binary with SHA-256
`056134d2c0b2b72817ba3b45e055cfe834cf7b832b2b6a56c0d66ddb10444b15`.
The generated campaign artifact had SHA-256
`ca2387a3ffd4c4b40b6597ec8161e422ab7616914fb1d70d078c438614555358`.
The noiseless control recovered the wanted payload, and the noise-only
control yielded no valid VDM output. No malformed, duplicate or
unexpected VDM appeared in the 3000 measured trials.

| Nominal SNR (dB) | Measured SNR (dB) | RNG seed | Exact recovery (of 1000) | Observed PER (95% Wilson interval) | Model PER |
| ---: | ---: | ---: | ---: | ---: | ---: |
| −2 | −2.00047 | 100 | 0 | 1.000 (0.9962–1.0000) | 0.99887 |
| 2 | 1.99968 | 101 | 495 | 0.505 (0.4741–0.5359) | 0.40056 |
| 6 | 6.00029 | 102 | 996 | 0.004 (0.0016–0.0102) | 0.00184 |

At nominal 2 dB, observed PER exceeds the modeled PER by 10.44 percentage
points. The run leaves the calibration unchanged. Its limits include one
wanted payload, isolated AWGN, and the pinned receiver's effective
filtering and decoding behavior.
