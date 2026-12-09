# Controlled terrestrial relay

The sending ship addresses its segment to the destination ship. The first Message 90 carries that original destination and names shore as the immediate destination. Shore reassembles the segment and acknowledges the first hop on DSCH. The second Message 90 names shore and the destination ship as immediate endpoints and carries both original ship identities. Shore keeps the transaction sequence and application bytes when it fragments for the second allocation.

```mermaid
sequenceDiagram
    participant Source
    participant Shore
    participant Destination
    Source->>Shore: Message 90 on RAC
    Shore->>Source: Message 4 on ASC
    Source->>Shore: Fragments on uplink DC
    Shore->>Source: Message 13 on uplink DSCH
    Shore->>Destination: Messages 90 and 4 together on ASC
    Shore->>Destination: Fragments on downlink DC
    Destination->>Shore: Message 13 on downlink DSCH
```

Reassembly starts a three-frame shore buffer timer. An ASC grant may start the second hop after the first hop's acknowledgment opportunity. If shore cannot start the second hop within the buffer interval, it discards the queued segment and emits `relayOutcome` locally. Once the second hop starts, its own retry and acknowledgment deadlines apply. The source socket result describes the first hop.

`M20922VdeTerControlledShipToShip.test` checks the original and immediate endpoints, both link exchanges, and one destination delivery. It also checks buffer expiry when local AIS transmissions take shore's ASC opportunities and physical loss of the initial second-hop burst. It exercises a fresh successful relay after each failure.
