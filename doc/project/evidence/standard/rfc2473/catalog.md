# RFC 2473 (Generic Packet Tunneling in IPv6 Specification) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC2473-*` · **Stands on:** [standards.md](../../protocol/ipv6tunnel/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 2473, Generic Packet Tunneling in IPv6 Specification, of December 1998, the base document of the IPv6 tunnel. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc2473.txt`](../../../../../../standards/RFC/rfc2473.txt) — Generic Packet Tunneling in IPv6 Specification, December 1998. Downloaded 2026-09-23 from <https://www.rfc-editor.org/rfc/rfc2473.txt>.

The family of documents and the in-scope set are in [`standards.md`](../../protocol/ipv6tunnel/standards.md). The features these statements build are in [`features.md`](../../protocol/ipv6tunnel/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`ipv6tunnel/coverage.md`](../../model/ipv6tunnel/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc2473.txt:309-311` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the whole document, not only the sections of level 2: the document is short, and a later pass then needs no new extraction. Two agents drafted the entries in two line ranges, and the drafts were merged; the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC2473-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text.
- **Strength** — the word the document uses. RFC 2473 adopts the keywords of RFC 2119 (`rfc2473.txt:101-103`), but it writes them in lower case only. The entry records the word and says so, for example `must (lower case)`. The document writes "recommended" in lower case six times; RFC 2119 makes RECOMMENDED the same as SHOULD, so the entry records `should (lower case "recommended")`. Most rules of the document have no keyword: they are `description`. A step of a numbered procedure that states an action is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (fields of a header on a link, or the presence or absence of a packet), `end-to-end` (what a node accepts, forwards, delivers or discards, seen in what it sends or delivers afterwards), `error-signal` (an ICMPv6 or ICMPv4 error message), `internal` (state inside a node: a tunnel state variable, a configuration value), `encoding` (the exact bit layout, sizes and alignment).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC2473-INTRO-1](#rfc2473-intro-1) | A packet is encapsulated and carried as payload within an IPv6 packet. |
| [RFC2473-INTRO-2](#rfc2473-intro-2) | An intermediate node prepends IPv6 headers to selected original packets to control the forwarding path. |
| [RFC2473-TERM-1](#rfc2473-term-1) | The tunnel header holds the tunnel end-points as source and destination. |
| [RFC2473-TERM-2](#rfc2473-term-2) | The tunnel MTU is the Path MTU between the entry point and the exit point, minus the size of the tunnel header. |
| [RFC2473-TERM-3](#rfc2473-term-3) | The tunnel encapsulation limit is the maximum number of nested encapsulations of a packet. |
| [RFC2473-TUN-1](#rfc2473-tun-1) | The tunnel entry-point node encapsulates original packets from other nodes or from itself and forwards the tunnel packets through the tunnel. |
| [RFC2473-TUN-2](#rfc2473-tun-2) | The tunnel exit-point node decapsulates the tunnel packets and forwards the original packets towards their destinations. |
| [RFC2473-TUN-3](#rfc2473-tun-3) | The tunnel entry-point node is the source of the tunnel packets, and the tunnel exit-point node is their destination. |
| [RFC2473-TUN-4](#rfc2473-tun-4) | The mechanisms of the tunnel also apply to exit-point nodes with anycast or multicast addresses. |
| [RFC2473-TUN-5](#rfc2473-tun-5) | An IPv6 tunnel carries tunnel packets in one direction only. |
| [RFC2473-TUN-6](#rfc2473-tun-6) | Two tunnels in opposite directions give bi-directional tunneling. |
| [RFC2473-ENC-1](#rfc2473-enc-1) | Encapsulation prepends an IPv6 header and, optionally, IPv6 extension headers to the original packet. |
| [RFC2473-ENC-2](#rfc2473-enc-2) | The tunnel entry-point node encapsulates an original packet when it forwards the packet onto the tunnel. |
| [RFC2473-ENC-3](#rfc2473-enc-3) | The tunnel entry-point node processes the original packet according to the forwarding rules of its protocol. |
| [RFC2473-ENC-4](#rfc2473-enc-4) | For an IPv6 original packet, the entry point decrements the Hop Limit of the original header by one. |
| [RFC2473-ENC-5](#rfc2473-enc-5) | For an IPv4 original packet, the entry point decrements the TTL of the original header by one. |
| [RFC2473-ENC-6](#rfc2473-enc-6) | The entry point fills the source field of the tunnel IPv6 header with an IPv6 address of the tunnel entry-point node. |
| [RFC2473-ENC-7](#rfc2473-enc-7) | The entry point fills the destination field of the tunnel IPv6 header with an IPv6 address of the tunnel exit-point node. |
| [RFC2473-ENC-8](#rfc2473-enc-8) | The entry point sends the tunnel packet towards the tunnel exit-point node. |
| [RFC2473-ENC-9](#rfc2473-enc-9) | Tunnel extension headers should appear in the order that their defining specifications recommend. |
| [RFC2473-ENC-10](#rfc2473-enc-10) | A source of original packets and a tunnel entry-point node can be the same node. |
| [RFC2473-PROC-1](#rfc2473-proc-1) | An intermediate node of the tunnel processes the tunnel packets according to the IPv6 protocol. |
| [RFC2473-PROC-2](#rfc2473-proc-2) | Each receiving node in the tunnel processes a tunnel Hop by Hop Options extension header. |
| [RFC2473-PROC-3](#rfc2473-proc-3) | A tunnel Routing extension header names the intermediate processing nodes and controls the path of the tunnel packet. |
| [RFC2473-PROC-4](#rfc2473-proc-4) | The tunnel exit-point node processes a tunnel Destination Options extension header. |
| [RFC2473-DEC-1](#rfc2473-dec-1) | A node that gets an IPv6 packet for a tunnel exit-point address processes the tunnel headers in its IPv6 layer. |
| [RFC2473-DEC-2](#rfc2473-dec-2) | The node applies the strict left-to-right rule to the extension headers of the tunnel packet. |
| [RFC2473-DEC-3](#rfc2473-dec-3) | After the headers, the node hands control to the protocol engine named by the Next Header value of the last header. |
| [RFC2473-DEC-4](#rfc2473-dec-4) | If the Next Header value is a tunnel protocol value, the tunnel protocol engine discards the tunnel headers. |
| [RFC2473-DEC-5](#rfc2473-dec-5) | The tunnel protocol engine passes the original packet to the protocol that the Next Header value names. |
| [RFC2473-DEC-6](#rfc2473-dec-6) | If the Next Header value is the IPv6 tunnel protocol value, the node passes the original packet to its IPv6 layer. |
| [RFC2473-DEC-7](#rfc2473-dec-7) | The tunnel exit-point node and the destination node of the original packet can be the same node. |
| [RFC2473-ENG-1](#rfc2473-eng-1) | Tunnel packets from a link layer for this node go to decapsulation (path 1). |
| [RFC2473-ENG-2](#rfc2473-eng-2) | A node that discards one nested tunnel header decapsulates the remaining tunnel packet again (path 7). |
| [RFC2473-ENG-3](#rfc2473-eng-3) | The tunnel protocol engine passes the resulting original packets back to the IPv6 layer. |
| [RFC2473-ENG-4](#rfc2473-eng-4) | Tunnel packets from encapsulation go through the IPv6 layer to a link layer, towards the exit point (path 2). |
| [RFC2473-ENG-5](#rfc2473-eng-5) | Tunnel packets that undergo nested encapsulation go back through the IPv6 layer (path 8). |
| [RFC2473-ENG-6](#rfc2473-eng-6) | The tunnel link-layer input consists of original IPv6 packets that the node encapsulates. |
| [RFC2473-ENG-7](#rfc2473-eng-7) | An original packet that the node itself originates undergoes encapsulation (path 4). |
| [RFC2473-ENG-8](#rfc2473-eng-8) | An original packet from a link of a different node undergoes encapsulation (path 6). |
| [RFC2473-ENG-9](#rfc2473-eng-9) | A tunnel packet that the node gets from its own tunnel upper layer undergoes nested encapsulation (path 8). |
| [RFC2473-ENG-10](#rfc2473-eng-10) | The resulting tunnel packets go as tunnel upper-layer output through the IPv6 layer. |
| [RFC2473-ENG-11](#rfc2473-eng-11) | The tunnel link-layer output consists of the original IPv6 packets that result from decapsulation. |
| [RFC2473-ENG-12](#rfc2473-eng-12) | A decapsulated original packet for this node goes to an upper layer (path 3). |
| [RFC2473-ENG-13](#rfc2473-eng-13) | A decapsulated original packet for another node is transmitted on a link towards its destination (path 5). |
| [RFC2473-ENG-14](#rfc2473-eng-14) | A decapsulated nested tunnel packet undergoes another decapsulation (path 7). |
| [RFC2473-ENG-15](#rfc2473-eng-15) | The routing table decides whether a packet uses the IPv6 tunnel link. |
| [RFC2473-NEST-1](#rfc2473-nest-1) | Nested encapsulation is the encapsulation of a tunnel packet, when a hop of an IPv6 tunnel is a tunnel. |
| [RFC2473-NEST-2](#rfc2473-nest-2) | The entry point of an inner tunnel treats received tunnel packets as original packets and encapsulates them. |
| [RFC2473-NEST-3](#rfc2473-nest-3) | The resulting packets are tunnel packets for the inner tunnel and nested tunnel packets for the outer tunnel. |
| [RFC2473-NEST-4](#rfc2473-nest-4) | The maximum IPv6 packet size limits a tunnel IPv6 packet. |
| [RFC2473-NEST-5](#rfc2473-nest-5) | Each encapsulation adds the size of the tunnel IPv6 headers to the encapsulated packet. |
| [RFC2473-NEST-6](#rfc2473-nest-6) | Nested encapsulations can make a tunnel packet need fragmentation at a tunnel entry point. |
| [RFC2473-NEST-7](#rfc2473-nest-7) | Fragmentation of an already fragmented tunnel packet doubles the number of fragments. |
| [RFC2473-NEST-8](#rfc2473-nest-8) | The text recommends limiting nested encapsulation. |
| [RFC2473-NEST-9](#rfc2473-nest-9) | The Tunnel Encapsulation Limit option limits nested encapsulation. It is carried in a Destination Options extension header with the encapsulating IPv6 header. |
| [RFC2473-LIM-1](#rfc2473-lim-1) | A tunnel entry-point node may be configured to add a Tunnel Encapsulation Limit option to all packets that enter the tunnel. |
| [RFC2473-LIM-2](#rfc2473-lim-2) | A Destination Options header between the tunnel IPv6 header and the original IPv6 header carries the option. |
| [RFC2473-LIM-3](#rfc2473-lim-3) | Other extension headers may stand before or after the Destination Options header. |
| [RFC2473-LIM-4](#rfc2473-lim-4) | The option gives the number of further encapsulation levels that the packet may undergo, not counting the encapsulation that holds it. |
| [RFC2473-LIM-5](#rfc2473-lim-5) | A limit value of zero means that the packet may not enter another tunnel before it leaves the current tunnel. |
| [RFC2473-LIM-6](#rfc2473-lim-6) | The Option Type field of the option has the decimal value 4 (bits 00000100). |
| [RFC2473-LIM-7](#rfc2473-lim-7) | The two highest-order bits of the Option Type are 00, so a node that does not know the option skips it. |
| [RFC2473-LIM-8](#rfc2473-lim-8) | The third-highest-order bit of the Option Type is 0, so the option data does not change en route. |
| [RFC2473-LIM-9](#rfc2473-lim-9) | The Opt Data Len field has the value 1. |
| [RFC2473-LIM-10](#rfc2473-lim-10) | The Tun Encap Lim field is an 8-bit unsigned integer. It gives how many further levels of encapsulation are permitted. |
| [RFC2473-LIM-11](#rfc2473-lim-11) | Only tunnel entry-point nodes act on Tunnel Encapsulation Limit options. |
| [RFC2473-LIM-12](#rfc2473-lim-12) | A tunnel entry-point node runs the following procedure for every packet that enters a tunnel. |
| [RFC2473-LIM-13](#rfc2473-lim-13) | Step (a): The entry point looks in the packet for a Tunnel Encapsulation Limit option after its IPv6 header, in strict left-to-right order. |
| [RFC2473-LIM-14](#rfc2473-lim-14) | Step (a): The entry point stops the search at a Destination Options header with the option, at another IPv6 header, at a non-extension header, or at a header that it cannot parse. |
| [RFC2473-LIM-15](#rfc2473-lim-15) | The entry point examines a Destination Options header, although it is not the destination of the packet. |
| [RFC2473-LIM-16](#rfc2473-lim-16) | Step (b): If the option has the limit value zero, the entry point discards the packet. |
| [RFC2473-LIM-17](#rfc2473-lim-17) | Step (b): The entry point sends an ICMP Parameter Problem message to the source of the packet, the previous tunnel entry-point node. |
| [RFC2473-LIM-18](#rfc2473-lim-18) | Step (b): The Code field of the Parameter Problem message is zero, "erroneous header field encountered". |
| [RFC2473-LIM-19](#rfc2473-lim-19) | Step (b): The Pointer field of the Parameter Problem message points to the third octet of the option, the octet with the limit value. |
| [RFC2473-LIM-20](#rfc2473-lim-20) | Step (c): If the option has a non-zero limit value, the entry point adds another option to the encapsulating headers. |
| [RFC2473-LIM-21](#rfc2473-lim-21) | Step (c): The limit value of the added option is one less than the limit value of the packet. |
| [RFC2473-LIM-22](#rfc2473-lim-22) | Step (d): If the packet has no option and the tunnel has a configured limit, the entry point adds an option. |
| [RFC2473-LIM-23](#rfc2473-lim-23) | Step (d): The limit value of the added option is the configured limit. |
| [RFC2473-LIM-24](#rfc2473-lim-24) | Step (e): If the packet has no option and the tunnel has no configured limit, the entry point adds no option. |
| [RFC2473-LIM-25](#rfc2473-lim-25) | The exit-point node removes an option that the entry point added, as part of decapsulation. |
| [RFC2473-LIM-26](#rfc2473-lim-26) | Two cases of encapsulation should be avoided: loopback encapsulation and routing-loop nested encapsulation. |
| [RFC2473-LOOP-1](#rfc2473-loop-1) | A node must avoid loopback encapsulation. |
| [RFC2473-LOOP-2](#rfc2473-loop-2) | An implementation checks for, and rejects, a tunnel configuration with entry-point and exit-point addresses on the same node. |
| [RFC2473-LOOP-3](#rfc2473-loop-3) | The encapsulating engine rejects a packet whose entry-point and exit-point address pair equals its source and destination address pair. |
| [RFC2473-LOOP-4](#rfc2473-loop-4) | Two mechanisms used together control the maximum number of hops of a packet through tunnels. |
| [RFC2473-LOOP-5](#rfc2473-loop-5) | Mechanism (a): The Hop Limit of the original packet decreases at each forwarding operation, including each encapsulation. |
| [RFC2473-LOOP-6](#rfc2473-loop-6) | Mechanism (a): Nested encapsulations of the original packet do not decrease its Hop Limit. |
| [RFC2473-LOOP-7](#rfc2473-loop-7) | Mechanism (b): The tunnel encapsulation limit of the packet decreases at each nested encapsulation. |
| [RFC2473-HDR-1](#rfc2473-hdr-1) | The tunnel entry-point node fills out a tunnel IPv6 main header for each original packet that it encapsulates. |
| [RFC2473-HDR-2](#rfc2473-hdr-2) | The Version field of the tunnel IPv6 header holds the value 6. |
| [RFC2473-HDR-3](#rfc2473-hdr-3) | The tunnel entry-point node sets the Traffic Class of the tunnel IPv6 header to that of the original packet or to a pre-configured value. |
| [RFC2473-HDR-4](#rfc2473-hdr-4) | The tunnel entry-point node can set the Flow Label of the tunnel IPv6 header to a pre-configured value, typically zero. |
| [RFC2473-HDR-5](#rfc2473-hdr-5) | The Payload Length of the tunnel IPv6 header is the original packet length plus the length of the prepended extension headers. |
| [RFC2473-HDR-6](#rfc2473-hdr-6) | The Next Header field of the tunnel IPv6 header holds the protocol number of the packet that follows, as the Assigned Numbers list gives it. |
| [RFC2473-HDR-7](#rfc2473-hdr-7) | For an IPv6 original packet with no tunnel extension headers, the Next Header field of the tunnel IPv6 header is 41. |
| [RFC2473-HDR-8](#rfc2473-hdr-8) | If a Hop-by-Hop Options header follows the tunnel IPv6 header, the Next Header field of the tunnel IPv6 header is 0. |
| [RFC2473-HDR-9](#rfc2473-hdr-9) | If a Destination Options header follows the tunnel IPv6 header, the Next Header field of the tunnel IPv6 header is 60. |
| [RFC2473-HDR-10](#rfc2473-hdr-10) | The tunnel entry-point node sets the Hop Limit of the tunnel IPv6 header to a pre-configured value. |
| [RFC2473-HDR-11](#rfc2473-hdr-11) | The default Hop Limit of the tunnel IPv6 header is the advertised hop limit for a host and the default IPv6 Hop Limit (64) for a router. |
| [RFC2473-HDR-12](#rfc2473-hdr-12) | The Source Address of the tunnel IPv6 header is an address of the outgoing interface, configured as the tunnel entry-point node address. |
| [RFC2473-HDR-13](#rfc2473-hdr-13) | The Destination Address of the tunnel IPv6 header is the address of the tunnel exit-point node, configured as the tunnel exit-point node address. |
| [RFC2473-EXT-1](#rfc2473-ext-1) | A tunnel entry-point node may append extension headers to the tunnel IPv6 main header, as its configuration says. |
| [RFC2473-EXT-2](#rfc2473-ext-2) | A tunnel entry-point node that is configured to limit nested encapsulations includes a Destination Options header with a Tunnel Encapsulation Limit option. |
| [RFC2473-EXT-3](#rfc2473-ext-3) | If the Tunnel Encapsulation Limit option is the only option, the Destination Options header has the format of the figure, with the option followed by a PadN option. |
| [RFC2473-EXT-4](#rfc2473-ext-4) | The Next Header field of the Destination Options header identifies the type of the original packet header; for an IPv6 original packet it is 41. |
| [RFC2473-EXT-5](#rfc2473-ext-5) | The Hdr Ext Len field of the Destination Options header is 0 if no other option is present. |
| [RFC2473-EXT-6](#rfc2473-ext-6) | The Option Type of the Tunnel Encapsulation Limit option is 4. |
| [RFC2473-EXT-7](#rfc2473-ext-7) | The Opt Data Len of the Tunnel Encapsulation Limit option is 1. |
| [RFC2473-EXT-8](#rfc2473-ext-8) | The Tun Encap Lim field is an 8-bit unsigned integer. |
| [RFC2473-EXT-9](#rfc2473-ext-9) | The PadN option that follows the Tunnel Encapsulation Limit option has Option Type 1, and aligns the header that follows. |
| [RFC2473-EXT-10](#rfc2473-ext-10) | The Opt Data Len of the PadN option is 1, one octet of option data. |
| [RFC2473-EXT-11](#rfc2473-ext-11) | The option data of the PadN option is one zero-valued octet. |
| [RFC2473-STATE-1](#rfc2473-state-1) | The tunnel entry-point node address is a valid IPv6 unicast address of the entry-point node. |
| [RFC2473-STATE-2](#rfc2473-state-2) | The validation of the tunnel entry-point node address at configuration time is recommended. |
| [RFC2473-STATE-3](#rfc2473-state-3) | The tunnel entry-point node copies its tunnel entry-point node address into the source address field of the tunnel IPv6 header. |
| [RFC2473-STATE-4](#rfc2473-state-4) | The tunnel exit-point node address is the destination address of the tunnel IPv6 header. |
| [RFC2473-STATE-5](#rfc2473-state-5) | The tunnel entry-point node copies the tunnel exit-point node address into the destination address field of the tunnel IPv6 header. |
| [RFC2473-STATE-6](#rfc2473-state-6) | The configuration of the entry-point and exit-point addresses is not subject to IPv6 Autoconfiguration or Neighbor Discovery. |
| [RFC2473-STATE-7](#rfc2473-state-7) | The tunnel entry-point node sets the hop limit of the tunnel packet independently of the hop limit of the original header. |
| [RFC2473-STATE-8](#rfc2473-state-8) | The tunnel hides the number of IPv6 hops of the tunnel from the original packets. |
| [RFC2473-STATE-9](#rfc2473-state-9) | The configured tunnel hop limit should be high enough to reach the exit-point node and low enough for a quick expiry in a routing loop. |
| [RFC2473-STATE-10](#rfc2473-state-10) | The default tunnel hop limit is the advertised hop limit for a host and the default IPv6 Hop Limit (64) for a router. |
| [RFC2473-STATE-11](#rfc2473-state-11) | The tunnel entry-point node copies the tunnel hop limit into the Hop Limit field of each tunnel IPv6 header. |
| [RFC2473-STATE-12](#rfc2473-state-12) | The default tunnel Traffic Class is zero. |
| [RFC2473-STATE-13](#rfc2473-state-13) | The configured tunnel Traffic Class says whether the tunnel entry-point node copies the Traffic Class from the original header or sets a pre-configured value. |
| [RFC2473-STATE-14](#rfc2473-state-14) | The default tunnel Flow Label is zero. |
| [RFC2473-STATE-15](#rfc2473-state-15) | The tunnel Flow Label is the value that the tunnel entry-point node sets in the Flow Label field of the tunnel header. |
| [RFC2473-STATE-16](#rfc2473-state-16) | The tunnel Encapsulation Limit says whether the tunnel entry-point node limits the number of encapsulations of the packets that start at that node. |
| [RFC2473-STATE-17](#rfc2473-state-17) | The Encapsulation Limit is the maximum number of additional encapsulations that the entry-point node permits for a packet. |
| [RFC2473-STATE-18](#rfc2473-state-18) | The recommended default value of the Encapsulation Limit is 4. |
| [RFC2473-STATE-19](#rfc2473-state-19) | An entry-point node that limits nested encapsulations prepends a Destination Options header with a Tunnel Encapsulation Limit option. |
| [RFC2473-STATE-20](#rfc2473-state-20) | The tunnel MTU is the Path MTU between the entry-point and exit-point nodes, minus the size of the tunnel headers. |
| [RFC2473-STATE-21](#rfc2473-state-21) | The tunnel entry-point node performs Path MTU discovery on the path to the tunnel exit-point node. |
| [RFC2473-STATE-22](#rfc2473-state-22) | The tunnel MTU of a nested tunnel is the tunnel MTU of the outer tunnel minus the size of the nested tunnel headers. |
| [RFC2473-SIZE-1](#rfc2473-size-1) | A tunnel IPv6 packet is an IPv6 packet that starts at the tunnel entry-point node. |
| [RFC2473-SIZE-2](#rfc2473-size-2) | A tunnel entry-point node must support the fragmentation of tunnel IPv6 packets. |
| [RFC2473-SIZE-3](#rfc2473-size-3) | A tunnel intermediate node does not fragment a tunnel packet that it forwards. |
| [RFC2473-SIZE-4](#rfc2473-size-4) | A tunnel exit-point node applies the strict left-to-right processing of the extension headers of a tunnel packet. |
| [RFC2473-SIZE-5](#rfc2473-size-5) | The tunnel exit-point node reassembles the fragments of a tunnel packet before it determines that an original packet is present. |
| [RFC2473-SIZE-6](#rfc2473-size-6) | An IPv6 original packet that is larger than the IPv6 minimum link MTU and exceeds the tunnel MTU is discarded by the tunnel entry-point node. |
| [RFC2473-SIZE-7](#rfc2473-size-7) | For that discarded IPv6 original packet, the tunnel entry-point node sends an ICMPv6 Packet Too Big message to the source address of the original packet. |
| [RFC2473-SIZE-8](#rfc2473-size-8) | The MTU field of that Packet Too Big message is the larger of the tunnel MTU and the IPv6 minimum link MTU. |
| [RFC2473-SIZE-9](#rfc2473-size-9) | A tunnel entry-point node encapsulates an IPv6 original packet that is not larger than the IPv6 minimum link MTU, even if it exceeds the tunnel MTU. |
| [RFC2473-SIZE-10](#rfc2473-size-10) | The tunnel entry-point node fragments the resulting tunnel packet into fragments that do not exceed the Path MTU to the tunnel exit-point. |
| [RFC2473-SIZE-11](#rfc2473-size-11) | For an IPv4 original packet with the DF bit set that exceeds the tunnel MTU, the tunnel entry-point node discards the packet and returns an ICMP message. |
| [RFC2473-SIZE-12](#rfc2473-size-12) | That ICMP message has type "unreachable" and code "packet too big". |
| [RFC2473-SIZE-13](#rfc2473-size-13) | The recommended MTU size field of that ICMP message is the tunnel MTU. |
| [RFC2473-SIZE-14](#rfc2473-size-14) | For an IPv4 original packet with the DF bit clear that exceeds the tunnel MTU, the tunnel entry-point node encapsulates the packet. |
| [RFC2473-SIZE-15](#rfc2473-size-15) | The tunnel entry-point node fragments the resulting tunnel packet into fragments that do not exceed the Path MTU to the tunnel exit-point. |
| [RFC2473-ERR-1](#rfc2473-err-1) | An error that a node detects while it processes an IPv6 packet is reported by an ICMP message to the source of the packet. |
| [RFC2473-ERR-2](#rfc2473-err-2) | A node that is not in any tunnel reports an error directly to the source of the original IPv6 packet. |
| [RFC2473-ERR-3](#rfc2473-err-3) | An error that a node inside a tunnel detects is reported to the source of the tunnel packet, the tunnel entry-point node. |
| [RFC2473-ERR-4](#rfc2473-err-4) | The ICMP message to the tunnel entry-point node has the tunnel IPv6 packet, which holds the original packet, as ICMP payload. |
| [RFC2473-ERR-5](#rfc2473-err-5) | Problems with the tunnel header and problems with the tunnel packet are both reported to the tunnel entry-point node. |
| [RFC2473-ERR-6](#rfc2473-err-6) | If a tunnel packet problem comes from a problem with the original packet, the problem is also reported to the source of the original packet. |
| [RFC2473-ERR-7](#rfc2473-err-7) | The tunnel entry-point node relays the ICMP message from inside the tunnel to the source of the original IPv6 packet. |
| [RFC2473-ERR-8](#rfc2473-err-8) | The IPv6 layer of the tunnel entry-point node passes the ICMP message from inside the tunnel to the ICMPv6 input. |
| [RFC2473-ERR-9](#rfc2473-err-9) | The ICMPv6 input generates an internal error code from the ICMP type and code. |
| [RFC2473-ERR-10](#rfc2473-err-10) | The internal error code and the ICMPv6 payload pass to the tunnel error input of the upper layer. |
| [RFC2473-ERR-11](#rfc2473-err-11) | The tunnel error input decapsulates the tunnel IPv6 packet that is the ICMPv6 payload and obtains the original packet. |
| [RFC2473-ERR-12](#rfc2473-err-12) | The tunnel error input passes the error code, the source address of the original packet and the original packet to the error report block of the protocol in the Next Header field. |
| [RFC2473-ERR-13](#rfc2473-err-13) | For an IPv6 original packet, the ICMPv6 error report builds an ICMP message with type and code from the internal error code and the original packet as payload. |
| [RFC2473-ERR-14](#rfc2473-err-14) | The ICMP message for an IPv6 original packet has the tunnel entry-point node address as source address and the source of the original packet as destination address. |
| [RFC2473-ERR-15](#rfc2473-err-15) | The tunnel entry-point node sends the ICMP message to the source node of the original IPv6 packet. |
| [RFC2473-ERR-16](#rfc2473-err-16) | For an IPv4 original packet, the ICMPv4 error report builds an ICMP message with type and code derived from the internal error code and the original packet as payload. |
| [RFC2473-ERR-17](#rfc2473-err-17) | The ICMP message for an IPv4 original packet has the tunnel entry-point node IPv4 address as source address and the IPv4 source of the original packet as destination address. |
| [RFC2473-ERR-18](#rfc2473-err-18) | The tunnel entry-point node sends the ICMP message to the source node of the original IPv4 packet. |
| [RFC2473-ICMP-1](#rfc2473-icmp-1) | A "hop limit exceeded" problem inside the tunnel is reported to the tunnel entry-point node. |
| [RFC2473-ICMP-2](#rfc2473-icmp-2) | The "hop limit exceeded" problem is also reported to the source of the original packet. |
| [RFC2473-ICMP-3](#rfc2473-icmp-3) | An "unreachable node" problem inside the tunnel is reported to the tunnel entry-point node. |
| [RFC2473-ICMP-4](#rfc2473-icmp-4) | The tunnel entry-point node should be reconfigured with a valid and active path between the entry-point and the exit-point of the tunnel. |
| [RFC2473-ICMP-5](#rfc2473-icmp-5) | The "unreachable node" problem is also reported to the source of the original packet. |
| [RFC2473-ICMP-6](#rfc2473-icmp-6) | A Parameter Problem message that points to a valid Tunnel Encapsulation Limit option with the value one shows that the tunnel packet exceeded the maximum number of encapsulations. |
| [RFC2473-ICMP-7](#rfc2473-icmp-7) | The "parameter problem" about the encapsulation limit is also reported to the source of the original packet. |
| [RFC2473-ICMP-8](#rfc2473-icmp-8) | The three problems are reported to the source of the original IPv6 packet as a generic "unreachable" problem caused by a "link problem". |
| [RFC2473-ICMP-9](#rfc2473-icmp-9) | A tunnel entry-point node that gets a Packet Too Big message uses it to set or adjust the tunnel MTU. |
| [RFC2473-ICMP-10](#rfc2473-icmp-10) | A tunnel entry-point node uses the Packet Too Big information to tell the source of an original packet the MTU size to use towards the entry-point node. |
| [RFC2473-ICMP-11](#rfc2473-icmp-11) | The tunnel entry-point node builds the ICMP and IPv6 headers of the message to the source of an IPv6 original packet. |
| [RFC2473-ICMP-12](#rfc2473-icmp-12) | The source address of that IPv6 packet is a valid unicast address of the outgoing interface. |
| [RFC2473-ICMP-13](#rfc2473-icmp-13) | The destination address of that IPv6 packet is copied from the source address of the original IPv6 header. |
| [RFC2473-ICMP-14](#rfc2473-icmp-14) | For hop limit exceeded, unreachable node, and a parameter problem on a zero Tun Encap Lim, the ICMPv6 type is 1, "unreachable node". |
| [RFC2473-ICMP-15](#rfc2473-icmp-15) | For the same three tunnel errors, the ICMPv6 code is 3, "address unreachable". |
| [RFC2473-ICMP-16](#rfc2473-icmp-16) | For a tunnel "packet too big" message, the ICMPv6 type is 2. |
| [RFC2473-ICMP-17](#rfc2473-icmp-17) | For a tunnel "packet too big" message, the ICMPv6 code is 0. |
| [RFC2473-ICMP-18](#rfc2473-icmp-18) | The MTU field of that message is the MTU field of the tunnel ICMP message minus the length of the tunnel headers. |
| [RFC2473-ICMP-19](#rfc2473-icmp-19) | The tunnel entry-point node sends a Packet Too Big message to the source of an IPv6 original packet only if the original packet is larger than the IPv6 minimum link MTU. |
| [RFC2473-ICMP-20](#rfc2473-icmp-20) | The tunnel entry-point node builds the ICMP and IPv4 headers of the message to the source of an IPv4 original packet. |
| [RFC2473-ICMP-21](#rfc2473-icmp-21) | The source address of that IPv4 packet is a valid unicast address of the outgoing interface. |
| [RFC2473-ICMP-22](#rfc2473-icmp-22) | The destination address of that IPv4 packet is copied from the source address of the original IPv4 header. |
| [RFC2473-ICMP-23](#rfc2473-icmp-23) | For hop limit exceeded, unreachable node, and a parameter problem on a zero Tun Encap Lim, the ICMPv4 type is 3, destination unreachable. |
| [RFC2473-ICMP-24](#rfc2473-icmp-24) | For the same three tunnel errors, the ICMPv4 code is 1, host unreachable. |
| [RFC2473-ICMP-25](#rfc2473-icmp-25) | For a tunnel "packet too big" message and an IPv4 original packet, the ICMPv4 type is 3, destination unreachable. |
| [RFC2473-ICMP-26](#rfc2473-icmp-26) | For that message, the ICMPv4 code is 4, packet too big. |
| [RFC2473-ICMP-27](#rfc2473-icmp-27) | The MTU field of that ICMPv4 message is the MTU field of the tunnel ICMP message minus the length of the tunnel headers. |
| [RFC2473-ICMP-28](#rfc2473-icmp-28) | The tunnel entry-point node sends a Packet Too Big message to the source of an IPv4 original packet if the DF bit of the original packet is set. |
| [RFC2473-ICMP-29](#rfc2473-icmp-29) | The inner tunnel entry-point node relays an ICMP error message from the inner tunnel to the outer tunnel entry-point node. |
| [RFC2473-ICMP-30](#rfc2473-icmp-30) | The outer tunnel entry-point node relays the ICMP message to the source of the original packet by the same mechanisms. |
| [RFC2473-SEC-1](#rfc2473-sec-1) | The entry-point node of a secure tunnel performs the security algorithms on the packet and prepends one or more security headers to the tunnel headers. |
| [RFC2473-SEC-2](#rfc2473-sec-2) | The exit-point node of a secure tunnel performs the security algorithms and processes the tunnel security headers as part of the tunnel headers processing. |
| [RFC2473-SEC-3](#rfc2473-sec-3) | The exit-point node discards the tunnel security headers with the rest of the tunnel headers after it completes the tunnel headers processing. |
| [RFC2473-SEC-4](#rfc2473-sec-4) | The security of the tunnel packets does not depend on, and does not interact with, the security of the original packets. |
| [RFC2473-SEC-5](#rfc2473-sec-5) | Each inner tunnel of nested tunnels may have its own security services, independent of the outer tunnels and of the end-to-end security. |
| [RFC2473-APP-1](#rfc2473-app-1) | A single tunnel entry-point node can avoid recursive encapsulation by checking that the packet to encapsulate does not start on the entry-point node. |

## INTRO: Introduction

### RFC2473-INTRO-1

**A packet is encapsulated and carried as payload within an IPv6 packet.**

> "This document specifies a method and generic mechanisms by which a
> packet is encapsulated and carried as payload within an IPv6 packet." — §1, `rfc2473.txt:85-86`

- Strength: description. Class: wire.
- Check idea: Give the tunnel entry-point node an original packet to tunnel. Observe that the tunnel packet carries the original packet as its payload.

### RFC2473-INTRO-2

**An intermediate node prepends IPv6 headers to selected original packets to control the forwarding path.**

> "A typical scenario for IPv6 tunneling is the case in which an
> intermediate node exerts explicit routing control by specifying
> particular forwarding paths for selected packets.  This control is
> achieved by prepending IPv6 headers to each of the selected original
> packets. These prepended headers identify the forwarding paths." — §1, `rfc2473.txt:91-95`

- Strength: description. Class: wire.
- Check idea: Select some original packets for a tunnel. Observe that each selected packet leaves with a prepended IPv6 header that names the forwarding path.

## TERM: Terminology

### RFC2473-TERM-1

**The tunnel header holds the tunnel end-points as source and destination.**

> "the header prepended to the original packet during
> encapsulation.  It specifies the tunnel end-points as source and
> destination." — §2, `rfc2473.txt:134-136`

- Strength: description. Class: wire.
- Check idea: Capture a tunnel packet. Check that the source address is the tunnel entry-point address and the destination address is the tunnel exit-point address.

### RFC2473-TERM-2

**The tunnel MTU is the Path MTU between the entry point and the exit point, minus the size of the tunnel header.**

> "the maximum size of a tunnel packet payload without requiring
> fragmentation, that is, the Path MTU between the tunnel entry-
> point and the tunnel exit-point nodes minus the size of the
> tunnel header." — §2, `rfc2473.txt:157-160`

- Strength: description. Class: internal.
- Check idea: Set a known Path MTU between the tunnel entry-point node and the tunnel exit-point node. Check that the tunnel MTU is smaller by the size of the tunnel header.

### RFC2473-TERM-3

**The tunnel encapsulation limit is the maximum number of nested encapsulations of a packet.**

> "tunnel encapsulation limit
> 
> the maximum number of nested encapsulations of a packet." — §2, `rfc2473.txt:200-202`

- Strength: description. Class: internal.
- Check idea: Configure a tunnel encapsulation limit. Check that a packet gets no more nested encapsulations than this number.

## TUN: IPv6 tunneling

### RFC2473-TUN-1

**The tunnel entry-point node encapsulates original packets from other nodes or from itself and forwards the tunnel packets through the tunnel.**

> "IPv6 nodes play specific roles.  One node encapsulates original
> packets received from other nodes or from itself and forwards the
> resulting tunnel packets through the tunnel.  The other node
> decapsulates the received tunnel packets and forwards the resulting" — §3, `rfc2473.txt:211-214`

- Strength: description. Class: wire.
- Check idea: Send original packets to the tunnel entry-point node from another node and from the node itself. Observe a tunnel packet on the tunnel for each one.

### RFC2473-TUN-2

**The tunnel exit-point node decapsulates the tunnel packets and forwards the original packets towards their destinations.**

> "resulting tunnel packets through the tunnel.  The other node
> decapsulates the received tunnel packets and forwards the resulting
> original packets towards their destinations, possibly itself. The" — §3, `rfc2473.txt:213-215`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet to the tunnel exit-point node. Observe that the original packet leaves the node towards its destination.

### RFC2473-TUN-3

**The tunnel entry-point node is the source of the tunnel packets, and the tunnel exit-point node is their destination.**

> "encapsulator node is called the tunnel entry-point node, and it is
> the source of the tunnel packets. The decapsulator node is called the
> tunnel exit-point, and it is the destination of the tunnel packets." — §3, `rfc2473.txt:216-218`

- Strength: description. Class: wire.
- Check idea: Capture a tunnel packet. Check that its source is the tunnel entry-point node and its destination is the tunnel exit-point node.

### RFC2473-TUN-4

**The mechanisms of the tunnel also apply to exit-point nodes with anycast or multicast addresses.**

> "point to point links". The mechanisms described herein apply also to
> tunnels in which the exit-point nodes are identified by other types
> of addresses, such as anycast or multicast.  These tunnels may look" — §3 (Note), `rfc2473.txt:234-236`

- Strength: description. Class: end-to-end.
- Check idea: Set the tunnel exit-point address to an anycast or a multicast address. Check that the tunnel entry-point node encapsulates packets to that address as it does for a unicast address.

### RFC2473-TUN-5

**An IPv6 tunnel carries tunnel packets in one direction only.**

> "An IPv6 tunnel is a unidirectional mechanism - tunnel packet flow
> takes place in one direction between the IPv6 tunnel entry-point and
> exit-point nodes (see Fig.1)." — §3, `rfc2473.txt:255-257`

- Strength: description. Class: wire.
- Check idea: Send original packets through one tunnel. Check that tunnel packets flow only from the tunnel entry-point node to the tunnel exit-point node.

### RFC2473-TUN-6

**Two tunnels in opposite directions give bi-directional tunneling.**

> "Bi-directional tunneling is achieved by merging two unidirectional
> mechanisms, that is, configuring two tunnels, each in opposite
> direction to the other - the entry-point node of one tunnel is the
> exit-point node of the other tunnel (see Fig.2)." — §3, `rfc2473.txt:287-290`

- Strength: description. Class: wire.
- Check idea: Configure two tunnels, where the entry-point node of one is the exit-point node of the other. Send original packets in both directions and check that each direction uses its own tunnel.

## ENC: IPv6 encapsulation

### RFC2473-ENC-1

**Encapsulation prepends an IPv6 header and, optionally, IPv6 extension headers to the original packet.**

> "IPv6 encapsulation consists of prepending to the original packet an
> IPv6 header and, optionally, a set of IPv6 extension headers (see
> Fig.3), which are collectively called tunnel IPv6 headers.  The" — §3.1, `rfc2473.txt:294-296`

- Strength: description. Class: wire.
- Check idea: Capture a tunnel packet. Check that an IPv6 header, and optionally extension headers, precede the original packet.

### RFC2473-ENC-2

**The tunnel entry-point node encapsulates an original packet when it forwards the packet onto the tunnel.**

> "Fig.3), which are collectively called tunnel IPv6 headers.  The
> encapsulation takes place in an IPv6 tunnel entry-point node, as the
> result of an original packet being forwarded onto the virtual link
> represented by the tunnel. The original packet is processed during" — §3.1, `rfc2473.txt:296-299`

- Strength: description. Class: wire.
- Check idea: Send an original packet whose route uses the tunnel. Observe a tunnel packet. Send one whose route does not use the tunnel and observe no encapsulation.

### RFC2473-ENC-3

**The tunnel entry-point node processes the original packet according to the forwarding rules of its protocol.**

> "represented by the tunnel. The original packet is processed during
> forwarding according to the forwarding rules of the protocol of that
> packet. For instance if the original packet is an:" — §3.1, `rfc2473.txt:299-301`

- Strength: description. Class: end-to-end.
- Check idea: Send original packets of both protocols into the tunnel. Check that the entry point applies the forwarding rules of each protocol to the original packet.

### RFC2473-ENC-4

**For an IPv6 original packet, the entry point decrements the Hop Limit of the original header by one.**

> "packet. For instance if the original packet is an:
> 
> (a)  IPv6 packet, the IPv6 original header hop limit is  decremented
> by one." — §3.1, `rfc2473.txt:301-304`

- Strength: description. Class: wire.
- Check idea: Send an IPv6 original packet with a known Hop Limit into the tunnel. Check that the Hop Limit of the encapsulated original header is one less.

### RFC2473-ENC-5

**For an IPv4 original packet, the entry point decrements the TTL of the original header by one.**

> "(b)  IPv4 packet, the IPv4 original header time to live field (TTL)
> is decremented by one." — §3.1, `rfc2473.txt:306-307`

- Strength: description. Class: wire.
- Check idea: Send an IPv4 original packet with a known TTL into the tunnel. Check that the TTL of the encapsulated original header is one less.

### RFC2473-ENC-6

**The entry point fills the source field of the tunnel IPv6 header with an IPv6 address of the tunnel entry-point node.**

> "At encapsulation, the source field of the tunnel IPv6 header is
> filled with an IPv6 address of the tunnel entry-point node, and the" — §3.1, `rfc2473.txt:309-310`

- Strength: description. Class: wire.
- Check idea: Capture a tunnel packet. Check that its source address is an address of the tunnel entry-point node.

### RFC2473-ENC-7

**The entry point fills the destination field of the tunnel IPv6 header with an IPv6 address of the tunnel exit-point node.**

> "filled with an IPv6 address of the tunnel entry-point node, and the
> destination field with an IPv6 address of the tunnel exit-point." — §3.1, `rfc2473.txt:310-311`

- Strength: description. Class: wire.
- Check idea: Capture a tunnel packet. Check that its destination address is an address of the tunnel exit-point node.

### RFC2473-ENC-8

**The entry point sends the tunnel packet towards the tunnel exit-point node.**

> "destination field with an IPv6 address of the tunnel exit-point.
> Subsequently, the tunnel packet resulting from encapsulation is sent
> towards the tunnel exit-point node." — §3.1, `rfc2473.txt:311-313`

- Strength: description. Class: wire.
- Check idea: Send an original packet into the tunnel. Observe that the tunnel packet leaves the entry point and travels towards the tunnel exit-point node.

### RFC2473-ENC-9

**Tunnel extension headers should appear in the order that their defining specifications recommend.**

> "Tunnel extension headers should appear in the order recommended by
> the specifications that define the extension headers, such as [IPv6-
> Spec]." — §3.1, `rfc2473.txt:343-345`

- Strength: should (lower case). Class: wire.
- Check idea: Configure several tunnel extension headers. Capture a tunnel packet and check that the headers follow the recommended order.

### RFC2473-ENC-10

**A source of original packets and a tunnel entry-point node can be the same node.**

> "A source of original packets and a tunnel entry-point that
> encapsulates those packets can be the same node." — §3.1, `rfc2473.txt:347-348`

- Strength: description. Class: end-to-end.
- Check idea: Let the tunnel entry-point node originate a packet that uses the tunnel. Check that the node encapsulates its own packet.

## PROC: Packet processing in tunnels

### RFC2473-PROC-1

**An intermediate node of the tunnel processes the tunnel packets according to the IPv6 protocol.**

> "The intermediate nodes in the tunnel process the IPv6 tunnel packets
> according to the IPv6 protocol.  For example, a tunnel Hop by Hop" — §3.2, `rfc2473.txt:352-353`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet through an intermediate node. Check that the node forwards it by the IPv6 rules, for example it decrements the Hop Limit.

### RFC2473-PROC-2

**Each receiving node in the tunnel processes a tunnel Hop by Hop Options extension header.**

> "according to the IPv6 protocol.  For example, a tunnel Hop by Hop
> Options extension header is processed by each receiving node in the
> tunnel; a tunnel Routing extension header identifies the intermediate" — §3.2, `rfc2473.txt:353-355`

- Strength: description. Class: end-to-end.
- Check idea: Add a Hop by Hop Options header to the tunnel header. Check that each node on the tunnel path processes it.

### RFC2473-PROC-3

**A tunnel Routing extension header names the intermediate processing nodes and controls the path of the tunnel packet.**

> "tunnel; a tunnel Routing extension header identifies the intermediate
> processing nodes, and controls at a finer granularity the forwarding
> path of the tunnel packet through the tunnel; a tunnel Destination" — §3.2, `rfc2473.txt:355-357`

- Strength: description. Class: wire.
- Check idea: Add a Routing header with an intermediate node to the tunnel header. Check that the tunnel packet goes through that node.

### RFC2473-PROC-4

**The tunnel exit-point node processes a tunnel Destination Options extension header.**

> "path of the tunnel packet through the tunnel; a tunnel Destination
> Options extension header is processed at the tunnel exit-point node." — §3.2, `rfc2473.txt:357-358`

- Strength: description. Class: end-to-end.
- Check idea: Add a Destination Options header to the tunnel header. Check that the tunnel exit-point node processes it and an intermediate node does not.

## DEC: IPv6 decapsulation

### RFC2473-DEC-1

**A node that gets an IPv6 packet for a tunnel exit-point address processes the tunnel headers in its IPv6 layer.**

> "Upon receiving an IPv6 packet destined to an IPv6 address of a tunnel
> exit-point node, its IPv6 protocol layer processes the tunnel
> headers. The strict left-to-right processing rules for extension" — §3.3, `rfc2473.txt:382-384`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet to the tunnel exit-point node. Check that the node processes the tunnel headers.

### RFC2473-DEC-2

**The node applies the strict left-to-right rule to the extension headers of the tunnel packet.**

> "headers. The strict left-to-right processing rules for extension
> headers is applied. When processing is complete, control is handed to" — §3.3, `rfc2473.txt:384-385`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet with several extension headers. Check that the node processes them one by one from left to right.

### RFC2473-DEC-3

**After the headers, the node hands control to the protocol engine named by the Next Header value of the last header.**

> "headers is applied. When processing is complete, control is handed to
> the next protocol engine, which is identified by the Next Header
> field value in the last header processed. If this is set to a tunnel" — §3.3, `rfc2473.txt:385-387`

- Strength: description. Class: end-to-end.
- Check idea: Send tunnel packets with different Next Header values in the last header. Check that each one goes to the protocol engine of that value.

### RFC2473-DEC-4

**If the Next Header value is a tunnel protocol value, the tunnel protocol engine discards the tunnel headers.**

> "field value in the last header processed. If this is set to a tunnel
> protocol value, the tunnel protocol engine discards the tunnel
> headers and passes the resulting original packet to the Internet or" — §3.3, `rfc2473.txt:387-389`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet whose last Next Header holds a tunnel protocol value. Check that the node removes the tunnel headers.

### RFC2473-DEC-5

**The tunnel protocol engine passes the original packet to the protocol that the Next Header value names.**

> "headers and passes the resulting original packet to the Internet or
> lower layer protocol identified by that value for further processing." — §3.3, `rfc2473.txt:389-390`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet that holds an original packet. Check that the original packet is processed by the protocol that the Next Header value names.

### RFC2473-DEC-6

**If the Next Header value is the IPv6 tunnel protocol value, the node passes the original packet to its IPv6 layer.**

> "For example, in the case the Next Header field has the IPv6 Tunnel
> Protocol value, the resulting original packet is passed to the IPv6
> protocol layer." — §3.3, `rfc2473.txt:399-401`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet that holds an IPv6 original packet. Check that the node processes the original packet as an IPv6 packet, for example it forwards it.

### RFC2473-DEC-7

**The tunnel exit-point node and the destination node of the original packet can be the same node.**

> "The tunnel exit-point node, which decapsulates the tunnel packets,
> and the destination node, which receives the resulting original
> packets can be the same node." — §3.3, `rfc2473.txt:403-405`

- Strength: description. Class: end-to-end.
- Check idea: Send an original packet whose destination is the tunnel exit-point node. Check that the node delivers the original packet to its own upper layer.

## ENG: The IPv6 tunnel protocol engine

### RFC2473-ENG-1

**Tunnel packets from a link layer for this node go to decapsulation (path 1).**

> "(u.i) "tunnel upper-layer input" - consists of  tunnel  IPv6  packets
> that are going to be decapsulated.  The tunnel packets are
> incoming through the IPv6 layer from:
> 
> (u.i.1) a link-layer - (path #1, Fig.5)
> 
> These are tunnel packets destined to this node and will
> undergo decapsulation." — §3.4 (u.i.1), `rfc2473.txt:425-432`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet to the node from a link. Check that the node decapsulates it.

### RFC2473-ENG-2

**A node that discards one nested tunnel header decapsulates the remaining tunnel packet again (path 7).**

> "(u.i.2) a tunnel link-layer - (path #7, Fig.5)
> 
> These are tunnel packets that underwent one or more
> decapsulations on this node, that is, the packets had
> one or more nested tunnel headers and one nested tunnel
> header was just discarded. This node is the exit-point
> of both an outer tunnel and one or more of its inner
> tunnels." — §3.4 (u.i.2), `rfc2473.txt:434-441`

- Strength: description. Class: end-to-end.
- Check idea: Send a nested tunnel packet to a node that is the exit point of both tunnels. Check that the node removes both tunnel headers.

### RFC2473-ENG-3

**The tunnel protocol engine passes the resulting original packets back to the IPv6 layer.**

> "For both above cases the resulting original packets are passed
> back to the IPv6 layer as "tunnel link-layer" output for
> further processing (see b.2)." — §3.4, `rfc2473.txt:443-445`

- Strength: description. Class: end-to-end.
- Check idea: Decapsulate a tunnel packet. Check that the node then processes the original packet in its IPv6 layer, for example forwards it.

### RFC2473-ENG-4

**Tunnel packets from encapsulation go through the IPv6 layer to a link layer, towards the exit point (path 2).**

> "(u.o.1) a link-layer - (path #2, Fig.5)
> 
> These packets underwent encapsulation and are sent
> towards the tunnel exit-point" — §3.4 (u.o.1), `rfc2473.txt:493-496`

- Strength: description. Class: wire.
- Check idea: Encapsulate an original packet. Observe the tunnel packet on a link towards the tunnel exit-point node.

### RFC2473-ENG-5

**Tunnel packets that undergo nested encapsulation go back through the IPv6 layer (path 8).**

> "(u.o.2) a tunnel link-layer - (path #8, Fig.5)
> 
> These tunnel packets undergo nested encapsulation.
> This node is the entry-point node of both an outer
> tunnel and one or more of its inner tunnel." — §3.4 (u.o.2), `rfc2473.txt:498-502`

- Strength: description. Class: wire.
- Check idea: Send a packet into an inner tunnel whose outer tunnel starts at the same node. Check that the node adds both tunnel headers.

### RFC2473-ENG-6

**The tunnel link-layer input consists of original IPv6 packets that the node encapsulates.**

> "(l.i) "tunnel link-layer input" - consists of original IPv6  packets
> that are going to be encapsulated." — §3.4 (l.i), `rfc2473.txt:518-519`

- Strength: description. Class: wire.
- Check idea: Send original packets to the node. Check that the node encapsulates those that use the tunnel.

### RFC2473-ENG-7

**An original packet that the node itself originates undergoes encapsulation (path 4).**

> "(l.i.1) an upper-layer - (path #4, Fig.5)
> 
> These are original packets originating on this node
> that undergo encapsulation. The original packet source
> and tunnel entry-point are the same node." — §3.4 (l.i.1), `rfc2473.txt:523-527`

- Strength: description. Class: wire.
- Check idea: Let the node originate a packet for the tunnel. Observe the tunnel packet.

### RFC2473-ENG-8

**An original packet from a link of a different node undergoes encapsulation (path 6).**

> "(l.i.2) a link-layer - (path #6, Fig.5)
> 
> These are original packets incoming from a different
> node that undergo encapsulation on this tunnel entry-
> point node." — §3.4 (l.i.2), `rfc2473.txt:529-533`

- Strength: description. Class: wire.
- Check idea: Send a packet from another node to the tunnel entry-point node. Observe the tunnel packet.

### RFC2473-ENG-9

**A tunnel packet that the node gets from its own tunnel upper layer undergoes nested encapsulation (path 8).**

> "(l.i.3) a tunnel upper-layer - (path #8, Fig.5)
> 
> These packets are tunnel packets that undergo nested
> encapsulation.  This node is the entry-point node of
> both an outer tunnel and one or more of its inner
> tunnels." — §3.4 (l.i.3), `rfc2473.txt:535-540`

- Strength: description. Class: wire.
- Check idea: Send a packet that needs an inner and an outer tunnel at one node. Check that the node adds the outer tunnel header to the inner tunnel packet.

### RFC2473-ENG-10

**The resulting tunnel packets go as tunnel upper-layer output through the IPv6 layer.**

> "The resulting tunnel packets are passed as tunnel  upper-layer
> output packets through the IPv6 layer (see u.o) down to:" — §3.4, `rfc2473.txt:542-543`

- Strength: description. Class: wire.
- Check idea: Encapsulate an original packet. Check that the node sends the tunnel packet by the IPv6 rules.

### RFC2473-ENG-11

**The tunnel link-layer output consists of the original IPv6 packets that result from decapsulation.**

> "(l.o) "tunnel link-layer output" - consists of original IPv6 packets
> resulting from decapsulation. These packets are passed through the
> IPv6 layer to:" — §3.4 (l.o), `rfc2473.txt:545-547`

- Strength: description. Class: end-to-end.
- Check idea: Decapsulate a tunnel packet. Check that the original packet goes on in the IPv6 layer.

### RFC2473-ENG-12

**A decapsulated original packet for this node goes to an upper layer (path 3).**

> "(l.o.1) an upper-layer - (path #3, Fig.5)
> 
> These original packets are destined to this node." — §3.4 (l.o.1), `rfc2473.txt:549-551`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet whose original packet is for the tunnel exit-point node. Check that the node delivers it to its upper layer.

### RFC2473-ENG-13

**A decapsulated original packet for another node is transmitted on a link towards its destination (path 5).**

> "(l.o.2) a link-layer - (path #5, Fig.5)
> 
> These original packets are destined to another node;
> they are transmitted on a link towards their
> destination." — §3.4 (l.o.2), `rfc2473.txt:553-557`

- Strength: description. Class: wire.
- Check idea: Send a tunnel packet whose original packet is for another node. Observe the original packet on a link towards that node.

### RFC2473-ENG-14

**A decapsulated nested tunnel packet undergoes another decapsulation (path 7).**

> "(l.o.3) a tunnel upper-layer - (path #7, Fig.5)
> 
> These packets undergo another decapsulation; they were
> nested tunnel packets.  This node is both the exit-
> point node of an outer tunnel and one or more inner
> tunnels." — §3.4 (l.o.3), `rfc2473.txt:567-572`

- Strength: description. Class: end-to-end.
- Check idea: Send a nested tunnel packet to a node that is the exit point of both tunnels. Check that the node decapsulates it twice.

### RFC2473-ENG-15

**The routing table decides whether a packet uses the IPv6 tunnel link.**

> "The selection of the "IPv6 tunnel link" over other links results
> from the packet forwarding decision taken based on the content of
> the node's routing table." — §3.4 (Implementation Note), `rfc2473.txt:581-583`

- Strength: description. Class: end-to-end.
- Check idea: Change a route so that it uses the tunnel link. Check that matching packets enter the tunnel and other packets do not.

## NEST: Nested encapsulation

### RFC2473-NEST-1

**Nested encapsulation is the encapsulation of a tunnel packet, when a hop of an IPv6 tunnel is a tunnel.**

> "Nested IPv6 encapsulation is the encapsulation of a tunnel packet.
> It takes place when a hop of an IPv6 tunnel is a tunnel. The tunnel
> containing a tunnel is called an outer tunnel. The tunnel contained" — §4, `rfc2473.txt:587-589`

- Strength: description. Class: wire.
- Check idea: Send a packet through an inner tunnel that is a hop of an outer tunnel. Check that the packet carries both tunnel headers.

### RFC2473-NEST-2

**The entry point of an inner tunnel treats received tunnel packets as original packets and encapsulates them.**

> "The entry-point node of an "inner IPv6 tunnel" receives tunnel IPv6
> packets encapsulated by the "outer IPv6 tunnel" entry-point node. The
> "inner tunnel entry-point node" treats the receiving tunnel packets
> as original packets and performs encapsulation.  The resulting" — §4, `rfc2473.txt:593-596`

- Strength: description. Class: wire.
- Check idea: Send a tunnel packet of the outer tunnel to the inner tunnel entry-point node. Check that the node adds a new tunnel header.

### RFC2473-NEST-3

**The resulting packets are tunnel packets for the inner tunnel and nested tunnel packets for the outer tunnel.**

> "as original packets and performs encapsulation.  The resulting
> packets are "tunnel packets" for the "inner IPv6 tunnel", and "nested
> tunnel packets" for the "outer IPv6 tunnel"." — §4, `rfc2473.txt:596-598`

- Strength: description. Class: wire.
- Check idea: Capture the packet after the inner encapsulation. Check that it holds the inner tunnel header and the outer tunnel header.

### RFC2473-NEST-4

**The maximum IPv6 packet size limits a tunnel IPv6 packet.**

> "A tunnel IPv6 packet is limited to the maximum IPv6 packet size
> [IPv6-Spec].  Each encapsulation adds to the size of an encapsulated" — §4.1, `rfc2473.txt:645-646`

- Strength: description. Class: wire.
- Check idea: Nest tunnels until the packet reaches the maximum IPv6 packet size. Check that the node sends no larger tunnel packet.

### RFC2473-NEST-5

**Each encapsulation adds the size of the tunnel IPv6 headers to the encapsulated packet.**

> "[IPv6-Spec].  Each encapsulation adds to the size of an encapsulated
> packet the size of the tunnel IPv6 headers. Consequently, the number" — §4.1, `rfc2473.txt:646-647`

- Strength: description. Class: wire.
- Check idea: Compare the size of a packet before and after encapsulation. Check that the difference equals the size of the tunnel IPv6 headers.

### RFC2473-NEST-6

**Nested encapsulations can make a tunnel packet need fragmentation at a tunnel entry point.**

> "The increase in the size of a tunnel IPv6 packet due to nested
> encapsulations may require fragmentation [IPv6-Spec] at a tunnel
> entry point - see section 7.  Furthermore, each fragmentation, due to" — §4.1, `rfc2473.txt:653-655`

- Strength: may (lower case). Class: wire.
- Check idea: Nest an encapsulation so that the packet grows beyond the link MTU. Check that fragmentation happens as section 7 states.

### RFC2473-NEST-7

**Fragmentation of an already fragmented tunnel packet doubles the number of fragments.**

> "entry point - see section 7.  Furthermore, each fragmentation, due to
> nested encapsulation, of an already fragmented tunnel packet results
> in a doubling of the number of fragments.  Moreover, it is probable" — §4.1, `rfc2473.txt:655-657`

- Strength: description. Class: wire.
- Check idea: Fragment an already fragmented tunnel packet through a nested encapsulation. Check that the number of fragments doubles.

### RFC2473-NEST-8

**The text recommends limiting nested encapsulation.**

> "results in yet additional fragmentation.  Therefore limiting nested
> encapsulation is recommended." — §4.1, `rfc2473.txt:659-660`

- Strength: description. Class: internal.
- Check idea: Configure a tunnel encapsulation limit. Check that the entry point stops excessive nesting.

### RFC2473-NEST-9

**The Tunnel Encapsulation Limit option limits nested encapsulation. It is carried in a Destination Options extension header with the encapsulating IPv6 header.**

> "The proposed mechanism for limiting excessive nested encapsulation is
> a "Tunnel Encapsulation Limit" option, which is carried in an IPv6
> Destination Options extension header accompanying an encapsulating
> IPv6 header." — §4.1, `rfc2473.txt:662-665`

- Strength: description. Class: wire.
- Check idea: Configure a limit for a tunnel. Capture a tunnel packet and check that a Destination Options header carries the Tunnel Encapsulation Limit option.

## LIM: The Tunnel Encapsulation Limit option

### RFC2473-LIM-1

**A tunnel entry-point node may be configured to add a Tunnel Encapsulation Limit option to all packets that enter the tunnel.**

> "A tunnel entry-point node may be configured to include a Tunnel
> Encapsulation Limit option as part of the information prepended to
> all packets entering a tunnel at that node.  The Tunnel Encapsulaton" — §4.1.1, `rfc2473.txt:681-683`

- Strength: may (lower case). Class: wire.
- Check idea: Configure the option on a tunnel entry-point node. Check that every tunnel packet carries the option.

### RFC2473-LIM-2

**A Destination Options header between the tunnel IPv6 header and the original IPv6 header carries the option.**

> "all packets entering a tunnel at that node.  The Tunnel Encapsulaton
> Limit option is carried in a Destination Options extension header
> [IPv6-Spec] placed between the encapsulating IPv6 header and the IPv6
> header of the original packet.  (Other IPv6 extension headers may" — §4.1.1, `rfc2473.txt:683-686`

- Strength: description. Class: wire.
- Check idea: Capture a tunnel packet. Check that the Destination Options header with the option stands between the tunnel IPv6 header and the original IPv6 header.

### RFC2473-LIM-3

**Other extension headers may stand before or after the Destination Options header.**

> "header of the original packet.  (Other IPv6 extension headers may
> also be present preceding or following the Destination Options
> extension header, depending on configuration information at the
> tunnel entry-point node.)" — §4.1.1, `rfc2473.txt:686-689`

- Strength: may (lower case). Class: wire.
- Check idea: Configure other extension headers with the option. Check that the tunnel packet is valid with the option header before or after them.

### RFC2473-LIM-4

**The option gives the number of further encapsulation levels that the packet may undergo, not counting the encapsulation that holds it.**

> "The Tunnel Encapsulation Limit option specifies how many additional
> levels of encapsulation are permitted to be prepended to the packet
> -- or, in other words, how many further levels of nesting the packet
> is permitted to undergo -- not counting the encapsulation in which
> the option itself is contained.  For example, a Tunnel Encapsulation" — §4.1.1, `rfc2473.txt:691-695`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet with a limit of two into a tunnel. Check that two more encapsulations are allowed and a third is refused.

### RFC2473-LIM-5

**A limit value of zero means that the packet may not enter another tunnel before it leaves the current tunnel.**

> "the option itself is contained.  For example, a Tunnel Encapsulation
> Limit option containing a limit value of zero means that a packet
> carrying that option may not enter another tunnel before exiting the
> current tunnel." — §4.1.1, `rfc2473.txt:695-698`

- Strength: may not (lower case). Class: end-to-end.
- Check idea: Send a packet with a limit of zero to a node that starts another tunnel. Check that the node does not encapsulate the packet.

### RFC2473-LIM-6

**The Option Type field of the option has the decimal value 4 (bits 00000100).**

> "|0 0 0 0 0 1 0 0|       1       | Tun Encap Lim |" — §4.1.1, `rfc2473.txt:705`
> and
> "Option Type decimal value 4" — §4.1.1, `rfc2473.txt:709`

- Strength: description. Class: encoding.
- Check idea: Capture a tunnel packet with the option. Check that the first octet of the option is 4.

### RFC2473-LIM-7

**The two highest-order bits of the Option Type are 00, so a node that does not know the option skips it.**

> "- the highest-order two bits - set to 00 -
> indicate "skip over this option if the option is
> not recognized"." — §4.1.1, `rfc2473.txt:711-713`

- Strength: description. Class: encoding.
- Check idea: Check that the two highest bits of the Option Type are zero. Send the packet to a node that does not know the option and check that it skips the option.

### RFC2473-LIM-8

**The third-highest-order bit of the Option Type is 0, so the option data does not change en route.**

> "- the third-highest-order bit - set to 0 -
> indicates that the option data in this option
> does not change en route to the packet's
> destination [IPv6-Spec]." — §4.1.1, `rfc2473.txt:715-718`

- Strength: description. Class: encoding.
- Check idea: Check that the third-highest bit of the Option Type is zero. Check that the option data is the same at the exit point.

### RFC2473-LIM-9

**The Opt Data Len field has the value 1.**

> "Opt Data Len value 1 - the data portion of the Option is one octet
> long." — §4.1.1, `rfc2473.txt:720-721`

- Strength: description. Class: encoding.
- Check idea: Capture a tunnel packet with the option. Check that the second octet of the option is 1 and the option data is one octet.

### RFC2473-LIM-10

**The Tun Encap Lim field is an 8-bit unsigned integer. It gives how many further levels of encapsulation are permitted.**

> "Opt Data Value the Tunnel Encapsulation Limit value - 8-bit
> unsigned integer specifying how many further
> levels of encapsulation are permitted for the" — §4.1.1, `rfc2473.txt:723-725`

- Strength: description. Class: encoding.
- Check idea: Configure limits such as 0, 1 and 255. Check that the third octet of the option holds each value as an unsigned integer.

### RFC2473-LIM-11

**Only tunnel entry-point nodes act on Tunnel Encapsulation Limit options.**

> "Tunnel Encapsulation Limit options are of interest only to tunnel
> entry points.  A tunnel entry-point node is required to execute the" — §4.1.1, `rfc2473.txt:735-736`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet with the option through an intermediate node. Check that the node does not act on the option.

### RFC2473-LIM-12

**A tunnel entry-point node runs the following procedure for every packet that enters a tunnel.**

> "entry points.  A tunnel entry-point node is required to execute the
> following procedure for every packet entering a tunnel at that node:" — §4.1.1, `rfc2473.txt:736-737`

- Strength: description. Class: end-to-end.
- Check idea: Send packets with and without the option into a tunnel. Check that the entry point applies steps (a) to (e) to each one.

### RFC2473-LIM-13

**Step (a): The entry point looks in the packet for a Tunnel Encapsulation Limit option after its IPv6 header, in strict left-to-right order.**

> "(a)  Examine the packet to see if a Tunnel  Encapsulation  Limit
> option is present following its IPv6 header.  The headers
> following the IPv6 header must be examined in strict
> "left-to-right" order, with the examination stopping as" — §4.1.1, `rfc2473.txt:739-742`

- Strength: must (lower case). Class: end-to-end.
- Check idea: Place the option after several extension headers. Check that the entry point finds it.

### RFC2473-LIM-14

**Step (a): The entry point stops the search at a Destination Options header with the option, at another IPv6 header, at a non-extension header, or at a header that it cannot parse.**

> ""left-to-right" order, with the examination stopping as
> soon as any one of the following headers is encountered:
> (i) a Destination Options extension header containing a
> Tunnel Encapsulation Limit, (ii) another IPv6 header, (iii)
> a non-extension header, such as TCP, UDP, or ICMP, or (iv)
> a header that cannot be parsed because it is encrypted or
> its type is unknown.  (Note that this requirment is an" — §4.1.1, `rfc2473.txt:742-748`

- Strength: description. Class: end-to-end.
- Check idea: Place an option behind an IPv6 header, behind a TCP header and behind an encrypted header. Check that the entry point does not find the option in these cases.

### RFC2473-LIM-15

**The entry point examines a Destination Options header, although it is not the destination of the packet.**

> "its type is unknown.  (Note that this requirment is an
> exception to the general IPv6 rule that a Destination
> Options extension header need only be examined by a
> packet's destination node.  An alternative and "cleaner"" — §4.1.1, `rfc2473.txt:748-751`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet with the option in a Destination Options header to an entry point that is not its destination. Check that the entry point reads the option.

### RFC2473-LIM-16

**Step (b): If the option has the limit value zero, the entry point discards the packet.**

> "(b) If a Tunnel Encapsulation Limit option is found in the
> packet entering the tunnel and its limit value is zero, the
> packet is discarded and an ICMP Parameter Problem message
> [ICMP-Spec] is sent to the source of the packet, which is" — §4.1.1, `rfc2473.txt:758-761`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet with a limit of zero into a tunnel. Check that no tunnel packet leaves the entry point.

### RFC2473-LIM-17

**Step (b): The entry point sends an ICMP Parameter Problem message to the source of the packet, the previous tunnel entry-point node.**

> "(b) If a Tunnel Encapsulation Limit option is found in the
> packet entering the tunnel and its limit value is zero, the
> packet is discarded and an ICMP Parameter Problem message
> [ICMP-Spec] is sent to the source of the packet, which is
> the previous tunnel entry-point node.  The Code field of" — §4.1.1, `rfc2473.txt:758-762`

- Strength: description. Class: error-signal.
- Check idea: Send a packet with a limit of zero into a tunnel. Check that the previous tunnel entry-point node gets an ICMP Parameter Problem message.

### RFC2473-LIM-18

**Step (b): The Code field of the Parameter Problem message is zero, "erroneous header field encountered".**

> "the previous tunnel entry-point node.  The Code field of
> the Parameter Problem message is set to zero ("erroneous
> header field encountered") and the Pointer field is set to" — §4.1.1, `rfc2473.txt:762-764`

- Strength: description. Class: error-signal.
- Check idea: Trigger the message. Check that its Code field is zero.

### RFC2473-LIM-19

**Step (b): The Pointer field of the Parameter Problem message points to the third octet of the option, the octet with the limit value.**

> "header field encountered") and the Pointer field is set to
> point to the third octet of the Tunnel Encapsulation Limit
> option (i.e., the octet containing the limit value of
> zero)." — §4.1.1, `rfc2473.txt:764-767`

- Strength: description. Class: error-signal.
- Check idea: Trigger the message. Check that the Pointer field is the offset of the limit octet in the packet.

### RFC2473-LIM-20

**Step (c): If the option has a non-zero limit value, the entry point adds another option to the encapsulating headers.**

> "(c) If a Tunnel Encapsulation Limit option is found in the
> packet entering the tunnel and its limit value is non-zero,
> an additional Tunnel Encapsulation Limit option must be
> included as part of the encapsulating headers being added
> at this entry point.  The limit value in the encapsulating" — §4.1.1, `rfc2473.txt:769-773`

- Strength: must (lower case). Class: wire.
- Check idea: Send a packet with a limit of three into a tunnel. Check that the tunnel packet carries an option.

### RFC2473-LIM-21

**Step (c): The limit value of the added option is one less than the limit value of the packet.**

> "at this entry point.  The limit value in the encapsulating
> option is set to one less than the limit value found in the
> packet being encapsulated." — §4.1.1, `rfc2473.txt:773-775`

- Strength: description. Class: wire.
- Check idea: Send a packet with a limit of three into a tunnel. Check that the added option has the limit value two.

### RFC2473-LIM-22

**Step (d): If the packet has no option and the tunnel has a configured limit, the entry point adds an option.**

> "(d) If a Tunnel Encapsulation Limit option is not found in the
> packet entering the tunnel and if an encapsulation limit
> has been configured for this tunnel, a Tunnel Encapsulation
> Limit option must be included as part of the encapsulating
> headers being added at this entry point.  The limit value" — §4.1.1, `rfc2473.txt:777-781`

- Strength: must (lower case). Class: wire.
- Check idea: Configure a limit for the tunnel. Send a packet with no option. Check that the tunnel packet carries the option.

### RFC2473-LIM-23

**Step (d): The limit value of the added option is the configured limit.**

> "headers being added at this entry point.  The limit value
> in the option is set to the configured limit." — §4.1.1, `rfc2473.txt:781-782`

- Strength: description. Class: wire.
- Check idea: Configure a limit of five. Check that the added option has the limit value five.

### RFC2473-LIM-24

**Step (e): If the packet has no option and the tunnel has no configured limit, the entry point adds no option.**

> "(e)  If a Tunnel Encapsulation Limit option is not found in  the
> packet  entering  the  tunnel and if no encapsulation limit
> has  been  configured  for  this  tunnel,  then  no  Tunnel
> Encapsulation  Limit  option  is  included  as  part of the
> encapsulating headers being added at this entry point." — §4.1.1, `rfc2473.txt:791-795`

- Strength: description. Class: wire.
- Check idea: Configure no limit for the tunnel. Send a packet with no option. Check that the tunnel packet has no option.

### RFC2473-LIM-25

**The exit-point node removes an option that the entry point added, as part of decapsulation.**

> "A Tunnel Encapsulation Limit option added at a tunnel entry-point
> node is removed as part of the decapsulation process at that tunnel's
> exit-point node." — §4.1.1, `rfc2473.txt:797-799`

- Strength: description. Class: end-to-end.
- Check idea: Send a tunnel packet with the added option to the exit point. Check that the original packet that leaves has no such option.

### RFC2473-LIM-26

**Two cases of encapsulation should be avoided: loopback encapsulation and routing-loop nested encapsulation.**

> "Two cases of encapsulation that should be avoided are described
> below:" — §4.1.1, `rfc2473.txt:801-802`

- Strength: should (lower case). Class: internal.
- Check idea: See the entries of loopback and routing-loop encapsulation. Check that the node does not make these cases.

## LOOP: Loopback and routing-loop nested encapsulation

### RFC2473-LOOP-1

**A node must avoid loopback encapsulation.**

> "A particular case of encapsulation which must be avoided is the
> loopback encapsulation.  Loopback encapsulation takes place when a" — §4.1.2, `rfc2473.txt:806-807`

- Strength: must (lower case). Class: end-to-end.
- Check idea: Configure a tunnel so that a node would encapsulate its own packets for itself. Check that no endless processing loop starts.

### RFC2473-LOOP-2

**An implementation checks for, and rejects, a tunnel configuration with entry-point and exit-point addresses on the same node.**

> "To avoid such a case, it is recommended that an implementation have a
> mechanism that checks and rejects the configuration of a tunnel in
> which both the entry-point and exit-point node addresses belong to
> the same node. It is also recommended that the encapsulating engine" — §4.1.2, `rfc2473.txt:812-815`

- Strength: should (lower case "recommended"). Class: internal.
- Check idea: Configure a tunnel with both addresses on the same node. Check that the configuration is rejected.

### RFC2473-LOOP-3

**The encapsulating engine rejects a packet whose entry-point and exit-point address pair equals its source and destination address pair.**

> "the same node. It is also recommended that the encapsulating engine
> check for and reject the encapsulation of a packet that has the pair
> of tunnel entry-point and exit-point addresses identical with the
> pair of original packet source and final destination addresses." — §4.1.2, `rfc2473.txt:815-818`

- Strength: should (lower case "recommended"). Class: end-to-end.
- Check idea: Send a packet whose source and destination equal the tunnel entry-point and exit-point addresses. Check that the node does not encapsulate it.

### RFC2473-LOOP-4

**Two mechanisms used together control the maximum number of hops of a packet through tunnels.**

> "When the path of a packet from source to final destination includes
> tunnels, the maximum number of hops that the packet can traverse
> should be controlled by two mechanisms used together to avoid the
> negative effects of recursive encapsulation in routing loops:" — §4.1.3, `rfc2473.txt:833-836`

- Strength: should (lower case). Class: end-to-end.
- Check idea: Send a packet into a routing loop through nested tunnels. Check that the packet is discarded after a finite number of hops.

### RFC2473-LOOP-5

**Mechanism (a): The Hop Limit of the original packet decreases at each forwarding operation, including each encapsulation.**

> "(a)  the original packet hop limit.
> 
> It is decremented at each forwarding operation performed on
> an original packet. This includes each encapsulation of the
> original packet. It does not include nested encapsulations" — §4.1.3, `rfc2473.txt:847-851`

- Strength: description. Class: wire.
- Check idea: Send an original packet with a known Hop Limit through one encapsulation. Check that the Hop Limit is one less.

### RFC2473-LOOP-6

**Mechanism (a): Nested encapsulations of the original packet do not decrease its Hop Limit.**

> "original packet. It does not include nested encapsulations
> of the original packet" — §4.1.3, `rfc2473.txt:851-852`

- Strength: description. Class: wire.
- Check idea: Send an original packet through a nested encapsulation. Check that the nested encapsulation does not decrease the Hop Limit of the original packet.

### RFC2473-LOOP-7

**Mechanism (b): The tunnel encapsulation limit of the packet decreases at each nested encapsulation.**

> "(b)  the tunnel IPv6 packet encapsulation limit.
> 
> It is decremented at each nested encapsulation of the
> packet." — §4.1.3, `rfc2473.txt:854-857`

- Strength: description. Class: wire.
- Check idea: Send a packet with a limit of three through a nested encapsulation. Check that the added option has a limit of two.

## HDR: The tunnel IPv6 header

### RFC2473-HDR-1

**The tunnel entry-point node fills out a tunnel IPv6 main header for each original packet that it encapsulates.**

> "The tunnel entry-point node fills out a tunnel IPv6 main header
> [IPv6-Spec] as follows:" — §5, `rfc2473.txt:864-865`

- Strength: description. Class: wire.
- Check idea: send an original packet into the tunnel entry-point node. Check that the tunnel packet on the link starts with an IPv6 main header.

### RFC2473-HDR-2

**The Version field of the tunnel IPv6 header holds the value 6.**

> "Version:
> value 6" — §5, `rfc2473.txt:867-869`

- Strength: description. Class: encoding.
- Check idea: capture the tunnel packet. Check that the Version field of the tunnel IPv6 header is 6.

### RFC2473-HDR-3

**The tunnel entry-point node sets the Traffic Class of the tunnel IPv6 header to that of the original packet or to a pre-configured value.**

> "Depending on the entry-point node tunnel configuration, the
> traffic class can be set to that of either the original
> packet or a pre-configured value - see section 6.4." — §5, `rfc2473.txt:873-875`

- Strength: description. Class: wire.
- Check idea: configure the tunnel for each of the two choices in turn. Send an original packet with a known Traffic Class. Check the Traffic Class of the tunnel IPv6 header.

### RFC2473-HDR-4

**The tunnel entry-point node can set the Flow Label of the tunnel IPv6 header to a pre-configured value, typically zero.**

> "Depending on the entry-point node tunnel configuration, the
> flow label can be set to a pre-configured value. The typical
> value is zero - see section 6.5." — §5, `rfc2473.txt:879-881`

- Strength: description. Class: wire.
- Check idea: send an original packet with a non-zero Flow Label into the tunnel. Check that the Flow Label of the tunnel IPv6 header is the configured value.

### RFC2473-HDR-5

**The Payload Length of the tunnel IPv6 header is the original packet length plus the length of the prepended extension headers.**

> "The original packet length, plus the length of the
> encapsulating (prepended) IPv6 extension headers, if any." — §5, `rfc2473.txt:885-886`

- Strength: description. Class: wire.
- Check idea: send original packets of different sizes, with and without tunnel extension headers. Check that the Payload Length of the tunnel IPv6 header equals the original packet length plus the extension header length.

### RFC2473-HDR-6

**The Next Header field of the tunnel IPv6 header holds the protocol number of the packet that follows, as the Assigned Numbers list gives it.**

> "The next header value according to [IPv6-Spec] from the
> Assigned Numbers RFC [RFC-1700 or its successors]." — §5, `rfc2473.txt:890-891`

- Strength: description. Class: wire.
- Check idea: send an IPv6 original packet and an IPv4 original packet into the tunnel. Check the Next Header field of the tunnel IPv6 header in each tunnel packet.

### RFC2473-HDR-7

**For an IPv6 original packet with no tunnel extension headers, the Next Header field of the tunnel IPv6 header is 41.**

> "For example, if the original packet is an IPv6 packet, this
> is set to:" — §5, `rfc2473.txt:893-894`; and "- decimal value 41 (Assigned Next Header number for
> IPv6) - if there are no tunnel extension headers." — §5, `rfc2473.txt:903-904`

- Strength: description. Class: wire.
- Check idea: send an IPv6 original packet into a tunnel that adds no extension headers. Check that the Next Header field of the tunnel IPv6 header is 41.

### RFC2473-HDR-8

**If a Hop-by-Hop Options header follows the tunnel IPv6 header, the Next Header field of the tunnel IPv6 header is 0.**

> "- value 0 (Assigned Next Header number for IPv6 Hop by
> Hop Options extension header) - if a hop by hop options
> extension header immediately follows the tunnel IPv6
> header." — §5, `rfc2473.txt:906-909`

- Strength: description. Class: wire.
- Check idea: configure the tunnel entry-point node to add a Hop-by-Hop Options header. Check that the Next Header field of the tunnel IPv6 header is 0.

### RFC2473-HDR-9

**If a Destination Options header follows the tunnel IPv6 header, the Next Header field of the tunnel IPv6 header is 60.**

> "- decimal value 60 (Assigned Next Header number for
> IPv6 Destination Options extension header) - if a
> destination options extension header immediately
> follows the tunnel IPv6 header." — §5, `rfc2473.txt:911-914`

- Strength: description. Class: wire.
- Check idea: configure the tunnel entry-point node to add a Destination Options header. Check that the Next Header field of the tunnel IPv6 header is 60.

### RFC2473-HDR-10

**The tunnel entry-point node sets the Hop Limit of the tunnel IPv6 header to a pre-configured value.**

> "The tunnel IPv6 header hop limit is set to a pre-configured
> value - see section 6.3." — §5, `rfc2473.txt:918-919`

- Strength: description. Class: wire.
- Check idea: configure a tunnel hop limit. Send original packets with different Hop Limit values. Check that every tunnel IPv6 header carries the configured value.

### RFC2473-HDR-11

**The default Hop Limit of the tunnel IPv6 header is the advertised hop limit for a host and the default IPv6 Hop Limit (64) for a router.**

> "The default value for hosts is the Neighbor Discovery
> advertised hop limit [ND-Spec].  The default value for
> routers is the default IPv6 Hop Limit value from the
> Assigned Numbers RFC (64 at the time of writing this
> document)." — §5, `rfc2473.txt:921-925`

- Strength: description. Class: wire.
- Check idea: leave the tunnel hop limit at its default on a host and on a router. Check the Hop Limit of the tunnel IPv6 header in each case.

### RFC2473-HDR-12

**The Source Address of the tunnel IPv6 header is an address of the outgoing interface, configured as the tunnel entry-point node address.**

> "An IPv6 address of the outgoing interface of the tunnel
> entry-point node.  This address is configured as the tunnel
> entry-point node address - see section 6.1." — §5, `rfc2473.txt:929-931`

- Strength: description. Class: wire.
- Check idea: configure the tunnel entry-point node address. Check that the Source Address of the tunnel IPv6 header equals it.

### RFC2473-HDR-13

**The Destination Address of the tunnel IPv6 header is the address of the tunnel exit-point node, configured as the tunnel exit-point node address.**

> "An IPv6 address of the tunnel exit-point node. This address
> is configured as the tunnel exit-point node address - see
> section 6.2." — §5, `rfc2473.txt:935-937`

- Strength: description. Class: wire.
- Check idea: configure the tunnel exit-point node address. Check that the Destination Address of the tunnel IPv6 header equals it.

## EXT: Tunnel IPv6 extension headers

### RFC2473-EXT-1

**A tunnel entry-point node may append extension headers to the tunnel IPv6 main header, as its configuration says.**

> "Depending on IPv6 node configuration parameters, a tunnel entry-point
> node may append to the tunnel IPv6 main header one or more IPv6
> extension headers, such as a Hop-by-Hop Options header, a Routing
> header, or others." — §5.1, `rfc2473.txt:941-944`

- Strength: may (lower case). Class: wire.
- Check idea: configure the tunnel entry-point node to add extension headers. Check that the tunnel packet carries them after the tunnel IPv6 main header.

### RFC2473-EXT-2

**A tunnel entry-point node that is configured to limit nested encapsulations includes a Destination Options header with a Tunnel Encapsulation Limit option.**

> "To limit the number of nested encapsulations of a packet, if it was
> configured to do so - see section 6.6 - a tunnel entry-point includes
> a Destination Options extension header containing a Tunnel
> Encapsulation Limit option." — §5.1, `rfc2473.txt:959-962`

- Strength: description. Class: wire.
- Check idea: configure an encapsulation limit on the tunnel entry-point node. Check that the tunnel packet has a Destination Options header with the Tunnel Encapsulation Limit option. Remove the configuration and check that the header is absent.

### RFC2473-EXT-3

**If the Tunnel Encapsulation Limit option is the only option, the Destination Options header has the format of the figure, with the option followed by a PadN option.**

> "If that option is the only option present
> in the Destination Options header, the header has the following
> format:" — §5.1, `rfc2473.txt:962-964`

- Strength: description. Class: encoding.
- Check idea: capture the tunnel packet. Check that the Destination Options header is 8 octets long. Check that it holds the Tunnel Encapsulation Limit option and the PadN option, in this order.

### RFC2473-EXT-4

**The Next Header field of the Destination Options header identifies the type of the original packet header; for an IPv6 original packet it is 41.**

> "Identifies the type of the original packet header.  For
> example, if the original packet is an IPv6 packet, the next
> header protocol value is set to decimal value 41 (Assigned
> payload type number for IPv6)." — §5.1, `rfc2473.txt:974-977`

- Strength: description. Class: wire.
- Check idea: send an IPv6 original packet through a tunnel with the encapsulation limit. Check that the Next Header field of the Destination Options header is 41.

### RFC2473-EXT-5

**The Hdr Ext Len field of the Destination Options header is 0 if no other option is present.**

> "Length of the Destination Options extension header in 8-
> octet units, not including the first 8 octets. Set to value
> 0, if no other options are present in this destination
> options header." — §5.1, `rfc2473.txt:981-984`

- Strength: description. Class: encoding.
- Check idea: capture a tunnel packet whose Destination Options header holds only the encapsulation limit option. Check that Hdr Ext Len is 0.

### RFC2473-EXT-6

**The Option Type of the Tunnel Encapsulation Limit option is 4.**

> "value 4 - see section 4.1.1." — §5.1, `rfc2473.txt:988`

- Strength: description. Class: encoding.
- Check idea: capture the tunnel packet. Check that the first option of the Destination Options header has Option Type 4.

### RFC2473-EXT-7

**The Opt Data Len of the Tunnel Encapsulation Limit option is 1.**

> "value 1 - see section 4.1.1." — §5.1, `rfc2473.txt:992`

- Strength: description. Class: encoding.
- Check idea: capture the tunnel packet. Check that Opt Data Len of the Tunnel Encapsulation Limit option is 1.

### RFC2473-EXT-8

**The Tun Encap Lim field is an 8-bit unsigned integer.**

> "8 bit unsigned integer - see section 4.1.1." — §5.1, `rfc2473.txt:996`

- Strength: description. Class: encoding.
- Check idea: configure the largest limit value, 255, and capture the tunnel packet. Check that the Tun Encap Lim field is one octet and holds 255.

### RFC2473-EXT-9

**The PadN option that follows the Tunnel Encapsulation Limit option has Option Type 1, and aligns the header that follows.**

> "value 1 - PadN option, to align the  header  following
> this header." — §5.1, `rfc2473.txt:1000-1001`

- Strength: description. Class: encoding.
- Check idea: capture the tunnel packet. Check that the second option of the Destination Options header has Option Type 1. Check that the next header starts on an 8-octet boundary.

### RFC2473-EXT-10

**The Opt Data Len of the PadN option is 1, one octet of option data.**

> "value 1 - one octet of option data." — §5.1, `rfc2473.txt:1005`

- Strength: description. Class: encoding.
- Check idea: capture the tunnel packet. Check that Opt Data Len of the PadN option is 1.

### RFC2473-EXT-11

**The option data of the PadN option is one zero-valued octet.**

> "value 0 - one zero-valued octet." — §5.1, `rfc2473.txt:1017`

- Strength: description. Class: encoding.
- Check idea: capture the tunnel packet. Check that the option data octet of the PadN option is 0.

## STATE: IPv6 tunnel state variables

### RFC2473-STATE-1

**The tunnel entry-point node address is a valid IPv6 unicast address of the entry-point node.**

> "The tunnel entry-point node address is one of the valid IPv6
> unicast addresses of the entry-point node" — §6.1, `rfc2473.txt:1026-1027`

- Strength: description. Class: internal.
- Check idea: read the tunnel entry-point node address of a configured tunnel. Check that it is a unicast address of the entry-point node.

### RFC2473-STATE-2

**The validation of the tunnel entry-point node address at configuration time is recommended.**

> "the validation of the address at
> tunnel configuration time is recommended." — §6.1, `rfc2473.txt:1027-1028`

- Strength: should (lower case "recommended"). Class: internal.
- Check idea: configure a tunnel with an address that does not belong to the entry-point node. Observe whether the node refuses the configuration.

### RFC2473-STATE-3

**The tunnel entry-point node copies its tunnel entry-point node address into the source address field of the tunnel IPv6 header.**

> "The tunnel entry-point node address is copied to the source
> address
> field in the tunnel IPv6 header during packet encapsulation." — §6.1, `rfc2473.txt:1030-1031`

- Strength: description. Class: wire.
- Check idea: encapsulate original packets. Check that the Source Address of each tunnel IPv6 header equals the configured tunnel entry-point node address.

### RFC2473-STATE-4

**The tunnel exit-point node address is the destination address of the tunnel IPv6 header.**

> "The tunnel exit-point node address is used as IPv6 destination
> address for the tunnel IPv6 header." — §6.2, `rfc2473.txt:1034-1036`

- Strength: description. Class: wire.
- Check idea: configure a tunnel exit-point node address. Check that the Destination Address of the tunnel IPv6 header equals it.

### RFC2473-STATE-5

**The tunnel entry-point node copies the tunnel exit-point node address into the destination address field of the tunnel IPv6 header.**

> "The tunnel exit-point node address is copied to the destination
> address field in the tunnel IPv6 header during packet encapsulation." — §6.2, `rfc2473.txt:1039-1040`

- Strength: description. Class: wire.
- Check idea: encapsulate original packets. Check that the Destination Address of each tunnel IPv6 header equals the configured tunnel exit-point node address.

### RFC2473-STATE-6

**The configuration of the entry-point and exit-point addresses is not subject to IPv6 Autoconfiguration or Neighbor Discovery.**

> "The configuration of the tunnel entry-point and exit-point addresses
> is not subject to IPv6 Autoconfiguration or IPv6 Neighbor Discovery." — §6.2, `rfc2473.txt:1042-1043`

- Strength: description. Class: internal.
- Check idea: change the addresses of the entry-point node by autoconfiguration or by Neighbor Discovery. Check that the tunnel addresses do not change.

### RFC2473-STATE-7

**The tunnel entry-point node sets the hop limit of the tunnel packet independently of the hop limit of the original header.**

> "The "single-hop" mechanism should be implemented by having the tunnel
> entry point node set a tunnel IPv6 header hop limit independently of
> the hop limit of the original header." — §6.3, `rfc2473.txt:1052-1054`

- Strength: should (lower case). Class: wire.
- Check idea: send original packets with different Hop Limit values into a tunnel. Check that the Hop Limit of the tunnel IPv6 header does not depend on them.

### RFC2473-STATE-8

**The tunnel hides the number of IPv6 hops of the tunnel from the original packets.**

> "The "single-hop" mechanism hides from the original IPv6 packets the
> number of IPv6 hops of the tunnel." — §6.3, `rfc2473.txt:1056-1057`

- Strength: description. Class: end-to-end.
- Check idea: send an original packet through a tunnel of several hops. Check that the Hop Limit of the original packet at the exit-point node is one less than at the entry-point node, whatever the number of tunnel hops.

### RFC2473-STATE-9

**The configured tunnel hop limit should be high enough to reach the exit-point node and low enough for a quick expiry in a routing loop.**

> "It is recommended that the tunnel hop limit be configured with a
> value that ensures:" — §6.3, `rfc2473.txt:1059-1060`; and "(a)  that tunnel IPv6 packets can reach  the  tunnel  exit-point
> node" — §6.3, `rfc2473.txt:1071-1072`; and "(b)  a quick expiration of the tunnel packet if a  routing  loop
> occurs within the IPv6 tunnel." — §6.3, `rfc2473.txt:1074-1075`

- Strength: should (lower case "recommended"). Class: internal.
- Check idea: configure a hop limit equal to the tunnel path length. Check that the tunnel packet reaches the tunnel exit-point node. Create a routing loop inside the tunnel and check that the tunnel packet expires.

### RFC2473-STATE-10

**The default tunnel hop limit is the advertised hop limit for a host and the default IPv6 Hop Limit (64) for a router.**

> "The tunnel hop limit default value for hosts is the IPv6 Neighbor
> Discovery advertised hop limit [ND-Spec].  The tunnel hop limit
> default value for routers is the default IPv6 Hop Limit value from
> the Assigned Numbers RFC (64 at the time of writing this document)." — §6.3, `rfc2473.txt:1077-1080`

- Strength: description. Class: internal.
- Check idea: leave the tunnel hop limit unconfigured on a host and on a router. Check the Hop Limit of the tunnel IPv6 header in each case.

### RFC2473-STATE-11

**The tunnel entry-point node copies the tunnel hop limit into the Hop Limit field of each tunnel IPv6 header.**

> "The tunnel hop limit is copied into the hop limit field of the tunnel
> IPv6 header of each packet encapsulated by the tunnel entry-point
> node." — §6.3, `rfc2473.txt:1082-1084`

- Strength: description. Class: wire.
- Check idea: configure a tunnel hop limit and send several original packets. Check that every tunnel IPv6 header carries that Hop Limit.

### RFC2473-STATE-12

**The default tunnel Traffic Class is zero.**

> "The default value is zero." — §6.4, `rfc2473.txt:1090`

- Strength: description. Class: internal.
- Check idea: leave the tunnel Traffic Class unconfigured. Check that the Traffic Class of the tunnel IPv6 header is zero.

### RFC2473-STATE-13

**The configured tunnel Traffic Class says whether the tunnel entry-point node copies the Traffic Class from the original header or sets a pre-configured value.**

> "The configured Packet Traffic
> Class can also indicate whether the value of the Traffic Class field
> in the tunnel header is copied from the original header, or it is set
> to the pre-configured value." — §6.4, `rfc2473.txt:1090-1093`

- Strength: description. Class: internal.
- Check idea: configure the copy choice and send an original packet with a known Traffic Class. Check that the tunnel header holds the same value. Configure a fixed value and check that the tunnel header holds that value.

### RFC2473-STATE-14

**The default tunnel Flow Label is zero.**

> "The default value is zero." — §6.5, `rfc2473.txt:1098-1099`

- Strength: description. Class: internal.
- Check idea: leave the tunnel Flow Label unconfigured. Check that the Flow Label of the tunnel IPv6 header is zero.

### RFC2473-STATE-15

**The tunnel Flow Label is the value that the tunnel entry-point node sets in the Flow Label field of the tunnel header.**

> "The IPv6 Tunnel Flow Label indicates the value that a tunnel entry-
> point node sets in the flow label of a tunnel header." — §6.5, `rfc2473.txt:1097-1098`

- Strength: description. Class: wire.
- Check idea: configure a tunnel Flow Label. Check that every tunnel header carries it.

### RFC2473-STATE-16

**The tunnel Encapsulation Limit says whether the tunnel entry-point node limits the number of encapsulations of the packets that start at that node.**

> "The Tunnel Encapsulation Limit value can indicate whether the entry-
> point node is configured to limit the number of encapsulations of
> tunnel packets originating on that node." — §6.6, `rfc2473.txt:1103-1105`

- Strength: description. Class: internal.
- Check idea: configure the limit, and then remove it. Check that the tunnel packets carry the Tunnel Encapsulation Limit option only in the first case.

### RFC2473-STATE-17

**The Encapsulation Limit is the maximum number of additional encapsulations that the entry-point node permits for a packet.**

> "The IPv6 Tunnel
> Encapsulation Limit is the maximum number of additional
> encapsulations permitted for packets undergoing encapsulation at that
> entry-point node." — §6.6, `rfc2473.txt:1105-1108`

- Strength: description. Class: internal.
- Check idea: configure a limit of N. Nest tunnels and check that the node permits N more encapsulations and no further one.

### RFC2473-STATE-18

**The recommended default value of the Encapsulation Limit is 4.**

> "Recommended default value is 4." — §6.6, `rfc2473.txt:1108`

- Strength: should (lower case "recommended"). Class: internal.
- Check idea: enable the limit without a value. Check that the Tun Encap Lim field of the tunnel packet is 4.

### RFC2473-STATE-19

**An entry-point node that limits nested encapsulations prepends a Destination Options header with a Tunnel Encapsulation Limit option.**

> "An entry-point node
> configured to limit the number of nested encapsulations prepends a
> Destination Options extension header containing a Tunnel
> Encapsulation Limit option to an original packet undergoing
> encapsulation" — §6.6, `rfc2473.txt:1108-1112`

- Strength: description. Class: wire.
- Check idea: configure the limit and send an original packet into the tunnel. Check that the tunnel packet has a Destination Options header with the Tunnel Encapsulation Limit option.

### RFC2473-STATE-20

**The tunnel MTU is the Path MTU between the entry-point and exit-point nodes, minus the size of the tunnel headers.**

> "The tunnel MTU is set dynamically to the Path MTU between the tunnel
> entry-point and the tunnel exit-point nodes, minus the size of the
> tunnel headers" — §6.7, `rfc2473.txt:1116-1118`

- Strength: description. Class: internal.
- Check idea: set a Path MTU on the path between the two nodes. Send original packets of sizes around the expected tunnel MTU. Check that the node treats the size limit as Path MTU minus tunnel header size.

### RFC2473-STATE-21

**The tunnel entry-point node performs Path MTU discovery on the path to the tunnel exit-point node.**

> "The tunnel entry-point node performs Path MTU discovery on the path
> between the tunnel entry-point and exit-point nodes [PMTU-Spec],
> [ICMP-Spec]." — §6.7, `rfc2473.txt:1127-1130`

- Strength: description. Class: error-signal.
- Check idea: send a tunnel packet that is too big for a link on the path. Check that the entry-point node reduces the tunnel MTU after the Packet Too Big message.

### RFC2473-STATE-22

**The tunnel MTU of a nested tunnel is the tunnel MTU of the outer tunnel minus the size of the nested tunnel headers.**

> "The tunnel MTU of a nested tunnel is the tunnel MTU of
> the outer tunnel minus the size of the nested tunnel headers." — §6.7, `rfc2473.txt:1130-1131`

- Strength: description. Class: internal.
- Check idea: nest one tunnel in another. Send original packets of sizes around the expected inner MTU. Check the size limit against the outer tunnel MTU minus the nested tunnel header size.

## SIZE: Tunnel packet size

### RFC2473-SIZE-1

**A tunnel IPv6 packet is an IPv6 packet that starts at the tunnel entry-point node.**

> "A tunnel IPv6 packet resulting from the encapsulation of an original
> packet is considered an IPv6 packet originating from the tunnel
> entry-point node." — §7, `rfc2473.txt:1139-1141`

- Strength: description. Class: end-to-end.
- Check idea: encapsulate an original packet. Check that the tunnel packet follows the rules for an IPv6 packet from a source node, for example the Hop Limit and the fragmentation rules.

### RFC2473-SIZE-2

**A tunnel entry-point node must support the fragmentation of tunnel IPv6 packets.**

> "Therefore, like any source of an IPv6 packet, a
> tunnel entry-point node must support fragmentation of tunnel IPv6
> packets." — §7, `rfc2473.txt:1141-1143`

- Strength: must (lower case). Class: wire.
- Check idea: send an original packet that fits the IPv6 minimum link MTU, so that the tunnel packet exceeds the Path MTU. Check that the tunnel entry-point node sends fragments.

### RFC2473-SIZE-3

**A tunnel intermediate node does not fragment a tunnel packet that it forwards.**

> "A tunnel intermediate node that forwards a tunnel packet to another
> node in the tunnel follows the general IPv6 rule that it must not
> fragment a packet undergoing forwarding." — §7, `rfc2473.txt:1145-1147`

- Strength: must not (lower case). Class: wire.
- Check idea: send a tunnel packet that exceeds the link MTU after an intermediate node. Check that the intermediate node does not send fragments and sends a Packet Too Big message instead.

### RFC2473-SIZE-4

**A tunnel exit-point node applies the strict left-to-right processing of the extension headers of a tunnel packet.**

> "A tunnel exit-point node receiving tunnel packets at the end of the
> tunnel for decapsulation applies the strict left-to-right processing
> rules for extension headers." — §7, `rfc2473.txt:1149-1151`

- Strength: description. Class: end-to-end.
- Check idea: send a tunnel packet with several extension headers before the original packet. Check that the tunnel exit-point node processes them in order, and decapsulates only after the last one.

### RFC2473-SIZE-5

**The tunnel exit-point node reassembles the fragments of a tunnel packet before it determines that an original packet is present.**

> "In the case of a fragmented tunnel
> packet, the fragments are reassembled into a complete tunnel packet
> before determining that an embedded packet is present." — §7, `rfc2473.txt:1151-1153`

- Strength: description. Class: end-to-end.
- Check idea: send a fragmented tunnel packet to the tunnel exit-point node. Check that the node delivers or forwards the original packet only after the last fragment arrives.

### RFC2473-SIZE-6

**An IPv6 original packet that is larger than the IPv6 minimum link MTU and exceeds the tunnel MTU is discarded by the tunnel entry-point node.**

> "if the original IPv6 packet size is larger  than  the  IPv6
> minimum link MTU [IPv6-Spec], the entry-point node discards
> the packet" — §7.1, `rfc2473.txt:1183-1185`

- Strength: description. Class: end-to-end.
- Check idea: send an IPv6 original packet that is larger than 1280 octets and larger than the tunnel MTU. Check that no tunnel packet leaves the entry-point node.

### RFC2473-SIZE-7

**For that discarded IPv6 original packet, the tunnel entry-point node sends an ICMPv6 Packet Too Big message to the source address of the original packet.**

> "and sends an ICMPv6 "Packet Too Big" message to
> the source address of the original packet" — §7.1, `rfc2473.txt:1185-1186`

- Strength: description. Class: error-signal.
- Check idea: send the same IPv6 original packet. Check that the source node of the original packet gets a Packet Too Big message from the entry-point node.

### RFC2473-SIZE-8

**The MTU field of that Packet Too Big message is the larger of the tunnel MTU and the IPv6 minimum link MTU.**

> "with the
> recommended MTU size field set to the tunnel MTU or the
> IPv6 minimum link MTU, whichever is larger, i.e. max
> (tunnel MTU, IPv6 minimum link MTU)." — §7.1, `rfc2473.txt:1186-1189`

- Strength: description. Class: error-signal.
- Check idea: repeat the test with a tunnel MTU above 1280 and with one below 1280. Check that the MTU field is the larger of the tunnel MTU and 1280.

### RFC2473-SIZE-9

**A tunnel entry-point node encapsulates an IPv6 original packet that is not larger than the IPv6 minimum link MTU, even if it exceeds the tunnel MTU.**

> "if the original IPv6 packet is equal or  smaller  than  the  IPv6
> minimum link MTU, the tunnel entry-point node
> encapsulates the original packet" — §7.1, `rfc2473.txt:1192-1195`

- Strength: description. Class: wire.
- Check idea: send an IPv6 original packet of at most 1280 octets whose tunnel packet exceeds the Path MTU. Check that the node sends a tunnel packet or fragments of it.

### RFC2473-SIZE-10

**The tunnel entry-point node fragments the resulting tunnel packet into fragments that do not exceed the Path MTU to the tunnel exit-point.**

> "and subsequently
> fragments the resulting IPv6 tunnel packet into IPv6
> fragments that do not exceed the Path MTU to the tunnel
> exit-point." — §7.1, `rfc2473.txt:1194-1197`

- Strength: description. Class: wire.
- Check idea: run the test above. Check that every fragment is no larger than the Path MTU, and that the fragments reassemble to the tunnel packet.

### RFC2473-SIZE-11

**For an IPv4 original packet with the DF bit set that exceeds the tunnel MTU, the tunnel entry-point node discards the packet and returns an ICMP message.**

> "if in the original IPv4 packet header the Don't Fragment  -
> DF - bit flag is SET, the entry-point node discards the
> packet and returns an ICMP message." — §7.2, `rfc2473.txt:1206-1208`

- Strength: description. Class: error-signal.
- Check idea: send an IPv4 original packet with DF set that exceeds the tunnel MTU. Check that no tunnel packet leaves the node and that the source node gets an ICMP message.

### RFC2473-SIZE-12

**That ICMP message has type "unreachable" and code "packet too big".**

> "The ICMP message has
> the type = "unreachable", the code = "packet too big"" — §7.2, `rfc2473.txt:1208-1209`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check the type and the code of the ICMP message.

### RFC2473-SIZE-13

**The recommended MTU size field of that ICMP message is the tunnel MTU.**

> "and
> the recommended MTU size field set to the size of the
> tunnel MTU" — §7.2, `rfc2473.txt:1209-1211`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the MTU field of the ICMP message equals the tunnel MTU.

### RFC2473-SIZE-14

**For an IPv4 original packet with the DF bit clear that exceeds the tunnel MTU, the tunnel entry-point node encapsulates the packet.**

> "if in the original packet header the Don't Fragment - DF  -
> bit flag is CLEAR, the tunnel entry-point node encapsulates
> the original packet" — §7.2, `rfc2473.txt:1213-1215`

- Strength: description. Class: wire.
- Check idea: send an IPv4 original packet with DF clear that exceeds the tunnel MTU. Check that the node sends a tunnel packet or fragments of it.

### RFC2473-SIZE-15

**The tunnel entry-point node fragments the resulting tunnel packet into fragments that do not exceed the Path MTU to the tunnel exit-point.**

> "and subsequently fragments the
> resulting IPv6 tunnel packet into IPv6 fragments that do
> not exceed the Path MTU to the tunnel exit-point." — §7.2, `rfc2473.txt:1215-1217`

- Strength: description. Class: wire.
- Check idea: run the test above. Check that every fragment is no larger than the Path MTU.

## ERR: Error processing and reporting

### RFC2473-ERR-1

**An error that a node detects while it processes an IPv6 packet is reported by an ICMP message to the source of the packet.**

> "IPv6 Tunneling follows the general rule that an error detected during
> the processing of an IPv6 packet is reported through an ICMP message
> to the source of the packet." — §8, `rfc2473.txt:1221-1223`

- Strength: description. Class: error-signal.
- Check idea: cause an error at a node, for example an expired Hop Limit. Check that the source of the packet gets an ICMP message.

### RFC2473-ERR-2

**A node that is not in any tunnel reports an error directly to the source of the original IPv6 packet.**

> "On a forwarding path that includes IPv6 tunnels, an error detected by
> a node that is not in any tunnel is directly reported to the source
> of the original IPv6 packet." — §8, `rfc2473.txt:1225-1227`

- Strength: description. Class: error-signal.
- Check idea: cause an error at a node on the path before the tunnel entry-point node. Check that the source of the original packet gets the ICMP message from that node.

### RFC2473-ERR-3

**An error that a node inside a tunnel detects is reported to the source of the tunnel packet, the tunnel entry-point node.**

> "An error detected by a node inside a tunnel is reported to the source
> of the tunnel packet, that is, the tunnel entry-point node." — §8, `rfc2473.txt:1239-1240`

- Strength: description. Class: error-signal.
- Check idea: cause an error at an intermediate node of the tunnel. Check that the ICMP message goes to the tunnel entry-point node.

### RFC2473-ERR-4

**The ICMP message to the tunnel entry-point node has the tunnel IPv6 packet, which holds the original packet, as ICMP payload.**

> "The ICMP
> message sent to the tunnel entry-point node has as ICMP payload the
> tunnel IPv6 packet that has the original packet as its payload." — §8, `rfc2473.txt:1240-1242`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the payload of the ICMP message starts with the tunnel IPv6 header and continues with the original packet.

### RFC2473-ERR-5

**Problems with the tunnel header and problems with the tunnel packet are both reported to the tunnel entry-point node.**

> "Both tunnel header and tunnel packet problems are reported to the
> tunnel entry-point node." — §8, `rfc2473.txt:1251-1252`

- Strength: description. Class: error-signal.
- Check idea: cause a tunnel header problem and a tunnel packet problem in turn. Check that the tunnel entry-point node gets an ICMP message in both cases.

### RFC2473-ERR-6

**If a tunnel packet problem comes from a problem with the original packet, the problem is also reported to the source of the original packet.**

> "If a tunnel packet problem is a consequence of a problem with the
> original packet, which is the payload of the tunnel packet, then the
> problem is also reported to the source of the original packet." — §8, `rfc2473.txt:1254-1256`

- Strength: description. Class: error-signal.
- Check idea: send an original packet that causes an error inside the tunnel. Check that the source of the original packet gets an ICMP message.

### RFC2473-ERR-7

**The tunnel entry-point node relays the ICMP message from inside the tunnel to the source of the original IPv6 packet.**

> "To report a problem detected inside the tunnel to the source of an
> original packet, the tunnel entry point node must relay the ICMP
> message received from inside the tunnel to the source of that
> original IPv6 packet." — §8, `rfc2473.txt:1258-1261`

- Strength: must (lower case). Class: error-signal.
- Check idea: send an ICMP error message from inside the tunnel to the tunnel entry-point node. Check that the source of the original packet gets a related ICMP message.

### RFC2473-ERR-8

**The IPv6 layer of the tunnel entry-point node passes the ICMP message from inside the tunnel to the ICMPv6 input.**

> "The IPv6 tunnel entry-point receives an
> ICMP packet from inside the tunnel, marked Tunnel ICMPv6 Message in
> Fig.7. The tunnel entry-point node IPv6 layer passes the received
> ICMP message to the ICMPv6 Input." — §8, `rfc2473.txt:1266-1269`

- Strength: description. Class: internal.
- Check idea: send a tunnel ICMP message to the tunnel entry-point node. Check that the node handles it as an ICMPv6 message.

### RFC2473-ERR-9

**The ICMPv6 input generates an internal error code from the ICMP type and code.**

> "The ICMPv6 Input, based on the ICMP
> type and code [ICMP-Spec] generates an internal "error code"." — §8, `rfc2473.txt:1269-1270`

- Strength: description. Class: internal.
- Check idea: send tunnel ICMP messages of different types and codes. Check that the ICMP message to the source of the original packet differs as the error code differs.

### RFC2473-ERR-10

**The internal error code and the ICMPv6 payload pass to the tunnel error input of the upper layer.**

> "The internal error code, is passed with the "ICMPv6
> message payload" to the upper-layer protocol - in this case the IPv6
> tunnel upper-layer error input." — §8, `rfc2473.txt:1272-1274`

- Strength: description. Class: internal.
- Check idea: send a tunnel ICMP message to the tunnel entry-point node. Check that the node uses its payload to find the tunnel and the original packet.

### RFC2473-ERR-11

**The tunnel error input decapsulates the tunnel IPv6 packet that is the ICMPv6 payload and obtains the original packet.**

> "The IPv6 tunnel error input
> decapsulates the tunnel IPv6 packet, which is the ICMPv6 message
> payload, obtaining the original packet, and thus the original headers" — §8, `rfc2473.txt:1331-1333`

- Strength: description. Class: error-signal.
- Check idea: send a tunnel ICMP message that holds a tunnel packet with a known original packet. Check that the ICMP message to the source node holds that original packet.

### RFC2473-ERR-12

**The tunnel error input passes the error code, the source address of the original packet and the original packet to the error report block of the protocol in the Next Header field.**

> "and dispatches the "internal error code", the source address from the
> original packet header, and the original packet, down to the error
> report block of the protocol identified by the Next Header field in
> the tunnel header immediately preceding the original packet in the
> ICMP message payload." — §8, `rfc2473.txt:1334-1338`

- Strength: description. Class: error-signal.
- Check idea: send tunnel ICMP messages for an IPv6 and for an IPv4 original packet. Check that the report to the source node is an ICMPv6 message in the first case and an ICMPv4 message in the second.

### RFC2473-ERR-13

**For an IPv6 original packet, the ICMPv6 error report builds an ICMP message with type and code from the internal error code and the original packet as payload.**

> "for an IPv6 original packet, the
> ICMPv6 error report builds an ICMP message of a type and code
> according to the "internal error code", containing the "original
> packet" as ICMP payload." — §8, `rfc2473.txt:1353-1356`

- Strength: description. Class: error-signal.
- Check idea: send a tunnel ICMP message for an IPv6 original packet. Check the type, the code and the payload of the ICMP message to the source node.

### RFC2473-ERR-14

**The ICMP message for an IPv6 original packet has the tunnel entry-point node address as source address and the source of the original packet as destination address.**

> "The ICMP message has the tunnel
> entry-point node address as source address, and the original
> packet source node address as destination address." — §8, `rfc2473.txt:1358-1360`

- Strength: description. Class: wire.
- Check idea: run the test above. Check the source and destination addresses of the ICMP message.

### RFC2473-ERR-15

**The tunnel entry-point node sends the ICMP message to the source node of the original IPv6 packet.**

> "The tunnel entry-point
> node sends the ICMP message to the source node of the original
> packet." — §8, `rfc2473.txt:1360-1362`

- Strength: description. Class: wire.
- Check idea: run the test above. Check that the ICMP message arrives at the source node of the original packet.

### RFC2473-ERR-16

**For an IPv4 original packet, the ICMPv4 error report builds an ICMP message with type and code derived from the internal error code and the original packet as payload.**

> "for an IPv4 original packet, the
> ICMPv4 error report builds an ICMP message of a type and code
> derived from the the "internal error code", containing the
> "original packet" as ICMP payload." — §8, `rfc2473.txt:1366-1369`

- Strength: description. Class: error-signal.
- Check idea: send a tunnel ICMP message for an IPv4 original packet. Check the type, the code and the payload of the ICMP message to the source node.

### RFC2473-ERR-17

**The ICMP message for an IPv4 original packet has the tunnel entry-point node IPv4 address as source address and the IPv4 source of the original packet as destination address.**

> "The ICMP message has the tunnel
> entry-point node IPv4 address as source address, and the original
> packet IPv4 source node address as destination address." — §8, `rfc2473.txt:1371-1373`

- Strength: description. Class: wire.
- Check idea: run the test above. Check the source and destination addresses of the ICMP message.

### RFC2473-ERR-18

**The tunnel entry-point node sends the ICMP message to the source node of the original IPv4 packet.**

> "The tunnel entry-point
> node sends the ICMP message to the source node of the original
> packet." — §8, `rfc2473.txt:1373-1375`

- Strength: description. Class: wire.
- Check idea: run the test above. Check that the ICMP message arrives at the source node of the original packet.

## ICMP: Tunnel ICMP messages

### RFC2473-ICMP-1

**A "hop limit exceeded" problem inside the tunnel is reported to the tunnel entry-point node.**

> "This problem is reported to the tunnel entry-
> point node, where the tunnel hop limit can be reconfigured
> to a higher value." — §8.1, `rfc2473.txt:1490-1492`

- Strength: description. Class: error-signal.
- Check idea: set the tunnel hop limit so low that tunnel packets expire inside the tunnel. Check that the tunnel entry-point node gets a Time Exceeded message.

### RFC2473-ICMP-2

**The "hop limit exceeded" problem is also reported to the source of the original packet.**

> "The problem is further reported to the
> source of the original packet as described in section 8.2,
> or 8.3." — §8.1, `rfc2473.txt:1492-1494`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the source of the original packet gets an ICMP message.

### RFC2473-ICMP-3

**An "unreachable node" problem inside the tunnel is reported to the tunnel entry-point node.**

> "One of the nodes in the tunnel is not or is no longer
> reachable.  This problem is reported to the tunnel entry-
> point node" — §8.1, `rfc2473.txt:1498-1500`

- Strength: description. Class: error-signal.
- Check idea: make a node inside the tunnel unreachable. Check that the tunnel entry-point node gets a Destination Unreachable message.

### RFC2473-ICMP-4

**The tunnel entry-point node should be reconfigured with a valid and active path between the entry-point and the exit-point of the tunnel.**

> "which should be reconfigured with a valid and
> active path between the entry and exit-point of the tunnel." — §8.1, `rfc2473.txt:1500-1501`

- Strength: should (lower case). Class: internal.
- Check idea: this is an action of the network operator. Check that a tunnel works again after the operator restores a valid path.

### RFC2473-ICMP-5

**The "unreachable node" problem is also reported to the source of the original packet.**

> "The problem is further reported to the source of the
> original packet as described in section 8.2, or 8.3." — §8.1, `rfc2473.txt:1503-1504`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the source of the original packet gets an ICMP message.

### RFC2473-ICMP-6

**A Parameter Problem message that points to a valid Tunnel Encapsulation Limit option with the value one shows that the tunnel packet exceeded the maximum number of encapsulations.**

> "A Parameter Problem ICMP message pointing to a valid Tunnel
> Encapsulation Limit Destination header with a Tun Encap Lim
> field value set to one is an indication that the tunnel" — §8.1, `rfc2473.txt:1508-1510`; and "packet exceeded the maximum number of encapsulations
> allowed." — §8.1, `rfc2473.txt:1519-1520`

- Strength: description. Class: error-signal.
- Check idea: nest tunnels beyond the limit. Check that the tunnel entry-point node treats a Parameter Problem message that points to the option as the limit error.

### RFC2473-ICMP-7

**The "parameter problem" about the encapsulation limit is also reported to the source of the original packet.**

> "The problem is further reported to the source of
> the original packet as described in section 8.2, or 8.3." — §8.1, `rfc2473.txt:1520-1521`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the source of the original packet gets an ICMP message.

### RFC2473-ICMP-8

**The three problems are reported to the source of the original IPv6 packet as a generic "unreachable" problem caused by a "link problem".**

> "The above three problems detected inside the tunnel, which are a
> tunnel configuration and a tunnel topology problem, are reported to
> the source of the original IPv6 packet, as a tunnel generic
> "unreachable" problem caused by a "link problem"" — §8.1, `rfc2473.txt:1523-1526`

- Strength: description. Class: error-signal.
- Check idea: cause each of the three problems. Check that the source of the original packet gets the same kind of unreachable message in every case.

### RFC2473-ICMP-9

**A tunnel entry-point node that gets a Packet Too Big message uses it to set or adjust the tunnel MTU.**

> "- by a receiving tunnel entry-point node to set or adjust
> the tunnel MTU" — §8.1, `rfc2473.txt:1536-1537`

- Strength: description. Class: internal.
- Check idea: send a Packet Too Big message with a smaller MTU to the tunnel entry-point node. Check that the node then limits original packets to that MTU minus the tunnel header size.

### RFC2473-ICMP-10

**A tunnel entry-point node uses the Packet Too Big information to tell the source of an original packet the MTU size to use towards the entry-point node.**

> "- by a sending tunnel entry-point node to indicate to the
> source of an original packet the MTU size that should be
> used in sending IPv6 packets towards the tunnel entry-point
> node." — §8.1, `rfc2473.txt:1539-1542`

- Strength: should (lower case), for the MTU size that the source of the original packet uses. Class: error-signal.
- Check idea: send an original packet that is too big. Check that the Packet Too Big message to its source holds the MTU for the tunnel.

### RFC2473-ICMP-11

**The tunnel entry-point node builds the ICMP and IPv6 headers of the message to the source of an IPv6 original packet.**

> "The tunnel entry-point node builds the ICMP and IPv6 headers of the
> ICMP message that is sent to the source of the original packet as
> follows:" — §8.2, `rfc2473.txt:1546-1548`

- Strength: description. Class: wire.
- Check idea: cause a tunnel error for an IPv6 original packet. Check that the source of the original packet gets an ICMPv6 message in an IPv6 packet.

### RFC2473-ICMP-12

**The source address of that IPv6 packet is a valid unicast address of the outgoing interface.**

> "A valid unicast IPv6 address of the outgoing
> interface." — §8.2, `rfc2473.txt:1554-1555`

- Strength: description. Class: wire.
- Check idea: run the test above. Check that the source address is a unicast address of the outgoing interface.

### RFC2473-ICMP-13

**The destination address of that IPv6 packet is copied from the source address of the original IPv6 header.**

> "Copied from the Source Address field of the Original
> IPv6 header." — §8.2, `rfc2473.txt:1559-1560`

- Strength: description. Class: wire.
- Check idea: run the test above. Check that the destination address equals the source address of the original packet.

### RFC2473-ICMP-14

**For hop limit exceeded, unreachable node, and a parameter problem on a zero Tun Encap Lim, the ICMPv6 type is 1, "unreachable node".**

> "For any of the following tunnel ICMP error messages:" — §8.2, `rfc2473.txt:1564`; and "pointing to a valid Tunnel Encapsulation
> Limit destination header with the Tun Encap Lim field set to a
> value zero:" — §8.2, `rfc2473.txt:1577-1579`; and "Type 1 - unreachable node" — §8.2, `rfc2473.txt:1581`

- Strength: description. Class: error-signal.
- Check idea: cause each of the three tunnel errors for an IPv6 original packet. Check that the ICMPv6 type to the source of the original packet is 1.

### RFC2473-ICMP-15

**For the same three tunnel errors, the ICMPv6 code is 3, "address unreachable".**

> "Code 3 - address unreachable" — §8.2, `rfc2473.txt:1583`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the ICMPv6 code is 3.

### RFC2473-ICMP-16

**For a tunnel "packet too big" message, the ICMPv6 type is 2.**

> "For tunnel ICMP error message "packet too big":" — §8.2, `rfc2473.txt:1585`; and "Type 2 - packet too big" — §8.2, `rfc2473.txt:1587`

- Strength: description. Class: error-signal.
- Check idea: send a Packet Too Big message to the tunnel entry-point node for an IPv6 original packet. Check that the ICMPv6 type to the source node is 2.

### RFC2473-ICMP-17

**For a tunnel "packet too big" message, the ICMPv6 code is 0.**

> "Code 0" — §8.2, `rfc2473.txt:1589`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the ICMPv6 code is 0.

### RFC2473-ICMP-18

**The MTU field of that message is the MTU field of the tunnel ICMP message minus the length of the tunnel headers.**

> "The MTU field from the tunnel ICMP message minus
> the length of the tunnel headers." — §8.2, `rfc2473.txt:1591-1592`

- Strength: description. Class: error-signal.
- Check idea: run the test above with a known MTU value. Check the MTU field of the message to the source node.

### RFC2473-ICMP-19

**The tunnel entry-point node sends a Packet Too Big message to the source of an IPv6 original packet only if the original packet is larger than the IPv6 minimum link MTU.**

> "an ICMP "packet too
> big" message is sent to the source of the original packet only if the
> original packet size is larger than the minimum link MTU size
> required for IPv6 [IPv6-Spec]." — §8.2, `rfc2473.txt:1594-1597`

- Strength: description. Class: error-signal.
- Check idea: send an IPv6 original packet of at most 1280 octets and a Packet Too Big message for it. Check that the source node gets no Packet Too Big message.

### RFC2473-ICMP-20

**The tunnel entry-point node builds the ICMP and IPv4 headers of the message to the source of an IPv4 original packet.**

> "The tunnel entry-point node builds the ICMP and IPv4 header of the
> ICMP message that is sent to the source of the original packet as
> follows:" — §8.3, `rfc2473.txt:1601-1603`

- Strength: description. Class: wire.
- Check idea: cause a tunnel error for an IPv4 original packet. Check that the source of the original packet gets an ICMPv4 message in an IPv4 packet.

### RFC2473-ICMP-21

**The source address of that IPv4 packet is a valid unicast address of the outgoing interface.**

> "A valid unicast IPv4 address of the outgoing
> interface." — §8.3, `rfc2473.txt:1609-1610`

- Strength: description. Class: wire.
- Check idea: run the test above. Check that the source address is a unicast address of the outgoing interface.

### RFC2473-ICMP-22

**The destination address of that IPv4 packet is copied from the source address of the original IPv4 header.**

> "Copied from the Source Address field of the Original
> IPv4 header." — §8.3, `rfc2473.txt:1614-1615`

- Strength: description. Class: wire.
- Check idea: run the test above. Check that the destination address equals the source address of the original packet.

### RFC2473-ICMP-23

**For hop limit exceeded, unreachable node, and a parameter problem on a zero Tun Encap Lim, the ICMPv4 type is 3, destination unreachable.**

> "For any of the following tunnel ICMP error messages:" — §8.3, `rfc2473.txt:1619`; and "pointing to a valid Tunnel Enacpsulation
> Limit destination header with the Tun Encap Lim field set to a
> value zero:" — §8.3, `rfc2473.txt:1633-1635`; and "Type 3 - destination unreachable" — §8.3, `rfc2473.txt:1637`

- Strength: description. Class: error-signal.
- Check idea: cause each of the three tunnel errors for an IPv4 original packet. Check that the ICMPv4 type to the source of the original packet is 3.

### RFC2473-ICMP-24

**For the same three tunnel errors, the ICMPv4 code is 1, host unreachable.**

> "Code 1 - host unreachable" — §8.3, `rfc2473.txt:1639`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the ICMPv4 code is 1.

### RFC2473-ICMP-25

**For a tunnel "packet too big" message and an IPv4 original packet, the ICMPv4 type is 3, destination unreachable.**

> "For a tunnel ICMP error message "packet too big":" — §8.3, `rfc2473.txt:1641`; and "Type 3 - destination unreachable" — §8.3, `rfc2473.txt:1643`

- Strength: description. Class: error-signal.
- Check idea: send a Packet Too Big message to the tunnel entry-point node for an IPv4 original packet. Check that the ICMPv4 type to the source node is 3.

### RFC2473-ICMP-26

**For that message, the ICMPv4 code is 4, packet too big.**

> "Code 4 - packet too big" — §8.3, `rfc2473.txt:1645`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the ICMPv4 code is 4.

### RFC2473-ICMP-27

**The MTU field of that ICMPv4 message is the MTU field of the tunnel ICMP message minus the length of the tunnel headers.**

> "The MTU field from the tunnel ICMP message minus
> the length of the tunnel headers." — §8.3, `rfc2473.txt:1647-1648`

- Strength: description. Class: error-signal.
- Check idea: run the test above with a known MTU value. Check the MTU field of the message to the source node.

### RFC2473-ICMP-28

**The tunnel entry-point node sends a Packet Too Big message to the source of an IPv4 original packet if the DF bit of the original packet is set.**

> "an ICMP
> "packet too big" message is sent to the original IPv4 packet source
> node if the the original IPv4 header has the DF - don't fragment -
> bit flag SET." — §8.3, `rfc2473.txt:1650-1653`

- Strength: description. Class: error-signal.
- Check idea: send an IPv4 original packet with DF set, and then one with DF clear, that each cause a Packet Too Big message. Check that only the first one causes a message to the source node.

### RFC2473-ICMP-29

**The inner tunnel entry-point node relays an ICMP error message from the inner tunnel to the outer tunnel entry-point node.**

> "In case of an error uncovered with a nested tunnel packet, the inner
> tunnel entry-point, which receives the ICMP error message from the
> inner tunnel reporting node, relays the ICMP message to the outer
> tunnel entry-point following the mechanisms described in sections
> 8.,8.1, 8.2, and 8.3." — §8.4, `rfc2473.txt:1657-1661`

- Strength: description. Class: error-signal.
- Check idea: nest two tunnels and cause an error inside the inner tunnel. Check that the outer tunnel entry-point node gets an ICMP message from the inner tunnel entry-point node.

### RFC2473-ICMP-30

**The outer tunnel entry-point node relays the ICMP message to the source of the original packet by the same mechanisms.**

> "Further, the outer tunnel entry-point relays
> the ICMP message to the source of the original packet, following the
> same mechanisms." — §8.4, `rfc2473.txt:1661-1663`

- Strength: description. Class: error-signal.
- Check idea: run the test above. Check that the source of the original packet gets an ICMP message from the outer tunnel entry-point node.

## SEC: Security considerations

### RFC2473-SEC-1

**The entry-point node of a secure tunnel performs the security algorithms on the packet and prepends one or more security headers to the tunnel headers.**

> "the entry-point node of the tunnel performs
> security algorithms on the packet and prepends as part of the tunnel
> headers one or more security headers" — §9, `rfc2473.txt:1674-1676`

- Strength: description. Class: wire.
- Check idea: configure a secure tunnel. Check that the tunnel packet carries an AH or ESP header as part of the tunnel headers.

### RFC2473-SEC-2

**The exit-point node of a secure tunnel performs the security algorithms and processes the tunnel security headers as part of the tunnel headers processing.**

> "The exit-point node of a secure IPv6 tunnel performs security
> algorithms and processes the tunnel security header[s] as part of the
> tunnel headers processing described earlier" — §9, `rfc2473.txt:1687-1689`

- Strength: description. Class: end-to-end.
- Check idea: send a secure tunnel packet with a valid and then with an invalid security header. Check that the exit-point node decapsulates only the valid one.

### RFC2473-SEC-3

**The exit-point node discards the tunnel security headers with the rest of the tunnel headers after it completes the tunnel headers processing.**

> "The exit-point node discards
> the tunnel security header[s] with the rest of the tunnel headers
> after tunnel headers processing completion." — §9, `rfc2473.txt:1690-1692`

- Strength: description. Class: end-to-end.
- Check idea: send a secure tunnel packet. Check that the original packet that the exit-point node forwards or delivers has no security header from the tunnel.

### RFC2473-SEC-4

**The security of the tunnel packets does not depend on, and does not interact with, the security of the original packets.**

> "There is no dependency or interaction between the security level and
> mechanisms applied to the tunnel packets and the security applied to
> the original packets which are the payloads of the tunnel packets." — §9, `rfc2473.txt:1699-1701`

- Strength: description. Class: end-to-end.
- Check idea: send an original packet that has its own security header through a secure tunnel. Check that the tunnel security changes nothing in the original packet.

### RFC2473-SEC-5

**Each inner tunnel of nested tunnels may have its own security services, independent of the outer tunnels and of the end-to-end security.**

> "In case of nested tunnels, each inner tunnel may have its own set of
> security services, independently from those of the outer tunnels, or
> of those between the source and destination of the original packet." — §9, `rfc2473.txt:1702-1704`

- Strength: may (lower case). Class: wire.
- Check idea: nest two tunnels and secure only the inner one. Check that the inner tunnel packet has a security header and the outer tunnel packet adds none.

## APP: Appendix A

### RFC2473-APP-1

**A single tunnel entry-point node can avoid recursive encapsulation by checking that the packet to encapsulate does not start on the entry-point node.**

> "a recursive encapsulation can be avoided in case of a
> single tunnel (non-inner), by checking that the packet to be
> encapsulated is not originated on the entry-point node." — §A.1.1, `rfc2473.txt:1832-1834`

- Strength: description. Class: end-to-end.
- Check idea: create a routing loop that returns a tunnel packet to its own entry-point node. Check that the node does not encapsulate the packet again.

## What the catalog leaves out

The catalog leaves out the parts of the document that state no behavior of a node: the headings, the figures, the page breaks, the definitions of terms that no rule follows from, the explanations and the rationale, and the informative Appendix A except one mechanism. "May" in plain English ("these tunnels may look like") is not a keyword. The parts, by line:

- Lines 83-84, 87-89, 97-99, 101-103: Introduction: the name of the packet, scope, and the RFC 2119 statement (101-103; it names the keywords in capitals and states no rule; the lines 101-102 match the keyword count for that reason).
- Lines 105-133, 137-149, 150-153, 162-165, 175-198: Terminology: definitions of terms without rule (original packet, header, tunnel, end-node, tunnel packet, entry-point, exit-point, IPv6 tunnel, tunnel hop limit, inner and outer tunnel, nested terms, recursive encapsulation). Page-break lines 114-118 and 170-174 are also here.
- Lines 204-210, 219-233, 237-254, 258-286, 291: Section 3: the "virtual link" description (206-210), the heading, figure 1 and 2, the Note introduction (231-233), the remark on anycast work (237-239) and the "may look like" of lines 236-237 (plain English, not a keyword). Page-break lines 226-230 and 282-286 are also here.
- Lines 292-293, 314-342, 349: Section 3.1: heading, figure 3, page-break lines 338-342.
- Lines 350-351, 359-381, 391-398, 402, 406: Sections 3.2 to 3.3: headings, figure 4, page-break lines 394-398.
- Lines 407-424, 446-492, 503-517, 541, 544, 548, 552, 558-566, 573-580, 584: Section 3.4: introduction, note on the protocols (412-420), figure 5 (455-488), headings of the paths, the two Implementation Notes (511-514, 574-579; informative), page-break lines. The sentence on line 422-423 only introduces (u.i) and (u.o).
- Lines 585-586, 590-592, 599-644: Section 4: heading, the explanation of outer and inner tunnels (589-592), figure 6, heading 4.1.
- Lines 648-652, 657-658, 661, 666-678: Section 4.1: the remark that the size limit is not effective (649-651), the explanation that new nested encapsulation probably gives more fragmentation (657-659; rationale), the word "proposed" on line 662 is in NEST-9, page-break lines.
- Lines 679-680, 699-704, 706-708, 710, 714, 719, 722, 726-734, 752-757, 783-790, 796, 800: Section 4.1.1: headings, the format figure line 702-706 (the field rows are in LIM entries), the rationale for a Destination Options header (751-756), page-break lines. The word "required" on line 736 is in LIM-12 and is not one of must, should, may.
- Lines 804-805, 809-811, 819-832, 837-846, 853, 858-861: Sections 4.1.2 and 4.1.3: headings, the consequence of loopback encapsulation (809-810), the explanation of routing-loop recursion (822-831), page-break lines, the pointer to Appendix A (859-860).
- 862-863, 866, 870, 872, 876, 878, 882, 884, 887, 889, 895-902, 915, 917, 920, 926, 928, 932, 934, 938: headings, field names, blank lines and page headers/footers of §5.
- 945-958, 965-973, 978, 985, 989, 993, 997, 999, 1002, 1006-1014, 1018: page breaks, the figure of the Destination Options header (966-970), field names and blank lines of §5.1. The figure is drawn from the field entries EXT-3 to EXT-11.
- 1019-1023: heading of §6 and its lead-in sentence "The IPv6 tunnel state variables, some of which are or may be configured ..." (an introduction to the list; the "may be" is plain English, not a keyword).
- 1024-1025, 1029, 1032, 1044-1046: headings and blank lines.
- 1037-1038: "A tunnel acts like a virtual point to point link between the entry-point node and exit-point node." Explanation of the model.
- 1047-1050: the "single-hop virtual link" model of the tunnel. Explanation; the rules that follow from it are STATE-7 and STATE-8.
- 1061-1070, 1073, 1076, 1081, 1085-1087, 1094-1096, 1100-1102, 1113-1115, 1119-1126, 1132: page breaks, headings, blank lines.
- 1133-1137: lead-in of §7. "may require fragmentation" is plain English (a consequence, not a rule); the rule is SIZE-2.
- 1154-1164: Note on fragments to an anycast exit-point address. Explanation of a problem; "must arrive at the same destination" states a need of reassembly, not a rule on a tunnel node.
- 1165-1182, 1198-1205, 1212, 1218: headings, the condition lead-in of §7.1 and §7.2 (included in the quotes of SIZE-6 to SIZE-15 by their conditions), page breaks.
- 1219-1220, 1224, 1228-1238, 1243: heading, blank lines and page break of §8.
- 1244-1250: the two possible causes of a packet error (tunnel header, tunnel packet). Classification; the rule on them is ERR-5.
- 1262-1265, 1271, 1275-1330: lead-in of the example, the figure Fig.7 (error reporting flow in a node) and its caption.
- 1339-1352, 1357, 1363-1365, 1370, 1376-1378: lead-in lines, the case labels (a) and (b), page break.
- 1377-1480: lead-in, figure Fig.8 (ICMP error reporting and processing), its sub-figures (a) to (d.2) and its caption. The rules that the figure shows are in ERR-11 to ERR-18.
- 1481-1485, 1486-1487, 1495-1497, 1502, 1505-1507, 1511-1518, 1522, 1527-1535, 1538, 1543-1545: headings, the names of the problems, blank lines and page breaks. The text "The tunnel has a misconfigured hop limit, or contains a routing loop, and packets do not reach the tunnel exit-point node" (1488-1490) explains the cause of the hop limit problem. Lines 1529-1531, "packet too big: The tunnel packet exceeds the tunnel Path MTU", define the term; the behavior is in ICMP-9 and ICMP-10.
- 1549-1553, 1556-1558, 1561-1563, 1565-1576, 1580, 1582, 1584, 1586, 1588, 1590, 1593, 1598-1600, 1604-1608, 1611-1613, 1616-1618, 1620-1632, 1636, 1638, 1640, 1642, 1644, 1646, 1649, 1654-1656: headings, field labels, blank lines and page breaks of §8.2 and §8.3.
- 1664-1672: heading of §9. Lines 1667-1671 say that a tunnel can be secured by securing the path, and name the IPsec documents and gateway-to-gateway use: reference and explanation. The "may act as" of 1670 is plain English.
- 1673, 1678-1686, 1693: blank lines and page break of §9.
- 1694-1698: "The degree of integrity, authentication, and confidentiality ... depend on the type of security header ... and parameters configured in the Security Association." Explanation of what the security level depends on.
- 1705-1798: acknowledgments, references, authors' addresses and page break (one bullet, as the brief says).
- 1799-1832, 1835-1966: Appendix A, informative: the risk factors of recursive encapsulation by tunnel type (A.1.1) and by route type (A.1.2), apart from APP-1. The "may occur" of line 1898 is plain English, not a keyword. Lines 1850-1854 and 1906-1910 are page breaks; 1922-1961 are blank.
