# The floor of the threshold after a loss: tests for "tcp: fix: the floor of ssthresh counts SMSS without the timestamp option (RFC 5681)"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/done/baseline-catch-up-defect-repairs.md), change R20, commit C24, subject "tcp: fix: the floor of ssthresh counts SMSS without the timestamp option (RFC 5681)". The fault is BD-6 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc5681TimeoutThresholdSmss.test](rfc/Rfc5681TimeoutThresholdSmss.test), program `rfc5681_timeout_threshold_smss`
- [Rfc5681FastRetransmitThresholdSmss.test](rfc/Rfc5681FastRetransmitThresholdSmss.test), program `rfc5681_fast_retransmit_threshold_smss`
- [Rfc5681FastRetransmitThresholdSmssReno.test](rfc/Rfc5681FastRetransmitThresholdSmssReno.test), program `rfc5681_fast_retransmit_threshold_smss_reno` (a guard)

One existing test changes its expected value: [TcpFrtoEnabledOff.test](parameter/recovery/TcpFrtoEnabledOff.test) reads the threshold of a timeout with the timestamp option on each segment and expected 2920; it expects 2896 now.

## Protocol requirement and current gap

RFC 5681 section 3.1, equation (4), sets the threshold after a loss that the retransmission timer finds: "ssthresh = max (FlightSize / 2, 2*SMSS)". Section 3.2, step 2, uses the same equation at the third duplicate ACK, and RFC 6675 section 5, step (4.2), at the entry of the SACK recovery. Section 2 defines "SENDER MAXIMUM SEGMENT SIZE (SMSS): The SMSS is the size of the largest segment that the sender can transmit. ... The size does not include the TCP/IP headers and options", and "FULL-SIZED SEGMENT: A segment that contains the maximum number of data bytes permitted (i.e., a segment containing SMSS bytes of data)".

So SMSS counts data bytes, and the largest segment that the sender can transmit carries the data that is left of the MTU after the IP header, the TCP header and the options on that segment. RFC 1122 section 4.2.2.6 says the same: the effective send MSS is "min(SendMSS+20, MMS_S) - TCPhdrsize - IPoptionsize", where TCPhdrsize "is normally 20, but may be larger if TCP options are to be sent". RFC 6691 section 2 gives the other half: the MSS option is the MTU less the fixed headers, and "the sender MUST reduce the TCP data length to account for any IP or TCP options that it is including in the packets that it sends". With the timestamp option on each segment (RFC 7323 section 3.2: 10 bytes and 2 of padding), a connection with an MSS option of 1460 sends at most 1448 bytes of data in a segment, so SMSS is 1448 and 2*SMSS is 2896. Linux agrees: it counts the congestion window in segments of `mss_cache`, the MSS less the options of each segment.

In the model, `snd_mss` is the MSS option, 1460, and `snd_effmss` is `snd_mss` less 12 bytes with timestamps (`TcpConnection::calculateEffectiveMss()`). The initial window, the growth of slow start and congestion avoidance, the loss window after a timeout and the threshold of TcpCubic count in `snd_effmss`, and so does `TcpAlgorithmBase::calculateSsthresh()`, which `Rfc5681Recovery` calls at the third duplicate ACK without SACK. The floor of the threshold counted 2*`snd_mss`, 2920, in two places that RFC 5681 equation (4) names: `TcpClassicAlgorithmBase::calculateSsthreshForRto()`, since `b2313324ef`, which `TcpNewReno`, `TcpReno` and `DcTcp` use at a timeout, and `TcpAlgorithmBase::calculateSsthreshForFastRecovery()`, which `Rfc6675Recovery` and the loss response of the tail loss probe use. So with SACK, the default, the floor was 2920 at a timeout and at a fast retransmit, and without SACK it was 2920 at a timeout and 2896 at a fast retransmit.

## Code correction and protocol result

`calculateSsthreshForRto()` and `calculateSsthreshForFastRecovery()` return `calculateSsthresh()` of the outstanding data and of `getFlightSize()`. `calculateSsthresh()` is the one function of equation (4), with `snd_effmss`, and it says why. After the commit the floor is 2*`snd_effmss` at a timeout, at a fast retransmit with SACK and at a fast retransmit without SACK. `TcpCubic` overrides all three and is not changed. The threshold changes by 24 bytes (2 * 12) where the floor binds, that is where half of FlightSize is below it; a larger half of FlightSize gives the same threshold as before.

## Test scenarios and assertions

The three tests have one structure. Host A and host B are two hosts with a relay on the link; the timestamp option is on, as the default of `Tcp` sets it. Host A sends data, the relay removes segments, and two observers keep what host A sent and what host B acknowledged from the segments and acknowledgments themselves, so the check reads FlightSize from the wire and not from the window, as [Rfc5681TimeoutResponse.test](rfc/Rfc5681TimeoutResponse.test) does. SMSS is the largest data length that host A sent, 1448 (Rfc5681TimeoutThresholdSmss takes it from the MSS option of host B instead, see below). A guard forbids a data segment of host A whose TCP header is not 32 bytes, which is the header with the timestamp option: only with it the two floors differ. At the ssthresh publication that the loss causes, the assertion is `threshold == max(FlightSize / 2, 2*SMSS)`, and it also demands that half of FlightSize is not above the floor, so a run in which the floor does not bind fails and does not pass for the wrong reason.

