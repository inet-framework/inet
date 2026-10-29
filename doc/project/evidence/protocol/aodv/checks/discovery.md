# AODV checks — route discovery

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc3561/catalog.md](../../../standard/rfc3561/catalog.md)

The checks of the origination and the processing of route requests, RFC 3561 §6.1 to §6.5. The common mockup and the rules are in [`checks.md`](../checks.md).

## The origination of a RREQ

Checks: **RFC3561-GEN-1**, **GEN-4**, **GEN-5**, **GEN-7**, **GEN-9** (description), **GEN-3**, **GEN-14**, **SEQ-7** (must); covers **RFC3561-GEN-6**, **SEQ-5** (description).

### Requirement

RFC 3561 §6.1 and §6.3: a node that needs a route to a destination and has none broadcasts a RREQ. Immediately before, it increments its own sequence number, and puts it into the Originator Sequence Number field. It increments the RREQ ID by one from the last RREQ ID that it used, sets the Hop Count to 0, and sets the U flag when it knows no sequence number for the destination. A new attempt of the discovery has a new RREQ ID. The originator does not process or forward again a RREQ that it receives back from its neighbors.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node, and the data datagrams of A, until 3 seconds.

### Expected observations

1. A sends two RREQs for D: the first gets no RREP, and the second does. This confirms the stimulus.
2. A sends its first RREQ for D after its first data datagram for D comes, to the IP address 255.255.255.255 (RFC3561-GEN-1).
3. The first RREQ of A has the U flag set and the Destination Sequence Number 0, because A knows no sequence number of D (RFC3561-GEN-3).
4. The Hop Count of every RREQ that A sends is 0 (RFC3561-GEN-7).
5. The RREQ ID of each RREQ of A is the RREQ ID of the RREQ before it plus 1 (RFC3561-GEN-5, GEN-14).
6. The Originator Sequence Number of each RREQ of A is larger than that of the RREQ before it (RFC3561-SEQ-7, GEN-4).
7. A sends no copy of a RREQ that it originated: every RREQ of A with the Originator IP Address of A has the Hop Count 0 (RFC3561-GEN-9).

## The expanding ring search

Checks: **RFC3561-DISS-2**, **DISS-4**, **DISS-5** (description), **DISS-1** (should); covers **RFC3561-GEN-15**, **DISS-3** (description).

### Requirement

RFC 3561 §6.3 and §6.4: to prevent the dissemination of RREQs through the whole network, the originating node uses an expanding ring search. Its first RREQ has the IP TTL TTL_START. If no RREP comes, the originator broadcasts the RREQ again with the TTL incremented by TTL_INCREMENT, until the TTL reaches TTL_THRESHOLD. After that, each attempt uses the TTL NET_DIAMETER.

### Scenario constants

- The mockup, but A sends its datagrams to 10.0.0.9, an address that no node has.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the RREQs of A until 6 seconds.

### Expected observations

1. A sends RREQs for 10.0.0.9, and no RREP comes. This confirms the stimulus.
2. The first RREQ of A has the IP TTL TTL_START, 2 (RFC3561-DISS-1, DISS-2).
3. The IP TTL of each next RREQ, up to TTL_THRESHOLD, is the TTL of the RREQ before it plus TTL_INCREMENT: 4 and 6 (RFC3561-DISS-4).
4. After TTL_THRESHOLD, the IP TTL of each RREQ is NET_DIAMETER, 35 (RFC3561-DISS-5).

## A new route after a route loss

Checks: **RFC3561-GEN-2**, **DISS-9**, **DISS-10** (description), **SEQ-8**, **REPD-6** (must); covers **RFC3561-DISS-8**, **REPD-7**, **SEQ-6** (description).

### Requirement

