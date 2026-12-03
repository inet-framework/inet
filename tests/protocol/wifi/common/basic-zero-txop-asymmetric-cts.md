# Basic DATA after a slower CTS

[WifiBasicZeroTxopAsymmetricCts.test](WifiBasicZeroTxopAsymmetricCts.test) checks the first protected DATA exchange under a zero TXOP limit. It runs both a matched CTS prediction and a slower-than-predicted CTS, with **single and multiple protection**. The four configurations use seed 0.

The sender associates through an AP, negotiates a Basic agreement, and queues two unfragmented DATA frames. Its TXOP limit is zero. The AP sends CTS at 6 Mbps. The test observes the sender's RTS, the accepted CTS, DATA and Basic Block Ack bitmap. It requires DATA to start after SIFS and finish inside the accepted CTS reservation.

IEEE Std 802.11-2024 clause 10.23.2.9 permits a zero-limit TXOP to carry one MSDU, its protection exchange and feedback. Clause 9.2.5.2 defines the single- and multiple-protection Duration/ID settings.

## Matched CTS rate

The sender predicts a 6 Mbps CTS. That reservation covers the response and DATA. The first RTS and CTS lead directly to DATA, followed by feedback that acknowledges it.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS reserving a 6 Mbps CTS and DATA
    A-->>S: 6 Mbps CTS
    S->>A: Basic DATA at SIFS, within CTS reservation
    S->>A: Basic BAR
    A-->>S: Basic Block Ack, bit 0
```

## Slower CTS than predicted

The sender initially predicts a 24 Mbps CTS, but the AP sends at 6 Mbps. The received CTS consumes 16 µs more than the sender estimated. The first reservation cannot fit DATA, so HCF declines the transmission and retains the observed CTS cost for that numbered MPDU. A fresh RTS reserves the longer response, allowing DATA and its feedback.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS sized for a 24 Mbps CTS
    A-->>S: Slower 6 Mbps CTS
    Note over S: DATA does not fit the accepted reservation
    S->>A: Fresh RTS sized for the observed CTS
    A-->>S: 6 Mbps CTS
    S->>A: Basic DATA at SIFS, within CTS reservation
    S->>A: Basic BAR
    A-->>S: Basic Block Ack, bit 0
```

The earlier single-protection repair added the observed-CTS retry. Before the multiple-protection extension, a zero-limit multiple-protection Basic DATA frame bypassed that protected opening. The expanded fixture requires the opening RTS and accepted-reservation checks for both settings. It covers the live first-hop exchange and retry boundary.

Run `opp_run_protocol_tests --load . -p inet --no-build -m release -w '^tests/protocol/wifi$' -f 'WifiBasicZeroTxopAsymmetricCts[.]test$'` with a current release model and matching protocol support library.

The expanded test was replayed on the exact parent and on the repaired library. The parent passed both single-protection cases and failed both multiple-protection cases while waiting for the opening RTS. The fixture rejects any failure marker in the combined output so a passing control cannot hide a failed run. The repaired library passed all four configurations in debug and release.
