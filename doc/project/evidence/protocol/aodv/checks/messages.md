# AODV checks — the messages

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc3561/catalog.md](../../../standard/rfc3561/catalog.md)

The checks of the four message formats of RFC 3561 §5. The common mockup and the rules are in [`checks.md`](../checks.md).

## The RREQ message

Checks: **RFC3561-RREQ-1**, **RREQ-2**, **RREQ-3**, **RREQ-7**, **RREQ-8**, **RREQ-9**, **RREQ-10**, **RREQ-12**, **RREQ-13**, **SEQ-2** (description); covers **RFC3561-RREQ-11** (description).

### Requirement

RFC 3561 §5.1 and §6: a node sends each AODV message to UDP port 654. A RREQ message has 24 octets: the Type 1, the flags J, R, G, D and U, a Reserved field of 0, the Hop Count, the RREQ ID, the Destination IP Address, the Destination Sequence Number, the Originator IP Address and the Originator Sequence Number. The J and R flags are for multicast. The Hop Count is the number of hops from the originator to the node that handles the request, and the RREQ ID identifies the RREQ together with the Originator IP Address.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node until 3 seconds.

### Expected observations

1. A sends RREQs for D, and B and C send copies of them. This confirms the stimulus.
2. Every AODV message goes to UDP port 654 (RFC3561-SEQ-2).
3. Every RREQ has 24 octets and the Type 1 (RFC3561-RREQ-1).
4. The J and R flags of every RREQ are 0, and its Reserved field is 0 (RFC3561-RREQ-2, RREQ-3, RREQ-7).
5. The Hop Count of a RREQ is the number of hops from A to its sender: 0 from A, 1 from B and 2 from C (RFC3561-RREQ-8).
6. Every RREQ with one RREQ ID has the Originator IP Address of A, 10.0.0.1, and the Originator Sequence Number of the RREQ that A sent with that RREQ ID (RFC3561-RREQ-9, RREQ-12, RREQ-13).
7. The Destination IP Address of every RREQ is the address of D, 10.0.0.4 (RFC3561-RREQ-10).

## The RREP message

Checks: **RFC3561-RREP-1**, **RREP-2**, **RREP-4**, **RREP-6**, **RREP-7**, **RREP-9**, **RREP-10** (description); covers **RFC3561-RREP-5**, **RREP-8** (description).

### Requirement

RFC 3561 §5.2: a RREP message has 20 octets: the Type 2, the flags R and A, a Reserved field of 0, the Prefix Size, the Hop Count, the Destination IP Address, the Destination Sequence Number, the Originator IP Address and the Lifetime. The R flag is for multicast. The Hop Count is the number of hops from the originator to the destination, and the Lifetime is the time in milliseconds for which the nodes that receive the RREP consider the route valid.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node until 3 seconds.

### Expected observations

1. D sends a RREP for the RREQ of A, and C and B send copies of it. This confirms the stimulus.
2. Every RREP has 20 octets and the Type 2 (RFC3561-RREP-1).
3. The R flag of every RREP is 0, and its Reserved field is 0 (RFC3561-RREP-2, RREP-4).
4. The Hop Count of a RREP is the number of hops from its sender to D: 0 from D, 1 from C and 2 from B (RFC3561-RREP-6).
5. The Destination IP Address of every RREP is the address of D, 10.0.0.4, and its Originator IP Address is the address of A, 10.0.0.1 (RFC3561-RREP-7, RREP-9).
6. The Lifetime of every RREP is 6000 ms, MY_ROUTE_TIMEOUT in milliseconds (RFC3561-RREP-10).

## The RERR message

Checks: **RFC3561-RERR-1**, **RERR-2**, **RERR-3**, **RERR-5**, **ERR-17** (description), **RERR-4** (must); covers **RFC3561-RERR-6** (description).

### Requirement

RFC 3561 §5.3 and §6.11: a RERR message has the Type 3, the N flag, a Reserved field of 0, the DestCount, and for each unreachable destination its IP address and its sequence number. The N flag is set only after a local repair. The DestCount is the number of unreachable destinations in the message, and it must be at least 1.

### Scenario constants

- The mockup, and C moves away from the chain.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of every node until 7 seconds.

### Expected observations

1. After 6 seconds, B sends a RERR, because it can no longer reach C. This confirms the stimulus.
2. Every RERR has the Type 3 and 4 octets plus 8 octets for each unreachable destination that its DestCount gives (RFC3561-RERR-1, ERR-17).
3. The N flag of every RERR is 0, because no node did a local repair, and its Reserved field is 0 (RFC3561-RERR-2, RERR-3).
4. The DestCount of every RERR is at least 1 and is the number of unreachable destinations in the message: each destination is in the list once (RFC3561-RERR-4).
5. The unreachable destinations of the RERR of B are C, 10.0.0.3, and D, 10.0.0.4, the destinations that B reached through C (RFC3561-RERR-5).

## The RREP-ACK message

Checks: **RFC3561-RREP-3** (description), **RACK-1** (must); covers **RFC3561-RACK-2**, **RACK-3**, **RREP-15** (description).

### Requirement

RFC 3561 §5.2 and §5.4: the A flag of a RREP tells the node that receives it to acknowledge the RREP, and a node must send a RREP-ACK message in response to a RREP message with the A flag set. The RREP-ACK message has the Type 4 and a Reserved field of 0.

### Scenario constants

- The mockup, but the traffic goes from A to B, its neighbor.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages of A and B until 3 seconds.

### Expected observations

1. B answers the RREQ of A with a RREP to A, with the A flag set. This confirms the stimulus.
2. A sends a RREP-ACK message to B in response to that RREP (RFC3561-RACK-1, RREP-3).
