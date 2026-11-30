# Basic BAR in a zero-limit EDCA TXOP

The change titled `ieee80211: fix: send a due Basic BAR in the zero-limit DATA grant`
extends [WifiBasicZeroTxopFragmentBurst.test](WifiBasicZeroTxopFragmentBurst.test).
IEEE Std 802.11-2012 §9.19.2.2(f) permits a BlockAckReq at zero TXOP limit.
Sections 9.19.2.4 and 9.21.3 govern continuation and the Basic Block Ack
exchange. The Basic frame encodings are defined in §§8.3.1.8.2 and 8.3.1.9.2.

The parent carries a due BAR on a fresh grant because the single-protection
sequence stops at zero remaining TXOP time. Its RTS reserves DATA fragments
and the last fragment advertises zero Duration/ID. HCF now forecasts the
due Basic BAR and its reply as part of the RTS reservation. At DATA
completion, it uses the actual BAR decision and admits the request only
for the same receiver and TID within both the accepted CTS reservation
and the last DATA's live TXNAV. Small unfragmented Basic DATA also starts
with RTS/CTS. The next MSDU acquires a fresh grant.

The fixture uses the associated-station setup described in
[the fragment burst test](basic-zero-txop-fragment-burst.md). It checks
the grant start, the exact SIFS on the sender clock, the BAR's announced
reply coverage, and the AP's bitmap.

## Full reservation

The sender transmits three fragments. The final fragment reserves the BAR and
the AP's reply. The parent has no such reservation in the last DATA.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS covering DATA, BAR and reply
    S->>A: Fragments 0, 1 and 2 at SIFS
    S->>A: Basic BAR at SIFS in grant 1
    A-->>S: Basic Block Ack, bits 0 through 2
```

## Shortened CTS

The medium tap subtracts one microsecond from the CTS. All three fragments
fit and the BAR plus reply exceeds the accepted reservation. The last
fragment advertises zero and a fresh grant carries the BAR.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS shortened by 1 microsecond
    S->>A: Fragments 0, 1 and 2
    S->>A: Basic BAR, fresh grant
    A-->>S: Basic Block Ack, bits 0 through 2
```

## Empty CTS

The tap clears the first CTS Duration/ID. The first grant carries zero DATA.
The retry obtains full protection and sends the fragment burst and feedback.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS with zero Duration/ID
    S->>A: RTS, fresh grant
    A-->>S: Full CTS
    S->>A: Fragments 0, 1 and 2
    S->>A: Basic BAR in the same grant
    A-->>S: Basic Block Ack, bits 0 through 2
```

## Two negotiated buffers

The AP advertises two MPDU buffers. The request becomes due after fragment 1
even though the configured threshold is three. The bitmap covers two
fragments and fragment 2 takes a fresh grant.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    A-->>S: ADDBA Response, two buffers
    S->>A: RTS, grant 1
    A-->>S: CTS covering two fragments, BAR and reply
    S->>A: Fragments 0 and 1
    S->>A: Basic BAR in grant 1
    A-->>S: Basic Block Ack, bits 0 and 1
    S->>A: Protection and fragment 2 in a fresh grant
```

## Unfragmented DATA

A 1,200 B fragmentation threshold keeps the 700 B datagram in one MPDU.
A request threshold of one makes its BAR due. The test requires RTS/CTS
even though the frame is below the configured RTS threshold and checks
that the following MSDU acquires a fresh grant.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS covering DATA, BAR and reply
    S->>A: One Basic DATA frame
    S->>A: Basic BAR in grant 1
    A-->>S: Basic Block Ack, bit 0
    S->>A: Next MSDU in a fresh grant
```

Run `opp_run_protocol_tests --load . -p inet -m release --no-build -w wifi -f 'WifiBasicZeroTxopFragmentBurst[.]test$'`
after building INET in release mode. Runs 0 through 4 use the default
run-associated seeds and exercise the Basic single-protection path.