RFC 3561 §6.1, §6.3, §6.4 and §6.6.1: the Hop Count of an invalid route table entry is the last known hop count to the destination. When the node needs a new route to that destination, its first RREQ has the IP TTL of that Hop Count plus TTL_INCREMENT, and after each timeout the TTL grows by TTL_INCREMENT until TTL_THRESHOLD, and then is NET_DIAMETER. The RREQ carries the last known sequence number of the destination in its Destination Sequence Number field. The destination sets its own sequence number to the maximum of its current value and the value in the RREQ before it sends the RREP: it increments its sequence number by one when the RREQ holds that incremented value.

### Scenario constants

- The mockup, and C moves away from the chain and comes back.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node until 16 seconds.

### Expected observations

1. B sends a RERR for D after C leaves; A then sends RREQs for D, and after C comes back, D answers one of them. This confirms the stimulus.
2. The first RREQ of A after the RERR has the IP TTL 5: the last hop count from A to D, 3, plus TTL_INCREMENT (RFC3561-DISS-9).
3. The IP TTL of each next RREQ of A grows by TTL_INCREMENT up to TTL_THRESHOLD, and is NET_DIAMETER after it (RFC3561-DISS-10).
4. Every RREQ of A after the RERR has the Destination Sequence Number that the RERR gave for D, and the U flag clear (RFC3561-GEN-2).
5. The RREP of D for these RREQs has the Destination Sequence Number of the RREQ: the sequence number of D, which was one less, incremented by one (RFC3561-SEQ-8, REPD-6).

## The processing of a RREQ

Checks: **RFC3561-FWD-2**, **FWD-3**, **FWD-4**, **FWD-13**, **FWD-14**, **FWD-15**, **FWD-16**, **RREQ-6** (description); covers **RFC3561-FWD-17** (must not).

### Requirement

RFC 3561 §5.1 and §6.5: a node that receives a RREQ first creates or updates a route to the previous hop. It silently discards a RREQ that it has already received, by the Originator IP Address and the RREQ ID. Otherwise it increments the Hop Count by one and creates or updates the reverse route to the originator. If it does not answer the RREQ and the incoming IP TTL is larger than 1, it broadcasts the RREQ to 255.255.255.255, with the IP TTL decreased by one and the Hop Count incremented by one. The Destination Sequence Number of the forwarded RREQ is the maximum of the received value and the value that the node knows. The U flag of a RREQ tells that the destination sequence number is unknown.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node until 3 seconds.

### Expected observations

1. B and C receive the RREQs of A, and send copies of them. This confirms the stimulus.
2. No node sends two RREQs with the same Originator IP Address and RREQ ID (RFC3561-FWD-2, FWD-3).
3. Each copy of a RREQ goes to 255.255.255.255 with the IP TTL of the RREQ that its sender received, less 1 (RFC3561-FWD-13, FWD-14).
4. No node sends a copy of a RREQ that it received with the IP TTL 1: C sends no copy of the first RREQ of A (RFC3561-FWD-13).
5. The Hop Count of each copy is the Hop Count of the RREQ that its sender received, plus 1 (RFC3561-FWD-4, FWD-15).
6. The Destination Sequence Number of each copy is the value of the RREQ that its sender received, because no node knows a sequence number of D (RFC3561-FWD-16).
7. Each copy has the U flag of the RREQ that its sender received, because no node knows a sequence number of D (RFC3561-RREQ-6).

## The buffer of data packets

Checks: **RFC3561-RTE-8** (description), **GEN-16**, **GEN-17** (should).

### Requirement

RFC 3561 §6.2 and §6.3: a node buffers the data packets that wait for a route, first in, first out. When the route comes, the node sends the data packets that wait for it.

### Scenario constants

- The mockup, but A sends a datagram to D every 0.1 seconds from 1 second on.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the RREP that A receives, the data datagrams of A, and the datagrams that D receives, until 2 seconds.

### Expected observations

1. A sends datagrams before the RREP of its route to D comes. This confirms the stimulus.
2. Every datagram that A sends before the RREP comes arrives at D (RFC3561-RTE-8, GEN-16).
3. The datagrams arrive at D in the order in which A sent them (RFC3561-GEN-17).
