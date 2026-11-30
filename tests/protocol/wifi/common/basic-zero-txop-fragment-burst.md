# Basic Block Ack fragments in a zero-limit TXOP

The change titled `ieee80211: fix: protect Basic Block Ack fragment bursts at zero TXOP limit`
is exercised by [WifiBasicZeroTxopFragmentBurst.test](WifiBasicZeroTxopFragmentBurst.test).

An EDCA TXOP with limit zero can carry fragments of one MSDU in the historical
Basic Block Ack profile. IEEE Std 802.11e-2005, 9.9.1.2 and 9.9.1.4, define the
MSDU boundary and SIFS continuation. Section 9.10.3 requires a response to the
first frame when the block lacks another form of protection. It permits a
separate TXOP for the BAR and caps the block by the negotiated buffer size.
Sections 7.1.4 and 7.2.1 define the Duration/ID fields used here.

At the parent commit, HCF forces an opening RTS only in a positive-limit
Basic TXOP. Its zero-limit continuation also requires an immediate ACK.
Consequently, a small Basic fragment starts without RTS/CTS and needs
another grant for the next fragment. The first RTS assertion exposes that gap.

The new path uses single protection. HCF forecasts an ordered prefix of
eligible fragments to size the RTS reservation. The accepted CTS supplies the
deadline for that grant, bounded by the airtime the RTS requested. Each
nonfinal DATA advertises airtime for its next eligible fragment. HCF checks
the remaining reservation again before submitting DATA. Fragment identity
includes the MAC sequence allocation, receiver, TID and fragment number.
BAR arbitration runs on a later grant. The burst is for an ordinary MSDU.
At zero limit, the stock
single-protection BAR policy also treats a full negotiated buffer as due.

## Test setup

An associated station sends to another station through an AP. At 1.02 s a
100 B UDP datagram starts the transfer and prompts negotiation on that TID.
While that frame transmits, two 700 B UDP datagrams queue. A 300 B MAC
fragmentation threshold produces three fragments in each MSDU.
The 3,000 B RTS threshold makes an RTS on these small fragments evidence of
the Basic opening rule. The test observes the real transmitter, its channel
grant and the AP's CTS and Basic Block Ack. Propagation is fixed at 1 ns.
The test checks exact SIFS on the originator clock.

## Full CTS reservation

The first RTS opens the grant, the first DATA follows the CTS by SIFS, and
fragments 1 and 2 follow at SIFS. The test checks the Basic Ack Policy,
Duration/ID coverage and the original grant at each DATA. A later grant starts
with the matching BAR, and its reply acknowledges all three fragments.
Fragment 0 of the next MSDU starts in a fresh grant.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS, reserves all three fragments
    S->>A: SIFS, MSDU 1 fragment 0
    S->>A: SIFS, MSDU 1 fragment 1
    S->>A: SIFS, MSDU 1 fragment 2
    S->>A: Basic BAR, grant 2
    A-->>S: Basic Block Ack, bits 0 through 2
    S->>A: RTS and then MSDU 2 in a fresh grant
```

## Short CTS reservation

The medium tap removes one microsecond from the first CTS Duration/ID.
Fragments 0 and 1 fit. Fragment 1 advertises zero and fragment 2 takes a
later grant. Only then does the sender obtain its three-fragment bitmap.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS with shortened Duration/ID
    S->>A: SIFS, fragment 0
    S->>A: SIFS, fragment 1 and zero Duration/ID
    S->>A: New grant, protection and fragment 2
    S->>A: New grant, Basic BAR
    A-->>S: Basic Block Ack, bits 0 through 2
```

## Empty CTS reservation

The medium tap replaces the first CTS Duration/ID with zero. The test
forbids DATA in that grant and requires another RTS in a fresh grant. The
sender then completes the original MSDU and its feedback exchange.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    S->>A: RTS, grant 1
    A-->>S: CTS with zero Duration/ID
    Note over S: Grant ends without DATA
    S->>A: Fresh RTS, grant 2
    A-->>S: Full CTS
    S->>A: Fragments 0 through 2 at SIFS
    S->>A: Basic BAR in a new grant
    A-->>S: Basic Block Ack, bits 0 through 2
```

## Two negotiated buffers

The AP advertises two MPDU buffers while the sender's configured request
threshold is three. After two fragments, the sender obtains a Basic Block Ack
in another grant. Its bitmap acknowledges fragments 0 and 1, with bit 2
clear. Fragment 2 transmits only after that exchange, and the next MSDU
begins in a fresh grant.

```mermaid
sequenceDiagram
    participant S as Sender
    participant A as AP
    A-->>S: ADDBA Response, two buffers
    S->>A: RTS, grant 1
    A-->>S: CTS covering two fragments
    S->>A: SIFS, fragment 0
    S->>A: SIFS, fragment 1
    S->>A: Basic BAR, grant 2
    A-->>S: Basic Block Ack, bits 0 and 1
    S->>A: Fragment 2 with protection in a fresh grant
```

Run `opp_run_protocol_tests -w wifi -f WifiBasicZeroTxopFragmentBurst` with
a matching INET build. The four cases use seed 0. Their scope is the legacy
Basic single-protection path and its grant and feedback boundaries. Positive
limits, Normal Ack, and multiple protection have separate coverage.
