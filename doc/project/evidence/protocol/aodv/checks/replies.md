# AODV checks — route replies

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc3561/catalog.md](../../../standard/rfc3561/catalog.md)

The checks of the generation and the processing of route replies, RFC 3561 §6.5 to §6.7. The common mockup and the rules are in [`checks.md`](../checks.md).

## The reply of the destination

Checks: **RFC3561-REPD-1**, **REPD-3**, **REPD-4**, **REPD-9**, **REPD-10**, **FWD-9**, **FWD-18** (description); covers **RFC3561-REPD-8**, **FWD-1**, **FWD-5**, **FWD-6**, **FWD-7**, **FWD-8**, **FWD-10**, **RTE-1**, **RTE-2**, **RTE-3** (description), **REPD-11** (may).

### Requirement

RFC 3561 §6.5, §6.6 and §6.6.1: a node generates a RREP when it is itself the destination of a RREQ, and then discards the RREQ. It copies the Destination IP Address and the Originator Sequence Number from the RREQ into the RREP, sets the Hop Count to 0 and the Lifetime to MY_ROUTE_TIMEOUT, and unicasts the RREP to the next hop toward the originator. That next hop is the node from which it received the RREQ: each node that receives the RREQ creates a route to the previous hop, and creates or updates the reverse route to the originator, with that node as next hop (§6.2, §6.5).

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node until 3 seconds.

### Expected observations

1. The second RREQ of A reaches D, through C. This confirms the stimulus.
2. D answers each RREQ that reaches it with one RREP, and sends no copy of the RREQ (RFC3561-REPD-1, FWD-18).
3. D sends its RREP by unicast to C, the node from which it received the RREQ (RFC3561-REPD-4, FWD-9).
4. The RREP of D has the Destination IP Address of D and the Originator IP Address of A, from the RREQ (RFC3561-REPD-3).
5. The Hop Count of the RREP of D is 0 (RFC3561-REPD-9).
6. The Lifetime of the RREP of D is MY_ROUTE_TIMEOUT, 6000 ms (RFC3561-REPD-10).

## The processing of a RREP

Checks: **RFC3561-REPD-5**, **RECV-12**, **RECV-16**, **RECV-17** (description); covers **RFC3561-RECV-1**, **RECV-2**, **RECV-3**, **RECV-4**, **RECV-10**, **RECV-11**, **RECV-13**, **RECV-15**, **FWD-12** (description).

### Requirement

RFC 3561 §6.6 and §6.7: a node that receives a RREP creates or updates the forward route to the destination, with the node from which it received the RREP as next hop and the Hop Count of the RREP plus one as hop count. A node that is not the originator then forwards the RREP toward the originator, by its route to the originator, and each node that forwards the RREP increments its Hop Count by one. The originator, and each node on the way, can then use the forward route for data packets.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages and the data datagrams of every node, and the datagrams that D receives, until 3 seconds.

### Expected observations

1. D sends a RREP for the RREQ of A. This confirms the stimulus.
2. C forwards the RREP to B, and B forwards it to A: each node sends it to its next hop toward A (RFC3561-RECV-17).
3. The Hop Count of the RREP of C is 1 and that of B is 2: each node that forwards the RREP increments the Hop Count by one (RFC3561-REPD-5).
4. After the RREP, A sends its datagrams for D to B, B sends them to C, and C sends them to D: each node sends them to the node from which it received the RREP (RFC3561-RECV-12).
5. The datagrams of A arrive at D (RFC3561-RECV-16).

## The reply of an intermediate node

Checks: **RFC3561-REPD-2**, **REPI-1**, **REPI-4**, **REPI-5**, **GRAT-1** (description); covers **RFC3561-REPI-2**, **REPI-3** (description), **SEQ-3** (must).

### Requirement

RFC 3561 §6.6 and §6.6.2: an intermediate node with an active route to the destination, and a destination sequence number that is valid and not smaller than that of the RREQ, answers the RREQ with a RREP, and then discards the RREQ. It copies its known sequence number of the destination into the Destination Sequence Number of the RREP, puts its distance in hops to the destination into the Hop Count, and sets the Lifetime to the expiration time of its route table entry minus the current time.

