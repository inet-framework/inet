# Serialized fragments through normal IPv6 delivery

The [protocol fixture](Ipv6SerializedFragmentDelivery.test) uses the topology and configurator from `Rfc8200SourceFragmentation.test` and the existing `PacketTap`. It complements the [module fixture](../../module/Ipv6SerializedFragment.test), which isolates reassembly using an overridden local-delivery continuation. The protocol fixture follows normal IPv6 delivery through UDP to `UdpSink`.

```mermaid
flowchart LR
 A["hostA sends UDP, MTU 1280"] --> R["IPv6 router"]
 R --> T["PacketTap converts IPv6 region to wire bytes"]
 T --> B["hostB reassembles and delivers to UDP and UdpSink"]
```

With seed 0, the source sends a 1452-byte UDP application payload at 5 s, after IPv6 discovery and duplicate address detection. Source IPv6 splits the 1500-byte packet into two fragments with a shared identification and offsets 0 and 1232. The router forwards both fragments over Ethernet through the tap. The simulation runs to 10 s to detect extra deliveries.

A rule on the tap selects frames carrying an IPv6 Fragment header and reads addresses, identification, offset and the More Fragments flag from the wire bytes. `Packet::replaceDataAt` replaces the IPv6 region with a byte-identical `BytesChunk` while preserving the Ethernet framing, packet identity, offsets and tags. The fixture enables computed Ethernet FCS so it can serialize the entire frame and verify that both conversions preserve every byte. The receiver decodes the base and Fragment headers from those bytes.

The fixture captures the source application's bytes before transport processing. After reassembly, UDP must observe one 1460-byte datagram with source port 4000, destination port 5000, the IPv6 addresses from the fragments, and the original 1452 payload bytes. `UdpSink` must receive those same bytes exactly once.

On the parent, `Ipv6::localDeliver` saves a raw pointer to the decoded Fragment header. The last owning reference can leave scope before the subsequent read of the fragment offset. The fix keeps a shared reference alive through the handoff to reassembly. The seed-0 comparison terminated at the fragment-offset read on the parent and delivered the expected datagram on the fixed revision. The symptom can vary with allocator behavior.

Run the same fixture on the parent and fixed revision after building their matching libraries.

```sh
for mode in debug release; do
    opp_run_protocol_tests --load . -p inet -m "$mode" --no-build --no-concurrent \
      -w '^tests/protocol/ipv6$' -f 'Ipv6SerializedFragmentDelivery[.]test$'
done
```

Both build modes check the headers, byte equality and packet identity and report two conversions and one delivery at both UDP and the application. The companion module test checks the reassembled bytes and delivery count in both modes.
