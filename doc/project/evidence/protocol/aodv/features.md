# AODV — feature map

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `AODV-F-*` · **Stands on:** [standards.md](standards.md), [rfc3561/catalog.md](../../standard/rfc3561/catalog.md), [rfc5148/catalog.md](../../standard/rfc5148/catalog.md)

Step 4 artifact of the standards test workflow. The catalogs are flat, fine-grained, and per document. This document is the high-level view above them: the capabilities that the in-scope set of [`standards.md`](standards.md#in-scope-set) defines, the requirement level of each, and the cross reference into the catalogs.

The map reads in two directions:

- **Down** — which checks tell whether a feature works. A `core` check is one the feature cannot work without. A `supporting` check is a detail or an edge case.
- **Up** — which features the simulation model supports. Step 7 writes the answer into [`coverage.md`](../../model/aodv/coverage.md), and step 8 compares it with the claims of the model in [`conformance.md`](../../model/aodv/conformance.md).

The feature list comes from the standard texts only. The support of each feature — what the run actually showed — is **not** in this document. It lives in the coverage ledger, [`coverage.md`](../../model/aodv/coverage.md).

## How this map decides the level

The rule of the guide: `mandatory` when any core statement says `must` or `shall`, or when the mechanism is the only path the document gives to a state or an outcome; `optional` when every core statement says `may` or `should`; `unstated` otherwise.

RFC 3561 states most of its rules without a keyword of RFC 2119, so the "only path" reason decides the level of most features of RFC 3561: the message formats, the route table, the processing of a RREP and the route errors. The expanding ring search takes the level of the one sentence that governs it, a "should". RFC 5148 is advice to a protocol designer, so its features take the level of the keywords that it writes. A feature takes the IDs of the document that it comes from; an ID without a document prefix in a list continues the prefix of the ID before it. The core statements of a feature are the rules that the feature cannot work without; a rule that holds only in a fault or for a timer is core where the feature is about that fault or that timer.

## Index

| ID | Feature |
| --- | --- |
| [AODV-F-TRANSPORT](#aodv-f-transport) | A node sends every AODV message to UDP port 654. |
| [AODV-F-RREQ-MESSAGE](#aodv-f-rreq-message) | A RREQ message has the Type 1, the flags J, R, G, D and U, a Reserved field of 0, the Hop Count, the RREQ ID, the Destination IP Address and Destination Sequence Number, and the Originator IP Address and Originator Sequence Number. |
| [AODV-F-RREP-MESSAGE](#aodv-f-rrep-message) | A RREP message has the Type 2, the flags R and A, a Reserved field of 0, the Prefix Size, the Hop Count, the Destination IP Address and Destination Sequence Number, the Originator IP Address, and the Lifetime in milliseconds. |
| [AODV-F-RERR-MESSAGE](#aodv-f-rerr-message) | A RERR message has the Type 3, the N flag, a Reserved field of 0, a DestCount of at least 1, and for each unreachable destination its address and its sequence number. |
| [AODV-F-RREP-ACK](#aodv-f-rrep-ack) | A node that receives a RREP with the A flag set answers with a RREP-ACK message of the Type 4; a node sets the A flag when the link of the RREP can be unreliable or unidirectional. |
| [AODV-F-SUBNET-ROUTES](#aodv-f-subnet-routes) | A subnet router that answers for every host of its subnet sets a nonzero Prefix Size in the RREP, and keeps one route and one precursor list for the subnet. |
| [AODV-F-SEQUENCE-NUMBERS](#aodv-f-sequence-numbers) | Each node keeps its own sequence number, increments it before a route discovery and before a RREP of its own, compares sequence numbers with signed 32-bit arithmetic, and discards information with an older sequence number. |
| [AODV-F-ROUTE-TABLE](#aodv-f-route-table) | A node creates a route table entry for a destination that it learns of, updates it only with a higher sequence number, an equal sequence number and fewer hops, or an unknown sequence number, and keeps a precursor list for each valid route. |
| [AODV-F-ROUTE-LIFETIME](#aodv-f-route-lifetime) | Each route table entry has a Lifetime: a node extends it at each use of an active route, sets it from the RREQ or the RREP that created the route, keeps an invalid entry for DELETE_PERIOD, and expunges an entry only after that. |
| [AODV-F-ROUTE-REQUEST-GENERATION](#aodv-f-route-request-generation) | A node that needs a route and has none broadcasts a RREQ with its incremented sequence number, the next RREQ ID, the Hop Count 0, the last known destination sequence number or the U flag, and buffers the RREQ ID so that it does not process the RREQ again. |
| [AODV-F-ROUTE-DISCOVERY-RETRIES](#aodv-f-route-discovery-retries) | A node that gets no RREP repeats the RREQ with a new RREQ ID, up to RREQ_RETRIES times, with a binary exponential backoff of the wait, and then drops the buffered data packets and reports the destination as unreachable. |
| [AODV-F-DATA-BUFFERING](#aodv-f-data-buffering) | A node buffers the data packets that wait for a route, first in first out, and sends them when the route comes. |
| [AODV-F-EXPANDING-RING-SEARCH](#aodv-f-expanding-ring-search) | The originator sends its first RREQ with the IP TTL TTL_START, and each repeated RREQ with a TTL larger by TTL_INCREMENT, up to TTL_THRESHOLD, and then NET_DIAMETER; a new route to a destination with an invalid entry starts at its last hop count plus TTL_INCREMENT. |
| [AODV-F-RATE-LIMITS](#aodv-f-rate-limits) | A node originates no more than RREQ_RATELIMIT RREQ messages and RERR_RATELIMIT RERR messages per second. |
| [AODV-F-REQUEST-PROCESSING](#aodv-f-request-processing) | A node that receives a RREQ creates a route to the previous hop, discards a RREQ that it has received before, increments the Hop Count, creates or updates the reverse route to the originator, and, when it does not answer, broadcasts the RREQ with the IP TTL less by one. |
| [AODV-F-REPLY-BY-DESTINATION](#aodv-f-reply-by-destination) | The destination answers a RREQ with a RREP that it unicasts toward the originator, with its own sequence number, incremented when the RREQ asks for it, the Hop Count 0 and the Lifetime MY_ROUTE_TIMEOUT. |
| [AODV-F-REPLY-BY-INTERMEDIATE](#aodv-f-reply-by-intermediate) | An intermediate node with an active route and a fresh enough destination sequence number answers a RREQ without the D flag with a RREP of its known sequence number, its hop count to the destination and the remaining lifetime of its route. |
| [AODV-F-GRATUITOUS-RREP](#aodv-f-gratuitous-rrep) | An intermediate node that answers a RREQ with the G flag set also unicasts a gratuitous RREP to the destination, which gives the destination a route to the originator. |
| [AODV-F-REPLY-PROCESSING](#aodv-f-reply-processing) | A node that receives a RREP creates or updates the forward route to the destination by the rules of §6.7, with the sender of the RREP as next hop, the Hop Count plus one, the sequence number and the Lifetime of the RREP, and forwards the RREP toward the originator. |
| [AODV-F-ROUTE-ERROR](#aodv-f-route-error) | A node that detects a link break, gets a data packet for a destination without an active route, or receives a RERR, invalidates the routes, increments their sequence numbers, and sends a RERR with the unreachable destinations to their precursors. |
| [AODV-F-JITTER-PERIODIC](#aodv-f-jitter-periodic) | A node shortens the interval to its next periodic message by a jitter, uniform between zero and MAXJITTER. |
| [AODV-F-JITTER-TRIGGERED](#aodv-f-jitter-triggered) | A node delays an externally triggered message by a jitter, uniform between zero and MAXJITTER, and keeps a minimum interval between triggered messages less a jitter. |
| [AODV-F-JITTER-FORWARDING](#aodv-f-jitter-forwarding) | A node delays a forwarded message by a jitter, uniform between zero and MAXJITTER, and gives the messages of one received packet one jitter. |
| [AODV-F-MAXJITTER](#aodv-f-maxjitter) | A protocol uses jitter with a MAXJITTER for each case that is not negative, at most MESSAGE_INTERVAL/2, at most MESSAGE_MIN_INTERVAL, and as small as the aim of the jitter permits. |

## Summary table

| Feature | Level | Sources | Core checks |
| --- | --- | --- | --- |
| [AODV-F-TRANSPORT](#aodv-f-transport) | mandatory | RFC 3561 §6 | RFC3561-SEQ-2 |
| [AODV-F-RREQ-MESSAGE](#aodv-f-rreq-message) | mandatory | RFC 3561 §5.1 | RFC3561-RREQ-1, RREQ-7, RREQ-8, RREQ-9, RREQ-10, RREQ-11, RREQ-12, RREQ-13 |
| [AODV-F-RREP-MESSAGE](#aodv-f-rrep-message) | mandatory | RFC 3561 §5.2 | RFC3561-RREP-1, RREP-4, RREP-6, RREP-7, RREP-8, RREP-9, RREP-10 |
| [AODV-F-RERR-MESSAGE](#aodv-f-rerr-message) | mandatory | RFC 3561 §5.3, §6.11 | RFC3561-RERR-1, RERR-4, RERR-5, RERR-6 |
| [AODV-F-RREP-ACK](#aodv-f-rrep-ack) | mandatory | RFC 3561 §5.2, §5.4, §6.7 | RFC3561-RACK-1, RACK-2 |
| [AODV-F-SUBNET-ROUTES](#aodv-f-subnet-routes) | mandatory | RFC 3561 §5.2, §6.11 | RFC3561-RREP-13 |
| [AODV-F-SEQUENCE-NUMBERS](#aodv-f-sequence-numbers) | mandatory | RFC 3561 §6.1 | RFC3561-SEQ-7, SEQ-8, SEQ-9, SEQ-12, SEQ-13 |
| [AODV-F-ROUTE-TABLE](#aodv-f-route-table) | mandatory | RFC 3561 §6, §6.2, §6.6.2, §6.7 | RFC3561-RTE-2, RTE-3, RTE-4, RTE-5, RTE-6, RTE-12 |
| [AODV-F-ROUTE-LIFETIME](#aodv-f-route-lifetime) | mandatory | RFC 3561 §6.2, §6.4, §6.5, §6.7, §6.11 | RFC3561-RTE-7, RTE-9, ERR-21, ERR-22 |
| [AODV-F-ROUTE-REQUEST-GENERATION](#aodv-f-route-request-generation) | mandatory | RFC 3561 §6.3 | RFC3561-GEN-1, GEN-3, GEN-4, GEN-5, GEN-7, GEN-8, GEN-9 |
| [AODV-F-ROUTE-DISCOVERY-RETRIES](#aodv-f-route-discovery-retries) | mandatory | RFC 3561 §6.3 | RFC3561-GEN-14, GEN-20, GEN-22 |
| [AODV-F-DATA-BUFFERING](#aodv-f-data-buffering) | optional | RFC 3561 §6.2, §6.3 | RFC3561-GEN-16, GEN-17 |
| [AODV-F-EXPANDING-RING-SEARCH](#aodv-f-expanding-ring-search) | optional | RFC 3561 §6.4 | RFC3561-DISS-1, DISS-2, DISS-4, DISS-5 |
| [AODV-F-RATE-LIMITS](#aodv-f-rate-limits) | optional | RFC 3561 §6.3, §6.11 | RFC3561-GEN-12, ERR-4 |
| [AODV-F-REQUEST-PROCESSING](#aodv-f-request-processing) | mandatory | RFC 3561 §6.5 | RFC3561-FWD-1, FWD-3, FWD-4, FWD-6, FWD-9, FWD-10, FWD-13, FWD-14, FWD-16, FWD-17 |
| [AODV-F-REPLY-BY-DESTINATION](#aodv-f-reply-by-destination) | mandatory | RFC 3561 §6.5, §6.6, §6.6.1, §6.6.3 | RFC3561-REPD-1, REPD-3, REPD-4, REPD-6, REPD-8, REPD-9, REPD-10 |
| [AODV-F-REPLY-BY-INTERMEDIATE](#aodv-f-reply-by-intermediate) | unstated | RFC 3561 §5.1, §6.6, §6.6.2 | RFC3561-REPD-2, REPI-1, REPI-4, REPI-5 |
| [AODV-F-GRATUITOUS-RREP](#aodv-f-gratuitous-rrep) | mandatory | RFC 3561 §5.1, §6.3, §6.5, §6.6.3 | RFC3561-FWD-20, GRAT-2, GRAT-3, GRAT-4, GRAT-5, GRAT-6, GRAT-8 |
| [AODV-F-REPLY-PROCESSING](#aodv-f-reply-processing) | mandatory | RFC 3561 §6.6, §6.7 | RFC3561-REPD-5, RECV-3, RECV-4, RECV-7, RECV-9, RECV-10, RECV-12, RECV-13, RECV-14, RECV-15, RECV-17 |
| [AODV-F-ROUTE-ERROR](#aodv-f-route-error) | mandatory | RFC 3561 §5.3, §6.1, §6.2, §6.11 | RFC3561-SEQ-16, ERR-5, ERR-7, ERR-8, ERR-11, ERR-13, ERR-14, ERR-19, ERR-20 |
| [AODV-F-JITTER-PERIODIC](#aodv-f-jitter-periodic) | optional | RFC 5148 §5, §5.1 | RFC5148-JPER-3, JPER-6 |
| [AODV-F-JITTER-TRIGGERED](#aodv-f-jitter-triggered) | optional | RFC 5148 §5, §5.2 | RFC5148-JTRG-1, JTRG-3 |
| [AODV-F-JITTER-FORWARDING](#aodv-f-jitter-forwarding) | optional | RFC 5148 §5.3 | RFC5148-JFWD-1, JFWD-2 |
| [AODV-F-MAXJITTER](#aodv-f-maxjitter) | mandatory | RFC 5148 §5, §5.4 | RFC5148-JMAX-2, JMAX-3, JMAX-5 |

## AODV-F-TRANSPORT

**A node sends every AODV message to UDP port 654.**

- **Sources** — RFC 3561 §6.
- **Level** — mandatory (reason: only path). the document gives no other port for the AODV messages.
- **Description** — The messages of every type use the same port.
- **Checks** — core: RFC3561-SEQ-2.

## AODV-F-RREQ-MESSAGE

**A RREQ message has the Type 1, the flags J, R, G, D and U, a Reserved field of 0, the Hop Count, the RREQ ID, the Destination IP Address and Destination Sequence Number, and the Originator IP Address and Originator Sequence Number.**

- **Sources** — RFC 3561 §5.1.
- **Level** — mandatory (reason: only path). §5.1 gives the one format of a route request.
- **Description** — The message has 24 octets; the J and R flags are for multicast.
- **Checks** — core: RFC3561-RREQ-1, RREQ-7, RREQ-8, RREQ-9, RREQ-10, RREQ-11, RREQ-12, RREQ-13. Supporting: RFC3561-RREQ-2, RREQ-3, RREQ-6.

## AODV-F-RREP-MESSAGE

**A RREP message has the Type 2, the flags R and A, a Reserved field of 0, the Prefix Size, the Hop Count, the Destination IP Address and Destination Sequence Number, the Originator IP Address, and the Lifetime in milliseconds.**

- **Sources** — RFC 3561 §5.2.
- **Level** — mandatory (reason: only path). §5.2 gives the one format of a route reply.
- **Description** — The message has 20 octets.
- **Checks** — core: RFC3561-RREP-1, RREP-4, RREP-6, RREP-7, RREP-8, RREP-9, RREP-10. Supporting: RFC3561-RREP-2.

## AODV-F-RERR-MESSAGE

**A RERR message has the Type 3, the N flag, a Reserved field of 0, a DestCount of at least 1, and for each unreachable destination its address and its sequence number.**

- **Sources** — RFC 3561 §5.3, §6.11.
- **Level** — mandatory (reason: keyword). RFC3561-RERR-4 has the strength "must": "DestCount The number of unreachable destinations included in the message; MUST be at least 1." (`rfc3561.txt:538-539`).
- **Description** — The length of the message follows from the DestCount.
- **Checks** — core: RFC3561-RERR-1, RERR-4, RERR-5, RERR-6. Supporting: RFC3561-RERR-2, RERR-3, ERR-17.

## AODV-F-RREP-ACK

**A node that receives a RREP with the A flag set answers with a RREP-ACK message of the Type 4; a node sets the A flag when the link of the RREP can be unreliable or unidirectional.**

- **Sources** — RFC 3561 §5.2, §5.4, §6.7.
- **Level** — mandatory (reason: keyword). RFC3561-RACK-1 has the strength "must": "The Route Reply Acknowledgment (RREP-ACK) message MUST be sent in response to a RREP message with the 'A' bit set (see section 5.2)." (`rfc3561.txt:569-570`).
- **Description** — The acknowledgment confirms the link in the direction of the RREP.
- **Checks** — core: RFC3561-RACK-1, RACK-2. Supporting: RFC3561-RACK-3, RREP-3, RREP-14, RREP-15, RECV-18.

## AODV-F-SUBNET-ROUTES

**A subnet router that answers for every host of its subnet sets a nonzero Prefix Size in the RREP, and keeps one route and one precursor list for the subnet.**

- **Sources** — RFC 3561 §5.2, §6.11.
- **Level** — mandatory (reason: keyword). RFC3561-RREP-13 has the strength "must": "When the prefix size is nonzero, any routing information (and precursor data) MUST be kept with respect to the subnet route, not the individual destination IP a…" (`rfc3561.txt:485-488`).
- **Description** — A RERR names an unreachable subnet by its prefix with zeroes appended.
- **Checks** — core: RFC3561-RREP-13. Supporting: RFC3561-RREP-5, RREP-11, RREP-12, ERR-9.

## AODV-F-SEQUENCE-NUMBERS

**Each node keeps its own sequence number, increments it before a route discovery and before a RREP of its own, compares sequence numbers with signed 32-bit arithmetic, and discards information with an older sequence number.**

- **Sources** — RFC 3561 §6.1.
- **Level** — mandatory (reason: keyword). RFC3561-SEQ-7 has the strength "must": "Immediately before a node originates a route discovery, it MUST increment its own sequence number. This prevents conflicts with previously established reverse r…" (`rfc3561.txt:610-613`).
- **Description** — An increment of 4294967295 gives 0.
- **Checks** — core: RFC3561-SEQ-7, SEQ-8, SEQ-9, SEQ-12, SEQ-13. Supporting: RFC3561-SEQ-3, SEQ-4, SEQ-5, SEQ-6, SEQ-10, SEQ-11, SEQ-17, SEQ-18.

## AODV-F-ROUTE-TABLE

**A node creates a route table entry for a destination that it learns of, updates it only with a higher sequence number, an equal sequence number and fewer hops, or an unknown sequence number, and keeps a precursor list for each valid route.**

- **Sources** — RFC 3561 §6, §6.2, §6.6.2, §6.7.
- **Level** — mandatory (reason: only path). §6.2 gives the only conditions under which a node creates or updates a route table entry.
- **Description** — The precursors are the neighbors to which the node sent or forwarded a RREP for the destination.
- **Checks** — core: RFC3561-RTE-2, RTE-3, RTE-4, RTE-5, RTE-6, RTE-12. Supporting: RFC3561-SEQ-1, RTE-1, RTE-14, REPI-2, REPI-3, RECV-19, RECV-21.

## AODV-F-ROUTE-LIFETIME

**Each route table entry has a Lifetime: a node extends it at each use of an active route, sets it from the RREQ or the RREP that created the route, keeps an invalid entry for DELETE_PERIOD, and expunges an entry only after that.**

- **Sources** — RFC 3561 §6.2, §6.4, §6.5, §6.7, §6.11.
- **Level** — mandatory (reason: only path). the Lifetime is the only rule of the document that ends a route.
- **Description** — The Lifetime is the expiry time of an active route and the deletion time of an invalid one.
- **Checks** — core: RFC3561-RTE-7, RTE-9, ERR-21, ERR-22. Supporting: RFC3561-RTE-10, RTE-11, FWD-11, RECV-20, ERR-23, ERR-24, DISS-12, DISS-13, DISS-14.

## AODV-F-ROUTE-REQUEST-GENERATION

**A node that needs a route and has none broadcasts a RREQ with its incremented sequence number, the next RREQ ID, the Hop Count 0, the last known destination sequence number or the U flag, and buffers the RREQ ID so that it does not process the RREQ again.**

- **Sources** — RFC 3561 §6.3.
- **Level** — mandatory (reason: keyword). RFC3561-GEN-3 has the strength "must": "If no sequence number is known, the unknown sequence number flag MUST be set." (`rfc3561.txt:750-752`).
- **Description** — The node keeps one RREQ ID for all destinations.
- **Checks** — core: RFC3561-GEN-1, GEN-3, GEN-4, GEN-5, GEN-7, GEN-8, GEN-9. Supporting: RFC3561-GEN-2, GEN-6, GEN-15.

## AODV-F-ROUTE-DISCOVERY-RETRIES

**A node that gets no RREP repeats the RREQ with a new RREQ ID, up to RREQ_RETRIES times, with a binary exponential backoff of the wait, and then drops the buffered data packets and reports the destination as unreachable.**

- **Sources** — RFC 3561 §6.3.
- **Level** — mandatory (reason: keyword). RFC3561-GEN-14 has the strength "must": "Each new attempt MUST increment and update the RREQ ID." (`rfc3561.txt:791-792`).
- **Description** — The wait after the first RREQ is NET_TRAVERSAL_TIME.
- **Checks** — core: RFC3561-GEN-14, GEN-20, GEN-22. Supporting: RFC3561-GEN-13, GEN-18, GEN-19, GEN-21, GEN-23, GEN-24.

## AODV-F-DATA-BUFFERING

**A node buffers the data packets that wait for a route, first in first out, and sends them when the route comes.**

- **Sources** — RFC 3561 §6.2, §6.3.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC3561-GEN-16 has "should".
- **Description** — The packets leave the buffer in the order in which they came.
- **Checks** — core: RFC3561-GEN-16, GEN-17. Supporting: RFC3561-RTE-8.

## AODV-F-EXPANDING-RING-SEARCH

**The originator sends its first RREQ with the IP TTL TTL_START, and each repeated RREQ with a TTL larger by TTL_INCREMENT, up to TTL_THRESHOLD, and then NET_DIAMETER; a new route to a destination with an invalid entry starts at its last hop count plus TTL_INCREMENT.**

- **Sources** — RFC 3561 §6.4.
- **Level** — optional (reason: keyword of the mechanism). RFC3561-DISS-1 makes the whole search a "should": the originating node "SHOULD use an expanding ring search technique".
- **Description** — The wait for each RREP is RING_TRAVERSAL_TIME, which grows with the TTL.
- **Checks** — core: RFC3561-DISS-1, DISS-2, DISS-4, DISS-5. Supporting: RFC3561-DISS-3, DISS-6, DISS-7, DISS-8, DISS-9, DISS-10, DISS-11.

## AODV-F-RATE-LIMITS

**A node originates no more than RREQ_RATELIMIT RREQ messages and RERR_RATELIMIT RERR messages per second.**

- **Sources** — RFC 3561 §6.3, §6.11.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC3561-GEN-12 has "should not".
- **Description** — A RERR that a node unicasts to several precursors counts as one message.
- **Checks** — core: RFC3561-GEN-12, ERR-4.

## AODV-F-REQUEST-PROCESSING

**A node that receives a RREQ creates a route to the previous hop, discards a RREQ that it has received before, increments the Hop Count, creates or updates the reverse route to the originator, and, when it does not answer, broadcasts the RREQ with the IP TTL less by one.**

- **Sources** — RFC 3561 §6.5.
- **Level** — mandatory (reason: keyword). RFC3561-FWD-17 has the strength "must not": "However, the forwarding node MUST NOT modify its maintained value for the destination sequence number, even if the value received in the incoming RREQ is larger…" (`rfc3561.txt:926-929`).
- **Description** — The forwarded RREQ carries the larger of the received and the known destination sequence number, and the node does not change its own destination sequence number.
- **Checks** — core: RFC3561-FWD-1, FWD-3, FWD-4, FWD-6, FWD-9, FWD-10, FWD-13, FWD-14, FWD-16, FWD-17. Supporting: RFC3561-FWD-2, FWD-5, FWD-7, FWD-8, FWD-12, FWD-15.

## AODV-F-REPLY-BY-DESTINATION

**The destination answers a RREQ with a RREP that it unicasts toward the originator, with its own sequence number, incremented when the RREQ asks for it, the Hop Count 0 and the Lifetime MY_ROUTE_TIMEOUT.**

- **Sources** — RFC 3561 §6.5, §6.6, §6.6.1, §6.6.3.
- **Level** — mandatory (reason: keyword). RFC3561-REPD-6 has the strength "must": "If the generating node is the destination itself, it MUST increment its own sequence number by one if the sequence number in the RREQ packet is equal to that in…" (`rfc3561.txt:990-992`).
- **Description** — A node that answers a RREQ discards it.
- **Checks** — core: RFC3561-REPD-1, REPD-3, REPD-4, REPD-6, REPD-8, REPD-9, REPD-10. Supporting: RFC3561-REPD-7, REPD-11, FWD-18, GRAT-1.

## AODV-F-REPLY-BY-INTERMEDIATE

**An intermediate node with an active route and a fresh enough destination sequence number answers a RREQ without the D flag with a RREP of its known sequence number, its hop count to the destination and the remaining lifetime of its route.**

- **Sources** — RFC 3561 §5.1, §6.6, §6.6.2.
- **Level** — unstated (reason: no keyword in the core statements).
- **Description** — With the D flag set, only the destination answers.
- **Checks** — core: RFC3561-REPD-2, REPI-1, REPI-4, REPI-5. Supporting: RFC3561-RREQ-5.

## AODV-F-GRATUITOUS-RREP

**An intermediate node that answers a RREQ with the G flag set also unicasts a gratuitous RREP to the destination, which gives the destination a route to the originator.**

- **Sources** — RFC 3561 §5.1, §6.3, §6.5, §6.6.3.
- **Level** — mandatory (reason: keyword). RFC3561-FWD-20 has the strength "must": "If, in response to a RREQ with the 'G' flag set, an intermediate node returns a RREP, it MUST also unicast a gratuitous RREP to the destination node (see sectio…" (`rfc3561.txt:942-944`).
- **Description** — The RREP to the originator is the same with and without the G flag.
- **Checks** — core: RFC3561-FWD-20, GRAT-2, GRAT-3, GRAT-4, GRAT-5, GRAT-6, GRAT-8. Supporting: RFC3561-RREQ-4, GEN-10, GEN-11, FWD-19, GRAT-7, GRAT-9.

## AODV-F-REPLY-PROCESSING

**A node that receives a RREP creates or updates the forward route to the destination by the rules of §6.7, with the sender of the RREP as next hop, the Hop Count plus one, the sequence number and the Lifetime of the RREP, and forwards the RREP toward the originator.**

- **Sources** — RFC 3561 §6.6, §6.7.
- **Level** — mandatory (reason: only path). §6.7 gives the only way in which the originator and the nodes between get the forward route.
- **Description** — Each node that forwards the RREP increments its Hop Count.
- **Checks** — core: RFC3561-REPD-5, RECV-3, RECV-4, RECV-7, RECV-9, RECV-10, RECV-12, RECV-13, RECV-14, RECV-15, RECV-17. Supporting: RFC3561-RECV-1, RECV-2, RECV-5, RECV-6, RECV-8, RECV-11, RECV-16.

## AODV-F-ROUTE-ERROR

**A node that detects a link break, gets a data packet for a destination without an active route, or receives a RERR, invalidates the routes, increments their sequence numbers, and sends a RERR with the unreachable destinations to their precursors.**

- **Sources** — RFC 3561 §5.3, §6.1, §6.2, §6.11.
- **Level** — mandatory (reason: only path). §6.11 gives the only way in which the precursors learn of a link break.
- **Description** — A node unicasts the RERR when only one neighbor needs it, and broadcasts it with the IP TTL 1 otherwise.
- **Checks** — core: RFC3561-SEQ-16, ERR-5, ERR-7, ERR-8, ERR-11, ERR-13, ERR-14, ERR-19, ERR-20. Supporting: RFC3561-RERR-7, RTE-13, SEQ-14, SEQ-15, ERR-1, ERR-2, ERR-3, ERR-6, ERR-10, ERR-12, ERR-15, ERR-16, ERR-18.

## AODV-F-JITTER-PERIODIC

**A node shortens the interval to its next periodic message by a jitter, uniform between zero and MAXJITTER.**

- **Sources** — RFC 5148 §5, §5.1.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC5148-JPER-3 has "should".
- **Description** — The node bases the next transmission time on the previous transmission time.
- **Checks** — core: RFC5148-JPER-3, JPER-6. Supporting: RFC5148-JIT-4, JPER-1, JPER-2, JPER-4, JPER-5.

## AODV-F-JITTER-TRIGGERED

**A node delays an externally triggered message by a jitter, uniform between zero and MAXJITTER, and keeps a minimum interval between triggered messages less a jitter.**

- **Sources** — RFC 5148 §5, §5.2.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC5148-JTRG-1 has "should".
- **Description** — A second trigger during the wait gives one message.
- **Checks** — core: RFC5148-JTRG-1, JTRG-3. Supporting: RFC5148-JIT-5, JTRG-2, JTRG-4, JTRG-5, JTRG-6, JTRG-7, JTRG-8, JTRG-9, JTRG-10, JTRG-11, JTRG-12, JTRG-13, JTRG-14.

## AODV-F-JITTER-FORWARDING

**A node delays a forwarded message by a jitter, uniform between zero and MAXJITTER, and gives the messages of one received packet one jitter.**

- **Sources** — RFC 5148 §5.3.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC5148-JFWD-1 has "should".
- **Description** — A node may combine the messages of several packets.
- **Checks** — core: RFC5148-JFWD-1, JFWD-2. Supporting: RFC5148-JFWD-3, JFWD-4, JFWD-5, JFWD-6, JFWD-7, JFWD-8, JFWD-9, JFWD-10.

## AODV-F-MAXJITTER

**A protocol uses jitter with a MAXJITTER for each case that is not negative, at most MESSAGE_INTERVAL/2, at most MESSAGE_MIN_INTERVAL, and as small as the aim of the jitter permits.**

- **Sources** — RFC 5148 §5, §5.4.
- **Level** — mandatory (reason: keyword). RFC5148-JMAX-2 has the strength "must not": "When messages are periodically generated, all of the following that are relevant apply to each instance of MAXJITTER:" (`rfc5148.txt:432-433`).
- **Description** — MAXJITTER should be at most MESSAGE_INTERVAL/4.
- **Checks** — core: RFC5148-JMAX-2, JMAX-3, JMAX-5. Supporting: RFC5148-JIT-1, JIT-2, JIT-3, JIT-6, JIT-7, JIT-8, JMAX-1, JMAX-4, JMAX-6, JMAX-7, JMAX-8, JMAX-9, JMAX-10.

## Coverage of the catalog entries

Every one of the 246 entries of the two catalogs is in exactly one feature above, as core or as supporting: 198 of RFC 3561, 48 of RFC 5148.
