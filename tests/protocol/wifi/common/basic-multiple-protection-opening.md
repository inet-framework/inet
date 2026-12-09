# Basic Block Ack at the start of a multiple-protection TXOP

A Basic Block Ack agreement governs feedback but does not reserve the medium for a fresh EDCA grant. Basic DATA solicits no immediate reply. IEEE Std 802.11-2012 §9.21.3 requires an opening frame that elicits a response and establishes the NAV when a block opens without separate protection. Annex G permits RTS/CTS or CTS-to-self before QoS DATA using Block Ack policy.

The hybrid coordination function (HCF) already used RTS/CTS below the ordinary threshold for protected Basic openings at a zero TXOP limit and for eligible positive-limit single-protection openings. It now budgets the complete opening under positive-limit multiple protection too. The DATA uses the rate selected for admission and must fit the received CTS reservation before transmission. When the complete exchange cannot fit, HCF can send the MPDU with Normal Ack.

## Protocol reproduction

[WifiBasicMultipleProtectionOpening.test](WifiBasicMultipleProtectionOpening.test) associates a sender with an AP and puts two 700-byte UDP datagrams on the voice access category at seed 0. The first transmission initiates ADDBA while the second datagram is queued. After ADDBA the fixture observes the sender MAC's first frame of the DATA grant. The 3,000-byte RTS threshold is above the observed MPDU length.

### The BAR fits at a 4 ms limit

Before the fix, the sender transmits Basic DATA directly and fails the opening RTS assertion. With the fix, the fixture checks RTS/CTS, Basic DATA at SIFS within the CTS reservation, and a direct BAR at SIFS in the same grant. The reply acknowledges that DATA within the CTS reservation.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    Note over S,A: Basic agreement established, 4 ms TXOP limit
    S->>A: RTS
    A-->>S: CTS reserves DATA and feedback
    S->>A: Basic DATA at SIFS
    S->>A: BAR at SIFS in the same grant
    A-->>S: Block Ack with the DATA bit set
```

### Feedback needs a fresh grant at a 450 µs limit

The parent again transmits DATA directly. After the fix, DATA fits after RTS/CTS but the complete BAR exchange needs a separate grant. The fixture checks that the BAR itself opens the later grant and its reply acknowledges the original DATA.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    Note over S,A: Basic agreement established, 450 µs TXOP limit
    S->>A: RTS
    A-->>S: CTS reserves the protected DATA
    S->>A: Basic DATA at SIFS
    Note over S: End grant and contend again
    S->>A: BAR opens a fresh grant
    A-->>S: Block Ack with the DATA bit set
```

### The protected opening does not fit at a 300 µs limit

Before the fix, the opening DATA selects Basic Block Ack and fails the Normal Ack assertion. With the fix, the first DATA uses Normal Ack and the AP acknowledges it immediately.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    Note over S,A: Basic agreement established, 300 µs TXOP limit
    Note over S: RTS, CTS and DATA exceed the available airtime
    S->>A: DATA with Normal Ack policy
    A-->>S: Immediate Ack
```

All three cases failed on parent `9222030454` at the assertions above and passed with the fix in release. All three passed with the fix in debug. The [Block Ack scheduling module fixture](../../../module/Ieee80211BlockAckScheduling_1.test) also checks the Normal Ack fallback at 50 µs under both protection mechanisms. All 80 configurations of that fixture passed in debug. The protocol reproduction uses one seed, an immediate Basic agreement, and one AP response rate.
