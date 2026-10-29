# AODV checks — route errors

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc3561/catalog.md](../../../standard/rfc3561/catalog.md)

The check of the route errors of RFC 3561 §6.11, and of the sequence numbers that a link break changes, §6.1. The common mockup and the rules are in [`checks.md`](../checks.md).

## A route error after a link break

Checks: **RFC3561-RERR-7**, **RTE-13**, **SEQ-16**, **ERR-5**, **ERR-7**, **ERR-8**, **ERR-12**, **ERR-19**, **ERR-20** (description), **ERR-13**, **ERR-14**, **ERR-15** (should); covers **RFC3561-ERR-1**, **ERR-18**, **SEQ-14**, **SEQ-15**, **RTE-12**, **RTE-14**, **RECV-19**, **RECV-21** (description), **ERR-11** (should), **ERR-16** (description).

### Requirement

RFC 3561 §6.1, §6.2 and §6.11: a node that detects a link break for the next hop of an active route makes a list of the unreachable destinations: the unreachable neighbor, and the destinations that use it as next hop. For each of them, it increments a valid destination sequence number, marks the entry invalid, and then sends a RERR. The RERR lists the unreachable destinations that have a non-empty precursor list, and goes to the neighbors in those precursor lists: by unicast when only one neighbor needs it. A node that receives a RERR for its active routes through the sender marks them invalid, and copies the sequence numbers of the RERR. It sends a RERR of its own only for the destinations that its neighbors use.

### Scenario constants

- The mockup, and C moves away from the chain.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the AODV messages and the data datagrams of every node until 8 seconds.

### Expected observations

1. C leaves the range of B at 6 seconds, while the datagrams of A go to D through B and C. This confirms the stimulus.
2. B sends a RERR after the first datagram that it cannot deliver to C (RFC3561-ERR-5, RERR-7, RTE-13).
3. The unreachable destinations of the RERR are C, the unreachable neighbor, and D, the destination that B reaches through C (RFC3561-ERR-8).
4. Each unreachable destination of the RERR has a neighbor of B in its precursor list: A, to which B forwarded the RREP of D (RFC3561-ERR-13).
5. B sends the RERR by unicast to A, the only neighbor that needs it (RFC3561-ERR-14, ERR-15).
6. The sequence number of D in the RERR is the sequence number that B knew for D, from the RREP of D, plus 1 (RFC3561-ERR-19, SEQ-16).
7. A takes its route to D as invalid: its next datagram for D starts a route discovery, with a RREQ for D (RFC3561-ERR-7, ERR-20).
8. A sends no RERR, because no neighbor of A uses A to reach C or D (RFC3561-ERR-12).
