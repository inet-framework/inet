# TCP — the state of the model, its known defects and its differences from the RFCs and from Linux

> **Kind:** report · **Status:** snapshot 2026-12-19 · **Seal:** none · **Owns:** — · **Stands on:** [Tcp.ned](../../../../../src/inet/transportlayer/tcp/Tcp.ned), [LinuxTcp.ned](../../../../../src/inet/transportlayer/tcp/LinuxTcp.ned), [tcp-test-repairs.md](../../../../../plan/done/tcp-test-repairs.md), [tcp-model-findings.md](../../../../../plan/done/tcp-model-findings.md)

What a user of the TCP model needs to know before relying on it: which module follows which source, how far the model is
verified, and the defects and differences that are known and not repaired. The snapshot is master `5f50a24e3c`
(2026-12-19). The two plans that it stands on hold the evidence of each point; the backlog of open work is section 6 of
[tcp-model-findings.md](../../../../../plan/done/tcp-model-findings.md), where each candidate `Cn` has its sources.

## 1. The modules

- **`Tcp`** is the default, and its defaults follow the current RFCs (rule D2-B of the plans): RFC 9293, RFC 5681 and
  RFC 6298; NewReno (RFC 6582), the SACK recovery (RFC 6675), RACK-TLP (RFC 8985) and PRR (RFC 9937); SACK and D-SACK
  (RFC 2018, RFC 2883); RFC 7323; ECN (RFC 3168) and AccECN (RFC 9768); Fast Open (RFC 7413). The congestion control
  classes (`tcpAlgorithmClass`) are `TcpReno`, `TcpNewReno` (the default), `TcpTahoe`, `TcpVegas` (its paper),
  `TcpWestwood` (its paper, with the recovery of RFC 6582), `TcpCubic` (RFC 9438), `DcTcp` (RFC 8257) and
  `TcpNoCongestionControl`.
- **`LinuxTcp`** is `Tcp` with the defaults of Linux 7.1.3 and its stock sysctls. It sets the parameters that select a
  behavior of Linux; they are at the end of the parameter list of `Tcp` (rule D4: follow Linux where the change is
  small, else document the difference). The packetdrill suite of inet-gpl compares it with Linux.
- **`LegacyTcp`** keeps the defaults that `Tcp` had before it took those of the RFCs. It stays for its users; it was not
  reviewed for conformance.

## 2. How far it is verified

