# Multiple-protection reservations across fractional propagation

`WifiMultipleProtectionReservation.test` sends a 700-byte UDP datagram from an associated station through an AP. A 300-byte MAC fragmentation threshold produces three Normal Ack fragments. Best effort has a 3 ms TXOP limit and multiple protection, with aggregation and Block Ack disabled. ERP DATA and ACK rates are fixed at 6 Mbit/s. The two configurations differ only in one-way propagation, 0.500000 or 0.500001 µs, and both use seed 0.

The original duration calculation advertised the full TXOP limit. After a response moved a continuation off the microsecond grid, rounding the next Duration/ID upward could put its reservation past the original deadline. The sender then ended a grant early and waited for its own remaining TXNAV. The corrected calculation reserves the current exchange and a fitting pending successor, preserving the previous reservation while leaving space for rounding.

The fixture observes each transmitted DATA at the station MAC, each matching received fragment at the AP MAC, and each ACK received back at the station. It requires the three fragments to share the same grant, later DATA to start exactly one SIFS after the preceding ACK, every Duration/ID to be an integer number of microseconds, later reservations to retain the previous endpoint, and DATA reservations and returning ACKs to fit the deadline. These assertions run through the production radio and HCF paths.

```mermaid
sequenceDiagram
    participant S as Station
    participant A as AP
    S->>A: Fragment 0, grant 1, reserve pending exchanges
    A-->>S: ACK
    S->>A: Fragment 1 after SIFS, grant 1
    A-->>S: ACK
    S->>A: Fragment 2 after SIFS, grant 1
    A-->>S: ACK before the deadline
```

Both propagation settings must pass these checks. Replaying the same executable against the original cumulative library passes at 0.500000 µs and fails at 0.500001 µs because a transmitted reservation exceeds the deadline. The corrected library passes both configurations. The module fixture `Ieee80211HcfMultipleProtection_1` additionally covers RTS/CTS, exact deadlines, response-rate bounds, and a queued MSDU whose first fragment fits while its whole unfragmented size does not.

```mermaid
sequenceDiagram
    participant S as Station
    participant A as AP
    S->>A: Fragment 0 with full-limit reservation
    A-->>S: ACK
    S->>A: Fragment 1 with rounded Duration
    A-->>S: ACK
    Note over S: Original off-grid reservation exceeds the deadline
    Note over S: Grant ends, residual TXNAV blocks contention
    S->>A: Fragment 2 in a fresh grant
```

IEEE Std 802.11-2024 clauses 9.2.5.1 and 9.2.5.2(b), physical PDF pages 709 and 711, define Duration/ID rounding and multiple-protection bounds. Clauses 10.23.2.8–10.23.2.9, physical pages 2010–2012, govern continuation and the TXOP time limit. The diagrams show the matched successful and original failure paths this fixture distinguishes.
