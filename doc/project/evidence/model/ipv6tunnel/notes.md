# IPv6 tunnel — quirks and follow-ups

> **Kind:** reference · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [coverage.md](coverage.md)

What this document is for. The workflow's artifacts each answer one question: what the standard says, what a run showed, what the model claims. This one holds what a person learned while doing the work and would otherwise have to learn again — the behaviors of the model behind the gaps, the traps of the mockup and of the tools, and the repairs in the order to do them.

The tooling quirks that apply to every protocol are in [`ipv4/notes.md`](../ipv4/notes.md#tooling-quirks). What follows is what the IPv6 tunnel added, in one pass: level 2 on 2026-10-29, over RFC 2473. The gaps themselves are in [`results.md`](results.md#the-model-gaps).

## Model quirks

### The tunnel is a plain IPv6 interface, and the IPv6 layer does the rest

`Ipv6Tunnel::handleUpperPacket` takes the original packet that the route gave to the tunnel interface, clears its tags, and gives it to the service side of the IPv6 layer with the two tunnel addresses ([Ipv6Tunnel.cc:39-57](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6Tunnel.cc#L39)). The IPv6 layer builds the tunnel header as for any packet of the node. So every field of the tunnel header is a value of the generic path: the Hop Limit is the node default (gap 1), the Traffic Class and the Flow Label are 0 because the cleared tags carry no request, and no extension header can enter (gaps 6 and 7). Decapsulation is generic too: any IPv6-in-IPv6 packet for an address of a node is decapsulated and processed as if it came from the network ([Ipv6.cc:845-857](../../../../../src/inet/networklayer/ipv6/Ipv6.cc#L845)), with no tunnel configured at the exit point.

### The tunnel MTU is a parameter, not a measurement

The tunnel interface takes its MTU from the parameter `mtu`, 1500 octets by default, and nothing changes it ([Ipv6TunnelInterface.ned:24](../../../../../src/inet/networklayer/ipv6tunneling/Ipv6TunnelInterface.ned#L24)). The IPv6 layer then accepts an original packet of up to 1500 octets into the tunnel, and fragments the tunnel packet that is too big for the outgoing link (gap 2). The IPv6 layer keeps no Path MTU at all, so a Packet Too Big from inside the tunnel can change nothing (gap 4).

### An ICMPv6 error about a tunnel packet goes back into the IPv6 layer

`Ipv6::handleIcmpErrorIndication` removes the quoted IPv6 header and gives the indication to the protocol that its Next Header names ([Ipv6.cc:306-338](../../../../../src/inet/networklayer/ipv6/Ipv6.cc#L306)). For a tunnel packet, that protocol is IPv6. The node dispatchers deliver the indication to the IPv6 layer again (in the log: `ipv6.up`, `tn`, `nl`, `ipv6.ifIn`), whose second pass removes the original header and gives the indication to the transport protocol of the original packet. A `Router` has no UDP, so the dispatcher throws "Unknown protocol ... udp" and the run stops (gap 3). At a node with UDP, the error reaches UDP, which has no socket for it; nothing relays it to the source of the original packet (gap 5).

### A loopback tunnel loops until the Hop Limit runs out

With the exit-point address of a tunnel on its own node, the node encapsulates the original packet, delivers the tunnel packet to itself, decapsulates it, and its route sends the original packet into the tunnel again (gap 8). Each pass lowers the original Hop Limit by one, as a forwarding operation, so the loop ends after 39 passes for a datagram that arrived with the Hop Limit 40, and the node sends a Time Exceeded to the source. All passes happen at one simulation instant.

### A recursive encapsulation never ends

When an inner tunnel has an exit-point address that the route into the inner tunnel also covers, each tunnel packet of the inner tunnel is routed into the inner tunnel again. No limit exists (gap 6), and each encapsulation writes a fresh tunnel Hop Limit, so the loop runs at one simulation instant until something stops the process. In the exploration a packet of the intermediate node itself started it at 0.143 s, before any application traffic, and the run reached 1.2 million events and 446 MiB in 20 seconds of CPU time. The checks avoid it by giving the inner tunnel an exit-point address outside its own route (2001:db8:4::c).

### The own packets of the entry point get a link-local source

The datagrams that B itself sends into the tunnel have the source address `fe80::`, the link-local address of the tunnel interface, which has no interface identifier. The exit point decapsulates them and forwards them to D, a node of another link. Source address selection (RFC 6724) and the rule against forwarding a link-local source (RFC 4291 §2.5.6) are outside RFC 2473, so no check of this pass fails on it.

### The router sends its control messages into the tunnel

At 0.115 s, B puts a packet with the Hop Limit 255 and no UDP header into its tunnel: a Neighbor Discovery message. The tunnel interface is an IPv6 interface of the router, so its control messages go out on it as on a link.

## Scenario quirks

### The routes are by hand, and the tunnel route is a host route

The mockup sets `addStaticRoutes = false` on the IPv6 configurator and gives every route in its XML, the on-link routes too. A route of the configurator to D's prefix and a tunnel route of the same length would compete; the tunnel route is a /128 route to the one destination that the check sends into the tunnel. A check that needs an unreachable node leaves one route of I out (`omit` in `tunnelcore.py`).

### A router needs UDP to send or receive a flow

`Router` has no UDP by default, and an application on it stops the run with "Unknown service ... udp". The checks with an application on B or on C set `hasUdp = true` on that router only. The other routers keep the default, which is what gap 3 meets.

### The inner tunnel needs an exit point outside its own route

See [A recursive encapsulation never ends](#a-recursive-encapsulation-never-ends). In the mockup, the route of I into the inner tunnel covers 2001:db8:3::c, the exit point of the outer tunnel, and the inner tunnel goes to 2001:db8:4::c, another address of C.

### Express mode and a CPU limit in every test

Every test has `cmdenv-express-mode = true` and `cpu-time-limit = 60s`. The first runaway exploration, with the normal log, wrote 23 GB of output before it was stopped. The tester prints its verdict with `std::cout`, so express mode keeps it; to see which steps matched, run a copy of the test without express mode.

## Tooling quirks

### A guard that starts first fires before the step can report a value

A test reports the values of the first packet in a `.once` step with assertions, and checks every later packet in a `never` guard. When the guard starts at the beginning, it sees the first packet too and fails first, with "forbidden event occurred" and no value. The generator puts each "for every packet" guard after the last step (`ordered()` in `gen-ipv6tunnel-tests.py`), with a window of 8 s from there.

### Read lengths with the slices closed

The helper header flattens a frame for its headers with the slice of a first fragment opened, so that the original header and the UDP header of a first fragment are visible. A length must not count that view: the slice holds the whole original packet. `ipv6PacketLength` counts the chunks of the wire with the slices closed. Before this rule, `Rfc2473FragmentedTunnelPacket` failed on a fragment of 1280 octets that the helper counted as larger.

### A frame with an ICMPv6 error also holds a UDP header

The packet in error inside an ICMPv6 message carries the UDP header of the original datagram, so a filter on the UDP port alone picks the ICMPv6 message too. `carries(p, port)` asks for the port and for no ICMPv6 header.

### A Fragment header can be inside or outside

A fragment of the tunnel packet has the Fragment header directly after the tunnel header; a fragment of the original packet, inside a tunnel packet, has it after the original header. `isFragmentAfter(p, 0)` asks for the first; a search for any Fragment header would let a wrong model pass.

### The tools of omnetpp-6.x need the release libraries

The worktree build stops at the first message file, because `opp_msgtool` of `omnetpp-6.x` is a coverage build whose library is missing. The release libraries under the coverage names on `LD_LIBRARY_PATH` give the same generated code (`/var/tmp/claude-standards-fixes/libfix`, from the wave 1 repairs).

### The exploration dump

`mkexplore.py <scenario>` writes `ZzExplore.test`, whose guards print every frame that the five nodes send, with each IPv6 header decoded from its octets; `explore.sh` runs it and `summarize.sh` shortens the log. Never commit `ZzExplore.test`. The scenarios of this pass are in the script: base, l2mtu, l3mtu, nested-ic, nested-loop, nested-bi, loopback, own, exitdest, noroute, tc.

## Follow-ups, in the order I would do them

1. **An ICMPv6 error about a tunnel packet must not stop the run** (gap 3). `Ipv6::handleIcmpErrorIndication` must not give the error of a tunnel packet back to the IPv6 layer as if it were a transport protocol; the tunnel interface, or the IPv6 layer, takes it. Run again: `Rfc2473TunnelMtuPacketTooBig`, `Rfc2473TunnelMtuFragments`, `Rfc2473ErrorUnreachableNode`. They then fail at gaps 4 and 5; declare them expected until those repairs.
2. **The default tunnel Hop Limit of a router is 64** (gap 1). It has the cause of gap 1 of the Neighbor Discovery pass; a repair of the constant must give a router the default IPv6 Hop Limit. Run again: `Rfc2473TunnelHopLimitDefault`.
3. **The tunnel MTU follows the outgoing link** (gap 2): the link MTU less the 40 octets of the tunnel header, unless a configuration gives a smaller value. Run again: `Rfc2473OriginalTooBig`, `Rfc2473FragmentedTunnelPacket`.
4. **The tunnel MTU follows a Packet Too Big, and the source is told** (gap 4): the entry point lowers the tunnel MTU and relays the Packet Too Big; it needs a Path MTU in the IPv6 layer, which [gap 12 of IPsec](../ipsec/results.md#gap-12-unimplemented-feature--no-path-mtu) needs too. Run again: `Rfc2473TunnelMtuPacketTooBig`, `Rfc2473TunnelMtuFragments`.
5. **The entry point relays an error from inside the tunnel** (gap 5): an ICMPv6 Type 1, Code 3 to the source of the original packet, from the address of the outgoing interface, with the original packet. Run again: `Rfc2473ErrorUnreachableNode`, `Rfc2473ErrorHopLimitExceeded`, `Rfc2473EncapsulationLimitZero`.
6. **The tunnel state of §6** (gap 7): parameters for the tunnel hop limit, the tunnel Traffic Class (a value or "copy") and the tunnel Flow Label. Run again: `Rfc2473ErrorHopLimitExceeded`, and remove its declaration.
7. **The Tunnel Encapsulation Limit option** (gap 6): a parameter for the limit, the Destination Options header of §5.1, the procedure of §4.1.1 at every entry point, and the removal at the exit point. It also ends the recursive encapsulation of the quirk above. Run again: `Rfc2473EncapsulationLimitNested`, `Rfc2473EncapsulationLimitZero`, and remove their declarations.
8. **A check against loopback encapsulation** (gap 8): refuse a tunnel whose exit-point address belongs to the node. Run again: `Rfc2473LoopbackEncapsulation`, and remove its declaration.
9. **The 2 owed statements**: a check of a nested tunnel with a smaller MTU inside the outer tunnel (RFC2473-NEST-7, STATE-22), after repair 4.
10. **Level 3**: a crafted packet with a header that the entry point cannot parse (§4.1.1 (a) (iv)), and a tunnel packet that a node changes on its way.
11. **Outside RFC 2473**: the source address of the own packets of the entry point (`fe80::`), and the forwarding of a link-local source by the exit point; both belong to an IPv6 pass.
