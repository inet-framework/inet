# Basic Block Ack fragments in a zero-limit TXOP

[WifiBasicZeroTxopFragmentBurst.test](WifiBasicZeroTxopFragmentBurst.test) exercises a protected Basic Block Ack transfer through the production HCF, frame sequences, EDCA, sender and AP. Each case runs with **single protection and multiple protection**, using seed 0.

IEEE Std 802.11-2024 clause 10.23.2.9(a)(1), (b), (c)(1) and (f) permits one MSDU's fragments, required acknowledgments, RTS/CTS and BlockAckReq frames in a zero-limit TXOP. Clause 9.2.5.2(b)(1)–(2) defines the initial and subsequent multiple-protection Duration/ID settings.

The TXNAV boundary cases vary one-way propagation across 0.25, 0.5, 5 and 11 µs with both protection settings. IEEE Std 802.11-2024 clause 10.23.2.8 requires the continuation to be shorter than the remaining TXNAV. The exchange must still fit after waiting the SIFS before the BAR starts. The 0.25 µs multiple-protection control fits and keeps the DATA grant. At 0.5 µs the previous sender started a 118 µs BAR and reply exchange with 117 µs left at BAR start. The sender now defers feedback to a fresh grant and receives the matching bitmap. At 5 and 11 µs the exchange equals or exceeds remaining TXNAV at the earlier admission decision, so those cases also use a fresh grant. All four single-protection controls keep the DATA grant.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS and protected DATA fragments
    alt 0.25 µs propagation under multiple protection, or any single-protection control
        S->>A: BAR in the DATA grant
    else 0.5, 5 or 11 µs propagation under multiple protection
        Note over S: End grant and contend again
        S->>A: BAR in a fresh grant
    end
    A-->>S: Basic Block Ack bitmap
```

INET models the historical Basic Block Ack exchange defined in IEEE Std 802.11-2012 clause 9.21.3. That profile calls for protection or a response to the first frame of the block. A standalone Basic DATA frame elicits no immediate response. The modeled sender therefore opens with RTS/CTS even for an unfragmented MSDU below the ordinary RTS threshold. This adds airtime when the grant carries only one DATA frame.

The sender forecasts the eligible fragment prefix and a due Basic Block Ack Request (BAR) when it constructs the RTS. An accepted CTS bounds the DATA and BAR airtime. The sender checks each subsequent fragment's receiver, TID, sequence allocation and fragment number, and rechecks the agreement and live reservation. With multiple protection, its DATA Duration/ID preserves the established holder NAV. For same-grant feedback, the BAR and bitmap exchange, including the preceding SIFS, must fit the accepted CTS and holder reservations. Feedback is due when the negotiated buffer is full, even if the configured request threshold is larger.

At the cumulative revision before this repair, the same-grant Basic fragment and BAR path was enabled only for single protection. A multiple-protection run acquired separate grants for the fragments. The full-reservation test requires the opening RTS and same-grant sequence, exposing that gap. During the repair, the two-buffer multiple-protection case exposed a second gap where the forecast reserved feedback but the live ACK policy deferred it. Enabling the buffer-size threshold for a zero-limit grant resolved that failure. Compressed Block Ack also uses this negotiated-buffer threshold under zero-limit multiple protection. [Scheduling coverage](../../../module/Ieee80211BlockAckScheduling_1.test)

## Setup

Two stations associate with an AP. A 100-byte UDP datagram starts an accepted Basic agreement on the voice TID at 1.02 s, and two 700-byte datagrams then queue. The 300-byte fragmentation threshold produces three fragments per datagram. The 3,000-byte RTS threshold makes RTS/CTS for these small frames evidence of the Basic protection path. The sender's TXOP limit is zero. Propagation is 1 ns in the standard burst cases. The timing boundary and slower reply cases use their stated propagation delays. Matching-rate cases set the sender's reply bound to the fixture's known 62 µs PPDU so the preceding SIFS and the reservation endpoint can be tested at the boundary.

The fixture observes transmissions and receptions at the sender MAC. It checks the grant start, SIFS intervals, ACK policy, fragment identity, Duration/ID, the accepted CTS deadline, and the Basic bitmap. Under multiple protection, it measures the AP's reply airtime from its transmitted frame and mode. For same-grant feedback, the nominal reply end must fit the BAR's Duration/ID, the accepted CTS deadline and the holder's reservation. For a fresh BAR, the reply must fit that BAR's Duration/ID. The timing calculation includes SIFS and uses nominal airtime without propagation.

## Full CTS reservation

The CTS covers all three fragments and feedback. The sender transmits fragments 0, 1 and 2 at SIFS, sends the BAR in the same grant, and receives a bitmap with bits 0–2 set. The next MSDU starts in a fresh grant.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: Full CTS
    S->>A: Fragments 0, 1, 2 at SIFS
    S->>A: Basic BAR at SIFS, grant 1
    A-->>S: Basic Block Ack, bits 0–2
    S->>A: Next MSDU in a fresh grant
```

## Short CTS reservation

The tap removes 1 µs from the first CTS Duration/ID. The three DATA fragments still fit the accepted reservation. The BAR and reply do not fit, so feedback moves to a fresh grant. Single-protection DATA advertises only the next reserved transmission. Multiple-protection DATA maintains the existing holder NAV, while the actual DATA transmission remains inside the accepted CTS deadline.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS shortened by 1 µs
    S->>A: Fragments 0, 1, 2 at SIFS
    Note over S: BAR and reply do not fit the accepted CTS
    S->>A: Basic BAR, fresh grant
    A-->>S: Basic Block Ack, bits 0–2
