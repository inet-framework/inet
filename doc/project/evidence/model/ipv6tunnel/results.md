# IPv6 tunnel — run results and model analysis

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../../protocol/ipv6tunnel/checks.md), [features.md](../../protocol/ipv6tunnel/features.md), [coverage.md](coverage.md)

Step 7 artifact of the standards test workflow for the IPv6 tunnel level 2 pass. This is the first document of the pass that may name the simulation model and reference code, and it does both: the verdicts of the run, the class of every failure, and where the model implements, or fails to implement, each checked behavior.

## Run record

- Date: 2026-10-29 10:47 +0100
- INET: branch `topic/standards-tests-ipv6tunnel-level2`, commit `c257a399d8`, tree clean
- Trees: src `23691e83dc`, tests/protocol `4cecc7bdd8`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`; only IDE project files under `ui/` differ from the commit)
- Build: debug, built from this commit in the worktree. The tools of `omnetpp-6.x` (`opp_msgtool` and others) are coverage builds whose libraries are missing, so the build ran them with the release libraries under the coverage names on `LD_LIBRARY_PATH`; the generated code is the same.
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/ipv6tunnel$'`

23 tests: 14 PASS, 9 FAIL, 4 of them declared expected.

## Verdicts

One row per test. The check sections are in [`checks/`](../../protocol/ipv6tunnel/checks); the statements are those of the `Checks:` line of each section. A test ends at its first failure, so where two rules of one check could both fail, each rule has a test of its own: the tunnel hop limit has two tests, and a check with two runs has one test for each run.

