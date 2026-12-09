# ASM Link ID 1 framing and reception

> **Kind:** report · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [M.2092-2 statements](../../../doc/project/evidence/standard/itu-r-m2092-2/catalog.md), [VDES plan](../../../plan/pending/vdes.md#c2--asm-add-packet-level-phy-and-frame-representation)

C2 implements the Link ID 1 functional PHY and Message 2. C1 supplies the published mode and CRC contracts and the checked AIS baseline. The parent lacks the ASM codec and transmitter types required to run these fixtures. Invalid CRC, malformed padding, out-of-band delivery and same-band overlap provide negative controls against the new production path.

| Test | Stimulus and required observation |
| --- | --- |
| [M20922AsmPhyTiming.test](M20922AsmPhyTiming.test) | At absolute slot 3, submit Message 2 through the production transmitter. The medium must expose a 16 kHz burst at 161.950 MHz for 248 symbols at 9,600 symbols per second. The matching chain must decode it before the end of the next slot boundary. Over-capacity input must be rejected during encoding. |
| [M20922AsmFrameEncoding.test](M20922AsmFrameEncoding.test) | Decode and re-encode independent Message 2 bytes with a non-octet payload. Reject an incorrect CRC, a shortened block, an unsupported Link ID, nonzero padding with a valid CRC and a physical receive error. Exercise the registered packet printer. |
| [M20922AsmPhyReception.test](M20922AsmPhyReception.test) | Start both band-separated bursts together, then overlap two equal-power bursts in one band. Matching remote chains must decode the separated bursts. The attempted wanted burst in the overlap must reach the production codec with an error indication. A later clean burst must decode. A co-located chain must exclude its own station's transmission. |

```mermaid
sequenceDiagram
  participant Probe as Test probe
  participant Tx as VDES transmitter
  participant Medium as Shared scalar medium
  participant Rx as Matching VDES receive chain
  Probe->>Tx: Encoded Message 2 at slot start
  Tx->>Medium: RF begins for 248 symbols
  Medium->>Rx: RF arrival and error decision
  Rx->>Probe: Packet for frame and CRC validation
```

The independent encoding example uses source `0x12345678`, repeat indicator 1, Session ID 17, application identifier `0x45ab` and five data bits `10101`. The 56-bit header and 21 application bits need 275 zero bits to reach the 352 CRC-covered bits. Polynomial division in GF(2) with the initial register placed ahead of the information gives `0x8dd3596d`. The fixture prefixes one model octet representing the decoded PHY Link ID. This prefix is outside the information block and adds no RF duration.

The receiver uses a 6 dB threshold. These checks cover fixed packet-level duration and logical data with conditional reception. Waveform encoding and calibrated error rates require separate evidence.

## Verification

The fresh debug library built on OMNeT++ 6.5.0 with `make MODE=debug CONFIGNAME=debug-vdes65 -j5`. The three tests passed with `opp_run_protocol_tests --load . -p inet -m debug --no-build -w '^tests/protocol/vdes$' -f 'M20922Asm(PhyTiming|FrameEncoding|PhyReception)\.test$'`. The RF fixtures ran for 0.3 simulated seconds. Their overlapping bursts start one simulation tick apart so the clean interval before interference does not dominate mean SNIR. The local artifacts are `asm-phy-build-65.log` and `asm-phy-protocol-65-final.log` under `~/workspace/.codex-artifacts/inet-vdes-implementation/`.

The feature tool disabled both VDES entries while keeping AIS enabled. It generated the same source exclusions used in the passing [AIS-only debug baseline](../../../doc/project/evidence/model/vdes/coverage.md#ais-baseline). Focused architecture and source-seal checks passed.
