# The ACK of the SYN-ACK with data: tests for "tcp: fix: the ACK of the SYN-ACK that carries data does not grow cwnd (RFC 5681)"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/done/baseline-catch-up-defect-repairs.md), change R11, commit C19, subject "tcp: fix: the ACK of the SYN-ACK that carries data does not grow cwnd (RFC 5681)". The fault is BD-15 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc5681HandshakeAckNoWindowGrowthTahoe.test](rfc/Rfc5681HandshakeAckNoWindowGrowthTahoe.test), program `Rfc5681HandshakeAckNoWindowGrowthTahoe`
- [Rfc5681HandshakeAckNoWindowGrowthWestwood.test](rfc/Rfc5681HandshakeAckNoWindowGrowthWestwood.test), program `Rfc5681HandshakeAckNoWindowGrowthWestwood`
- [Rfc5681HandshakeAckNoWindowGrowth.test](rfc/Rfc5681HandshakeAckNoWindowGrowth.test), program `Rfc5681HandshakeAckNoWindowGrowth` (the default algorithm, a guard)

## Protocol requirement and current gap

RFC 5681 section 3.1 (RFC5681-IW-2 of [catalog.md](../../../doc/project/evidence/standard/rfc5681/catalog.md)): "the SYN/ACK and the acknowledgment of the SYN/ACK MUST NOT increase the size of the congestion window". Slow start grows cwnd "for each ACK received that cumulatively acknowledges new data", and the data transfer starts with cwnd at the initial window. The ACK that completes the handshake acknowledges one sequence number of the passive side, the one of its SYN, and a SYN carries no data. [Rfc5681InitialWindow.test](rfc/Rfc5681InitialWindow.test) reads the active side and a pure ACK; the new tests read the passive side and an ACK that carries data.

`TcpConnection::processAckInEstabEtc()` already treats that ACK so when it carries no data: it does not tell the algorithm about it, because `established()` has just set the window (a Fast Open server that has sent data in SYN_RCVD is the exception, because then the ACK acknowledges data). `TcpConnection::processSegment1stThru8th()` told the algorithm about the same ACK when it carried data, as an ACK of 1 byte, the SYN. The algorithm then grew cwnd at an ACK that acknowledged no data:

- `TcpTahoe` and `TcpWestwood` grow cwnd by one SMSS for each ACK in slow start, so the window of the passive side was the initial window plus one segment at the start of the transfer.
- `TcpNewReno`, `TcpReno` and `DcTcp` grow cwnd in `Rfc5681CongestionControl::slowStart()` by min(N, SMSS), here by 1 byte, but only while the sender uses its window: the gate that Linux has in `tcp_is_cwnd_limited()` holds the growth back, because the passive side has nothing in flight yet. So they showed no fault, and the fault was latent: the plan removes that gate from `~Tcp` in change R15, and from then on the 1 byte would be there.
- `TcpCubic` grows by whole segments, so 1 byte gives none. `TcpVegas` acts only on an ACK of a segment that it timed, and the SYN-ACK is none. `DumbTcp` and `TcpNoCongestionControl` have no window.

Linux has no such ACK: the child socket of a passive open starts with `snd_una = ISS + 1` (`tcp_create_openreq_child()`), so the ACK of the SYN-ACK acknowledges nothing in its write queue, `tcp_ack()` takes the path for "no packets in flight" and calls no `tcp_cong_control()`, and `tcp_init_transfer()` sets the initial window. So Linux and the RFC agree, and no parameter of Linux is needed.

## Code correction and protocol result

`processSegment1stThru8th()` calls `receivedAckForUnackedData()` under the same condition as `processAckInEstabEtc()`: not for the ACK that completes the handshake in SYN_RCVD, unless a TCP Fast Open server has sent data that it acknowledges. The `dupAcks` signal and the counters still run, as before. After the repair the window at the end of the handshake is the initial window, for each algorithm.

## Test scenarios and assertions

The three tests have one program. Host A opens the connection at 0.1 s and sends 1000 bytes at the same instant, so the data waits at the end of its active open and goes with its ACK of the SYN-ACK (`sendDataWithFirstAck`, the default). Host B echoes twenty times the data, so it has data to send as soon as it has received the data. The segment size is 1000 bytes, there are no TCP options, and the initial window is 2 segments, 2000 bytes (`initialCwnd = 2`), so that one more byte and one more segment both change it. The link has a one-way delay of 20 ms, so the first ACK of host B's data cannot arrive in less than 40 ms.

Steps: the SYN-ACK of host B leaves (captures its sequence number); the first segment that acknowledges the SYN-ACK arrives at host B, and it must carry the data (RFC 9293 lets host A send a pure ACK first, "Data or controls that were queued for transmission MAY be included", and then the case would not happen; the ini sets `sendDataWithFirstAck = true` for host A); from then on for 30 ms, a guard forbids each `cwnd` publication of host B whose value is not 2000, because the first publication before change R16 was the change itself (the model did not publish the initial window), and since R16 it is the initial window, 2000, at the establishment; host B sends the first segment of its reply; the first ACK of that reply arrives at host B, which ends the test.

- **Rfc5681HandshakeAckNoWindowGrowthTahoe** and **Rfc5681HandshakeAckNoWindowGrowthWestwood** (`tcpAlgorithmClass = "TcpTahoe"` and `"TcpWestwood"`). Before the commit, host B publishes `cwnd` = 3000 at 0.16019424 s, when the ACK of the SYN-ACK arrives, and both tests fail there. After the commit they pass.
- **Rfc5681HandshakeAckNoWindowGrowth** (the default algorithm, `TcpNewReno`; the guard). It passes before and after the commit, because the gate of `slowStart()` holds the growth back (the log says "Not growing cwnd in slow start: not cwnd-limited"). It stays for the day that change R15 removes the gate: then the 1 byte would show as `cwnd` = 2001 without this commit. Since change R16 the model publishes the initial window at the establishment, and the guard sees the value 2000 at the arrival of the ACK of the SYN-ACK, so it passes.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (active)
    participant B as host B (passive, TcpTahoe)
    A->>B: SYN
    B->>A: SYN-ACK
    A->>B: ACK + 1000 bytes of data
    Note over B: before: cwnd 2000 -> 3000, as for an ACK of data
    Note over B: after: cwnd stays 2000
    B->>A: first segment of the reply (before: 3 segments are allowed, after: 2)
    A->>B: ACK of the reply, 40 ms later: the first ACK of data
```

## Execution and evidence

- In the editor, after a debug build: `run_protocol_tests!(project; file = "Rfc5681HandshakeAckNoWindowGrowth", mode = "debug")`, the protocol tests of `tcp/rfc/` and `tcp/parameter/`, and the module tests of TCP; the results are in the plan.
- `examples/inet/tcpapp` `BurstyTraffic` and `RequestResponseTraffic` have the ACK of the SYN-ACK with data (the client sends its first packet with it), over `TcpNewReno`: their results do not change, because of the gate.

## Coverage limits

- The tests cover `Tcp`. `TcpLwip` has its own congestion control and does not change.
- No test covers the ECN reaction at the ACK of the SYN-ACK (AccECN with ACE = 6 sets `gotEce`, and the first ACK of data acts on it, as for a pure ACK of the SYN-ACK; with data on the ACK of the SYN-ACK, the reaction came one ACK earlier before the commit).
- No test covers a TCP Fast Open server whose data the ACK acknowledges: the commit leaves that path as it is, with the SYN counted in the acknowledged bytes.
