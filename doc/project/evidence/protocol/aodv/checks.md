# AODV — English check procedures

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [rfc3561/catalog.md](../../standard/rfc3561/catalog.md), [rfc5148/catalog.md](../../standard/rfc5148/catalog.md), [features.md](features.md)

Step 5 artifact of the standards test workflow. The procedures come from the specification only. They name no simulation model and no code. This file holds the common mockup, the rules every check obeys, the index, and the statements that no check of this pass reaches. The checks themselves live in one file per feature group under [`checks/`](checks); the section names are the anchors that the coverage ledger links to.

## Common mockup

**The nodes and the links.** Four AODV nodes, A to D, in a chain, 200 m apart, with a radio range of 250 m, so each node reaches only its neighbors in the chain: the links are A–B, B–C and C–D, and each link works in both directions. Each node has one interface into the ad hoc network. A fifth node E, 200 m from B and more than 250 m from every other node, is in the mockup only where a check names it.

| Node | Address | Neighbors |
| --- | --- | --- |
| A | 10.0.0.1 | B |
| B | 10.0.0.2 | A, C, and E where E is present |
| C | 10.0.0.3 | B, D |
| D | 10.0.0.4 | C |
| E | 10.0.0.5 | B |

**The configuration.** No node has a route at the start. The parameters of RFC 3561 §10 have their default values, with two exceptions: TTL_START is 2, and no node sends Hello messages. So ACTIVE_ROUTE_TIMEOUT is 3000 ms, MY_ROUTE_TIMEOUT is 6000 ms, NODE_TRAVERSAL_TIME is 40 ms, NET_DIAMETER is 35, TTL_INCREMENT is 2 and TTL_THRESHOLD is 7. The link layer acknowledges each unicast frame; a unicast frame that gets no acknowledgment tells the sender that the link to the next hop is broken. Without Hello messages, this is how a node detects a link break (RFC 3561 §6.10).

**The traffic.** A sends a UDP datagram of 100 octets to D every second from 1 second on, unless a check says otherwise, and D receives them. So A needs a route to D at 1 second. The destination D is three hops from A, so the first RREQ of A, with the IP TTL 2, does not reach it, and the second, with the IP TTL 4, does.

**The movement.** Where a check names it, C moves away from the chain at 25 m/s from the start, at a right angle to the chain. It leaves the range of B and of D at 6 seconds. In one check, C comes back on the same line after 8.8 seconds and is again in the range of B and of D at 11.6 seconds.

## Rules every check obeys

- **An observation names the sender of a message.** "From B" means the AODV messages that B sends. The messages are read from the octets of the UDP payload of each datagram to or from port 654, by the formats of RFC 3561 §5.
- **A data datagram is a UDP datagram of the traffic**, to a port other than 654. Its IP TTL and the node that sends it show the route that it follows.
- **A route shows in the messages and the datagrams that follow it.** A check does not read the route table of a node.
- **One observation confirms the stimulus.** Each procedure has an observation that shows the situation the rule needs before the observation that checks the rule.
- **A rule for "every message" holds for the whole observation**, until the end that the check gives.

## Index