| Test | Check | Verdict | Class |
| --- | --- | --- | --- |
| `Rfc2473TunnelHeader` | [The tunnel header](../../protocol/ipv6tunnel/checks/encapsulation.md#the-tunnel-header) | PASS | — |
| `Rfc2473OriginalHopLimit` | [The original Hop Limit at the entry point](../../protocol/ipv6tunnel/checks/encapsulation.md#the-original-hop-limit-at-the-entry-point) | PASS | — |
| `Rfc2473TunnelHopLimitIndependent` | [The tunnel hop limit](../../protocol/ipv6tunnel/checks/encapsulation.md#the-tunnel-hop-limit) | PASS | — |
| `Rfc2473TunnelHopLimitDefault` | [The tunnel hop limit](../../protocol/ipv6tunnel/checks/encapsulation.md#the-tunnel-hop-limit) | FAIL at observation 3 | defect, [gap 1](#gap-1-defect--the-tunnel-hop-limit-is-30) |
| `Rfc2473SingleHop` | [The tunnel as one hop](../../protocol/ipv6tunnel/checks/encapsulation.md#the-tunnel-as-one-hop) | PASS | — |
| `Rfc2473TrafficClassFlowLabel` | [The Traffic Class and the Flow Label of the tunnel header](../../protocol/ipv6tunnel/checks/encapsulation.md#the-traffic-class-and-the-flow-label-of-the-tunnel-header) | PASS | — |
| `Rfc2473EntryPointIsSource` | [The entry point as the source](../../protocol/ipv6tunnel/checks/encapsulation.md#the-entry-point-as-the-source) | PASS | — |
| `Rfc2473IntermediateNode` | [Processing inside the tunnel](../../protocol/ipv6tunnel/checks/tunnel.md#processing-inside-the-tunnel) | PASS | — |
| `Rfc2473Decapsulation` | [Decapsulation at the exit point](../../protocol/ipv6tunnel/checks/tunnel.md#decapsulation-at-the-exit-point) | PASS | — |
| `Rfc2473ExitPointIsDestination` | [The exit point as the destination](../../protocol/ipv6tunnel/checks/tunnel.md#the-exit-point-as-the-destination) | PASS | — |
| `Rfc2473OneDirection` | [A tunnel in one direction](../../protocol/ipv6tunnel/checks/tunnel.md#a-tunnel-in-one-direction) | PASS | — |
| `Rfc2473BothDirections` | [A tunnel in one direction](../../protocol/ipv6tunnel/checks/tunnel.md#a-tunnel-in-one-direction) | PASS | — |
| `Rfc2473NestedInnerTunnel` | [Nested encapsulation](../../protocol/ipv6tunnel/checks/nesting.md#nested-encapsulation) | PASS | — |
| `Rfc2473NestedSameEntryPoint` | [Nested encapsulation](../../protocol/ipv6tunnel/checks/nesting.md#nested-encapsulation) | PASS | — |
| `Rfc2473EncapsulationLimitNested` | [The encapsulation limit of a nested tunnel](../../protocol/ipv6tunnel/checks/nesting.md#the-encapsulation-limit-of-a-nested-tunnel) | FAIL at observation 1, declared expected | unimplemented feature, [gap 6](#gap-6-unimplemented-feature--no-tunnel-encapsulation-limit-option) |
| `Rfc2473EncapsulationLimitZero` | [An encapsulation limit of zero](../../protocol/ipv6tunnel/checks/nesting.md#an-encapsulation-limit-of-zero) | FAIL at observation 1, declared expected | unimplemented feature, [gap 6](#gap-6-unimplemented-feature--no-tunnel-encapsulation-limit-option) |
| `Rfc2473LoopbackEncapsulation` | [Loopback encapsulation](../../protocol/ipv6tunnel/checks/nesting.md#loopback-encapsulation) | FAIL at observation 2, declared expected | unimplemented feature, [gap 8](#gap-8-unimplemented-feature--no-check-against-loopback-encapsulation) |
| `Rfc2473FragmentedTunnelPacket` | [A tunnel packet too big for the first link](../../protocol/ipv6tunnel/checks/size.md#a-tunnel-packet-too-big-for-the-first-link) | PASS | — |
| `Rfc2473OriginalTooBig` | [An original packet too big for the tunnel](../../protocol/ipv6tunnel/checks/size.md#an-original-packet-too-big-for-the-tunnel) | FAIL at observation 2 | defect, [gap 2](#gap-2-defect--the-tunnel-mtu-is-a-fixed-1500-octets) |
| `Rfc2473TunnelMtuPacketTooBig` | [The tunnel MTU after a Packet Too Big from inside the tunnel](../../protocol/ipv6tunnel/checks/size.md#the-tunnel-mtu-after-a-packet-too-big-from-inside-the-tunnel) | FAIL after observation 1: the run stops | defect, [gap 3](#gap-3-defect--an-icmpv6-error-about-a-tunnel-packet-stops-the-run) |
| `Rfc2473TunnelMtuFragments` | [The tunnel MTU after a Packet Too Big from inside the tunnel](../../protocol/ipv6tunnel/checks/size.md#the-tunnel-mtu-after-a-packet-too-big-from-inside-the-tunnel) | FAIL after observation 1: the run stops | defect, [gap 3](#gap-3-defect--an-icmpv6-error-about-a-tunnel-packet-stops-the-run) |
| `Rfc2473ErrorUnreachableNode` | [An error inside the tunnel](../../protocol/ipv6tunnel/checks/errors.md#an-error-inside-the-tunnel) | FAIL after observation 2: the run stops | defect, [gap 3](#gap-3-defect--an-icmpv6-error-about-a-tunnel-packet-stops-the-run) |
| `Rfc2473ErrorHopLimitExceeded` | [An error inside the tunnel](../../protocol/ipv6tunnel/checks/errors.md#an-error-inside-the-tunnel) | FAIL at observation 1, declared expected | unimplemented feature, [gap 7](#gap-7-unimplemented-feature--no-configuration-of-the-tunnel-state) |

## The class of every failure

Five failures are of the class **defect** of [the guide](../../../guide/derive-tests-from-a-standard.md#the-class-of-a-failure-and-when-to-declare-it-expected): the model has code for the behavior and gets it wrong. The tunnel header gets a Hop Limit, but the wrong default ([gap 1](#gap-1-defect--the-tunnel-hop-limit-is-30)). The tunnel interface has an MTU, but a fixed one ([gap 2](#gap-2-defect--the-tunnel-mtu-is-a-fixed-1500-octets)). The IPv6 layer handles an ICMPv6 error about a tunnel packet, and stops the run with it ([gap 3](#gap-3-defect--an-icmpv6-error-about-a-tunnel-packet-stops-the-run), three tests). None of the five declares a result.

Four failures are **unimplemented features**: the model has no code for the behavior, and no parameter that a test could set. Two tests need the Tunnel Encapsulation Limit option ([gap 6](#gap-6-unimplemented-feature--no-tunnel-encapsulation-limit-option)), one needs a configured tunnel hop limit ([gap 7](#gap-7-unimplemented-feature--no-configuration-of-the-tunnel-state)), and one a check against loopback encapsulation ([gap 8](#gap-8-unimplemented-feature--no-check-against-loopback-encapsulation)). Each test declares `%# expected-result: FAIL` and names the reason in its description.

**Two more unimplemented features wait behind gap 3**: the tunnel MTU after a Packet Too Big ([gap 4](#gap-4-unimplemented-feature--the-tunnel-mtu-does-not-follow-the-path)) and the relay of an error to the source of the original packet ([gap 5](#gap-5-unimplemented-feature--no-relay-of-an-error-from-inside-the-tunnel)). The three tests of gap 3 stop at the defect before they reach these observations, so they declare nothing now. When gap 3 is repaired, they fail at gaps 4 and 5; then they declare `%# expected-result: FAIL`, until those features exist.

No failure of this run is a test error or a misread of the specification. Two test errors of the first run were repaired before this run: a length helper that counted the whole original packet in the slice of a first fragment, and guards that fired before the step that reports the values; see [`notes.md`](notes.md#tooling-quirks).

## The model gaps

The code that each gap cites is that of this run, src `23691e83dc`.

### Gap 1 (defect) — the tunnel Hop Limit is 30

- **Test**: `Rfc2473TunnelHopLimitDefault`, observation 3: every tunnel packet from B has the tunnel Hop Limit 30. B is a router with no tunnel hop limit configured, and RFC 2473 §5 and §6.3 give 64, the default IPv6 Hop Limit.
- **Statements**: RFC2473-HDR-11, STATE-10.
- **The code**: `Ipv6Tunnel::handleUpperPacket` clears the tags of the original packet and gives it to the IPv6 layer with the tunnel addresses only ([`Ipv6Tunnel.cc:48-55`](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6Tunnel.cc)). `Ipv6::encapsulate` then sets `ttl != -1 ? ttl : IPv6_DEFAULT_ADVCURHOPLIMIT` ([`Ipv6.cc:964`](../../../../../src/inet/networklayer/ipv6/Ipv6.cc)), and the constant is 30 ([`Ipv6InterfaceData.h:31`](../../../../../src/inet/networklayer/ipv6/Ipv6InterfaceData.h)).
- **Scope**: every tunnel packet. It is the cause of [gap 1 of the Neighbor Discovery pass](../nd/results.md#gap-1-defect--the-hop-limit-of-a-host-is-a-constant), seen from the tunnel; a repair of that gap must also give a router the value 64. The independence from the original Hop Limit holds (`Rfc2473TunnelHopLimitIndependent` passes), and so does the single-hop model (`Rfc2473SingleHop` passes).

### Gap 2 (defect) — the tunnel MTU is a fixed 1500 octets

- **Test**: `Rfc2473OriginalTooBig`, observation 2: L2 has the MTU 1280, so the tunnel MTU is 1240; B tunnels the 1400-octet datagrams of A, and fragments each tunnel packet of 1440 octets for L2, where §7.1 (a) asks for a discard and a Packet Too Big to A with the MTU 1280. D delivers the datagrams.
- **Statements**: RFC2473-SIZE-6, STATE-20, TERM-2; RFC2473-SIZE-7 and SIZE-8 are not reached.
- **The code**: the tunnel interface has the parameter `mtu` with the default 1500 octets ([`Ipv6TunnelInterface.ned:24`](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6TunnelInterface.ned)), and `Ipv6Tunnel::configureNetworkInterface` sets it as the MTU of the interface ([`Ipv6Tunnel.cc:35`](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6Tunnel.cc)). No code derives it from the MTU of the outgoing link or from the Path MTU, or subtracts the tunnel header. The IPv6 layer accepts the original packet into an interface of 1500 octets and fragments the tunnel packet that it then originates.
- **Scope**: every original packet larger than the tunnel MTU and the minimum link MTU: it travels in fragments of the tunnel packet, and its source never learns the MTU of the tunnel. The fragmentation of a tunnel packet itself works (`Rfc2473FragmentedTunnelPacket` passes). A configuration can set `mtu` by hand to the right value for one known path; the check does not, because RFC 2473 §6.7 makes the tunnel MTU a dynamic value.

### Gap 3 (defect) — an ICMPv6 error about a tunnel packet stops the run

- **Tests**: `Rfc2473TunnelMtuPacketTooBig` and `Rfc2473TunnelMtuFragments`: I sends B a Packet Too Big about a tunnel packet (observation 1 holds), and the run stops with "Unknown protocol: protocolId = 69, protocolName = udp, servicePrimitive = INDICATION" at B. `Rfc2473ErrorUnreachableNode`: I sends B a Destination Unreachable about a tunnel packet (observations 1 and 2 hold), and the run stops in the same way.
- **Statements**: RFC2473-SIZE-3, STATE-21, ICMP-9, ICMP-10, ICMP-16 to ICMP-19; RFC2473-ERR-7, ERR-11, ERR-13 to ERR-15, ICMP-2, ICMP-5, ICMP-8, ICMP-11 to ICMP-15. All lose their verdict at the stop; RFC2473-ERR-3, ERR-4 and ICMP-3 pass, at observation 2 of `Rfc2473ErrorUnreachableNode`.
- **The code**: `Icmpv6` turns the error into an indication ([`Icmpv6.cc:111-146`](../../../../../src/inet/networklayer/icmpv6/Icmpv6.cc)). `Ipv6::handleIcmpErrorIndication` removes the quoted IPv6 header and gives the indication to the protocol that its Next Header names ([`Ipv6.cc:306-338`](../../../../../src/inet/networklayer/ipv6/Ipv6.cc)). For a tunnel packet that protocol is IPv6 itself: the dispatchers of the node give the indication back to the IPv6 layer, whose second pass removes the original header and gives it to UDP. The router has no UDP, and the dispatcher throws.
- **Scope**: every ICMPv6 error from inside a tunnel whose entry point has no module for the protocol of the original packet: by default, every `Router` that tunnels UDP. At an entry point with UDP, the error reaches UDP and goes nowhere, which is [gap 5](#gap-5-unimplemented-feature--no-relay-of-an-error-from-inside-the-tunnel).

### Gap 4 (unimplemented feature) — the tunnel MTU does not follow the path

- **Tests**: `Rfc2473TunnelMtuPacketTooBig`, observations 3 to 5, and `Rfc2473TunnelMtuFragments`, observations 6 and 7; both stop at gap 3 first.
- **Statements**: RFC2473-STATE-21, ICMP-9, and the Packet Too Big to the source, RFC2473-ICMP-10, ICMP-16 to ICMP-19.
- **The code**: none. The IPv6 layer keeps no Path MTU: `Icmpv6` copies the MTU of a Packet Too Big into the indication ([`Icmpv6.cc:124-128`](../../../../../src/inet/networklayer/icmpv6/Icmpv6.cc)), and no code of the IPv6 layer or of the tunnel reads it. The [IPsec pass](../ipsec/results.md#gap-12-unimplemented-feature--no-path-mtu) found the same for every IPv6 source.
- **Scope**: a tunnel whose path has a smaller MTU than the first link loses every tunnel packet that is too big for the path, and the source of the original packet is never told.

### Gap 5 (unimplemented feature) — no relay of an error from inside the tunnel

- **Tests**: `Rfc2473ErrorUnreachableNode`, observations 3 to 5, and `Rfc2473ErrorHopLimitExceeded`, observation 3, behind gaps 3 and 7; `Rfc2473EncapsulationLimitZero`, observation 5, behind gap 6.
- **Statements**: RFC2473-ERR-7, ERR-11, ERR-13 to ERR-15, ICMP-2, ICMP-5, ICMP-7, ICMP-8, ICMP-11 to ICMP-15.
- **The code**: none. No code of the IPv6 layer or of the tunnel builds an ICMPv6 message for the source of an original packet. `Ipv6::handleIcmpErrorIndication` gives the error of the original packet to its transport protocol, as for a packet of the node itself ([`Ipv6.cc:325-338`](../../../../../src/inet/networklayer/ipv6/Ipv6.cc)).
- **Scope**: the source of an original packet never learns of an error inside the tunnel: an unreachable exit point, a tunnel hop limit that is too low, or too many nested encapsulations.

### Gap 6 (unimplemented feature) — no Tunnel Encapsulation Limit option

- **Tests**: `Rfc2473EncapsulationLimitNested`, observation 2: the tunnel header of B has the Next Header 41 and no Destination Options header. `Rfc2473EncapsulationLimitZero`, observation 1: no option of the limit 0.
- **Statements**: RFC2473-LIM-1, LIM-2, LIM-6 to LIM-10, LIM-12 to LIM-14, LIM-16 to LIM-23, LIM-25, HDR-9, EXT-2 to EXT-11, STATE-19, ICMP-6, ICMP-7. RFC2473-LIM-24, no option without a configured limit, passes in `Rfc2473TunnelHeader`.
- **The code**: none. The tunnel interface has no parameter for an encapsulation limit ([`Ipv6TunnelInterface.ned:20-24`](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6TunnelInterface.ned)), `Ipv6Tunnel::handleUpperPacket` adds no extension header ([`Ipv6Tunnel.cc:39-57`](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6Tunnel.cc)), and the option types of a Destination Options header have no value 4 ([`Ipv6ExtensionHeaders.msg:40-46`](../../../../../src/inet/networklayer/ipv6/Ipv6ExtensionHeaders.msg)). No code examines an arriving packet for the option.
- **Scope**: nested tunnels have no limit, and a routing loop through nested tunnels encapsulates without end (see [Other findings](#other-findings)).

### Gap 7 (unimplemented feature) — no configuration of the tunnel state

- **Test**: `Rfc2473ErrorHopLimitExceeded`, observation 1: the tunnel Hop Limit is 30, and no parameter gives the value 1 that the check needs.
- **Statements**: RFC2473-ICMP-1, and the relay of the test: RFC2473-ICMP-2, ERR-7, ICMP-14, ICMP-15.
- **The code**: none. The tunnel interface has the parameters `source`, `destination` and `mtu` only ([`Ipv6TunnelInterface.ned:20-24`](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6TunnelInterface.ned)): no tunnel hop limit, no tunnel Traffic Class and no tunnel Flow Label of RFC 2473 §6.3 to §6.5.
- **Scope**: the defaults of the Traffic Class and the Flow Label, zero, are what the model writes, and they pass (`Rfc2473TrafficClassFlowLabel`). A configured value of any of the three, and the copy of the Traffic Class, are not possible.

### Gap 8 (unimplemented feature) — no check against loopback encapsulation

- **Test**: `Rfc2473LoopbackEncapsulation`, observation 2: with the exit-point address 2001:db8:2::b, an address of B, B puts the same datagram into its tunnel 39 times at one instant, until the Hop Limit of the original packet reaches 0, and then sends A a Time Exceeded.
- **Statements**: RFC2473-LOOP-1.
- **The code**: none. `Ipv6Tunnel::initialize` reads the two addresses with no check ([`Ipv6Tunnel.cc:19-30`](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6Tunnel.cc)), and `Ipv6Tunnel::handleUpperPacket` has no check of the packet. The IPv6 layer delivers the tunnel packet to B, decapsulates it, and processes the original packet as a packet from the network ([`Ipv6.cc:845-857`](../../../../../src/inet/networklayer/ipv6/Ipv6.cc)), so the route sends it into the tunnel again.
- **Scope**: a wrong tunnel configuration gives a loop that only the original Hop Limit ends. The loop takes no simulation time.

## What the model does well

- **The tunnel header** has the fields of RFC 2473 §5 on the wire: Version 6, the configured entry-point and exit-point addresses, the Payload Length of the original packet, and the Next Header 41 directly before the original header. The generic IPv6 path builds it, as the design note of `Ipv6Tunnel` says ([`Ipv6Tunnel.h:20-27`](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6Tunnel.h)): there is no code private to the tunnel for the fields.
- **The Hop Limits follow the single-hop model**: the entry point and the exit point each lower the original Hop Limit by one, as forwarding nodes; the nodes inside the tunnel lower only the tunnel Hop Limit; and the tunnel Hop Limit does not depend on the original packet.
- **Decapsulation** at the exit point gives the original packet to the IPv6 layer, which forwards it or delivers it ([`Ipv6.cc:845-857`](../../../../../src/inet/networklayer/ipv6/Ipv6.cc)). Nested tunnels work in both forms of RFC 2473 §3.4: a node that is the entry point of two tunnels, and a node that is the exit point of two.
- **Fragmentation** of a tunnel packet at the entry point and reassembly before decapsulation work, and a node inside the tunnel does not fragment a tunnel packet: it reports a Packet Too Big to the entry point.
- **A tunnel is one direction**; the reverse direction needs a second tunnel, as RFC 2473 §3 says.

## Other findings

These findings are outside the checks of this pass. `notes.md` keeps them as follow-ups.

- **A routing loop through nested tunnels never ends.** When the exit-point address of an inner tunnel is a destination that the route of the inner tunnel covers, each tunnel packet of the inner tunnel enters it again. The exploration had this route at I for 2001:db8:3::c: at 0.143 s a packet of I to C entered the inner tunnel, and the run encapsulated it at that instant until the CPU limit, with the memory in growth. RFC 2473 §4.1.3 names the encapsulation limit as one of the two controls ([gap 6](#gap-6-unimplemented-feature--no-tunnel-encapsulation-limit-option)); the tunnel hop limit cannot stop it, because each encapsulation writes a new one. Every test of the suite has a CPU time limit for this reason.
- **The own packets of the entry point have the source address `fe80::`.** In `Rfc2473EntryPointIsSource` the datagrams of B to D leave B with the source `fe80::`, the link-local address of the tunnel interface, which has no interface identifier; C decapsulates them and forwards them to D, a node of another link. The source address selection of RFC 6724 and the rule of RFC 4291 §2.5.6, that a router does not forward a packet with a link-local source address, are outside the in-scope set.
- **B sends a packet of its own into the tunnel at 0.115 s**: a packet with the Hop Limit 255 and no UDP header, the Hop Limit of the Neighbor Discovery messages. The tunnel interface is an IPv6 interface, so the IPv6 layer of the router sends its control messages on it as on a link.
- **The three facts that the level 1 pass named** hold: the fields of the tunnel header come from the generic IPv6 path; no code limits the number of decapsulations of one packet; and the files of the tunnel have no `TODO`. The missing parts are absences, as gaps 4 to 8 say.

## Sharpening candidates for the next pass

- Write the checks of the closing list that need only this mockup: a nested tunnel with a smaller MTU (the two `owed` statements), and the IPv4 original packet, if the model comes to claim it.
- After the repair of gap 3, declare the three tests of gaps 4 and 5 expected, and add an observation that the entry point keeps its tunnel after the error.
- At level 3, a crafted packet with a header that the entry point cannot parse (§4.1.1 (a) (iv)).
