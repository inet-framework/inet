# IPv6 tunnel checks — category decisions

> **Kind:** decision · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [test-anatomy.md](../../../design/test-anatomy.md)

Step 9 artifact of the standards test workflow. For each check, this document records the category the check belongs to, confirmed after the run, and the reason. The categories and what each can establish are in [test-anatomy.md](../../../design/test-anatomy.md#the-categories); the rule that the category must match the claim is [TR-CAT-MATCH](../../../rule/testing.md#tr-cat-match).

## The decision, per check

All 18 checks of this pass are **protocol tests**, and their 23 tests are all in `tests/protocol/ipv6tunnel/`. For the classes `wire`, `encoding`, `end-to-end` and `error-signal`, the prediction that step 3 made from the observation class held. For the class `internal`, it held too: each internal statement of a check is a tunnel state variable — the tunnel hop limit, the tunnel Traffic Class, the tunnel MTU — whose value shows in a header on the link, or in the size of the packets that the entry point sends.

| Check | Observation class of its statements | Category | Reason |
| --- | --- | --- | --- |
| [The tunnel header](../../protocol/ipv6tunnel/checks/encapsulation.md#the-tunnel-header) | wire, encoding | protocol test | The octets of the tunnel header and of the original packet in one frame. |
| [The original Hop Limit at the entry point](../../protocol/ipv6tunnel/checks/encapsulation.md#the-original-hop-limit-at-the-entry-point) | end-to-end, wire | protocol test | The Hop Limit of one datagram on two links. |
| [The tunnel hop limit](../../protocol/ipv6tunnel/checks/encapsulation.md#the-tunnel-hop-limit) | wire, internal | protocol test | The tunnel Hop Limit of two flows on one link. |
| [The tunnel as one hop](../../protocol/ipv6tunnel/checks/encapsulation.md#the-tunnel-as-one-hop) | end-to-end | protocol test | The Hop Limit of the datagram after the tunnel. |
| [The Traffic Class and the Flow Label of the tunnel header](../../protocol/ipv6tunnel/checks/encapsulation.md#the-traffic-class-and-the-flow-label-of-the-tunnel-header) | wire, internal | protocol test | Two fields of the tunnel header, beside the Traffic Class of the original. |
| [The entry point as the source](../../protocol/ipv6tunnel/checks/encapsulation.md#the-entry-point-as-the-source) | end-to-end, wire | protocol test | The tunnel packet of an own datagram on the link, and its delivery. |
| [Processing inside the tunnel](../../protocol/ipv6tunnel/checks/tunnel.md#processing-inside-the-tunnel) | end-to-end | protocol test | The two IPv6 headers of one datagram before and after the intermediate node. |
| [Decapsulation at the exit point](../../protocol/ipv6tunnel/checks/tunnel.md#decapsulation-at-the-exit-point) | end-to-end, wire | protocol test | The datagram after the exit point, and its delivery. |
| [The exit point as the destination](../../protocol/ipv6tunnel/checks/tunnel.md#the-exit-point-as-the-destination) | end-to-end | protocol test | The delivery at the exit point, and the absence of the datagram on the next link. |
| [A tunnel in one direction](../../protocol/ipv6tunnel/checks/tunnel.md#a-tunnel-in-one-direction) | wire | protocol test | The headers of the replies on the link inside the tunnel. |
| [Nested encapsulation](../../protocol/ipv6tunnel/checks/nesting.md#nested-encapsulation) | wire, end-to-end | protocol test | The number and the order of the IPv6 headers on each link. |
| [The encapsulation limit of a nested tunnel](../../protocol/ipv6tunnel/checks/nesting.md#the-encapsulation-limit-of-a-nested-tunnel) | wire, encoding, end-to-end | protocol test | The octets of the Destination Options header on two links. |
| [An encapsulation limit of zero](../../protocol/ipv6tunnel/checks/nesting.md#an-encapsulation-limit-of-zero) | end-to-end, error-signal | protocol test | The absence of the packet after the inner entry point, and the ICMPv6 messages on two links. |
| [Loopback encapsulation](../../protocol/ipv6tunnel/checks/nesting.md#loopback-encapsulation) | end-to-end | protocol test | The packets that the entry point puts into its tunnel, seen at the input of the tunnel interface. |
| [A tunnel packet too big for the first link](../../protocol/ipv6tunnel/checks/size.md#a-tunnel-packet-too-big-for-the-first-link) | wire, end-to-end | protocol test | The sizes of the fragments on the link, and the reassembled datagram. |
| [An original packet too big for the tunnel](../../protocol/ipv6tunnel/checks/size.md#an-original-packet-too-big-for-the-tunnel) | end-to-end, error-signal, internal | protocol test | The absence of the datagram on the link, and the Packet Too Big at the source. |
| [The tunnel MTU after a Packet Too Big from inside the tunnel](../../protocol/ipv6tunnel/checks/size.md#the-tunnel-mtu-after-a-packet-too-big-from-inside-the-tunnel) | error-signal, internal, wire | protocol test | The ICMPv6 messages on two links, and the sizes of the later tunnel packets. |
| [An error inside the tunnel](../../protocol/ipv6tunnel/checks/errors.md#an-error-inside-the-tunnel) | error-signal, wire | protocol test | The ICMPv6 message of the node inside the tunnel, and the one that the entry point relays. |

## The statements that belong in another suite

| Statements | Category | Why |
| --- | --- | --- |
| the Path MTU discovery of the entry point over time (RFC2473-STATE-21, with the aging of a learned Path MTU of the Path MTU documents) | a protocol test at level 4 | a learned value that changes and ages, which a check measures over time |
| the configuration checks of the entry point (RFC2473-STATE-2, LOOP-2) | a module test, if a model claims them | a refusal at configuration time shows in the start of the run, not on a link |

## A category this pass did not need

No check needs a module test: every checked behavior shows in a frame on a link, in a datagram that a host delivers, or in the packets that the tunnel interface takes. No check needs a fingerprint test: the pass locks behaviors to the standard, not trajectories to a reference run.