### Scenario constants

- The mockup with E, and E sends a datagram to D every second from 5.5 seconds on, while the datagrams of A keep the route of B to D active.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node, and the datagrams that D receives, until 7 seconds.

### Expected observations

1. At 5.5 seconds, E sends a RREQ for D, and B has an active route to D from the RREP of D. This confirms the stimulus.
2. B answers the RREQ of E with a RREP to E, and sends no copy of that RREQ (RFC3561-REPD-2, GRAT-1).
3. The Destination Sequence Number of the RREP of B is the sequence number of D that B received in the RREP of D (RFC3561-REPI-1).
4. The Hop Count of the RREP of B is 2, the distance in hops from B to D (RFC3561-REPI-4).
5. The Lifetime of the RREP of B is the remaining lifetime of its route to D: more than 0, and not more than ACTIVE_ROUTE_TIMEOUT, 3000 ms, since the last datagram of A through B (RFC3561-REPI-5).
6. The datagrams of E arrive at D (RFC3561-REPD-2).

## The destination only flag

Checks: **RFC3561-RREQ-5** (description).

### Requirement

RFC 3561 §5.1: the D flag of a RREQ tells that only the destination may answer the RREQ.

### Scenario constants

- The mockup with E, and E sends a datagram to D every second from 5.5 seconds on, while the datagrams of A keep the route of B to D active. E sets the D flag in its RREQs.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node until 7 seconds.

### Expected observations

1. At 5.5 seconds, E sends a RREQ for D with the D flag, and B has an active route to D. This confirms the stimulus.
2. B sends no RREP for a RREQ of E, and sends copies of the RREQs of E with the D flag (RFC3561-RREQ-5).
3. D answers a RREQ of E, and its RREP reaches E (RFC3561-RREQ-5).

## The gratuitous RREP

Checks: **RFC3561-RREQ-4**, **GEN-11**, **GRAT-3**, **GRAT-4**, **GRAT-5**, **GRAT-6**, **GRAT-7**, **GRAT-8** (description), **FWD-20**, **GRAT-2** (must); covers **RFC3561-GRAT-9** (description), **GEN-10**, **FWD-19** (should).

### Requirement

RFC 3561 §5.1, §6.3, §6.5 and §6.6.3: the originator sets the G flag in a RREQ when the destination needs a route to the originator. An intermediate node that answers a RREQ with the G flag must also unicast a gratuitous RREP to the destination, to the next hop toward it. The gratuitous RREP has the Hop Count of the route of the node to the originator, the Destination IP Address of the originator, the Originator Sequence Number of the RREQ as Destination Sequence Number, the Destination IP Address of the RREQ as Originator IP Address, and the remaining lifetime of the route to the originator as Lifetime.

### Scenario constants

- The mockup with E, and E sends a datagram to D every second from 5.5 seconds on, while the datagrams of A keep the route of B to D active. E sets the G flag in its RREQs.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node until 7 seconds.

### Expected observations

1. At 5.5 seconds, E sends a RREQ for D, and B answers it with a RREP to E. This confirms the stimulus.
2. The RREQ of E has the G flag set (RFC3561-GEN-11, RREQ-4).
3. B also sends a gratuitous RREP by unicast to C, its next hop toward D (RFC3561-FWD-20, GRAT-2, GRAT-8).
4. The Hop Count of the gratuitous RREP is 1, the hop count of the route of B to E (RFC3561-GRAT-3).
5. The Destination IP Address of the gratuitous RREP is the address of E, 10.0.0.5 (RFC3561-GRAT-4).
6. The Destination Sequence Number of the gratuitous RREP is the Originator Sequence Number of the RREQ of E (RFC3561-GRAT-5).
7. The Originator IP Address of the gratuitous RREP is the address of D, 10.0.0.4 (RFC3561-GRAT-6).
8. The Lifetime of the gratuitous RREP is the remaining lifetime of the route of B to E. B created that route from the RREQ, so the Lifetime is not more than 2 × NET_TRAVERSAL_TIME − 2 × 1 × NODE_TRAVERSAL_TIME, 5520 ms (RFC3561-GRAT-7).