```

## Empty CTS reservation

The tap sets the first CTS Duration/ID to zero. No DATA may leave in that grant. The sender obtains a new grant, repeats RTS/CTS, and completes the same MSDU and feedback.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS with zero Duration/ID
    Note over S: End grant without DATA
    S->>A: RTS, fresh grant
    A-->>S: Full CTS
    S->>A: Fragments 0, 1, 2 and BAR
    A-->>S: Basic Block Ack, bits 0–2
```

## Two negotiated buffers

The AP accepts two MPDU buffers while the sender's BAR threshold is three. The first grant carries fragments 0 and 1 and the due BAR. Its bitmap sets bits 0 and 1 and leaves bit 2 clear. Fragment 2 is sent after the buffer is available, in a fresh grant.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    A-->>S: ADDBA Response, two buffers
    S->>A: RTS, grant 1
    A-->>S: CTS covering two fragments and feedback
    S->>A: Fragments 0 and 1 at SIFS
    S->>A: Basic BAR at SIFS, grant 1
    A-->>S: Basic Block Ack, bits 0 and 1
    S->>A: Fragment 2 in a fresh grant
```

## Unfragmented DATA

The test raises the fragmentation threshold above the MSDU length and sets the feedback threshold to one. The sender protects the single Basic DATA frame with RTS/CTS, sends the BAR in that grant, and verifies bit 0 of the bitmap. The next MSDU starts in a fresh grant.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS
    S->>A: Unfragmented Basic DATA
    S->>A: Basic BAR at SIFS, grant 1
    A-->>S: Basic Block Ack, bit 0
    S->>A: Next MSDU in a fresh grant
```

## Lost Block Ack response

The tap drops the first Block Ack after the full protected burst. On timeout, the sender retries the same BAR starting sequence in a fresh grant. The AP's replacement bitmap acknowledges the original fragments and the next MSDU starts in a later grant.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS
    S->>A: Fragments 0–2 and BAR, grant 1
    A--xS: First Basic Block Ack dropped
    Note over S: Feedback timeout
    S->>A: Retry same Basic BAR, fresh grant
    A-->>S: Basic Block Ack, bits 0–2
    S->>A: Next MSDU in a fresh grant
```

## Slower Basic Block Ack replies

Under multiple protection, the sender transmits the BAR at 65 Mbps and would predict a 62 µs reply from that mode. With the AP configured to reply at 24 Mbps ERP-OFDM or 6.5 Mbps HT, its actual reply takes 78 or 234 µs. The previous multiple-protection sender started the BAR in the original grant and advertised room for a 62 µs reply. The receiver-airtime assertion exposes the short reservation. The repaired sender forecasts and admits the exchange with the default bound from the local receive modes. It checks the accepted CTS deadline and live holder TXNAV before starting the BAR. The original grant now covers the slower bitmap.

A third case shortens the first CTS and sets the known reply bound to 78 µs. DATA still fits, and the sender obtains a new grant for the BAR. The standalone BAR reserves room for the reply. In the single-protection controls, the AP uses the matching reply mode and the sender follows its existing timing rules.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS budgets the Block Ack reply
    A-->>S: Full or shortened CTS
    S->>A: Three Basic DATA fragments
    alt Full CTS with the default bound
        S->>A: BAR in the DATA grant
    else Shortened CTS with a 78 µs reply bound
        S->>A: BAR with reply reservation in a fresh grant
    end
    A-->>S: Slower Basic Block Ack, bits 0–2
```

## Execution and limits

Run `opp_run_protocol_tests --load . -p inet --no-build -m release -w '^tests/protocol/wifi$' -f 'WifiBasicZeroTxopFragmentBurst[.]test$'` with a current release model and matching protocol support library. The 13 cases yield 26 configurations. The shorter-than-predicted CTS case is covered separately by [WifiBasicZeroTxopAsymmetricCts.test](WifiBasicZeroTxopAsymmetricCts.test). Coverage is limited to first-hop MAC exchanges and their accepted reservation.

The initial 12-configuration selection was replayed before and after extending the burst to multiple protection. On the earlier parent, all six single-protection cases passed and all six multiple-protection cases failed while waiting for the opening RTS. All 12 passed after that repair. The two-buffer case was also replayed with fragment continuation enabled and the original live buffer-pressure selection. The multiple-protection case then deferred the BAR to a new grant and failed the same-grant assertion. Enabling the zero-limit buffer threshold made it pass. The eight TXNAV boundary configurations exercise the admission checks with both protection settings.

With the final 26-configuration fixture on the exact target parent, the 13 single-protection controls pass. The 13 multiple-protection cases fail while waiting for the opening RTS. Both the debug and release builds of the repaired sender pass all 26 configurations.

On the earlier revision that enabled multiple protection without the leading-SIFS check, the 20-configuration fixture passes 19 cases. At 0.5 µs with multiple protection, all three fragments transmit and the first BAR fails the fresh-grant assertion at 1.022215 s. With the check, the matching bitmap arrives after feedback in a fresh grant. The 0.25 µs same-grant control passes on both revisions.