- **Rfc5681TimeoutThresholdSmss** (`TcpNewReno`, SACK on, the tail loss probe off). Host A sends two segments of 1448 bytes, the whole of its initial window, and the relay removes every data segment of the first 0.6 s. The tail loss probe is off because its probe would leave 1 s after the last segment and start a recovery before the timer expires. The retransmission timer expires at 1.2 s with 2896 bytes outstanding, half of which is 1448, below the floor. Before the commit the threshold after the timeout is 2920 and the test fails; after it, 2896. Since step S5 of the TCP test repairs, SMSS is the effective send MSS of RFC 9293 section 3.7.1 for the MSS option of host B's SYN-ACK and the 32-byte header of host A, min(1460 + 20, 1480) - 32 = 1448, and not the largest data length that host A sent: a host A that sent 1460 bytes of data with the timestamp option would have made its own SMSS 1460 and its own floor 2920. A guard forbids a data segment of host A longer than that SMSS (RFC 6691 section 2), and the assertion is `threshold <= max(FlightSize / 2, 2*SMSS)`, because RFC 5681 sets ssthresh after a timeout to "no more than" the value of equation (4).
- **Rfc5681FastRetransmitThresholdSmss** (`TcpNewReno`, SACK on, the default loss detection of RACK). Host A sends four segments, which are its initial window (`initialCwnd = 4`), and the relay removes the first once. Host B answers each of the three that arrive with a duplicate ACK with a SACK block, and the reordering timer of RACK finds the loss after the first one, with 5792 bytes outstanding, half of which is 2896, the floor itself. Before the commit the threshold is 2920 and the test fails; after it, 2896. Since step S5 of the TCP test repairs, the assertion is `threshold <= max(FlightSize / 2, 2*SMSS)`, because RFC 5681 sets ssthresh at the third duplicate ACK to "no more than" the value of equation (4), and the threshold must come after the first duplicate ACK and no later than the third, where three SACKed segments set the reordering window of RACK to 0 (RFC 8985 section 6.2, step 4), with the retransmission of segment 1 in the same instant. A timeout with all four segments outstanding would set the same 2896, but 1 s later.
- **Rfc5681FastRetransmitThresholdSmssReno** (`TcpReno`, no SACK; the guard). The same four segments and the same loss; the third duplicate ACK starts the fast retransmit of `Rfc5681Recovery`, which has taken its threshold from `calculateSsthresh()`. It passes before and after the commit with 2896, and it keeps the three paths on the same floor. Since step S5 of the TCP test repairs, the assertion is `threshold <= max(FlightSize / 2, 2*SMSS)`, and the threshold and the retransmission of segment 1 must come in the instant of the third duplicate ACK; a threshold of four duplicates waits for the timer, which sets the same 2896.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, timestamps)
    participant B as host B
    A-xB: segment 1 (1448 bytes), removed by the relay
    A-xB: segment 2 (1448 bytes), removed by the relay
    Note over A: the retransmission timer expires at 1.2 s, FlightSize = 2896
    Note over A: before: ssthresh = max(1448, 2 * 1460) = 2920
    Note over A: after: ssthresh = max(1448, 2 * 1448) = 2896
    A->>B: segment 1 again, cwnd = 1448
```

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK)
    participant B as host B
    A-xB: segment 1, removed by the relay
    A->>B: segments 2, 3 and 4
    B->>A: duplicate ACKs with SACK blocks
    Note over A: RACK finds the loss, FlightSize = 5792
    Note over A: before: ssthresh = max(2896, 2 * 1460) = 2920
    Note over A: after: ssthresh = max(2896, 2 * 1448) = 2896
    A->>B: segment 1 again
```

## Execution and evidence

- In the editor, after a debug build: `run_protocol_tests!(project; file = "Rfc5681TimeoutThresholdSmss|Rfc5681FastRetransmitThresholdSmss", mode = "debug")`. Before the commit the first two fail and the third passes: the threshold is 2920 where the test expects 2896, in both. After it, all three pass. The protocol tests of `tcp/rfc/` (48: 47 pass and `Rfc9293ChecksumDefault.test` is the one expected failure), `tcp/parameter/rto/` and `tcp/parameter/recovery/` (39) and `tcp/parameter/congestion/` (82) pass. Of the 378 module tests of TCP, 368 pass and ten fail on an extra `Network hash` line, as they do before the commit.
- The fingerprints and the statistical tests that move, with their reasons, are in the message of the commit.

## Coverage limits

- The tests cover `TcpNewReno` and `TcpReno`. `DcTcp` derives from `TcpReno` and takes the same functions; `TcpCubic` has its own threshold, which already counts in `snd_effmss`.
- The threshold of an ECN-Echo (`calculateSsthreshForEce()`, "at least 1 MSS"), `TcpTahoe`, `TcpWestwood`, `TcpVegas` and the reduction of `DcTcp` count the floor or the loss window as `snd_mss` in lines of their own; they are not changed (BD-60). The probe of the tail loss probe that retransmits starts 12 bytes before the last segment (BD-61); it is not changed either.
- The scenarios have a floor that binds. A window in which half of FlightSize is above the floor gives the same threshold as before, and no test covers it again.