- A black-box review checked the 860 TCP tests (module, protocol and unit tests; not the packetdrill wrappers) against
  their sources. 465 had a finding; each of them is repaired and has an OK verdict for its present text
  ([tcp-test-repairs.md](../../../../../plan/done/tcp-test-repairs.md), #1636 to #1741).
- 56 model defects are repaired with a failing test each: 49 in step S9 of that plan (#1724, #1728 to #1738) and 7 in
  [tcp-model-findings.md](../../../../../plan/done/tcp-model-findings.md) (#1742).
- The suites on master (the OMNeT++ of the CI, debug mode): 893 module tests pass; the TCP protocol tests give 487 PASS
  and one marked expected failure (Rfc9293ChecksumDefault); 169 unit tests pass; the 306 packetdrill wrappers in the
  image of the CI give 303 PASS and 3 known failures (user-timeout-probe ×2,
  cubic-rack-reo-timeout-retrans-failed-incoming-data).
- Not verified: `LegacyTcp`, the lwIP model (`TcpLwip`), and the coverage mode of the module tests. 45 tests turn the
  delayed ACK off with an own value that breaks SHLD-18 of RFC 9293; their review predates that rule (step M6 in the
  backlog).

## 3. The parameters that select the behavior

A user selects a behavior with these parameters of `Tcp` (each comment in `Tcp.ned` names its source, and a value that
breaks an RFC rule names that rule):

| What | Parameters |
| --- | --- |
| The module and its defaults | `**.tcp.typename`: `"Tcp"` (RFC), `"LinuxTcp"` (Linux), `"LegacyTcp"` |
| Congestion control | `tcpAlgorithmClass`, `initialWindow`, `initialCwnd`, `initialSsthresh`, `limitedTransmitEnabled`, `cwndLimitedSlowStart`, `cwndLimitedCongestionAvoidance` |
| Loss recovery | `lossDetectionMode` ("rack" or "dupthresh"), `dupthresh`, `tlpEnabled`, `prrEnabled`, `frtoEnabled`, `lossUndoEnabled`, `retainSackAfterRto`, `rackMinRttWindow`, `adaptiveReorderingEnabled` |
| Options | `sackSupport`, `dsackEnabled`, `timestampSupport`, `windowScalingSupport`, `mss`, `sendMssOption` |
| Acknowledgments | `delayedAcksEnabled`, `delayedAckTimeout`, `delayedAckFrameCount`, `adaptiveDelayedAcks` |
| Sending | `nagleEnabled`, `minshallNagle`, `pushSegmentsOnWriteBoundary`, `notsentLowat`, `swsOverrideAfterRto` |
| Receive window | `advertisedWindow`, `receiveBufferSize`, `windowAutoTuning`, `windowUpdateAfterRead` |
| Retransmission timer | `initialRto`, `minRexmitTimeout`, `maxRexmitTimeout`, `maxRexmitCount`, `seedRttFromHandshake`, `synRetries`, `synLinearTimeouts` |
| ECN | `tcpEcnMode` ("passive" by default; "rfc3168", "accecn"), `ecnMarkAll`, `accEcnOptionEnabled`, `accEcnChangeTriggeredAck` |
| A rule of Linux instead of the RFC | `tlpRule`, `rackRttOrder`, `bytesInFlightRule`, `duplicateAckWindowRule`, `tsRecentAfterAckCheck`, `dsackForRepeatedSyn`, `synAckTsecrCheck`, `mssOptionFollowsPathMtu`, `firstProbeFromDataWait`, `abortRstWithAck`, `eceAtOneSegment`; in `TcpCubic`: `ssthreshRule`, `alphaRule`, `cntClamp` (`LinuxTcp` sets each of them) |

## 4. Known defects against the current RFCs

None of these has a failing test yet; each is in the backlog.

- **ECN.** `DcTcp` drops a pending CWR at each window end (RFC 3168); it may ignore the CE feedback of the ACK that ends
  its observation window (RFC 8257; not checked since the DCTCP repairs of S9). AccECN sends no increment-triggered ACK
  (RFC 9768); the ACE value of the plain ACK in SYN-RECEIVED is not checked.
- **Loss recovery.** The go-back after a retransmission timeout takes an RTT sample from a retransmitted segment, against
  Karn's algorithm (RFC 6298). Newly SACKed segments older than the RACK reference do not set RACK.rtt (RFC 8985). A SACK
  block that ends inside a segment sets no SACK bit. The reordering window of RACK counts SACKed bytes divided by the
  segment size, not segments.
- **Window.** With an SMSS from 1095 to 1460 bytes, the default `initialWindow = "rfc3390"` (4380 bytes) is above the
  bound 3 × SMSS of RFC 5681 section 3.1 (4344 bytes for an SMSS of 1448). The default congestion avoidance uses equation
  (3) of RFC 5681, which the RFC allows; it recommends the count of the acknowledged bytes.
- **TcpVegas.** At a timeout the threshold is min(cwnd, send window)/2, where RFC 5681 gives FlightSize/2; BaseRTT is set
  again after a timeout more often than the minimum RTT of the paper.
- **Connection.** No immediate duplicate ACK goes for an out-of-order segment that carries only a FIN (RFC 5681 SHOULD).
  The immediate ACK of a crossing SYN-ACK goes only with SACK. A CLOSE in SYN-RECEIVED is not queued until ESTABLISHED
  (RFC 9293). A Fast Open server counts the SYN as Limited Transmit data.
- **Undo.** The undo of a spurious reduction restores the ssthresh of the reduction, where RFC 4015 gives another value.

## 5. Known differences from Linux 7.1.3 (`LinuxTcp`)

- **The first window**: `LinuxTcp` offers 65535, where Linux offers rounddown(tcp_full_space(), mss), 64240 for an MSS
  of 1460.
- **The receive buffer and the delayed ACK**: the truesize of a segment (2280 against 2304, named in `Tcp.ned`); SO_RCVBUF
  on an open connection; check 2 of tcp_grow_window(), tcp_init_buffer_space(), the uncapped window after the SYN and the
  rcv_ssthresh of tcp_clamp_window() are not modeled; the drop under a locked buffer; the autoread application reads a
  segment before its ACK goes; details of the adaptive delayed ACK.
- **Timers**: an active open fails after about 11 s, Linux after about 131 s (named at `synLinearTimeouts`).
- **Congestion control**: the slow start of `TcpCubic` passes ssthresh within one ACK; cwnd grows in the CWR state,
  where Linux reduces it by PRR; `DcTcp` sets ssthresh after a cut to max(3/4 cwnd, 2 MSS), where Linux takes the cut
  value; no Eifel undo at a partial ACK.
- **Segments and options**: TS.Recent of an old copy under `tsRecentAfterAckCheck`; the RST of `abortRstWithAck`
  carries window 0; with `bytesInFlightRule = "linux"` the data that the go-back after a timeout skips does not count
  against rwnd; `markLost()` keeps the retransmitted mark of a segment that was not lost.
- **STATUS and the zero-copy completions**: the receive space and advmss leave out the timestamp bytes; ssthresh shows
  4294967295 for `TcpWestwood` and `TcpVegas`; `retrans` without SACK keeps its sentinel; the keepalive probes are not
  counted in `probes`; the send-buffer-limited time can start at a zero-window probe; a fresh socket and a closed
  connection reply with sentinels; a held Fast Open completion is lost when the connection ends before the ACK; a
  zero-copy SEND before ESTABLISHED completes at its end, where a blocking Linux send waits for ESTABLISHED.

## 6. The documented choices

- **Values that break an RFC rule, which a user selects (D2-A, each named at its parameter)**: `retainSackAfterRto`
  (RFC 2018 MUST), `abortRstWithAck` (RFC 9293 section 3.10.5), `dropSynData = "drop"` (RFC 9293 section 3.10.7.2),
  `fastopenBlackholeTimeout = 0s` (RFC 7413 SHOULD), and in `TcpCubic` `ssthreshRule = "linux"` (RFC 9438 MUST) and
  `alphaRule = "linux"` (RFC 9438 SHOULD).
- **Choices of INET where the sources are silent or differ**: `TcpReno` starts no fast retransmit after a timeout until
  the ACK covers recover (as RFC 6582 and Linux; RFC 5681 leaves it free); the checked ranges of `DcTcp.g`,
  `TcpCubic.hystartDetect`, `TcpCubic.hystartLowWindow` and the thresholds of `TcpVegas`; the timestamps come from a
  millisecond clock without the random offset of Linux; RACK orders the sends of one simulation time by their events,
  because the events of one time share its timestamp; `TcpTahoe`, `TcpVegas`, `TcpWestwood` and `TcpNoCongestionControl`,
  which make no cut at an ECN-Echo, decline ECN in each `tcpEcnMode`, with a warning in the log in the modes that request
  ECN (RFC 3168 lets a host decline; each congestion control of Linux reacts to ECN-Echo).
- **Where Linux departs from the RFC and the default follows the RFC**: the full ACK of NewReno takes option (1) of RFC
  6582, where Linux takes option (2); the default Nagle algorithm is that of RFC 9293, where Linux uses the variant of
  Minshall (`minshallNagle`); when a probe timeout expires with a probe in flight, the RTO is armed again from that
  time, where Linux arms it from the send time of the head.
