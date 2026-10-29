# RFC 3561 (Ad hoc On-Demand Distance Vector Routing, AODV) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC3561-*` · **Stands on:** [aodv/standards.md](../../protocol/aodv/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 3561, of July 2003, Experimental: the base document of AODV. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc3561.txt`](../../../../../../standards/RFC/rfc3561.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc3561.txt>.

The family of documents and the in-scope set are in [`aodv/standards.md`](../../protocol/aodv/standards.md). The features these statements build are in [`aodv/features.md`](../../protocol/aodv/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`aodv/coverage.md`](../../model/aodv/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc3561.txt:610-613` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §5 (the RREQ, RREP, RERR and RREP-ACK messages), §6 with §6.1 to §6.7 (the sequence numbers, the route table entries and the precursor lists, and the generation, the processing and the forwarding of route requests and route replies), and §6.11 (route errors, route expiry and route deletion). Four agents drafted the entries in four line ranges, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC3561-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of an AODV message, its IP destination address or IP TTL, or the presence, absence or order of a message on the air), `end-to-end` (what a node does with data packets: the next hop of a packet, its arrival, its buffer or its drop), `error-signal` (a RERR message, or the content of a RERR that a failure causes), `internal` (state inside a node: a route table entry and its fields, a sequence number, a precursor list, a timer, a buffer, a list of RREQ IDs), `encoding` (the exact bit layout, sizes, reserved bits).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC3561-RREQ-1](#rfc3561-rreq-1) | The Type field of a RREQ message is 8 bits wide and has the value 1. |
| [RFC3561-RREQ-2](#rfc3561-rreq-2) | The J flag of a RREQ message is the Join flag, one bit wide, and it is reserved for multicast. |
| [RFC3561-RREQ-3](#rfc3561-rreq-3) | The R flag of a RREQ message is the Repair flag, one bit wide, and it is reserved for multicast. |
| [RFC3561-RREQ-4](#rfc3561-rreq-4) | The G flag of a RREQ message is one bit wide and tells whether a gratuitous RREP must go to the destination. |
| [RFC3561-RREQ-5](#rfc3561-rreq-5) | The D flag of a RREQ message is one bit wide and tells that only the destination may answer the RREQ. |
| [RFC3561-RREQ-6](#rfc3561-rreq-6) | The U flag of a RREQ message is one bit wide and tells that the destination sequence number is unknown. |
| [RFC3561-RREQ-7](#rfc3561-rreq-7) | The Reserved field of a RREQ message is 0 on transmission and is ignored on reception. |
| [RFC3561-RREQ-8](#rfc3561-rreq-8) | The Hop Count field of a RREQ message is 8 bits wide and holds the hops from the originator to the node that handles the request. |
| [RFC3561-RREQ-9](#rfc3561-rreq-9) | The RREQ ID field of a RREQ message is 32 bits wide and identifies the RREQ together with the originator address. |
| [RFC3561-RREQ-10](#rfc3561-rreq-10) | The Destination IP Address field of a RREQ message is 32 bits wide and holds the address of the destination for which a route is desired. |
| [RFC3561-RREQ-11](#rfc3561-rreq-11) | The Destination Sequence Number field of a RREQ message is 32 bits wide and holds the latest sequence number that the originator received for any route to the destination. |
| [RFC3561-RREQ-12](#rfc3561-rreq-12) | The Originator IP Address field of a RREQ message is 32 bits wide and holds the address of the node that originated the RREQ. |
| [RFC3561-RREQ-13](#rfc3561-rreq-13) | The Originator Sequence Number field of a RREQ message is 32 bits wide and holds the current sequence number for the route entry that points to the originator. |
| [RFC3561-RREP-1](#rfc3561-rrep-1) | The Type field of a RREP message is 8 bits wide and has the value 2. |
| [RFC3561-RREP-2](#rfc3561-rrep-2) | The R flag of a RREP message is the Repair flag, one bit wide, and it is used for multicast. |
| [RFC3561-RREP-3](#rfc3561-rrep-3) | The A flag of a RREP message is one bit wide and tells that the receiver must acknowledge the RREP. |
| [RFC3561-RREP-4](#rfc3561-rrep-4) | The Reserved field of a RREP message is 0 on transmission and is ignored on reception. |
| [RFC3561-RREP-5](#rfc3561-rrep-5) | The Prefix Size field of a RREP message is 5 bits wide; a nonzero value lets the next hop serve all nodes with the same routing prefix. |
| [RFC3561-RREP-6](#rfc3561-rrep-6) | The Hop Count field of a RREP message is 8 bits wide and holds the hops from the originator to the destination. |
| [RFC3561-RREP-7](#rfc3561-rrep-7) | The Destination IP Address field of a RREP message is 32 bits wide and holds the address of the destination for which a route is supplied. |
| [RFC3561-RREP-8](#rfc3561-rrep-8) | The Destination Sequence Number field of a RREP message is 32 bits wide and holds the destination sequence number of the route. |
| [RFC3561-RREP-9](#rfc3561-rrep-9) | The Originator IP Address field of a RREP message is 32 bits wide and holds the address of the node that originated the RREQ. |
| [RFC3561-RREP-10](#rfc3561-rrep-10) | The Lifetime field of a RREP message is 32 bits wide and holds the time in milliseconds for which the receivers consider the route valid. |
| [RFC3561-RREP-11](#rfc3561-rrep-11) | A subnet router uses the Prefix Size to supply a route for every host of its subnet. |
| [RFC3561-RREP-12](#rfc3561-rrep-12) | A subnet router has to guarantee reachability to all hosts of the subnet before it uses the Prefix Size. |
| [RFC3561-RREP-13](#rfc3561-rrep-13) | When the Prefix Size is nonzero, a node keeps routing information and precursor data for the subnet route and not for the single destination address. |
| [RFC3561-RREP-14](#rfc3561-rrep-14) | A node uses the A flag when the link of the RREP may be unreliable or unidirectional. |
| [RFC3561-RREP-15](#rfc3561-rrep-15) | The receiver of a RREP with the A flag set is expected to return a RREP-ACK message. |
| [RFC3561-RERR-1](#rfc3561-rerr-1) | The Type field of a RERR message is 8 bits wide and has the value 3. |
| [RFC3561-RERR-2](#rfc3561-rerr-2) | The N flag of a RERR message is the No delete flag, one bit wide; a node sets it after a local repair so that upstream nodes keep the route. |
| [RFC3561-RERR-3](#rfc3561-rerr-3) | The Reserved field of a RERR message is 0 on transmission and is ignored on reception. |
| [RFC3561-RERR-4](#rfc3561-rerr-4) | The DestCount field of a RERR message is 8 bits wide, counts the unreachable destinations in the message, and is at least 1. |
| [RFC3561-RERR-5](#rfc3561-rerr-5) | The Unreachable Destination IP Address field of a RERR message is 32 bits wide and holds the address of a destination that became unreachable due to a link break. |
| [RFC3561-RERR-6](#rfc3561-rerr-6) | The Unreachable Destination Sequence Number field of a RERR message is 32 bits wide and holds the sequence number of the route table entry for the destination in the previous address field. |
| [RFC3561-RERR-7](#rfc3561-rerr-7) | A node sends a RERR message whenever a link break makes destinations unreachable from some of its neighbors. |
| [RFC3561-RACK-1](#rfc3561-rack-1) | A node sends a RREP-ACK message in response to a RREP message with the A flag set. |
| [RFC3561-RACK-2](#rfc3561-rack-2) | The Type field of a RREP-ACK message is 8 bits wide and has the value 4. |
| [RFC3561-RACK-3](#rfc3561-rack-3) | The Reserved field of a RREP-ACK message is 8 bits wide, is 0 on transmission and is ignored on reception. |
| [RFC3561-SEQ-1](#rfc3561-seq-1) | A node keeps in its route table entries the state that it needs to process AODV messages. |
| [RFC3561-SEQ-2](#rfc3561-seq-2) | A node sends all AODV messages to UDP port 654. |
| [RFC3561-SEQ-3](#rfc3561-seq-3) | Every route table entry holds the latest known sequence number of its destination. |
| [RFC3561-SEQ-4](#rfc3561-seq-4) | A node updates the destination sequence number of an entry when it receives new, not stale, sequence number information. |
| [RFC3561-SEQ-5](#rfc3561-seq-5) | Each node owns and maintains its own sequence number to keep the routes towards it free of loops. |
| [RFC3561-SEQ-6](#rfc3561-seq-6) | A destination node increments its own sequence number only in two circumstances. |
| [RFC3561-SEQ-7](#rfc3561-seq-7) | A node increments its own sequence number immediately before it originates a route discovery. |
| [RFC3561-SEQ-8](#rfc3561-seq-8) | A destination node sets its own sequence number to the maximum of the current value and the RREQ value before it sends a RREP. |
| [RFC3561-SEQ-9](#rfc3561-seq-9) | A node increments its sequence number as an unsigned number. |
| [RFC3561-SEQ-10](#rfc3561-seq-10) | A sequence number of 4294967295 becomes zero when the node increments it. |
| [RFC3561-SEQ-11](#rfc3561-seq-11) | A sequence number of 2147483647 becomes 2147483648 when the node increments it. |
| [RFC3561-SEQ-12](#rfc3561-seq-12) | A node compares sequence numbers with signed 32-bit arithmetic. |
| [RFC3561-SEQ-13](#rfc3561-seq-13) | A node discards AODV information with a sequence number that is older than the stored one. |
| [RFC3561-SEQ-14](#rfc3561-seq-14) | A node changes the sequence number of an entry otherwise only when the link to the next hop is lost or expired. |
| [RFC3561-SEQ-15](#rfc3561-seq-15) | A node finds the destinations that use a next hop from its route table. |
| [RFC3561-SEQ-16](#rfc3561-seq-16) | For each destination that uses a lost next hop, the node increments the sequence number and marks the route invalid. |
| [RFC3561-SEQ-17](#rfc3561-seq-17) | A node that holds an invalid entry updates it from fresh enough routing information. |
| [RFC3561-SEQ-18](#rfc3561-seq-18) | A node changes the sequence number of an entry only in three cases. |
| [RFC3561-RTE-1](#rfc3561-rte-1) | A node checks its route table for the destination when it receives a control packet from a neighbor or creates or updates a route. |
| [RFC3561-RTE-2](#rfc3561-rte-2) | A node creates a route table entry when none exists for the destination. |
| [RFC3561-RTE-3](#rfc3561-rte-3) | A node takes the sequence number of a new entry from the control packet, or sets the valid sequence number flag to false. |
| [RFC3561-RTE-4](#rfc3561-rte-4) | A node updates a route when the new sequence number is higher than the stored one. |
| [RFC3561-RTE-5](#rfc3561-rte-5) | A node updates a route when the sequence numbers are equal and the new hop count plus one is smaller. |
| [RFC3561-RTE-6](#rfc3561-rte-6) | A node updates a route when the sequence number of the new information is unknown. |
| [RFC3561-RTE-7](#rfc3561-rte-7) | The Lifetime of an entry comes from the control packet, or starts at ACTIVE_ROUTE_TIMEOUT. |
| [RFC3561-RTE-8](#rfc3561-rte-8) | A new or updated route sends the queued data packets and satisfies outstanding route requests. |
| [RFC3561-RTE-9](#rfc3561-rte-9) | When a node uses a route to forward a data packet, it extends the Active Route Lifetime of the source, destination and next hop entries. |
| [RFC3561-RTE-10](#rfc3561-rte-10) | When a node uses a route, it also extends the Active Route Lifetime of the previous hop on the reverse path. |
| [RFC3561-RTE-11](#rfc3561-rte-11) | A node extends the lifetime of an active route at each use, for a single node or for a subnet. |
| [RFC3561-RTE-12](#rfc3561-rte-12) | A node keeps a precursor list for each valid route. |
| [RFC3561-RTE-13](#rfc3561-rte-13) | The precursors receive a notification when the node detects the loss of the next hop link. |
| [RFC3561-RTE-14](#rfc3561-rte-14) | The precursor list holds the neighbors to which the node generated or forwarded a route reply. |
| [RFC3561-ERR-1](#rfc3561-err-1) | The processing of a route error invalidates routes, lists affected destinations, finds affected neighbors and delivers a RERR to them. |
| [RFC3561-ERR-2](#rfc3561-err-2) | A node sends a RERR by broadcast, by unicast, or by repeated unicast to each precursor. |
| [RFC3561-ERR-3](#rfc3561-err-3) | A RERR that is unicast to several precursors counts as a single control message. |
| [RFC3561-ERR-4](#rfc3561-err-4) | A node does not generate more than RERR_RATELIMIT RERR messages per second. |
| [RFC3561-ERR-5](#rfc3561-err-5) | A node starts the processing of a RERR when it detects a link break for the next hop of an active route. |
| [RFC3561-ERR-6](#rfc3561-err-6) | A node starts the processing of a RERR when it gets a data packet for a destination without an active route and not under repair. |
| [RFC3561-ERR-7](#rfc3561-err-7) | A node starts the processing of a RERR when it receives a RERR from a neighbor for one or more active routes. |
| [RFC3561-ERR-8](#rfc3561-err-8) | In case (i), the list of unreachable destinations holds the unreachable neighbor and all destinations that use it as next hop. |
| [RFC3561-ERR-9](#rfc3561-err-9) | The RERR names a newly unreachable subnet by its prefix with zeroes appended. |
| [RFC3561-ERR-10](#rfc3561-err-10) | In case (ii), the only unreachable destination is the destination of the undeliverable data packet. |
| [RFC3561-ERR-11](#rfc3561-err-11) | In case (iii), the list holds the RERR destinations whose local entry has the sender of the RERR as next hop. |
| [RFC3561-ERR-12](#rfc3561-err-12) | A node may need to send a new RERR because neighbors can use some unreachable destinations. |
| [RFC3561-ERR-13](#rfc3561-err-13) | The RERR holds the unreachable destinations that have a non-empty precursor list. |
| [RFC3561-ERR-14](#rfc3561-err-14) | The RERR goes to all neighbors in the precursor list of at least one unreachable destination. |
| [RFC3561-ERR-15](#rfc3561-err-15) | A node unicasts the RERR when only one neighbor needs it. |
| [RFC3561-ERR-16](#rfc3561-err-16) | Otherwise the node typically broadcasts the RERR with TTL 1 and lists the destinations with their sequence numbers. |
| [RFC3561-ERR-17](#rfc3561-err-17) | The DestCount field of the RERR holds the number of unreachable destinations in the packet. |
| [RFC3561-ERR-18](#rfc3561-err-18) | Just before it sends the RERR, the node updates the route table entries of the unreachable destinations. |
| [RFC3561-ERR-19](#rfc3561-err-19) | The node increments a valid destination sequence number in cases (i) and (ii), and copies it from the RERR in case (iii). |
| [RFC3561-ERR-20](#rfc3561-err-20) | The node marks the entry of an unreachable destination invalid. |
| [RFC3561-ERR-21](#rfc3561-err-21) | The node sets the Lifetime of the invalid entry to the current time plus DELETE_PERIOD. |
| [RFC3561-ERR-22](#rfc3561-err-22) | The node does not delete the entry before the Lifetime ends. |
| [RFC3561-ERR-23](#rfc3561-err-23) | The Lifetime field is the expiry time for an active route and the deletion time for an invalid route. |
| [RFC3561-ERR-24](#rfc3561-err-24) | A data packet for an invalid route sets the Lifetime to the current time plus DELETE_PERIOD. |
| [RFC3561-GEN-1](#rfc3561-gen-1) | A node disseminates a RREQ when it needs a route to a destination and has no route available. |
| [RFC3561-GEN-2](#rfc3561-gen-2) | The node copies the last known destination sequence number from its route table into the Destination Sequence Number field of the RREQ. |
| [RFC3561-GEN-3](#rfc3561-gen-3) | The node sets the unknown sequence number flag (U) in the RREQ when it knows no destination sequence number. |
| [RFC3561-GEN-4](#rfc3561-gen-4) | The node puts its own sequence number, incremented before the insertion, into the Originator Sequence Number field of the RREQ. |
| [RFC3561-GEN-5](#rfc3561-gen-5) | The node increments the RREQ ID by one from the last RREQ ID that it used. |
| [RFC3561-GEN-6](#rfc3561-gen-6) | The node keeps one RREQ ID only, for all destinations. |
| [RFC3561-GEN-7](#rfc3561-gen-7) | The node sets the Hop Count field of the RREQ that it originates to zero. |
| [RFC3561-GEN-8](#rfc3561-gen-8) | Before it broadcasts a RREQ, the originating node buffers the RREQ ID and its own address for PATH_DISCOVERY_TIME. |
| [RFC3561-GEN-9](#rfc3561-gen-9) | The originating node does not reprocess or re-forward a RREQ that it receives again from its neighbors. |
| [RFC3561-GEN-10](#rfc3561-gen-10) | An intermediate node that generates a RREP should also notify the destination of a route back to the originating node. |
| [RFC3561-GEN-11](#rfc3561-gen-11) | The originating node selects the notification of the destination by setting the G flag in the RREQ. |
| [RFC3561-GEN-12](#rfc3561-gen-12) | A node originates no more than RREQ_RATELIMIT RREQ messages per second. |
| [RFC3561-GEN-13](#rfc3561-gen-13) | After a RREQ, a node waits NET_TRAVERSAL_TIME for a RREP and may then broadcast another RREQ, up to RREQ_RETRIES times at the maximum TTL. |
| [RFC3561-GEN-14](#rfc3561-gen-14) | Each new attempt increments and updates the RREQ ID. |
| [RFC3561-GEN-15](#rfc3561-gen-15) | For each attempt, the node sets the TTL of the IP header as section 6.4 says. |
| [RFC3561-GEN-16](#rfc3561-gen-16) | Data packets that wait for a route should be buffered. |
| [RFC3561-GEN-17](#rfc3561-gen-17) | The buffer of the data packets that wait for a route works first-in, first-out. |
| [RFC3561-GEN-18](#rfc3561-gen-18) | After RREQ_RETRIES attempts at the maximum TTL without a RREP, the node drops the buffered data packets for the destination. |
| [RFC3561-GEN-19](#rfc3561-gen-19) | After the last failed attempt, the node delivers a Destination Unreachable message to the application. |
| [RFC3561-GEN-20](#rfc3561-gen-20) | Repeated attempts at route discovery for one destination use a binary exponential backoff. |
| [RFC3561-GEN-21](#rfc3561-gen-21) | The source node waits NET_TRAVERSAL_TIME for a RREP after the first RREQ and sends a new RREQ if none arrives. |
| [RFC3561-GEN-22](#rfc3561-gen-22) | After the second RREQ, the source node waits 2 * NET_TRAVERSAL_TIME for the RREP. |
| [RFC3561-GEN-23](#rfc3561-gen-23) | The source node may send another RREQ after the second wait, up to RREQ_RETRIES additional attempts after the first RREQ. |
| [RFC3561-GEN-24](#rfc3561-gen-24) | For each additional attempt, the node multiplies the time that it waits for the RREP by 2. |
| [RFC3561-DISS-1](#rfc3561-diss-1) | The originating node should use an expanding ring search to avoid network-wide dissemination of RREQs. |
| [RFC3561-DISS-2](#rfc3561-diss-2) | In an expanding ring search, the first RREQ has an IP TTL of TTL_START and the node waits RING_TRAVERSAL_TIME for a RREP. |
| [RFC3561-DISS-3](#rfc3561-diss-3) | The TTL_VALUE in the calculation of RING_TRAVERSAL_TIME is the value of the TTL field of the IP header. |
| [RFC3561-DISS-4](#rfc3561-diss-4) | When a RREQ times out without a RREP, the originator broadcasts it again with the TTL incremented by TTL_INCREMENT. |
| [RFC3561-DISS-5](#rfc3561-diss-5) | The increase continues until the TTL reaches TTL_THRESHOLD; after that, each attempt uses a TTL of NET_DIAMETER. |
| [RFC3561-DISS-6](#rfc3561-diss-6) | For each attempt in an expanding ring search, the timeout for the RREP is RING_TRAVERSAL_TIME. |
| [RFC3561-DISS-7](#rfc3561-diss-7) | If TTL_START and TTL_INCREMENT both equal NET_DIAMETER, all retries traverse the entire network. |
| [RFC3561-DISS-8](#rfc3561-diss-8) | The Hop Count of an invalid route table entry holds the last known hop count to the destination. |
| [RFC3561-DISS-9](#rfc3561-diss-9) | When the node needs a new route to the same destination later, the first RREQ has an IP TTL of the stored Hop Count plus TTL_INCREMENT. |
| [RFC3561-DISS-10](#rfc3561-diss-10) | After each timeout, the TTL grows by TTL_INCREMENT until TTL_THRESHOLD; after that, the TTL is NET_DIAMETER. |
| [RFC3561-DISS-11](#rfc3561-diss-11) | Once the TTL equals NET_DIAMETER, the timeout for the RREP is NET_TRAVERSAL_TIME. |
| [RFC3561-DISS-12](#rfc3561-diss-12) | A node does not expunge an expired route table entry before current_time + DELETE_PERIOD. |
| [RFC3561-DISS-13](#rfc3561-diss-13) | A node may configure a longer expunge time for route table entries. |
| [RFC3561-DISS-14](#rfc3561-diss-14) | A node does not expunge a route table entry that waits for a RREP before current_time + 2 * NET_TRAVERSAL_TIME. |
| [RFC3561-FWD-1](#rfc3561-fwd-1) | When a node receives a RREQ, it first creates or updates a route to the previous hop without a valid sequence number. |
| [RFC3561-FWD-2](#rfc3561-fwd-2) | The node checks whether it received a RREQ with the same Originator IP Address and RREQ ID within at least the last PATH_DISCOVERY_TIME. |
| [RFC3561-FWD-3](#rfc3561-fwd-3) | The node silently discards a RREQ that it has already received. |
| [RFC3561-FWD-4](#rfc3561-fwd-4) | The node increments the Hop Count of the RREQ by one. |
| [RFC3561-FWD-5](#rfc3561-fwd-5) | The node searches for a reverse route to the Originator IP Address with longest-prefix matching. |
| [RFC3561-FWD-6](#rfc3561-fwd-6) | If needed, the node creates the reverse route, or updates it with the Originator Sequence Number of the RREQ. |
| [RFC3561-FWD-7](#rfc3561-fwd-7) | When the node creates or updates the reverse route, it copies the Originator Sequence Number of the RREQ if that number is greater than the existing value. |
| [RFC3561-FWD-8](#rfc3561-fwd-8) | The node sets the valid sequence number field of the reverse route to true. |
| [RFC3561-FWD-9](#rfc3561-fwd-9) | The next hop of the reverse route is the node from which the node received the RREQ. |
| [RFC3561-FWD-10](#rfc3561-fwd-10) | The node copies the Hop Count of the RREQ message into the hop count of the reverse route. |
| [RFC3561-FWD-11](#rfc3561-fwd-11) | Whenever a node receives a RREQ, it sets the Lifetime of the reverse route to the maximum of the existing Lifetime and MinimalLifetime. |
| [RFC3561-FWD-12](#rfc3561-fwd-12) | The current node can use the reverse route to forward data packets like any other route. |
| [RFC3561-FWD-13](#rfc3561-fwd-13) | If the node does not generate a RREP and the incoming IP TTL is larger than 1, it broadcasts the updated RREQ to 255.255.255.255 on each interface. |
| [RFC3561-FWD-14](#rfc3561-fwd-14) | The node decreases the TTL of the IP header that it sends by one. |
| [RFC3561-FWD-15](#rfc3561-fwd-15) | The node increments the Hop Count field of the forwarded RREQ by one. |
| [RFC3561-FWD-16](#rfc3561-fwd-16) | The Destination Sequence Number of the forwarded RREQ is the maximum of the received value and the value that the node maintains. |
| [RFC3561-FWD-17](#rfc3561-fwd-17) | The forwarding node does not change its own destination sequence number, even if the received value is larger. |
| [RFC3561-FWD-18](#rfc3561-fwd-18) | If the node generates a RREP, it discards the RREQ. |
| [RFC3561-FWD-19](#rfc3561-fwd-19) | The originating node sets the G flag in the RREQ if the destination is likely to need a route to the originating node. |
| [RFC3561-FWD-20](#rfc3561-fwd-20) | An intermediate node that returns a RREP for a RREQ with the G flag also unicasts a gratuitous RREP to the destination node. |
| [RFC3561-REPD-1](#rfc3561-repd-1) | A node generates a RREP when it is itself the destination of the RREQ. |
| [RFC3561-REPD-2](#rfc3561-repd-2) | An intermediate node generates a RREP when it has an active route with a valid, fresh enough destination sequence number and the D flag is not set. |
| [RFC3561-REPD-3](#rfc3561-repd-3) | The node copies the Destination IP Address and the Originator Sequence Number from the RREQ into the RREP. |
| [RFC3561-REPD-4](#rfc3561-repd-4) | The node unicasts the RREP to the next hop toward the originator of the RREQ, as the route table entry for the originator gives. |
| [RFC3561-REPD-5](#rfc3561-repd-5) | Each node that forwards a RREP toward the originator increments the Hop Count field by one. |
| [RFC3561-REPD-6](#rfc3561-repd-6) | The destination increments its own sequence number by one if the sequence number in the RREQ equals that incremented value. |
| [RFC3561-REPD-7](#rfc3561-repd-7) | In all other cases the destination does not change its sequence number before it generates the RREP. |
| [RFC3561-REPD-8](#rfc3561-repd-8) | The destination puts its (perhaps incremented) sequence number into the Destination Sequence Number field of the RREP. |
| [RFC3561-REPD-9](#rfc3561-repd-9) | The destination sets the Hop Count field of the RREP to zero. |
| [RFC3561-REPD-10](#rfc3561-repd-10) | The destination copies MY_ROUTE_TIMEOUT into the Lifetime field of the RREP. |
| [RFC3561-REPD-11](#rfc3561-repd-11) | A node may set its own value of MY_ROUTE_TIMEOUT, within the limits of section 10. |
| [RFC3561-REPI-1](#rfc3561-repi-1) | An intermediate node copies its known sequence number for the destination into the Destination Sequence Number field of the RREP. |
| [RFC3561-REPI-2](#rfc3561-repi-2) | The intermediate node adds the last hop of the RREQ to the precursor list of the forward route entry. |
| [RFC3561-REPI-3](#rfc3561-repi-3) | The intermediate node adds the next hop toward the destination to the precursor list of the reverse route entry. |
| [RFC3561-REPI-4](#rfc3561-repi-4) | The intermediate node puts its hop distance to the destination into the Hop Count field of the RREP. |
| [RFC3561-REPI-5](#rfc3561-repi-5) | The intermediate node sets the Lifetime of the RREP to the expiration time of its route table entry minus the current time. |
| [RFC3561-GRAT-1](#rfc3561-grat-1) | A node that answers a RREQ with a RREP discards the RREQ. |
| [RFC3561-GRAT-2](#rfc3561-grat-2) | An intermediate node that answers a RREQ with the G flag set must also unicast a gratuitous RREP to the destination. |
| [RFC3561-GRAT-3](#rfc3561-grat-3) | The Hop Count of the gratuitous RREP is the hop count in the route table entry for the originator. |
| [RFC3561-GRAT-4](#rfc3561-grat-4) | The Destination IP Address of the gratuitous RREP is the address of the node that originated the RREQ. |
| [RFC3561-GRAT-5](#rfc3561-grat-5) | The Destination Sequence Number of the gratuitous RREP is the Originator Sequence Number of the RREQ. |
| [RFC3561-GRAT-6](#rfc3561-grat-6) | The Originator IP Address of the gratuitous RREP is the address of the destination node in the RREQ. |
| [RFC3561-GRAT-7](#rfc3561-grat-7) | The Lifetime of the gratuitous RREP is the remaining lifetime of the route toward the originator. |
| [RFC3561-GRAT-8](#rfc3561-grat-8) | The node sends the gratuitous RREP to the next hop toward the destination, as if the destination had sent a RREQ for the originator. |
| [RFC3561-GRAT-9](#rfc3561-grat-9) | The RREP that goes to the originator is the same whether or not the G flag is set. |
| [RFC3561-RECV-1](#rfc3561-recv-1) | A node that receives a RREP searches for a route to the previous hop with longest-prefix matching. |
| [RFC3561-RECV-2](#rfc3561-recv-2) | If the node has no route to the previous hop, it creates one without a valid sequence number. |
| [RFC3561-RECV-3](#rfc3561-recv-3) | The node increments the Hop Count of the RREP by one to get the New Hop Count. |
| [RFC3561-RECV-4](#rfc3561-recv-4) | The node creates the forward route for the destination if it does not exist. |
| [RFC3561-RECV-5](#rfc3561-recv-5) | If the forward route exists, the node compares the Destination Sequence Number of the RREP with its stored sequence number. |
| [RFC3561-RECV-6](#rfc3561-recv-6) | The node updates the existing entry when its sequence number is marked invalid. |
| [RFC3561-RECV-7](#rfc3561-recv-7) | The node updates the existing entry when the RREP has a greater sequence number and the known value is valid. |
| [RFC3561-RECV-8](#rfc3561-recv-8) | The node updates the existing entry when the sequence numbers are equal and the route is inactive. |
| [RFC3561-RECV-9](#rfc3561-recv-9) | The node updates the existing entry when the sequence numbers are equal and the New Hop Count is smaller. |
| [RFC3561-RECV-10](#rfc3561-recv-10) | When the node creates or updates the route, it marks the route as active. |
| [RFC3561-RECV-11](#rfc3561-recv-11) | The node marks the destination sequence number as valid. |
| [RFC3561-RECV-12](#rfc3561-recv-12) | The node sets the next hop to the node from which it received the RREP. |
| [RFC3561-RECV-13](#rfc3561-recv-13) | The node sets the hop count to the New Hop Count. |
| [RFC3561-RECV-14](#rfc3561-recv-14) | The node sets the expiry time to the current time plus the Lifetime of the RREP. |
| [RFC3561-RECV-15](#rfc3561-recv-15) | The node sets the destination sequence number to the Destination Sequence Number of the RREP. |
| [RFC3561-RECV-16](#rfc3561-recv-16) | The node can use the new route to forward data packets to the destination. |
| [RFC3561-RECV-17](#rfc3561-recv-17) | A node that is not the originator forwards the RREP toward the originator when it created or updated the forward route. |
| [RFC3561-RECV-18](#rfc3561-recv-18) | A node that forwards a RREP over a link that is likely to have errors or be unidirectional should set the A flag. |
| [RFC3561-RECV-19](#rfc3561-recv-19) | When a node transmits a RREP, it adds the next hop of the RREP to the precursor list of the route to the destination. |
| [RFC3561-RECV-20](#rfc3561-recv-20) | The reverse route used to forward a RREP gets a lifetime of at least the current time plus ACTIVE_ROUTE_TIMEOUT. |
| [RFC3561-RECV-21](#rfc3561-recv-21) | The node adds the next hop toward the source to the precursor list of the next hop toward the destination. |

## RREQ: The RREQ message format

### RFC3561-RREQ-1

**The Type field of a RREQ message is 8 bits wide and has the value 1.**

> "Type           1" — §5.1, `rfc3561.txt:366`

- Strength: description. Class: wire.
- Check idea: Cause a node to send a RREQ. Observe that the first octet of the message is 1.

### RFC3561-RREQ-2

**The J flag of a RREQ message is the Join flag, one bit wide, and it is reserved for multicast.**

> "J              Join flag; reserved for multicast." — §5.1, `rfc3561.txt:368`

- Strength: description. Class: encoding.
- Check idea: Cause a node to send a RREQ for unicast route discovery. Observe that the J flag is 0.

### RFC3561-RREQ-3

**The R flag of a RREQ message is the Repair flag, one bit wide, and it is reserved for multicast.**

> "R              Repair flag; reserved for multicast." — §5.1, `rfc3561.txt:370`

- Strength: description. Class: encoding.
- Check idea: Cause a node to send a RREQ for unicast route discovery. Observe that the R flag is 0.

### RFC3561-RREQ-4

**The G flag of a RREQ message is one bit wide and tells whether a gratuitous RREP must go to the destination.**

> "G              Gratuitous RREP flag; indicates whether a
>                 gratuitous RREP should be unicast to the node
>                 specified in the Destination IP Address field (see
>                 sections 6.3, 6.6.3)." — §5.1, `rfc3561.txt:372-375`

- Strength: description. Class: wire.
- Check idea: Cause a node to send a RREQ with the gratuitous RREP option on and off. Observe the G flag in each RREQ.

### RFC3561-RREQ-5

**The D flag of a RREQ message is one bit wide and tells that only the destination may answer the RREQ.**

> "D              Destination only flag; indicates only the
>                 destination may respond to this RREQ (see
>                 section 6.5)." — §5.1, `rfc3561.txt:377-379`

- Strength: description. Class: wire.
- Check idea: Cause a node to send a RREQ with the destination only option on and off. Observe the D flag in each RREQ.

### RFC3561-RREQ-6

**The U flag of a RREQ message is one bit wide and tells that the destination sequence number is unknown.**

> "U              Unknown sequence number; indicates the destination
>                 sequence number is unknown (see section 6.3)." — §5.1, `rfc3561.txt:381-382`

- Strength: description. Class: wire.
- Check idea: Cause a node with no route entry for the destination to send a RREQ. Observe that the U flag is set.

### RFC3561-RREQ-7

**The Reserved field of a RREQ message is 0 on transmission and is ignored on reception.**

> "Reserved       Sent as 0; ignored on reception." — §5.1, `rfc3561.txt:384`

- Strength: description. Class: encoding.
- Check idea: Observe that a RREQ from a node has 0 in the Reserved field. Send a RREQ with a nonzero Reserved field to a node. Observe that the node processes it as usual.

### RFC3561-RREQ-8

**The Hop Count field of a RREQ message is 8 bits wide and holds the hops from the originator to the node that handles the request.**

> "Hop Count      The number of hops from the Originator IP Address
>                 to the node handling the request." — §5.1, `rfc3561.txt:386-387`

- Strength: description. Class: wire.
- Check idea: Observe the RREQ at each node along a chain. Observe that the Hop Count equals the number of hops from the originating node.

### RFC3561-RREQ-9

**The RREQ ID field of a RREQ message is 32 bits wide and identifies the RREQ together with the originator address.**

> "RREQ ID        A sequence number uniquely identifying the
>                 particular RREQ when taken in conjunction with the
>                 originating node's IP address." — §5.1, `rfc3561.txt:399-401`

- Strength: description. Class: wire.
- Check idea: Cause one node to send several RREQs. Observe that each RREQ has a different RREQ ID.

### RFC3561-RREQ-10

**The Destination IP Address field of a RREQ message is 32 bits wide and holds the address of the destination for which a route is desired.**

> "Destination IP Address
>                 The IP address of the destination for which a route
>                 is desired." — §5.1, `rfc3561.txt:403-405`

- Strength: description. Class: wire.
- Check idea: Send data to an unknown destination. Observe that the RREQ carries the address of that destination.

### RFC3561-RREQ-11

**The Destination Sequence Number field of a RREQ message is 32 bits wide and holds the latest sequence number that the originator received for any route to the destination.**

> "Destination Sequence Number
>                 The latest sequence number received in the past
>                 by the originator for any route towards the
>                 destination." — §5.1, `rfc3561.txt:407-410`

- Strength: description. Class: wire.
- Check idea: Let the originating node learn a route with a known sequence number, and let the route fail. Observe that the next RREQ carries that sequence number.

### RFC3561-RREQ-12

**The Originator IP Address field of a RREQ message is 32 bits wide and holds the address of the node that originated the RREQ.**

> "Originator IP Address
>                 The IP address of the node which originated the
>                 Route Request." — §5.1, `rfc3561.txt:412-414`

- Strength: description. Class: wire.
- Check idea: Observe a RREQ at a node that forwards it. Observe that the field holds the address of the originating node and not of the forwarding node.

### RFC3561-RREQ-13

**The Originator Sequence Number field of a RREQ message is 32 bits wide and holds the current sequence number for the route entry that points to the originator.**

> "Originator Sequence Number
>                 The current sequence number to be used in the route
>                 entry pointing towards the originator of the route
>                 request." — §5.1, `rfc3561.txt:416-419`

- Strength: description. Class: wire.
- Check idea: Cause one node to send RREQs at different times. Observe that the Originator Sequence Number matches the sequence number of the originating node at the time of each RREQ.

## RREP: The RREP message format

### RFC3561-RREP-1

**The Type field of a RREP message is 8 bits wide and has the value 2.**

> "Type          2" — §5.2, `rfc3561.txt:440`

- Strength: description. Class: wire.
- Check idea: Cause a node to send a RREP. Observe that the first octet of the message is 2.

### RFC3561-RREP-2

**The R flag of a RREP message is the Repair flag, one bit wide, and it is used for multicast.**

> "R             Repair flag; used for multicast." — §5.2, `rfc3561.txt:442`

- Strength: description. Class: encoding.
- Check idea: Cause a node to send a RREP for a unicast route. Observe that the R flag is 0.

### RFC3561-RREP-3

**The A flag of a RREP message is one bit wide and tells that the receiver must acknowledge the RREP.**

> "A             Acknowledgment required; see sections 5.4 and 6.7." — §5.2, `rfc3561.txt:444`

- Strength: description. Class: wire.
- Check idea: Cause a node to send a RREP with and without the acknowledgment option. Observe the A flag in each RREP.

### RFC3561-RREP-4

**The Reserved field of a RREP message is 0 on transmission and is ignored on reception.**

> "Reserved      Sent as 0; ignored on reception." — §5.2, `rfc3561.txt:446`

- Strength: description. Class: encoding.
- Check idea: Observe that a RREP from a node has 0 in the Reserved field. Send a RREP with a nonzero Reserved field to a node. Observe that the node processes it as usual.

### RFC3561-RREP-5

**The Prefix Size field of a RREP message is 5 bits wide; a nonzero value lets the next hop serve all nodes with the same routing prefix.**

> "Prefix Size   If nonzero, the 5-bit Prefix Size specifies that the
>                indicated next hop may be used for any nodes with
>                the same routing prefix (as defined by the Prefix
>                Size) as the requested destination." — §5.2, `rfc3561.txt:455-458`

- Strength: description. Class: wire.
- Check idea: Observe a RREP that a node sends for a host of its own subnet. Observe the Prefix Size. Observe that it is 0 when the node does not act as a subnet router.

### RFC3561-RREP-6

**The Hop Count field of a RREP message is 8 bits wide and holds the hops from the originator to the destination.**

> "Hop Count     The number of hops from the Originator IP Address
>                to the Destination IP Address.  For multicast route
>                requests this indicates the number of hops to the
>                multicast tree member sending the RREP." — §5.2, `rfc3561.txt:460-463`

- Strength: description. Class: wire.
- Check idea: Observe the RREP at each node of a chain from the destination to the originating node. Observe that the Hop Count equals the hops to the destination, as measured from the originating node.

### RFC3561-RREP-7

**The Destination IP Address field of a RREP message is 32 bits wide and holds the address of the destination for which a route is supplied.**

> "Destination IP Address
>                The IP address of the destination for which a route
>                is supplied." — §5.2, `rfc3561.txt:465-467`

- Strength: description. Class: wire.
- Check idea: Cause a node to answer a RREQ. Observe that the RREP holds the address of the destination of the RREQ.

### RFC3561-RREP-8

**The Destination Sequence Number field of a RREP message is 32 bits wide and holds the destination sequence number of the route.**

> "Destination Sequence Number
>                The destination sequence number associated to the
>                route." — §5.2, `rfc3561.txt:469-471`

- Strength: description. Class: wire.
- Check idea: Cause a node to answer a RREQ. Observe that the sequence number in the RREP equals the sequence number of the route that the sender of the RREP holds for the destination.

### RFC3561-RREP-9

**The Originator IP Address field of a RREP message is 32 bits wide and holds the address of the node that originated the RREQ.**

> "Originator IP Address
>                The IP address of the node which originated the RREQ
>                for which the route is supplied." — §5.2, `rfc3561.txt:473-475`

- Strength: description. Class: wire.
- Check idea: Cause a node to answer a RREQ. Observe that the RREP holds the address of the originating node of the RREQ.

### RFC3561-RREP-10

**The Lifetime field of a RREP message is 32 bits wide and holds the time in milliseconds for which the receivers consider the route valid.**

> "Lifetime      The time in milliseconds for which nodes receiving
>                the RREP consider the route to be valid." — §5.2, `rfc3561.txt:477-478`

- Strength: description. Class: wire.
- Check idea: Cause a node to send a RREP. Observe the Lifetime. Observe that a node that receives the RREP keeps the route valid for that time.

### RFC3561-RREP-11

**A subnet router uses the Prefix Size to supply a route for every host of its subnet.**

> "Note that the Prefix Size allows a subnet router to supply a route
> for every host in the subnet defined by the routing prefix, which is
> determined by the IP address of the subnet router and the Prefix
> Size." — §5.2, `rfc3561.txt:480-483`

- Strength: description. Class: wire.
- Check idea: Send a RREQ for a host that is behind a subnet router. Observe that the subnet router answers with a RREP with a nonzero Prefix Size and that the originating node uses the route for other hosts of the subnet.

### RFC3561-RREP-12

**A subnet router has to guarantee reachability to all hosts of the subnet before it uses the Prefix Size.**

> "In order to make use of this feature, the subnet router has to
> guarantee reachability to all the hosts sharing the indicated subnet
> prefix." — §5.2, `rfc3561.txt:483-485`

- Strength: description. Class: end-to-end.
- Check idea: Send a RREQ for a host of the subnet of a subnet router. Observe that data packets for every host of the subnet arrive through the subnet router.

### RFC3561-RREP-13

**When the Prefix Size is nonzero, a node keeps routing information and precursor data for the subnet route and not for the single destination address.**

> "When the prefix size is nonzero,
> any routing information (and precursor data) MUST be kept with
> respect to the subnet route, not the individual destination IP
> address on that subnet." — §5.2, `rfc3561.txt:485-488`

- Strength: must. Class: internal.
- Check idea: Let a node receive a RREP with a nonzero Prefix Size. Observe that the node holds one route table entry for the subnet. Observe that a precursor and a RERR relate to the subnet route and not to one host.

### RFC3561-RREP-14

**A node uses the A flag when the link of the RREP may be unreliable or unidirectional.**

> "The 'A' bit is used when the link over which the RREP message is sent
> may be unreliable or unidirectional." — §5.2, `rfc3561.txt:490-491`

- Strength: description. Class: wire.
- Check idea: Cause a node to send a RREP over a link that may be unidirectional. Observe that the A flag is set in the RREP.

### RFC3561-RREP-15

**The receiver of a RREP with the A flag set is expected to return a RREP-ACK message.**

> "When the RREP message contains
> the 'A' bit set, the receiver of the RREP is expected to return a
> RREP-ACK message." — §5.2, `rfc3561.txt:491-493`

- Strength: description. Class: wire.
- Check idea: Send a RREP with the A flag set to a node. Observe that the node sends a RREP-ACK message to the sender of the RREP.

## RERR: The RERR message format

### RFC3561-RERR-1

**The Type field of a RERR message is 8 bits wide and has the value 3.**

> "Type        3" — §5.3, `rfc3561.txt:530`

- Strength: description. Class: wire.
- Check idea: Break an active link. Observe that the first octet of the RERR that a node sends is 3.

### RFC3561-RERR-2

**The N flag of a RERR message is the No delete flag, one bit wide; a node sets it after a local repair so that upstream nodes keep the route.**

> "N           No delete flag; set when a node has performed a local
>             repair of a link, and upstream nodes should not delete
>             the route." — §5.3, `rfc3561.txt:532-534`

- Strength: description. Class: wire.
- Check idea: Break a link and let the node repair it locally. Observe that the RERR has the N flag set. Observe that upstream nodes keep the route.

### RFC3561-RERR-3

**The Reserved field of a RERR message is 0 on transmission and is ignored on reception.**

> "Reserved    Sent as 0; ignored on reception." — §5.3, `rfc3561.txt:536`

- Strength: description. Class: encoding.
- Check idea: Observe that a RERR from a node has 0 in the Reserved field. Send a RERR with a nonzero Reserved field to a node. Observe that the node processes it as usual.

### RFC3561-RERR-4

**The DestCount field of a RERR message is 8 bits wide, counts the unreachable destinations in the message, and is at least 1.**

> "DestCount   The number of unreachable destinations included in the
>             message; MUST be at least 1." — §5.3, `rfc3561.txt:538-539`

- Strength: must. Class: wire.
- Check idea: Break links with one and with several affected destinations. Observe that DestCount equals the number of listed destinations and is never 0.

### RFC3561-RERR-5

**The Unreachable Destination IP Address field of a RERR message is 32 bits wide and holds the address of a destination that became unreachable due to a link break.**

> "Unreachable Destination IP Address
>             The IP address of the destination that has become
>             unreachable due to a link break." — §5.3, `rfc3561.txt:541-543`

- Strength: description. Class: wire.
- Check idea: Break a link to a next hop. Observe that the RERR lists the addresses of the destinations that used this next hop.

### RFC3561-RERR-6

**The Unreachable Destination Sequence Number field of a RERR message is 32 bits wide and holds the sequence number of the route table entry for the destination in the previous address field.**

> "Unreachable Destination Sequence Number
>             The sequence number in the route table entry for
>             the destination listed in the previous Unreachable
>             Destination IP Address field." — §5.3, `rfc3561.txt:545-548`

- Strength: description. Class: wire.
- Check idea: Break a link. Observe that each sequence number in the RERR matches the sequence number of the route table entry of the sending node for that destination.

### RFC3561-RERR-7

**A node sends a RERR message whenever a link break makes destinations unreachable from some of its neighbors.**

> "The RERR message is sent whenever a link break causes one or more
> destinations to become unreachable from some of the node's neighbors." — §5.3, `rfc3561.txt:550-551`

- Strength: description. Class: error-signal.
- Check idea: Break the link to the next hop of an active route that has a precursor. Observe that the node sends a RERR that lists the affected destinations.

## RACK: The RREP-ACK message format

### RFC3561-RACK-1

**A node sends a RREP-ACK message in response to a RREP message with the A flag set.**

> "The Route Reply Acknowledgment (RREP-ACK) message MUST be sent in
> response to a RREP message with the 'A' bit set (see section 5.2)." — §5.4, `rfc3561.txt:569-570`

- Strength: must. Class: wire.
- Check idea: Send a RREP with the A flag set to a node. Observe that the node sends a RREP-ACK. Send a RREP without the A flag. Observe that the node sends no RREP-ACK.

### RFC3561-RACK-2

**The Type field of a RREP-ACK message is 8 bits wide and has the value 4.**

> "Type        4" — §5.4, `rfc3561.txt:581`

- Strength: description. Class: wire.
- Check idea: Cause a node to send a RREP-ACK. Observe that the first octet of the message is 4 and that the message is 2 octets long.

### RFC3561-RACK-3

**The Reserved field of a RREP-ACK message is 8 bits wide, is 0 on transmission and is ignored on reception.**

> "Reserved    Sent as 0; ignored on reception." — §5.4, `rfc3561.txt:583`

- Strength: description. Class: encoding.
- Check idea: Observe that a RREP-ACK from a node has 0 in the Reserved field. Send a RREP-ACK with a nonzero Reserved field to a node. Observe that the node accepts it.

## SEQ: Maintaining sequence numbers

### RFC3561-SEQ-1

**A node keeps in its route table entries the state that it needs to process AODV messages.**

> "In order to process the messages correctly,
>    certain state information has to be maintained in the route table
>    entries for the destinations of interest." — §6, `rfc3561.txt:590-592`

- Strength: description. Class: internal.
- Check idea: Send a RREQ, a RREP and a RERR about a destination to a node. Observe that the node answers each message according to the state that it holds for that destination.

### RFC3561-SEQ-2

**A node sends all AODV messages to UDP port 654.**

> "All AODV messages are sent to port 654 using UDP." — §6, `rfc3561.txt:594`

- Strength: description. Class: wire.
- Check idea: Cause the node to send a RREQ, a RREP, a RERR and a Hello message. Observe that each message is a UDP datagram with destination port 654.

### RFC3561-SEQ-3

**Every route table entry holds the latest known sequence number of its destination.**

> "Every route table entry at every node MUST include the latest
>    information available about the sequence number for the IP address of
>    the destination node for which the route table entry is maintained." — §6.1, `rfc3561.txt:598-600`

- Strength: must. Class: internal.
- Check idea: Make a node learn a route to a destination from messages that carry increasing sequence numbers. Observe in later messages that the node reports the newest sequence number for that destination.

### RFC3561-SEQ-4

**A node updates the destination sequence number of an entry when it receives new, not stale, sequence number information.**

> "It is updated whenever a node receives new (i.e., not stale) information
>    about the sequence number from RREQ, RREP, or RERR messages that may
>    be received related to that destination." — §6.1, `rfc3561.txt:601-604`

- Strength: description. Class: internal.
- Check idea: Send to a node a RREQ, a RREP or a RERR with a higher sequence number for a known destination. Observe that the node uses the new sequence number in the messages that it sends later about that destination.

### RFC3561-SEQ-5

**Each node owns and maintains its own sequence number to keep the routes towards it free of loops.**

> "AODV depends on each node
>    in the network to own and maintain its destination sequence number to
>    guarantee the loop-freedom of all routes towards that node." — §6.1, `rfc3561.txt:604-606`

- Strength: description. Class: internal.
- Check idea: Observe the Destination Sequence Number that a node puts in its RREP messages over time. The value never goes back, except at rollover.

### RFC3561-SEQ-6

**A destination node increments its own sequence number only in two circumstances.**

> "A
>    destination node increments its own sequence number in two
>    circumstances:" — §6.1, `rfc3561.txt:606-608`

- Strength: description. Class: internal.
- Check idea: Let a node forward data and Hello messages without any route discovery. Observe that the sequence number of the node does not change in its messages until it originates a RREQ or a RREP.

### RFC3561-SEQ-7

**A node increments its own sequence number immediately before it originates a route discovery.**

> "Immediately before a node originates a route discovery, it MUST
>      increment its own sequence number.  This prevents conflicts with
>      previously established reverse routes towards the originator of a
>      RREQ." — §6.1, `rfc3561.txt:610-613`

- Strength: must. Class: wire.
- Check idea: Make the originating node start two route discoveries. Observe that the Originator Sequence Number in the second RREQ is greater than in the first by at least one.

### RFC3561-SEQ-8

**A destination node sets its own sequence number to the maximum of the current value and the RREQ value before it sends a RREP.**

> "Immediately before a destination node originates a RREP in
>    response to a RREQ, it MUST update its own sequence number to the
>    maximum of its current sequence number and the destination
>    sequence number in the RREQ packet." — §6.1, `rfc3561.txt:623-626`

- Strength: must. Class: wire.
- Check idea: Send a RREQ with a Destination Sequence Number greater than that of the destination node. Observe that the Destination Sequence Number in the RREP equals the RREQ value. Repeat with a lower value and observe that the RREP value is not lower than the node's own.

### RFC3561-SEQ-9

**A node increments its sequence number as an unsigned number.**

> "When the destination increments its sequence number, it MUST do so by
>    treating the sequence number value as if it were an unsigned number." — §6.1, `rfc3561.txt:628-629`

- Strength: must. Class: wire.
- Check idea: Make a destination node answer RREQs repeatedly and observe that its sequence number rises by unsigned steps in the RREP messages.

### RFC3561-SEQ-10

**A sequence number of 4294967295 becomes zero when the node increments it.**

> "To accomplish sequence number rollover, if the sequence number has
>    already been assigned to be the largest possible number representable
>    as a 32-bit unsigned integer (i.e., 4294967295), then when it is
>    incremented it will then have a value of zero (0)." — §6.1, `rfc3561.txt:630-633`

- Strength: description. Class: wire.
- Check idea: Bring the sequence number of a node to 4294967295 and cause one increment. Observe that the next message that carries the number has the value 0.

### RFC3561-SEQ-11

**A sequence number of 2147483647 becomes 2147483648 when the node increments it.**

> "On the other
>    hand, if the sequence number currently has the value 2147483647,
>    which is the largest possible positive integer if 2's complement
>    arithmetic is in use with 32-bit integers, the next value will be
>    2147483648, which is the most negative possible integer in the same
>    numbering system.  The representation of negative numbers is not
>    relevant to the increment of AODV sequence numbers." — §6.1, `rfc3561.txt:633-639`

- Strength: description. Class: wire.
- Check idea: Bring the sequence number of a node to 2147483647 and cause one increment. Observe that the next message that carries the number has the value 2147483648.

### RFC3561-SEQ-12

**A node compares sequence numbers with signed 32-bit arithmetic.**

> "In order to ascertain that information about a destination is not
>    stale, the node compares its current numerical value for the sequence
>    number with that obtained from the incoming AODV message.  This
>    comparison MUST be done using signed 32-bit arithmetic, this is
>    necessary to accomplish sequence number rollover." — §6.1, `rfc3561.txt:643-647`

- Strength: must. Class: internal.
- Check idea: Give a node a route with sequence number 4294967295. Send a RREP with sequence number 0 for the same destination. Observe that the node treats the new value as newer and updates the route.

### RFC3561-SEQ-13

**A node discards AODV information with a sequence number that is older than the stored one.**

> "If the result of
>    subtracting the currently stored sequence number from the value of
>    the incoming sequence number is less than zero, then the information
>    related to that destination in the AODV message MUST be discarded,
>    since that information is stale compared to the node's currently
>    stored information." — §6.1, `rfc3561.txt:647-652`

- Strength: must. Class: internal.
- Check idea: Send a RREP with a lower sequence number for a destination with a known route. Observe that the route and its sequence number do not change.

### RFC3561-SEQ-14

**A node changes the sequence number of an entry otherwise only when the link to the next hop is lost or expired.**

> "The only other circumstance in which a node may change the
>    destination sequence number in one of its route table entries is in
>    response to a lost or expired link to the next hop towards that
>    destination." — §6.1, `rfc3561.txt:654-657`

- Strength: description. Class: internal.
- Check idea: Let a route stay in use with no new messages about it. Observe that the sequence number of the entry in later RERR messages changes only after the next hop link breaks.

### RFC3561-SEQ-15

**A node finds the destinations that use a next hop from its route table.**

> "The node determines which destinations use a particular
>    next hop by consulting its routing table." — §6.1, `rfc3561.txt:657-658`

- Strength: description. Class: internal.
- Check idea: Build several routes through one next hop and one route through another. Break the first next hop. Observe that the RERR lists exactly the destinations that use that next hop.

### RFC3561-SEQ-16

**For each destination that uses a lost next hop, the node increments the sequence number and marks the route invalid.**

> "In this case, for each
>    destination that uses the next hop, the node increments the sequence
>    number and marks the route as invalid (see also sections 6.11, 6.12)." — §6.1, `rfc3561.txt:658-660`

- Strength: description. Class: internal.
- Check idea: Break the link to a next hop that serves a destination. Observe that the RERR carries a sequence number one higher than before, and that the node does not forward data on that route.

### RFC3561-SEQ-17

**A node that holds an invalid entry updates it from fresh enough routing information.**

> "Whenever any fresh enough (i.e., containing a sequence number at
>    least equal to the recorded sequence number) routing information for
>    an affected destination is received by a node that has marked that
>    route table entry as invalid, the node SHOULD update its route table
>    information according to the information contained in the update." — §6.1, `rfc3561.txt:661-665`

- Strength: should. Class: internal.
- Check idea: Invalidate a route. Send a RREP with a sequence number equal to the recorded one for that destination. Observe that the node accepts the route and forwards data on it.

### RFC3561-SEQ-18

**A node changes the sequence number of an entry only in three cases.**

> "A node may change the sequence number in the routing table entry of a
>    destination only if:" — §6.1, `rfc3561.txt:679-680`; "-  it is itself the destination node, and offers a new route to
>       itself, or" — §6.1, `rfc3561.txt:682-683`; "-  it receives an AODV message with new information about the
>       sequence number for a destination node, or" — §6.1, `rfc3561.txt:685-686`; "-  the path towards the destination node expires or breaks." — §6.1, `rfc3561.txt:688`

- Strength: may. Class: internal.
- Check idea: Watch the sequence number of one destination in the messages of a node. Observe that it changes only when the node is the destination and offers a new route, when new sequence number information arrives, or when the path breaks or expires.

## RTE: Route table entries and precursor lists

### RFC3561-RTE-1

**A node checks its route table for the destination when it receives a control packet from a neighbor or creates or updates a route.**

> "When a node receives an AODV control packet from a neighbor, or
>    creates or updates a route for a particular destination or subnet, it
>    checks its route table for an entry for the destination." — §6.2, `rfc3561.txt:692-694`

- Strength: description. Class: internal.
- Check idea: Send a control packet from a neighbor about a known destination. Observe that the node updates the existing entry and does not create a second one.

### RFC3561-RTE-2

**A node creates a route table entry when none exists for the destination.**

> "In the
>    event that there is no corresponding entry for that destination, an
>    entry is created." — §6.2, `rfc3561.txt:694-696`

- Strength: description. Class: internal.
- Check idea: Send a RREP for a destination that the node does not know. Observe that the node then forwards data packets to that destination through the sender of the RREP.

### RFC3561-RTE-3

**A node takes the sequence number of a new entry from the control packet, or sets the valid sequence number flag to false.**

> "The sequence number is either determined from the
>    information contained in the control packet, or else the valid
>    sequence number field is set to false." — §6.2, `rfc3561.txt:696-698`

- Strength: description. Class: internal.
- Check idea: Make a node learn a route from a Hello message and from a RREQ. Observe that the node uses the sequence number of the packet when the packet has one, and otherwise treats the sequence number as unknown.

### RFC3561-RTE-4

**A node updates a route when the new sequence number is higher than the stored one.**

> "The route is only updated if
>    the new sequence number is either" — §6.2, `rfc3561.txt:698-699`; "(i)       higher than the destination sequence number in the route
>              table, or" — §6.2, `rfc3561.txt:701-702`

- Strength: description. Class: internal.
- Check idea: Send a RREP with a higher sequence number and a longer path for a known destination. Observe that the node switches to the new route.

### RFC3561-RTE-5

**A node updates a route when the sequence numbers are equal and the new hop count plus one is smaller.**

> "The route is only updated if
>    the new sequence number is either" — §6.2, `rfc3561.txt:698-699`; "(ii)      the sequence numbers are equal, but the hop count (of the
>              new information) plus one, is smaller than the existing hop
>              count in the routing table, or" — §6.2, `rfc3561.txt:704-706`

- Strength: description. Class: internal.
- Check idea: Send two RREPs with the same sequence number, the second with a smaller Hop Count. Observe that the node switches to the second route. Send one with a larger Hop Count and observe that the node keeps the route.

### RFC3561-RTE-6

**A node updates a route when the sequence number of the new information is unknown.**

> "The route is only updated if
>    the new sequence number is either" — §6.2, `rfc3561.txt:698-699`; "(iii)     the sequence number is unknown." — §6.2, `rfc3561.txt:708`

- Strength: description. Class: internal.
- Check idea: Send to a node a message that has no known sequence number for a destination. Observe that the node updates the route from that message.

### RFC3561-RTE-7

**The Lifetime of an entry comes from the control packet, or starts at ACTIVE_ROUTE_TIMEOUT.**

> "The Lifetime field of the routing table entry is either determined
>    from the control packet, or it is initialized to
>    ACTIVE_ROUTE_TIMEOUT." — §6.2, `rfc3561.txt:710-712`

- Strength: description. Class: internal.
- Check idea: Make a node create an entry from a packet that has a lifetime and from one that has none. Observe that the route expires after the packet lifetime in the first case and after ACTIVE_ROUTE_TIMEOUT in the second.

### RFC3561-RTE-8

**A new or updated route sends the queued data packets and satisfies outstanding route requests.**

> "This route may now be used to send any queued
>    data packets and fulfills any outstanding route requests." — §6.2, `rfc3561.txt:712-713`

- Strength: description. Class: end-to-end.
- Check idea: Queue data packets at an originating node during a route discovery. Deliver a RREP. Observe that the node sends the queued packets to the next hop and stops its RREQ retries.

### RFC3561-RTE-9

**When a node uses a route to forward a data packet, it extends the Active Route Lifetime of the source, destination and next hop entries.**

> "Each time a route is used to forward a data packet, its Active Route
>    Lifetime field of the source, destination and the next hop on the
>    path to the destination is updated to be no less than the current
>    time plus ACTIVE_ROUTE_TIMEOUT." — §6.2, `rfc3561.txt:715-718`

- Strength: description. Class: internal.
- Check idea: Send data packets over a route at intervals shorter than ACTIVE_ROUTE_TIMEOUT for longer than that time. Observe that the route stays valid.

### RFC3561-RTE-10

**When a node uses a route, it also extends the Active Route Lifetime of the previous hop on the reverse path.**

> "Since the route between each
>    originator and destination pair is expected to be symmetric, the
>    Active Route Lifetime for the previous hop, along the reverse path
>    back to the IP source, is also updated to be no less than the current
>    time plus ACTIVE_ROUTE_TIMEOUT." — §6.2, `rfc3561.txt:718-722`

- Strength: description. Class: internal.
- Check idea: Send one-way data over a route for longer than ACTIVE_ROUTE_TIMEOUT. Observe that the reverse route at the intermediate node stays valid and carries a reply packet.

### RFC3561-RTE-11

**A node extends the lifetime of an active route at each use, for a single node or for a subnet.**

> "The lifetime for an Active Route is
>    updated each time the route is used regardless of whether the
>    destination is a single node or a subnet." — §6.2, `rfc3561.txt:722-724`

- Strength: description. Class: internal.
- Check idea: Send data packets over a route to a subnet at intervals shorter than ACTIVE_ROUTE_TIMEOUT. Observe that the subnet route stays valid as long as data flows.

### RFC3561-RTE-12

**A node keeps a precursor list for each valid route.**

> "For each valid route maintained by a node as a routing table entry,
>    the node also maintains a list of precursors that may be forwarding
>    packets on this route." — §6.2, `rfc3561.txt:735-737`

- Strength: description. Class: internal.
- Check idea: Establish a route through an intermediate node with an upstream neighbor. Break the next hop. Observe that the intermediate node sends a RERR to that neighbor.

### RFC3561-RTE-13

**The precursors receive a notification when the node detects the loss of the next hop link.**

> "These precursors will receive notifications
>    from the node in the event of detection of the loss of the next hop
>    link." — §6.2, `rfc3561.txt:737-739`

- Strength: description. Class: error-signal.
- Check idea: Break the link to the next hop of a route that has precursors. Observe that each precursor receives a RERR that lists the destination.

### RFC3561-RTE-14

**The precursor list holds the neighbors to which the node generated or forwarded a route reply.**

> "The list of precursors in a routing table entry contains those
>    neighboring nodes to which a route reply was generated or forwarded." — §6.2, `rfc3561.txt:739-740`

- Strength: description. Class: internal.
- Check idea: Let a node send a RREP for a destination to neighbor A and forward one to neighbor B. Break the next hop. Observe that A and B receive the RERR, and a third neighbor does not.

## ERR: RERR messages, route expiry and route deletion

### RFC3561-ERR-1

**The processing of a route error invalidates routes, lists affected destinations, finds affected neighbors and delivers a RERR to them.**

> "Generally, route error and link breakage processing requires the
>    following steps:

>    -  Invalidating existing routes

>    -  Listing affected destinations

>    -  Determining which, if any, neighbors may be affected

>    -  Delivering an appropriate RERR to such neighbors" — §6.11, `rfc3561.txt:1303-1312`

- Strength: description. Class: error-signal.
- Check idea: Break the link to the next hop of a route with a precursor. Observe that the node marks the route invalid and sends a RERR that lists the destination to the precursor only.

### RFC3561-ERR-2

**A node sends a RERR by broadcast, by unicast, or by repeated unicast to each precursor.**

> "A Route Error (RERR) message MAY be either broadcast (if there are
>    many precursors), unicast (if there is only 1 precursor), or
>    iteratively unicast to all precursors (if broadcast is
>    inappropriate)." — §6.11, `rfc3561.txt:1314-1317`

- Strength: may. Class: wire.
- Check idea: Give a route one precursor, then many precursors. Break the next hop each time. Observe that each precursor receives the RERR, by unicast or by broadcast.

### RFC3561-ERR-3

**A RERR that is unicast to several precursors counts as a single control message.**

> "Even when the RERR message is iteratively unicast to
>    several precursors, it is considered to be a single control message
>    for the purposes of the description in the text that follows." — §6.11, `rfc3561.txt:1317-1319`

- Strength: description. Class: wire.
- Check idea: Force the node to unicast a RERR to several precursors. Observe that the node counts the set of unicast copies as one RERR in the rate limit.

### RFC3561-ERR-4

**A node does not generate more than RERR_RATELIMIT RERR messages per second.**

> "With
>    that understanding, a node SHOULD NOT generate more than
>    RERR_RATELIMIT RERR messages per second." — §6.11, `rfc3561.txt:1319-1321`

- Strength: should not. Class: wire.
- Check idea: Cause many link breaks within one second. Count the RERR messages that the node generates in that second. The count does not exceed RERR_RATELIMIT.

### RFC3561-ERR-5

**A node starts the processing of a RERR when it detects a link break for the next hop of an active route.**

> "A node initiates processing for a RERR message in three situations:" — §6.11, `rfc3561.txt:1323`; "(i)       if it detects a link break for the next hop of an active
>              route in its routing table while transmitting data (and
>              route repair, if attempted, was unsuccessful), or" — §6.11, `rfc3561.txt:1325-1327`

- Strength: description. Class: error-signal.
- Check idea: Send data over an active route and then remove the next hop. Observe that the node sends a RERR after any route repair fails.

### RFC3561-ERR-6

**A node starts the processing of a RERR when it gets a data packet for a destination without an active route and not under repair.**

> "(ii)      if it gets a data packet destined to a node for which it
>              does not have an active route and is not repairing (if
>              using local repair), or" — §6.11, `rfc3561.txt:1329-1331`

- Strength: description. Class: error-signal.
- Check idea: Send to a node a data packet for a destination that has no active route. Observe that the node sends a RERR for that destination.

### RFC3561-ERR-7

**A node starts the processing of a RERR when it receives a RERR from a neighbor for one or more active routes.**

> "(iii)     if it receives a RERR from a neighbor for one or more
>              active routes." — §6.11, `rfc3561.txt:1333-1334`

- Strength: description. Class: error-signal.
- Check idea: Send to a node a RERR from its next hop for a destination that it uses. Observe that the node sends a RERR to its own precursors.

### RFC3561-ERR-8

**In case (i), the list of unreachable destinations holds the unreachable neighbor and all destinations that use it as next hop.**

> "For case (i), the node first makes a list of unreachable destinations
>    consisting of the unreachable neighbor and any additional
>    destinations (or subnets, see section 7) in the local routing table
>    that use the unreachable neighbor as the next hop." — §6.11, `rfc3561.txt:1336-1339`

- Strength: description. Class: error-signal.
- Check idea: Build routes to several destinations through one next hop. Break the link to it. Observe that the RERR lists the neighbor and every destination that used it.

### RFC3561-ERR-9

**The RERR names a newly unreachable subnet by its prefix with zeroes appended.**

> "In this case, if
>    a subnet route is found to be newly unreachable, an IP destination
>    address for the subnet is constructed by appending zeroes to the" — §6.11, `rfc3561.txt:1339-1341`; "subnet prefix as shown in the route table entry.  This is
>    unambiguous, since the precursor is known to have route table
>    information with a compatible prefix length for that subnet." — §6.11, `rfc3561.txt:1351-1353`

- Strength: description. Class: error-signal.
- Check idea: Hold a route to a subnet and break its next hop. Observe that the Unreachable Destination IP Address in the RERR is the subnet prefix followed by zero bits.

### RFC3561-ERR-10

**In case (ii), the only unreachable destination is the destination of the undeliverable data packet.**

> "For case (ii), there is only one unreachable destination, which is
>    the destination of the data packet that cannot be delivered." — §6.11, `rfc3561.txt:1355-1356`

- Strength: description. Class: error-signal.
- Check idea: Send a data packet for an unknown destination to a node that has other routes. Observe that the RERR lists only that destination.

### RFC3561-ERR-11

**In case (iii), the list holds the RERR destinations whose local entry has the sender of the RERR as next hop.**

> "For
>    case (iii), the list should consist of those destinations in the RERR
>    for which there exists a corresponding entry in the local routing
>    table that has the transmitter of the received RERR as the next hop." — §6.11, `rfc3561.txt:1356-1359`

- Strength: should. Class: error-signal.
- Check idea: Send to a node a RERR for destinations A and B. Let only A use the sender as next hop. Observe that the new RERR lists only A.

### RFC3561-ERR-12

**A node may need to send a new RERR because neighbors can use some unreachable destinations.**

> "Some of the unreachable destinations in the list could be used by
>    neighboring nodes, and it may therefore be necessary to send a (new)
>    RERR." — §6.11, `rfc3561.txt:1361-1363`

- Strength: description. Class: error-signal.
- Check idea: Break a next hop that serves destinations with precursors. Observe that the node sends a new RERR. Break one that serves none and observe that the node sends none.

### RFC3561-ERR-13

**The RERR holds the unreachable destinations that have a non-empty precursor list.**

> "The RERR should contain those destinations that are part of
>    the created list of unreachable destinations and have a non-empty
>    precursor list." — §6.11, `rfc3561.txt:1363-1365`

- Strength: should. Class: error-signal.
- Check idea: Break a next hop that serves destination A with precursors and destination B without. Observe that the RERR lists A and does not list B.

### RFC3561-ERR-14

**The RERR goes to all neighbors in the precursor list of at least one unreachable destination.**

> "The neighboring node(s) that should receive the RERR are all those
>    that belong to a precursor list of at least one of the unreachable
>    destination(s) in the newly created RERR." — §6.11, `rfc3561.txt:1367-1369`

- Strength: should. Class: error-signal.
- Check idea: Give two destinations different precursors. Break the shared next hop. Observe that each precursor receives a RERR, and that a neighbor in no precursor list receives none.

### RFC3561-ERR-15

**A node unicasts the RERR when only one neighbor needs it.**

> "In case there is only one unique neighbor that needs to receive the RERR, the RERR SHOULD be
>    unicast toward that neighbor." — §6.11, `rfc3561.txt:1369-1371`

- Strength: should. Class: wire.
- Check idea: Give all affected routes one common precursor. Break the next hop. Observe that the RERR has that neighbor as its IP destination.

### RFC3561-ERR-16

**Otherwise the node typically broadcasts the RERR with TTL 1 and lists the destinations with their sequence numbers.**

> "Otherwise the RERR is typically sent
>    to the local broadcast address (Destination IP == 255.255.255.255,
>    TTL == 1) with the unreachable destinations, and their corresponding
>    destination sequence numbers, included in the packet." — §6.11, `rfc3561.txt:1371-1374`

- Strength: description. Class: wire.
- Check idea: Give the affected routes several different precursors. Break the next hop. Observe a RERR with IP destination 255.255.255.255 and TTL 1 that holds each destination and its sequence number.

### RFC3561-ERR-17

**The DestCount field of the RERR holds the number of unreachable destinations in the packet.**

> "The DestCount
>    field of the RERR packet indicates the number of unreachable
>    destinations included in the packet." — §6.11, `rfc3561.txt:1374-1376`

- Strength: description. Class: encoding.
- Check idea: Break a next hop that serves one, then three, destinations with precursors. Observe that DestCount is 1 and 3 and equals the number of listed destinations.

### RFC3561-ERR-18

**Just before it sends the RERR, the node updates the route table entries of the unreachable destinations.**

> "Just before transmitting the RERR, certain updates are made on the
>    routing table that may affect the destination sequence numbers for
>    the unreachable destinations.  For each one of these destinations,
>    the corresponding routing table entry is updated as follows:" — §6.11, `rfc3561.txt:1378-1381`

- Strength: description. Class: internal.
- Check idea: Cause a RERR and read the route table state of each listed destination at the time of the RERR. The sequence number, the validity and the lifetime are already changed.

### RFC3561-ERR-19

**The node increments a valid destination sequence number in cases (i) and (ii), and copies it from the RERR in case (iii).**

> "1. The destination sequence number of this routing entry, if it
>       exists and is valid, is incremented for cases (i) and (ii) above,
>       and copied from the incoming RERR in case (iii) above." — §6.11, `rfc3561.txt:1383-1385`

- Strength: description. Class: error-signal.
- Check idea: Cause a RERR by case (i) and observe a sequence number one higher than before. Cause a RERR by case (iii) and observe that the sequence number equals the one in the incoming RERR.

### RFC3561-ERR-20

**The node marks the entry of an unreachable destination invalid.**

> "2. The entry is invalidated by marking the route entry as invalid" — §6.11, `rfc3561.txt:1387`

- Strength: description. Class: internal.
- Check idea: Cause a RERR for a destination. Send a data packet to it. Observe that the node does not forward the packet on the old route.

### RFC3561-ERR-21

**The node sets the Lifetime of the invalid entry to the current time plus DELETE_PERIOD.**

> "3. The Lifetime field is updated to current time plus DELETE_PERIOD." — §6.11, `rfc3561.txt:1389`

- Strength: description. Class: internal.
- Check idea: Invalidate a route. Observe that the node holds the invalid entry for DELETE_PERIOD and then removes it.

### RFC3561-ERR-22

**The node does not delete the entry before the Lifetime ends.**

> "Before this time, the entry SHOULD NOT be deleted." — §6.11, `rfc3561.txt:1390`

- Strength: should not. Class: internal.
- Check idea: Invalidate a route. Within DELETE_PERIOD send a RREP with the recorded sequence number. Observe that the node still knows the sequence number of the entry.

### RFC3561-ERR-23

**The Lifetime field is the expiry time for an active route and the deletion time for an invalid route.**

> "Note that the Lifetime field in the routing table plays dual role --
>    for an active route it is the expiry time, and for an invalid route
>    it is the deletion time." — §6.11, `rfc3561.txt:1392-1394`

- Strength: description. Class: internal.
- Check idea: Observe that an active route with no traffic becomes invalid after its Lifetime. Observe that an invalid entry is removed after its Lifetime.

### RFC3561-ERR-24

**A data packet for an invalid route sets the Lifetime to the current time plus DELETE_PERIOD.**

> "If a data packet is received for an invalid
>    route, the Lifetime field is updated to current time plus
>    DELETE_PERIOD." — §6.11, `rfc3561.txt:1394-1396`

- Strength: description. Class: internal.
- Check idea: Invalidate a route. Send a data packet for it near the end of DELETE_PERIOD. Observe that the node keeps the entry for a full DELETE_PERIOD after that packet.

## GEN: Generating route requests

### RFC3561-GEN-1

**A node disseminates a RREQ when it needs a route to a destination and has no route available.**

> "A node disseminates a RREQ when it determines that it needs a route
> to a destination and does not have one available." — §6.3, `rfc3561.txt:744-745`

- Strength: description. Class: wire.
- Check idea: Send data to a destination that the node does not know. Observe that the node broadcasts a RREQ. Repeat after the route to the destination expires or becomes invalid.

### RFC3561-GEN-2

**The node copies the last known destination sequence number from its route table into the Destination Sequence Number field of the RREQ.**

> "The
> Destination Sequence Number field in the RREQ message is the last
> known destination sequence number for this destination and is copied
> from the Destination Sequence Number field in the routing table." — §6.3, `rfc3561.txt:747-750`

- Strength: description. Class: wire.
- Check idea: Let the node learn a route with a known Destination Sequence Number and let the route become invalid. Trigger a new route discovery. Observe that the RREQ carries the last known number.

### RFC3561-GEN-3

**The node sets the unknown sequence number flag (U) in the RREQ when it knows no destination sequence number.**

> "If
> no sequence number is known, the unknown sequence number flag MUST be
> set." — §6.3, `rfc3561.txt:750-752`

- Strength: must. Class: wire.
- Check idea: Trigger a route discovery for a destination that the node never heard of. Observe that the U flag of the RREQ is set.

### RFC3561-GEN-4

**The node puts its own sequence number, incremented before the insertion, into the Originator Sequence Number field of the RREQ.**

> "The Originator Sequence Number in the RREQ message is the
> node's own sequence number, which is incremented prior to insertion
> in a RREQ." — §6.3, `rfc3561.txt:752-754`

- Strength: description. Class: wire.
- Check idea: Let the node originate two RREQs one after the other. Observe that the Originator Sequence Number of the second RREQ is larger than that of the first.

### RFC3561-GEN-5

**The node increments the RREQ ID by one from the last RREQ ID that it used.**

> "The RREQ ID field is incremented by one
> from the last RREQ ID used by the current node." — §6.3, `rfc3561.txt:754-755`

- Strength: description. Class: wire.
- Check idea: Let the node originate RREQs for two different destinations. Observe that the RREQ ID of the second RREQ is the RREQ ID of the first RREQ plus one.

### RFC3561-GEN-6

**The node keeps one RREQ ID only, for all destinations.**

> "Each node maintains only one RREQ
> ID." — §6.3, `rfc3561.txt:755-756`

- Strength: description. Class: internal.
- Check idea: Let the node originate RREQs for two different destinations in turn. Observe one single sequence of RREQ ID values, not one sequence for each destination.

### RFC3561-GEN-7

**The node sets the Hop Count field of the RREQ that it originates to zero.**

> "The Hop Count field is set to zero." — §6.3, `rfc3561.txt:756`

- Strength: description. Class: wire.
- Check idea: Capture the RREQ that the originating node broadcasts. Observe that the Hop Count is 0.

### RFC3561-GEN-8

**Before it broadcasts a RREQ, the originating node buffers the RREQ ID and its own address for PATH_DISCOVERY_TIME.**

> "Before broadcasting the RREQ, the originating node buffers the RREQ
> ID and the Originator IP address (its own address) of the RREQ for
> PATH_DISCOVERY_TIME." — §6.3, `rfc3561.txt:758-760`

- Strength: description. Class: internal.
- Check idea: Let the originating node send a RREQ. Let a neighbor rebroadcast it back to the originating node within PATH_DISCOVERY_TIME. Observe that the originating node does not process or forward it.

### RFC3561-GEN-9

**The originating node does not reprocess or re-forward a RREQ that it receives again from its neighbors.**

> "In this way, when the node receives the packet
> again from its neighbors, it will not reprocess and re-forward the
> packet." — §6.3, `rfc3561.txt:760-762`

- Strength: description. Class: wire.
- Check idea: Let a neighbor rebroadcast the RREQ of the originating node back to it. Observe that the originating node sends no RREP and no RREQ for it.

### RFC3561-GEN-10

**An intermediate node that generates a RREP should also notify the destination of a route back to the originating node.**

> "any generation of a RREP by an intermediate node (as in
> section 6.6) for delivery to the originating node SHOULD be
> accompanied by some action that notifies the destination about a
> route back to the originating node." — §6.3, `rfc3561.txt:769-772`

- Strength: should. Class: wire.
- Check idea: Let an intermediate node with a valid route answer a RREQ. Observe that the destination node learns a route back to the originating node, for example from a gratuitous RREP.

### RFC3561-GEN-11

**The originating node selects the notification of the destination by setting the G flag in the RREQ.**

> "The originating node selects
> this mode of operation in the intermediate nodes by setting the 'G'
> flag." — §6.3, `rfc3561.txt:772-774`

- Strength: description. Class: wire.
- Check idea: Let the originating node request a route in a case where the destination needs a route back. Observe that the G flag of the RREQ is set.

### RFC3561-GEN-12

**A node originates no more than RREQ_RATELIMIT RREQ messages per second.**

> "A node SHOULD NOT originate more than RREQ_RATELIMIT RREQ messages
> per second." — §6.3, `rfc3561.txt:777-778`

- Strength: should not. Class: wire.
- Check idea: Make the node need routes to many different destinations at the same time. Count the RREQs that it originates in each second. Observe that the count stays at or below RREQ_RATELIMIT.

### RFC3561-GEN-13

**After a RREQ, a node waits NET_TRAVERSAL_TIME for a RREP and may then broadcast another RREQ, up to RREQ_RETRIES times at the maximum TTL.**

> "If a route is not received within
> NET_TRAVERSAL_TIME milliseconds, the node MAY try again to discover a
> route by broadcasting another RREQ, up to a maximum of RREQ_RETRIES" — §6.3, `rfc3561.txt:780-782`; "times at the maximum TTL value." — §6.3, `rfc3561.txt:791`

- Strength: may. Class: wire.
- Check idea: Let a RREQ get no reply. Observe a new RREQ after the waiting time. Observe that the node sends at most RREQ_RETRIES RREQs at the maximum TTL.

### RFC3561-GEN-14

**Each new attempt increments and updates the RREQ ID.**

> "Each new attempt MUST increment and
> update the RREQ ID." — §6.3, `rfc3561.txt:791-792`

- Strength: must. Class: wire.
- Check idea: Let a RREQ get no reply. Observe that each retry RREQ has an RREQ ID larger than the one before.

### RFC3561-GEN-15

**For each attempt, the node sets the TTL of the IP header as section 6.4 says.**

> "For each attempt, the TTL field of the IP header
> is set according to the mechanism specified in section 6.4, in order
> to enable control over how far the RREQ is disseminated for the each
> retry." — §6.3, `rfc3561.txt:792-795`

- Strength: description. Class: wire.
- Check idea: Let a RREQ get no reply. Observe the IP TTL of each retry and compare it with the expanding ring search values.

### RFC3561-GEN-16

**Data packets that wait for a route should be buffered.**

> "Data packets waiting for a route (i.e., waiting for a RREP after a
> RREQ has been sent) SHOULD be buffered." — §6.3, `rfc3561.txt:797-798`

- Strength: should. Class: end-to-end.
- Check idea: Send data packets to a destination without a route. Let the RREP arrive. Observe that the packets reach the destination after the route is set.

### RFC3561-GEN-17

**The buffer of the data packets that wait for a route works first-in, first-out.**

> "The buffering SHOULD be
> "first-in, first-out" (FIFO)." — §6.3, `rfc3561.txt:798-799`

- Strength: should. Class: end-to-end.
- Check idea: Send several numbered data packets to a destination without a route. Let the RREP arrive. Observe that the packets arrive in the order of sending.

### RFC3561-GEN-18

**After RREQ_RETRIES attempts at the maximum TTL without a RREP, the node drops the buffered data packets for the destination.**

> "If a route discovery has been
> attempted RREQ_RETRIES times at the maximum TTL without receiving any
> RREP, all data packets destined for the corresponding destination
> SHOULD be dropped from the buffer" — §6.3, `rfc3561.txt:799-802`

- Strength: should. Class: end-to-end.
- Check idea: Send data packets to an unreachable destination. Wait until all attempts end. Observe that none of the packets arrive and that the node holds no buffered packet for the destination.

### RFC3561-GEN-19

**After the last failed attempt, the node delivers a Destination Unreachable message to the application.**

> "and a Destination Unreachable
> message SHOULD be delivered to the application." — §6.3, `rfc3561.txt:802-803`

- Strength: should. Class: error-signal.
- Check idea: Send data packets to an unreachable destination. Wait until all attempts end. Observe a Destination Unreachable indication at the sending application.

### RFC3561-GEN-20

**Repeated attempts at route discovery for one destination use a binary exponential backoff.**

> "To reduce congestion in a network, repeated attempts by a source node
> at route discovery for a single destination MUST utilize a binary
> exponential backoff." — §6.3, `rfc3561.txt:805-807`

- Strength: must. Class: wire.
- Check idea: Let all RREQs of one discovery get no reply. Measure the time between the RREQs. Observe that the waiting time doubles with each attempt.

### RFC3561-GEN-21

**The source node waits NET_TRAVERSAL_TIME for a RREP after the first RREQ and sends a new RREQ if none arrives.**

> "The first time a source node broadcasts a RREQ,
> it waits NET_TRAVERSAL_TIME milliseconds for the reception of a RREP.
> If a RREP is not received within that time, the source node sends a
> new RREQ." — §6.3, `rfc3561.txt:807-810`

- Strength: description. Class: wire.
- Check idea: Let the first RREQ get no reply. Measure the time to the second RREQ. Observe that it equals NET_TRAVERSAL_TIME.

### RFC3561-GEN-22

**After the second RREQ, the source node waits 2 * NET_TRAVERSAL_TIME for the RREP.**

> "When calculating the time to wait for the RREP after
> sending the second RREQ, the source node MUST use a binary
> exponential backoff.  Hence, the waiting time for the RREP
> corresponding to the second RREQ is 2 * NET_TRAVERSAL_TIME
> milliseconds." — §6.3, `rfc3561.txt:810-814`

- Strength: must. Class: wire.
- Check idea: Let the first two RREQs get no reply. Measure the time from the second RREQ to the third. Observe that it equals 2 * NET_TRAVERSAL_TIME.

### RFC3561-GEN-23

**The source node may send another RREQ after the second wait, up to RREQ_RETRIES additional attempts after the first RREQ.**

> "If a RREP is not received within this time period,
> another RREQ may be sent, up to RREQ_RETRIES additional attempts
> after the first RREQ." — §6.3, `rfc3561.txt:814-816`

- Strength: may. Class: wire.
- Check idea: Let every RREQ get no reply. Count the RREQs of one discovery. Observe at most 1 + RREQ_RETRIES RREQs.

### RFC3561-GEN-24

**For each additional attempt, the node multiplies the time that it waits for the RREP by 2.**

> "For each additional attempt, the waiting time
> for the RREP is multiplied by 2, so that the time conforms to a
> binary exponential backoff." — §6.3, `rfc3561.txt:816-818`

- Strength: description. Class: wire.
- Check idea: Let every RREQ get no reply. Measure each interval between RREQs. Observe that each interval is twice the one before.

## DISS: Controlling dissemination of route requests

### RFC3561-DISS-1

**The originating node should use an expanding ring search to avoid network-wide dissemination of RREQs.**

> "To prevent unnecessary network-wide dissemination of RREQs, the
> originating node SHOULD use an expanding ring search technique." — §6.4, `rfc3561.txt:822-823`

- Strength: should. Class: wire.
- Check idea: Let the originating node discover a route to a destination that is near. Observe that the first RREQ has a small IP TTL and does not reach the whole network.

### RFC3561-DISS-2

**In an expanding ring search, the first RREQ has an IP TTL of TTL_START and the node waits RING_TRAVERSAL_TIME for a RREP.**

> "In
> an expanding ring search, the originating node initially uses a TTL =
> TTL_START in the RREQ packet IP header and sets the timeout for
> receiving a RREP to RING_TRAVERSAL_TIME milliseconds." — §6.4, `rfc3561.txt:823-826`

- Strength: description. Class: wire.
- Check idea: Start a route discovery. Observe that the IP TTL of the first RREQ is TTL_START. Let it get no reply and measure the time to the next RREQ.

### RFC3561-DISS-3

**The TTL_VALUE in the calculation of RING_TRAVERSAL_TIME is the value of the TTL field of the IP header.**

> "RING_TRAVERSAL_TIME is calculated as described in section 10.  The
> TTL_VALUE used in calculating RING_TRAVERSAL_TIME is set equal to the
> value of the TTL field in the IP header." — §6.4, `rfc3561.txt:827-829`

- Strength: description. Class: internal.
- Check idea: Let RREQs with different TTL values get no reply. Measure the waiting time after each. Observe that each time matches RING_TRAVERSAL_TIME for the TTL of that RREQ.

### RFC3561-DISS-4

**When a RREQ times out without a RREP, the originator broadcasts it again with the TTL incremented by TTL_INCREMENT.**

> "If the RREQ times out
> without a corresponding RREP, the originator broadcasts the RREQ
> again with the TTL incremented by TTL_INCREMENT." — §6.4, `rfc3561.txt:829-831`

- Strength: description. Class: wire.
- Check idea: Let the first RREQ get no reply. Observe that the next RREQ has an IP TTL that is TTL_INCREMENT larger.

### RFC3561-DISS-5

**The increase continues until the TTL reaches TTL_THRESHOLD; after that, each attempt uses a TTL of NET_DIAMETER.**

> "This continues
> until the TTL set in the RREQ reaches TTL_THRESHOLD, beyond which a
> TTL = NET_DIAMETER is used for each attempt." — §6.4, `rfc3561.txt:831-833`

- Strength: description. Class: wire.
- Check idea: Let all RREQs get no reply. Observe the IP TTL of each RREQ. Observe that it grows by TTL_INCREMENT to TTL_THRESHOLD and then equals NET_DIAMETER.

### RFC3561-DISS-6

**For each attempt in an expanding ring search, the timeout for the RREP is RING_TRAVERSAL_TIME.**

> "Each time, the timeout
> for receiving a RREP is RING_TRAVERSAL_TIME." — §6.4, `rfc3561.txt:833-834`

- Strength: description. Class: wire.
- Check idea: Let RREQs of a ring search get no reply. Measure the time between RREQs. Observe that each time equals RING_TRAVERSAL_TIME for the TTL of the earlier RREQ.

### RFC3561-DISS-7

**If TTL_START and TTL_INCREMENT both equal NET_DIAMETER, all retries traverse the entire network.**

> "When it is desired to
> have all retries traverse the entire ad hoc network, this can be
> achieved by configuring TTL_START and TTL_INCREMENT both to be the
> same value as NET_DIAMETER." — §6.4, `rfc3561.txt:834-837`

- Strength: description. Class: wire.
- Check idea: Set TTL_START and TTL_INCREMENT to NET_DIAMETER. Let all RREQs get no reply. Observe that every RREQ has an IP TTL of NET_DIAMETER.

### RFC3561-DISS-8

**The Hop Count of an invalid route table entry holds the last known hop count to the destination.**

> "The Hop Count stored in an invalid routing table entry indicates the
> last known hop count to that destination in the routing table." — §6.4, `rfc3561.txt:847-848`

- Strength: description. Class: internal.
- Check idea: Let a route with a known hop count become invalid. Observe that the invalid route table entry keeps that hop count.

### RFC3561-DISS-9

**When the node needs a new route to the same destination later, the first RREQ has an IP TTL of the stored Hop Count plus TTL_INCREMENT.**

> "When
> a new route to the same destination is required at a later time
> (e.g., upon route loss), the TTL in the RREQ IP header is initially
> set to the Hop Count plus TTL_INCREMENT." — §6.4, `rfc3561.txt:848-851`

- Strength: description. Class: wire.
- Check idea: Let a route with a known hop count become invalid. Trigger a new discovery. Observe that the IP TTL of the first RREQ is the Hop Count plus TTL_INCREMENT.

### RFC3561-DISS-10

**After each timeout, the TTL grows by TTL_INCREMENT until TTL_THRESHOLD; after that, the TTL is NET_DIAMETER.**

> "Thereafter, following each
> timeout the TTL is incremented by TTL_INCREMENT until TTL =
> TTL_THRESHOLD is reached.  Beyond this TTL = NET_DIAMETER is used." — §6.4, `rfc3561.txt:851-853`

- Strength: description. Class: wire.
- Check idea: Repeat the discovery from an invalid route and let all RREQs get no reply. Observe that the IP TTL grows by TTL_INCREMENT to TTL_THRESHOLD and then equals NET_DIAMETER.

### RFC3561-DISS-11

**Once the TTL equals NET_DIAMETER, the timeout for the RREP is NET_TRAVERSAL_TIME.**

> "Once TTL = NET_DIAMETER, the timeout for waiting for the RREP is set
> to NET_TRAVERSAL_TIME, as specified in section 6.3." — §6.4, `rfc3561.txt:853-855`

- Strength: description. Class: wire.
- Check idea: Let RREQs with a TTL of NET_DIAMETER get no reply. Measure the time between them. Observe that it is NET_TRAVERSAL_TIME (doubled by the backoff of each further attempt).

### RFC3561-DISS-12

**A node does not expunge an expired route table entry before current_time + DELETE_PERIOD.**

> "An expired routing table entry SHOULD NOT be expunged before
> (current_time + DELETE_PERIOD) (see section 6.11).  Otherwise, the
> soft state corresponding to the route (e.g., last known hop count)
> will be lost." — §6.4, `rfc3561.txt:857-860`

- Strength: should not. Class: internal.
- Check idea: Let a route expire. Observe that the route table entry stays, with its last known hop count, until DELETE_PERIOD after the expiry.

### RFC3561-DISS-13

**A node may configure a longer expunge time for route table entries.**

> "Furthermore, a longer routing table entry expunge time
> MAY be configured." — §6.4, `rfc3561.txt:860-861`

- Strength: may. Class: internal.
- Check idea: Configure an expunge time longer than DELETE_PERIOD. Let a route expire. Observe that the entry stays for the longer time.

### RFC3561-DISS-14

**A node does not expunge a route table entry that waits for a RREP before current_time + 2 * NET_TRAVERSAL_TIME.**

> "Any routing table entry waiting for a RREP SHOULD
> NOT be expunged before (current_time + 2 * NET_TRAVERSAL_TIME)." — §6.4, `rfc3561.txt:861-862`

- Strength: should not. Class: internal.
- Check idea: Start a route discovery for a destination with an expired entry. Observe that the entry stays at least 2 * NET_TRAVERSAL_TIME after the start.

## FWD: Processing and forwarding route requests

### RFC3561-FWD-1

**When a node receives a RREQ, it first creates or updates a route to the previous hop without a valid sequence number.**

> "When a node receives a RREQ, it first creates or updates a route to
> the previous hop without a valid sequence number (see section 6.2)" — §6.5, `rfc3561.txt:866-867`

- Strength: description. Class: internal.
- Check idea: Send a RREQ to a node from a neighbor that the node does not know. Observe that the node has a route to that neighbor, and that the route has no valid sequence number.

### RFC3561-FWD-2

**The node checks whether it received a RREQ with the same Originator IP Address and RREQ ID within at least the last PATH_DISCOVERY_TIME.**

> "then checks to determine whether it has received a RREQ with the same
> Originator IP Address and RREQ ID within at least the last
> PATH_DISCOVERY_TIME." — §6.5, `rfc3561.txt:868-870`

- Strength: description. Class: internal.
- Check idea: Send the same RREQ twice to a node, the second time within PATH_DISCOVERY_TIME. Observe that the node treats the second RREQ as a duplicate.

### RFC3561-FWD-3

**The node silently discards a RREQ that it has already received.**

> "If such a RREQ has been received, the node
> silently discards the newly received RREQ." — §6.5, `rfc3561.txt:870-872`

- Strength: description. Class: wire.
- Check idea: Send the same RREQ twice to a node within PATH_DISCOVERY_TIME. Observe that the node forwards or answers the first RREQ only.

### RFC3561-FWD-4

**The node increments the Hop Count of the RREQ by one.**

> "First, it first increments the hop count value in the RREQ by one, to
> account for the new hop through the intermediate node." — §6.5, `rfc3561.txt:874-875`

- Strength: description. Class: wire.
- Check idea: Send a RREQ with a known Hop Count to an intermediate node. Observe that the RREQ that the node forwards has a Hop Count larger by one.

### RFC3561-FWD-5

**The node searches for a reverse route to the Originator IP Address with longest-prefix matching.**

> "Then the node
> searches for a reverse route to the Originator IP Address (see
> section 6.2), using longest-prefix matching." — §6.5, `rfc3561.txt:875-877`

- Strength: description. Class: internal.
- Check idea: Give the node a route table with a route to a prefix that contains the Originator IP Address and a less specific route. Send a RREQ. Observe that the node uses the more specific route as the reverse route.

### RFC3561-FWD-6

**If needed, the node creates the reverse route, or updates it with the Originator Sequence Number of the RREQ.**

> "If need be, the route
> is created, or updated using the Originator Sequence Number from the
> RREQ in its routing table." — §6.5, `rfc3561.txt:877-879`

- Strength: description. Class: internal.
- Check idea: Send a RREQ from an originator that the node does not know. Observe a new reverse route. Send another RREQ with a larger Originator Sequence Number and observe the update.

### RFC3561-FWD-7

**When the node creates or updates the reverse route, it copies the Originator Sequence Number of the RREQ if that number is greater than the existing value.**

> "1. the Originator Sequence Number from the RREQ is compared to the
>    corresponding destination sequence number in the route table entry
>    and copied if greater than the existing value there" — §6.5, `rfc3561.txt:885-887`

- Strength: description. Class: internal.
- Check idea: Send a RREQ with a smaller Originator Sequence Number than the stored number. Observe that the stored number stays. Send one with a larger number and observe that the stored number changes to it.

### RFC3561-FWD-8

**The node sets the valid sequence number field of the reverse route to true.**

> "2. the valid sequence number field is set to true;" — §6.5, `rfc3561.txt:889`

- Strength: description. Class: internal.
- Check idea: Send a RREQ to a node. Observe that the reverse route to the originator has a valid sequence number.

### RFC3561-FWD-9

**The next hop of the reverse route is the node from which the node received the RREQ.**

> "3. the next hop in the routing table becomes the node from which the
>    RREQ was received (it is obtained from the source IP address in
>    the IP header and is often not equal to the Originator IP Address
>    field in the RREQ message);" — §6.5, `rfc3561.txt:891-894`

- Strength: description. Class: internal.
- Check idea: Send a RREQ through a neighbor that is not the originator. Observe that the next hop of the reverse route is the neighbor, taken from the source IP address.

### RFC3561-FWD-10

**The node copies the Hop Count of the RREQ message into the hop count of the reverse route.**

> "4. the hop count is copied from the Hop Count in the RREQ message;" — §6.5, `rfc3561.txt:903`

- Strength: description. Class: internal.
- Check idea: Send a RREQ with a known Hop Count to a node. Observe that the hop count of the reverse route equals the Hop Count of the RREQ.

### RFC3561-FWD-11

**Whenever a node receives a RREQ, it sets the Lifetime of the reverse route to the maximum of the existing Lifetime and MinimalLifetime.**

> "Whenever a RREQ message is received, the Lifetime of the reverse
> route entry for the Originator IP address is set to be the maximum of
> (ExistingLifetime, MinimalLifetime), where" — §6.5, `rfc3561.txt:905-907`; "MinimalLifetime =    (current time + 2*NET_TRAVERSAL_TIME -
>                            2*HopCount*NODE_TRAVERSAL_TIME)." — §6.5, `rfc3561.txt:909-910`

- Strength: description. Class: internal.
- Check idea: Send a RREQ to a node. Observe that the Lifetime of the reverse route is at least current time + 2*NET_TRAVERSAL_TIME - 2*HopCount*NODE_TRAVERSAL_TIME. Send a RREQ for a route with a longer existing Lifetime and observe that the Lifetime does not shrink.

### RFC3561-FWD-12

**The current node can use the reverse route to forward data packets like any other route.**

> "The current node can use the reverse route to forward data packets in
> the same way as for any other route in the routing table." — §6.5, `rfc3561.txt:912-913`

- Strength: description. Class: end-to-end.
- Check idea: Let a node receive a RREQ from an originator. Send a data packet from that node to the originator. Observe that the packet goes to the next hop of the reverse route.

### RFC3561-FWD-13

**If the node does not generate a RREP and the incoming IP TTL is larger than 1, it broadcasts the updated RREQ to 255.255.255.255 on each interface.**

> "If a node does not generate a RREP (following the processing rules in
> section 6.6), and if the incoming IP header has TTL larger than 1,
> the node updates and broadcasts the RREQ to address 255.255.255.255
> on each of its configured interfaces (see section 6.14)." — §6.5, `rfc3561.txt:915-918`

- Strength: description. Class: wire.
- Check idea: Send a RREQ with an IP TTL larger than 1 to a node that has no route. Observe a RREQ broadcast to 255.255.255.255 on each interface. Repeat with a TTL of 1 and observe no forwarded RREQ.

### RFC3561-FWD-14

**The node decreases the TTL of the IP header that it sends by one.**

> "To update
> the RREQ, the TTL or hop limit field in the outgoing IP header is
> decreased by one" — §6.5, `rfc3561.txt:918-920`

- Strength: description. Class: wire.
- Check idea: Send a RREQ with a known IP TTL to a node. Observe that the forwarded RREQ has an IP TTL smaller by one.

### RFC3561-FWD-15

**The node increments the Hop Count field of the forwarded RREQ by one.**

> "and the Hop Count field in the RREQ message is
> incremented by one, to account for the new hop through the
> intermediate node." — §6.5, `rfc3561.txt:920-922`

- Strength: description. Class: wire.
- Check idea: Send a RREQ with a known Hop Count to a node. Observe that the forwarded RREQ has a Hop Count larger by one than the received one.

### RFC3561-FWD-16

**The Destination Sequence Number of the forwarded RREQ is the maximum of the received value and the value that the node maintains.**

> "Lastly, the Destination Sequence number for the
> requested destination is set to the maximum of the corresponding
> value received in the RREQ message, and the destination sequence
> value currently maintained by the node for the requested destination." — §6.5, `rfc3561.txt:922-925`

- Strength: description. Class: wire.
- Check idea: Give the node a destination sequence number for a destination. Send RREQs with a smaller and a larger value. Observe that the forwarded RREQ carries the larger of the two in each case.

### RFC3561-FWD-17

**The forwarding node does not change its own destination sequence number, even if the received value is larger.**

> "However, the forwarding node MUST NOT modify its maintained value for
> the destination sequence number, even if the value received in the
> incoming RREQ is larger than the value currently maintained by the
> forwarding node." — §6.5, `rfc3561.txt:926-929`

- Strength: must not. Class: internal.
- Check idea: Send a RREQ with a larger Destination Sequence Number than the stored one. Observe that the route table entry keeps the old number after the node forwards the RREQ.

### RFC3561-FWD-18

**If the node generates a RREP, it discards the RREQ.**

> "Otherwise, if a node does generate a RREP, then the node discards the
> RREQ." — §6.5, `rfc3561.txt:931-932`

- Strength: description. Class: wire.
- Check idea: Send a RREQ for a destination to which the node has a route and can answer. Observe that the node sends a RREP and does not forward the RREQ.

### RFC3561-FWD-19

**The originating node sets the G flag in the RREQ if the destination is likely to need a route to the originating node.**

> "In order that
> the destination learn of routes to the originating node, the
> originating node SHOULD set the "gratuitous RREP" ('G') flag in the
> RREQ if for any reason the destination is likely to need a route to
> the originating node." — §6.5, `rfc3561.txt:938-942`

- Strength: should. Class: wire.
- Check idea: Let the originating node start a TCP session to a destination. Observe that the RREQ has the G flag set.

### RFC3561-FWD-20

**An intermediate node that returns a RREP for a RREQ with the G flag also unicasts a gratuitous RREP to the destination node.**

> "If, in response to a RREQ with the 'G' flag
> set, an intermediate node returns a RREP, it MUST also unicast a
> gratuitous RREP to the destination node (see section 6.6.3)." — §6.5, `rfc3561.txt:942-944`

- Strength: must. Class: wire.
- Check idea: Send a RREQ with the G flag set to an intermediate node that has a route. Observe a RREP to the originator and a unicast gratuitous RREP to the destination node.

## REPD: Generating route replies, the introduction and the destination

### RFC3561-REPD-1

**A node generates a RREP when it is itself the destination of the RREQ.**

> "A node generates a RREP if either:

> (i)       it is itself the destination, or" — §6.6, `rfc3561.txt:961-963`

- Strength: description. Class: wire.
- Check idea: Send a RREQ for the address of the node to the node. Observe that the node sends a RREP.

### RFC3561-REPD-2

**An intermediate node generates a RREP when it has an active route with a valid, fresh enough destination sequence number and the D flag is not set.**

> "(ii)      it has an active route to the destination, the destination
> sequence number in the node's existing route table entry
> for the destination is valid and greater than or equal to
> the Destination Sequence Number of the RREQ (comparison
> using signed 32-bit arithmetic), and the "destination only"
> ('D') flag is NOT set." — §6.6, `rfc3561.txt:965-970`

- Strength: description. Class: wire.
- Check idea: Give an intermediate node an active route with a valid sequence number at least equal to the one in a RREQ. Send the RREQ with the D flag clear. Observe a RREP from the intermediate node. Repeat with the D flag set and observe no RREP from it.

### RFC3561-REPD-3

**The node copies the Destination IP Address and the Originator Sequence Number from the RREQ into the RREP.**

> "When generating a RREP message, a node copies the Destination IP
> Address and the Originator Sequence Number from the RREQ message into
> the corresponding fields in the RREP message." — §6.6, `rfc3561.txt:972-974`

- Strength: description. Class: wire.
- Check idea: Send a RREQ that gets a RREP. Observe that the Destination IP Address and Originator Sequence Number of the RREP equal those of the RREQ.

### RFC3561-REPD-4

**The node unicasts the RREP to the next hop toward the originator of the RREQ, as the route table entry for the originator gives.**

> "Once created, the RREP is unicast to the next hop toward the
> originator of the RREQ, as indicated by the route table entry for
> that originator." — §6.6, `rfc3561.txt:980-982`

- Strength: description. Class: wire.
- Check idea: Send a RREQ through a chain of nodes. Observe that the RREP leaves the replying node as a unicast message to the neighbor on the reverse route.

### RFC3561-REPD-5

**Each node that forwards a RREP toward the originator increments the Hop Count field by one.**

> "As the RREP is forwarded back towards the node
> which originated the RREQ message, the Hop Count field is incremented
> by one at each hop.  Thus, when the RREP reaches the originator, the
> Hop Count represents the distance, in hops, of the destination from
> the originator." — §6.6, `rfc3561.txt:982-986`

- Strength: description. Class: wire.
- Check idea: Observe the same RREP on each hop of a path. Check that the Hop Count grows by one per hop. Check that the originator receives the hop distance to the destination.

### RFC3561-REPD-6

**The destination increments its own sequence number by one if the sequence number in the RREQ equals that incremented value.**

> "If the generating node is the destination itself, it MUST increment
> its own sequence number by one if the sequence number in the RREQ
> packet is equal to that incremented value." — §6.6.1, `rfc3561.txt:990-992`

- Strength: must. Class: internal.
- Check idea: Send a RREQ whose Destination Sequence Number equals the destination sequence number plus one. Observe that the Destination Sequence Number of the RREP is that incremented value.

### RFC3561-REPD-7

**In all other cases the destination does not change its sequence number before it generates the RREP.**

> "Otherwise, the
> destination does not change its sequence number before generating the
> RREP message." — §6.6.1, `rfc3561.txt:992-994`

- Strength: description. Class: internal.
- Check idea: Send a RREQ whose Destination Sequence Number is lower than or equal to the sequence number of the destination. Observe that the RREP carries the unchanged sequence number.

### RFC3561-REPD-8

**The destination puts its (perhaps incremented) sequence number into the Destination Sequence Number field of the RREP.**

> "The destination node places its (perhaps newly
> incremented) sequence number into the Destination Sequence Number
> field of the RREP" — §6.6.1, `rfc3561.txt:994-996`

- Strength: description. Class: wire.
- Check idea: Observe a RREP from the destination. Check that its Destination Sequence Number is the current sequence number of the destination.

### RFC3561-REPD-9

**The destination sets the Hop Count field of the RREP to zero.**

> "and enters the value zero in the Hop Count field
> of the RREP." — §6.6.1, `rfc3561.txt:996-997`

- Strength: description. Class: wire.
- Check idea: Observe a RREP that the destination itself sends. Check that the Hop Count is 0.

### RFC3561-REPD-10

**The destination copies MY_ROUTE_TIMEOUT into the Lifetime field of the RREP.**

> "The destination node copies the value MY_ROUTE_TIMEOUT (see section
> 10) into the Lifetime field of the RREP." — §6.6.1, `rfc3561.txt:999-1000`

- Strength: description. Class: wire.
- Check idea: Observe a RREP from the destination. Check that the Lifetime equals MY_ROUTE_TIMEOUT.

### RFC3561-REPD-11

**A node may set its own value of MY_ROUTE_TIMEOUT, within the limits of section 10.**

> "Each node MAY reconfigure
> its value for MY_ROUTE_TIMEOUT, within mild constraints (see section
> 10)." — §6.6.1, `rfc3561.txt:1000-1002`

- Strength: may. Class: internal.
- Check idea: Set a different MY_ROUTE_TIMEOUT in the destination. Observe that the Lifetime of its RREP has the new value.

## REPI: Route reply generation by an intermediate node

### RFC3561-REPI-1

**An intermediate node copies its known sequence number for the destination into the Destination Sequence Number field of the RREP.**

> "If the node generating the RREP is not the destination node, but
> instead is an intermediate hop along the path from the originator to
> the destination, it copies its known sequence number for the
> destination into the Destination Sequence Number field in the RREP
> message." — §6.6.2, `rfc3561.txt:1017-1021`

- Strength: description. Class: wire.
- Check idea: Let an intermediate node answer a RREQ from its own route. Check that the Destination Sequence Number of the RREP equals the sequence number in its route table entry.

### RFC3561-REPI-2

**The intermediate node adds the last hop of the RREQ to the precursor list of the forward route entry.**

> "The intermediate node updates the forward route entry by placing the
> last hop node (from which it received the RREQ, as indicated by the
> source IP address field in the IP header) into the precursor list for
> the forward route entry -- i.e., the entry for the Destination IP
> Address." — §6.6.2, `rfc3561.txt:1023-1027`

- Strength: description. Class: internal.
- Check idea: Let an intermediate node answer a RREQ. Break the forward route and observe that a RERR goes to the neighbor that sent the RREQ.

### RFC3561-REPI-3

**The intermediate node adds the next hop toward the destination to the precursor list of the reverse route entry.**

> "The intermediate node also updates its route table entry
> for the node originating the RREQ by placing the next hop towards the
> destination in the precursor list for the reverse route entry --
> i.e., the entry for the Originator IP Address field of the RREQ
> message data." — §6.6.2, `rfc3561.txt:1027-1031`

- Strength: description. Class: internal.
- Check idea: Let an intermediate node answer a RREQ. Break the reverse route and observe that a RERR goes to the next hop toward the destination.

### RFC3561-REPI-4

**The intermediate node puts its hop distance to the destination into the Hop Count field of the RREP.**

> "The intermediate node places its distance in hops from the
> destination (indicated by the hop count in the routing table) Count
> field in the RREP." — §6.6.2, `rfc3561.txt:1033-1035`

- Strength: description. Class: wire.
- Check idea: Let an intermediate node answer a RREQ. Check that the Hop Count of the RREP equals the hop count of its route table entry.

### RFC3561-REPI-5

**The intermediate node sets the Lifetime of the RREP to the expiration time of its route table entry minus the current time.**

> "The Lifetime field of the RREP is calculated by
> subtracting the current time from the expiration time in its route
> table entry." — §6.6.2, `rfc3561.txt:1035-1037`

- Strength: description. Class: wire.
- Check idea: Let an intermediate node answer a RREQ at a known time. Check that the Lifetime of the RREP equals the remaining time of the route.

## GRAT: Gratuitous RREPs

### RFC3561-GRAT-1

**A node that answers a RREQ with a RREP discards the RREQ.**

> "After a node receives a RREQ and responds with a RREP, it discards
> the RREQ." — §6.6.3, `rfc3561.txt:1041-1042`

- Strength: description. Class: wire.
- Check idea: Let an intermediate node answer a RREQ. Observe that it does not rebroadcast the RREQ.

### RFC3561-GRAT-2

**An intermediate node that answers a RREQ with the G flag set must also unicast a gratuitous RREP to the destination.**

> "If the RREQ has the 'G' flag set, and the intermediate
> node returns a RREP to the originating node, it MUST also unicast a
> gratuitous RREP to the destination node." — §6.6.3, `rfc3561.txt:1042-1044`

- Strength: must. Class: wire.
- Check idea: Send a RREQ with the G flag set to an intermediate node that has a route. Observe a RREP to the originator and a unicast RREP toward the destination.

### RFC3561-GRAT-3

**The Hop Count of the gratuitous RREP is the hop count in the route table entry for the originator.**

> "Hop Count                        The Hop Count as indicated in the
>                                   node's route table entry for the
>                                   originator" — §6.6.3, `rfc3561.txt:1048-1050`

- Strength: description. Class: wire.
- Check idea: Observe the gratuitous RREP. Check that its Hop Count equals the hop count to the originator in the route table of the sender.

### RFC3561-GRAT-4

**The Destination IP Address of the gratuitous RREP is the address of the node that originated the RREQ.**

> "Destination IP Address           The IP address of the node that
>                                   originated the RREQ" — §6.6.3, `rfc3561.txt:1052-1053`

- Strength: description. Class: wire.
- Check idea: Observe the gratuitous RREP. Check that its Destination IP Address is the address of the originator of the RREQ.

### RFC3561-GRAT-5

**The Destination Sequence Number of the gratuitous RREP is the Originator Sequence Number of the RREQ.**

> "Destination Sequence Number      The Originator Sequence Number from
>                                   the RREQ" — §6.6.3, `rfc3561.txt:1055-1056`

- Strength: description. Class: wire.
- Check idea: Observe the gratuitous RREP. Check that its Destination Sequence Number equals the Originator Sequence Number of the RREQ.

### RFC3561-GRAT-6

**The Originator IP Address of the gratuitous RREP is the address of the destination node in the RREQ.**

> "Originator IP Address            The IP address of the Destination
>                                   node in the RREQ" — §6.6.3, `rfc3561.txt:1058-1059`

- Strength: description. Class: wire.
- Check idea: Observe the gratuitous RREP. Check that its Originator IP Address is the Destination IP Address of the RREQ.

### RFC3561-GRAT-7

**The Lifetime of the gratuitous RREP is the remaining lifetime of the route toward the originator.**

> "Lifetime                         The remaining lifetime of the route
>                                   towards the originator of the RREQ,
>                                   as known by the intermediate node." — §6.6.3, `rfc3561.txt:1071-1073`

- Strength: description. Class: wire.
- Check idea: Observe the gratuitous RREP. Check that its Lifetime equals the remaining lifetime of the reverse route at the sender.

### RFC3561-GRAT-8

**The node sends the gratuitous RREP to the next hop toward the destination, as if the destination had sent a RREQ for the originator.**

> "The gratuitous RREP is then sent to the next hop along the path to
> the destination node, just as if the destination node had already
> issued a RREQ for the originating node and this RREP was produced in
> response to that (fictitious) RREQ." — §6.6.3, `rfc3561.txt:1075-1078`

- Strength: description. Class: wire.
- Check idea: Observe the gratuitous RREP. Check that it goes to the next hop of the route to the destination. Check that the destination installs a route to the originator.

### RFC3561-GRAT-9

**The RREP that goes to the originator is the same whether or not the G flag is set.**

> "The RREP that is sent to the
> originator of the RREQ is the same whether or not the 'G' bit is set." — §6.6.3, `rfc3561.txt:1078-1079`

- Strength: description. Class: wire.
- Check idea: Send two RREQs, one with the G flag set and one without. Check that the two RREPs to the originator have the same fields.

## RECV: Receiving and forwarding route replies

### RFC3561-RECV-1

**A node that receives a RREP searches for a route to the previous hop with longest-prefix matching.**

> "When a node receives a RREP message, it searches (using longest-
> prefix matching) for a route to the previous hop." — §6.7, `rfc3561.txt:1083-1084`

- Strength: description. Class: internal.
- Check idea: Send a RREP to a node from a neighbor. Check that the node uses its best matching route for that neighbor.

### RFC3561-RECV-2

**If the node has no route to the previous hop, it creates one without a valid sequence number.**

> "If needed, a route
> is created for the previous hop, but without a valid sequence number
> (see section 6.2)." — §6.7, `rfc3561.txt:1084-1086`

- Strength: description. Class: internal.
- Check idea: Send a RREP from a neighbor that has no route entry in the node. Check that the node can then send packets to the neighbor and that the entry has no valid sequence number.

### RFC3561-RECV-3

**The node increments the Hop Count of the RREP by one to get the New Hop Count.**

> "Next, the node then increments the hop count
> value in the RREP by one, to account for the new hop through the
> intermediate node.  Call this incremented value the "New Hop Count"." — §6.7, `rfc3561.txt:1086-1088`

- Strength: description. Class: internal.
- Check idea: Send a RREP with Hop Count n. Check that the new route has hop count n plus 1.

### RFC3561-RECV-4

**The node creates the forward route for the destination if it does not exist.**

> "Then the forward route for this destination is created if it does not
> already exist." — §6.7, `rfc3561.txt:1089-1090`

- Strength: description. Class: internal.
- Check idea: Send a RREP for a destination with no route entry. Check that the node can then forward packets to the destination.

### RFC3561-RECV-5

**If the forward route exists, the node compares the Destination Sequence Number of the RREP with its stored sequence number.**

> "Otherwise, the node compares the Destination Sequence
> Number in the message with its own stored destination sequence number
> for the Destination IP Address in the RREP message." — §6.7, `rfc3561.txt:1090-1092`

- Strength: description. Class: internal.
- Check idea: Send RREPs with higher, equal and lower sequence numbers for a known destination. Check that only the cases of RECV-6 to RECV-9 change the route.

### RFC3561-RECV-6

**The node updates the existing entry when its sequence number is marked invalid.**

> "Upon comparison,
> the existing entry is updated only in the following circumstances:

> (i)       the sequence number in the routing table is marked as
>           invalid in route table entry." — §6.7, `rfc3561.txt:1092-1096`

- Strength: description. Class: internal.
- Check idea: Give the node a route with an invalid sequence number. Send a RREP for it. Check that the node updates the route.

### RFC3561-RECV-7

**The node updates the existing entry when the RREP has a greater sequence number and the known value is valid.**

> "(ii)      the Destination Sequence Number in the RREP is greater than
>           the node's copy of the destination sequence number and the
>           known value is valid, or" — §6.7, `rfc3561.txt:1098-1100`

- Strength: description. Class: internal.
- Check idea: Send a RREP with a higher sequence number than the valid stored one. Check that the node takes the new route.

### RFC3561-RECV-8

**The node updates the existing entry when the sequence numbers are equal and the route is inactive.**

> "(iii)     the sequence numbers are the same, but the route is is
>           marked as inactive, or" — §6.7, `rfc3561.txt:1102-1103`

- Strength: description. Class: internal.
- Check idea: Make a route inactive. Send a RREP with the same sequence number. Check that the node makes the route active again with the new data.

### RFC3561-RECV-9

**The node updates the existing entry when the sequence numbers are equal and the New Hop Count is smaller.**

> "(iv)      the sequence numbers are the same, and the New Hop Count is
>           smaller than the hop count in route table entry." — §6.7, `rfc3561.txt:1105-1106`

- Strength: description. Class: internal.
- Check idea: Send a RREP with the same sequence number and a smaller New Hop Count. Check that the node takes the shorter route. Repeat with a larger New Hop Count and check that the route stays.

### RFC3561-RECV-10

**When the node creates or updates the route, it marks the route as active.**

> "If the route table entry to the destination is created or updated,
> then the following actions occur:

> -  the route is marked as active," — §6.7, `rfc3561.txt:1108-1111`

- Strength: description. Class: internal.
- Check idea: Send a RREP that creates or updates a route. Check that the node uses the route for data packets.

### RFC3561-RECV-11

**The node marks the destination sequence number as valid.**

> "-  the destination sequence number is marked as valid," — §6.7, `rfc3561.txt:1113`

- Strength: description. Class: internal.
- Check idea: Send a RREP that creates a route. Then send a RREP with a lower sequence number. Check that the node keeps the first route.

### RFC3561-RECV-12

**The node sets the next hop to the node from which it received the RREP.**

> "-  the next hop in the route entry is assigned to be the node from
>    which the RREP is received, which is indicated by the source IP
>    address field in the IP header," — §6.7, `rfc3561.txt:1115-1117`

- Strength: description. Class: end-to-end.
- Check idea: Send a RREP from a neighbor. Check that data packets for the destination go to that neighbor.

### RFC3561-RECV-13

**The node sets the hop count to the New Hop Count.**

> "-  the hop count is set to the value of the New Hop Count," — §6.7, `rfc3561.txt:1127`

- Strength: description. Class: internal.
- Check idea: Send a RREP with Hop Count n. Check that the node later sends a RREP for this route with Hop Count n plus 1.

### RFC3561-RECV-14

**The node sets the expiry time to the current time plus the Lifetime of the RREP.**

> "-  the expiry time is set to the current time plus the value of the
>    Lifetime in the RREP message," — §6.7, `rfc3561.txt:1129-1130`

- Strength: description. Class: internal.
- Check idea: Send a RREP with a known Lifetime. Check that the node stops using the route after that time without traffic.

### RFC3561-RECV-15

**The node sets the destination sequence number to the Destination Sequence Number of the RREP.**

> "-  and the destination sequence number is the Destination Sequence
>    Number in the RREP message." — §6.7, `rfc3561.txt:1132-1133`

- Strength: description. Class: internal.
- Check idea: Send a RREP with a known sequence number. Check that a later RREP from the node for this destination carries that number.

### RFC3561-RECV-16

**The node can use the new route to forward data packets to the destination.**

> "The current node can subsequently use this route to forward data
> packets to the destination." — §6.7, `rfc3561.txt:1135-1136`

- Strength: description. Class: end-to-end.
- Check idea: Send a RREP that creates a route. Send data packets for the destination. Check that they go to the next hop of the route.

### RFC3561-RECV-17

**A node that is not the originator forwards the RREP toward the originator when it created or updated the forward route.**

> "If the current node is not the node indicated by the Originator IP
> Address in the RREP message AND a forward route has been created or
> updated as described above, the node consults its route table entry
> for the originating node to determine the next hop for the RREP
> packet, and then forwards the RREP towards the originator using the
> information in that route table entry." — §6.7, `rfc3561.txt:1138-1143`

- Strength: description. Class: wire.
- Check idea: Send a RREP that updates the route to an intermediate node. Observe that it forwards the RREP to the next hop toward the originator. Send a RREP that does not update the route and observe no forwarded RREP.

### RFC3561-RECV-18

**A node that forwards a RREP over a link that is likely to have errors or be unidirectional should set the A flag.**

> "If a node forwards a RREP
> over a link that is likely to have errors or be unidirectional, the
> node SHOULD set the 'A' flag to require that the recipient of the
> RREP acknowledge receipt of the RREP by sending a RREP-ACK message
> back (see section 6.8)." — §6.7, `rfc3561.txt:1143-1147`

- Strength: should. Class: wire.
- Check idea: Make a link error prone or unidirectional. Forward a RREP over it. Observe the A flag set and a RREP-ACK from the recipient.

### RFC3561-RECV-19

**When a node transmits a RREP, it adds the next hop of the RREP to the precursor list of the route to the destination.**

> "When any node transmits a RREP, the precursor list for the
> corresponding destination node is updated by adding to it the next
> hop node to which the RREP is forwarded." — §6.7, `rfc3561.txt:1149-1151`

- Strength: description. Class: internal.
- Check idea: Let a node forward a RREP. Break the route to the destination. Observe that a RERR goes to the node to which the RREP was forwarded.

### RFC3561-RECV-20

**The reverse route used to forward a RREP gets a lifetime of at least the current time plus ACTIVE_ROUTE_TIMEOUT.**

> "Also, at each node the
> (reverse) route used to forward a RREP has its lifetime changed to be
> the maximum of (existing-lifetime, (current time +
> ACTIVE_ROUTE_TIMEOUT)." — §6.7, `rfc3561.txt:1151-1154`

- Strength: description. Class: internal.
- Check idea: Let a node forward a RREP over a reverse route that is about to expire. Check that the route lasts for ACTIVE_ROUTE_TIMEOUT more. Check that a longer existing lifetime stays.

### RFC3561-RECV-21

**The node adds the next hop toward the source to the precursor list of the next hop toward the destination.**

> "Finally, the precursor list for the next hop
> towards the destination is updated to contain the next hop towards
> the source." — §6.7, `rfc3561.txt:1154-1156`

- Strength: description. Class: internal.
- Check idea: Let a node forward a RREP. Break the link to the next hop toward the destination. Observe that a RERR goes to the next hop toward the source.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 to §4 (the introduction, the overview, the terms and the applicability statement), §6.8 (unidirectional links, level 3), §6.9 and §6.10 (Hello messages and local connectivity, level 4), §6.12 (local repair, level 5), §6.13 (actions after reboot, level 5), §6.14 (interfaces, level 5), §7 (aggregated networks, level 5), §8 (other networks, level 5), §9 (extensions), §10 (the configuration parameters), and §11 to §18 (security, IANA, IPv6, acknowledgements, references and the addresses).

**Parts of the in-scope sections that state no behavior of a node**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc3561.txt:343-345`: section headings.
- `rfc3561.txt:347-361`, `rfc3561.txt:423-435`, `rfc3561.txt:513-525`, `rfc3561.txt:575-579`: ASCII diagrams of the messages. The fields are cataloged from the text that describes them.
- `rfc3561.txt:363-364`, `rfc3561.txt:437-438`, `rfc3561.txt:527-528`: sentences that only introduce the list of fields.
- `rfc3561.txt:552-554`: cross-reference to sections 6.2 and 6.11 with no rule of its own.
- `rfc3561.txt:571-573`: "This is typically done when there is danger of unidirectional links ..." is rationale.
- `rfc3561.txt:389-398`, `rfc3561.txt:420`, `rfc3561.txt:448-454`, `rfc3561.txt:494-510`, `rfc3561.txt:555-566`, `rfc3561.txt:574`, `rfc3561.txt:580`, `rfc3561.txt:582`, `rfc3561.txt:584`: blank lines, page footers, form feeds and page headers.
- `rfc3561.txt:585-589`: the section title and the statement of what the section describes, no rule of its own.
- `rfc3561.txt:596`: the heading of §6.1.
- `rfc3561.txt:614-622`, `rfc3561.txt:667-678`, `rfc3561.txt:726-734`, `rfc3561.txt:1342-1350`, `rfc3561.txt:1398-1406`: page footers, form feeds, page headers and blank lines.
- `rfc3561.txt:639-641`: the sentence "This is in contrast to the manner in which the result of comparing two AODV sequence numbers is to be treated (see below)." This is a pointer to the comparison rule, which is SEQ-12.
- `rfc3561.txt:690`: the heading of §6.2.
- `rfc3561.txt:1301`: the heading of §6.11.
- `rfc3561.txt:1396-1397`: "The determination of DELETE_PERIOD is discussed in Section 10." This is a pointer with no rule.
- `rfc3561.txt:742-743`: the section heading and a blank line.
- `rfc3561.txt:745-747`: the sentence on when the need for a route arises. It repeats the condition of entry GEN-1 and adds no rule.
- `rfc3561.txt:764-769`: the explanation of why bidirectional communication needs a route back. It is rationale. The rule that follows is in GEN-10.
- `rfc3561.txt:774-775`: the pointer to section 6.6.3. It states no rule.
- `rfc3561.txt:778-780`: the sentence that a node waits for a RREP "or other control message" after a broadcast. It is covered by the waiting rule of GEN-13 and GEN-21.
- `rfc3561.txt:783-790`: blank lines, the page footer, the form feed and the page header.
- `rfc3561.txt:838-846`: blank lines, the page footer, the form feed and the page header.
- `rfc3561.txt:872`: the sentence "The rest of this subsection describes actions taken for RREQs that are not discarded." It is a statement of scope.
- `rfc3561.txt:879-883`: the reason for the reverse route and the introduction of the list of actions. The actions are the entries FWD-7 to FWD-10.
- `rfc3561.txt:895-902`: blank lines, the page footer, the form feed and the page header.
- `rfc3561.txt:909`: the line of the formula that holds "MinimalLifetime =" is part of the entry FWD-11.
- `rfc3561.txt:932-938`: the note on intermediate nodes that answer every RREQ, and on the destination that may start its own route discovery. It is rationale. The rule that follows is in FWD-19.
- `rfc3561.txt:945-958`: blank lines, the page footer, the form feed and the page header.
- `rfc3561.txt:959-960`: section heading and blank line of §6.6.
- `rfc3561.txt:975-978`: pointer to sections 6.6.1 and 6.6.2; it states no rule beyond the entries of those sections.
- `rfc3561.txt:1004-1014`, `rfc3561.txt:1062-1070`, `rfc3561.txt:1118-1126`: blank lines, page footers, form feeds and page headers.
- `rfc3561.txt:988`, `rfc3561.txt:1015`, `rfc3561.txt:1039`, `rfc3561.txt:1081`: section headings of §6.6.1, §6.6.2, §6.6.3 and §6.7.
- `rfc3561.txt:1045-1047`, `rfc3561.txt:1057`, `rfc3561.txt:1060-1061`, `rfc3561.txt:1074`: introduction of the field table and blank lines; the fields are in GRAT-3 to GRAT-7.