| Check | File | Statements |
| --- | --- | --- |
| [The RREQ message](checks/messages.md#the-rreq-message) | `checks/messages.md` | RFC3561-RREQ-1, RREQ-2, RREQ-3, RREQ-7, RREQ-8, RREQ-9, RREQ-10, RREQ-12, RREQ-13, SEQ-2; covers RFC3561-RREQ-11 |
| [The RREP message](checks/messages.md#the-rrep-message) | `checks/messages.md` | RFC3561-RREP-1, RREP-2, RREP-4, RREP-6, RREP-7, RREP-9, RREP-10; covers RFC3561-RREP-5, RREP-8 |
| [The RERR message](checks/messages.md#the-rerr-message) | `checks/messages.md` | RFC3561-RERR-1, RERR-2, RERR-3, RERR-5, ERR-17, RERR-4; covers RFC3561-RERR-6 |
| [The RREP-ACK message](checks/messages.md#the-rrep-ack-message) | `checks/messages.md` | RFC3561-RREP-3, RACK-1; covers RFC3561-RACK-2, RACK-3, RREP-15 |
| [The origination of a RREQ](checks/discovery.md#the-origination-of-a-rreq) | `checks/discovery.md` | RFC3561-GEN-1, GEN-4, GEN-5, GEN-7, GEN-9, GEN-3, GEN-14, SEQ-7; covers RFC3561-GEN-6, SEQ-5 |
| [The expanding ring search](checks/discovery.md#the-expanding-ring-search) | `checks/discovery.md` | RFC3561-DISS-2, DISS-4, DISS-5, DISS-1; covers RFC3561-GEN-15, DISS-3 |
| [A new route after a route loss](checks/discovery.md#a-new-route-after-a-route-loss) | `checks/discovery.md` | RFC3561-GEN-2, DISS-9, DISS-10, SEQ-8, REPD-6; covers RFC3561-DISS-8, REPD-7, SEQ-6 |
| [The processing of a RREQ](checks/discovery.md#the-processing-of-a-rreq) | `checks/discovery.md` | RFC3561-FWD-2, FWD-3, FWD-4, FWD-13, FWD-14, FWD-15, FWD-16, RREQ-6; covers RFC3561-FWD-17 |
| [The buffer of data packets](checks/discovery.md#the-buffer-of-data-packets) | `checks/discovery.md` | RFC3561-RTE-8, GEN-16, GEN-17 |
| [The reply of the destination](checks/replies.md#the-reply-of-the-destination) | `checks/replies.md` | RFC3561-REPD-1, REPD-3, REPD-4, REPD-9, REPD-10, FWD-9, FWD-18; covers RFC3561-REPD-8, FWD-1, FWD-5, FWD-6, FWD-7, FWD-8, FWD-10, RTE-1, RTE-2, RTE-3, REPD-11 |
| [The processing of a RREP](checks/replies.md#the-processing-of-a-rrep) | `checks/replies.md` | RFC3561-REPD-5, RECV-12, RECV-16, RECV-17; covers RFC3561-RECV-1, RECV-2, RECV-3, RECV-4, RECV-10, RECV-11, RECV-13, RECV-15, FWD-12 |
| [The reply of an intermediate node](checks/replies.md#the-reply-of-an-intermediate-node) | `checks/replies.md` | RFC3561-REPD-2, REPI-1, REPI-4, REPI-5, GRAT-1; covers RFC3561-REPI-2, REPI-3, SEQ-3 |
| [The destination only flag](checks/replies.md#the-destination-only-flag) | `checks/replies.md` | RFC3561-RREQ-5 |
| [The gratuitous RREP](checks/replies.md#the-gratuitous-rrep) | `checks/replies.md` | RFC3561-RREQ-4, GEN-11, GRAT-3, GRAT-4, GRAT-5, GRAT-6, GRAT-7, GRAT-8, FWD-20, GRAT-2; covers RFC3561-GRAT-9, GEN-10, FWD-19 |
| [A route error after a link break](checks/errors.md#a-route-error-after-a-link-break) | `checks/errors.md` | RFC3561-RERR-7, RTE-13, SEQ-16, ERR-5, ERR-7, ERR-8, ERR-12, ERR-19, ERR-20, ERR-13, ERR-14, ERR-15; covers RFC3561-ERR-1, ERR-18, SEQ-14, SEQ-15, RTE-12, RTE-14, RECV-19, RECV-21, ERR-11, ERR-16 |

## Statements this pass wrote no check for

The statements below are in no check of this pass. Each group says what a check would need.

**A timer**, level 4: a value over time, with a tolerance — the waits for a RREP and their binary exponential backoff, the retries and the drop of the data packets after them, the lifetimes of the routes and of the RREQ IDs, the deletion of an invalid route, and the rate limits of the RREQ and RERR messages — RFC3561-RTE-7, RTE-9 to RTE-11, ERR-2 to ERR-4, ERR-21 to ERR-24, GEN-8, GEN-12, GEN-13, GEN-18 to GEN-24, DISS-6, DISS-11, DISS-12, DISS-14, FWD-11, RECV-14, RECV-20.

**Old, equal or wrapped sequence numbers**, level 3: a RREQ or a RREP that carries an older, an equal or a wrapped sequence number, or none where the node knows one, which only a crafted message gives — the comparison of sequence numbers, the discard of old information, and the rules by which a node updates a route — RFC3561-SEQ-4, SEQ-9 to SEQ-13, SEQ-17, SEQ-18, RTE-4, RTE-6, RECV-5 to RECV-8.

**Two paths of different lengths to one destination**, a mockup with two paths of different lengths from one node to one destination — the update of a route with an equal sequence number by a shorter path — RFC3561-RTE-5, RECV-9.

**A data packet without a route, and a link that is not reliable**, level 3: a node that gets a data packet for a destination without an active route, and a link that is likely to have errors or that works in one direction only — RFC3561-RREP-14, ERR-6, ERR-10, RECV-18.

**Subnets**, level 5 by the standards map: a subnet router that answers for the hosts of its subnet with a Prefix Size, and the RERR for an unreachable subnet — RFC3561-RREP-11 to RREP-13, ERR-9.

**Jitter**, level 4: the random delays of RFC 5148 for periodic, triggered and forwarded messages, and their bounds — RFC5148-JIT-1 to JIT-8, JPER-1 to JPER-6, JTRG-1 to JTRG-14, JFWD-1 to JFWD-10, JMAX-1 to JMAX-10.

**Rules for the implementer, and choices that no observation can fail**, no observation can fail: the state inside a node, and the values that the text leaves to the configuration — RFC3561-SEQ-1, DISS-7, DISS-13.
