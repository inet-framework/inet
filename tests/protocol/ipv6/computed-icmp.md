# Computed ICMPv6 and the error quote budget

The [Ipv6ComputedIcmp test](Ipv6ComputedIcmp.test) sends an Echo request and a 1500-byte IPv6 UDP datagram through a router. The link towards hostB has an MTU of 1280 bytes. The router returns a Packet Too Big message to hostA. The fixture observes real Ethernet MAC traffic and uses seed 0.

```mermaid
flowchart LR
    A["hostA sends Echo and a 1500-byte IPv6 UDP datagram"] <-->|"MTU 1500"| R["Router returns Packet Too Big"]
    R <-->|"MTU 1280"| B["hostB replies to Echo"]
```

The parent already sends Echo requests and replies with correct checksums. It reserves 1280 bytes for the ICMPv6 message and then adds the 40-byte IPv6 header. After the Echo checks, the fixture rejects the resulting 1320-byte IPv6 packet and reports its 1272-byte quote.

With the quote capped at 1232 bytes, the 8-byte ICMPv6 error header and the outer IPv6 header fit in 1280 bytes. The fixture requires that size, the advertised MTU of 1280, an independently computed checksum, and the expected bytes of the quoted packet with its Hop Limit decremented. It checks one Echo reply reaches PingApp and observes neither the original oversized datagram nor a fragment on the constrained link.

Run the same fixture on the parent and fixed revision after building their matching libraries. Each check throws a simulation error on a mismatch in both build modes.

```sh
for mode in debug release; do
    opp_run_protocol_tests --load . -p inet -m "$mode" --no-build \
      -w '^tests/protocol/ipv6$' -f 'Ipv6ComputedIcmp[.]test$'
done
```

The fixture covers this Ethernet path and Packet Too Big stimulus. Error construction uses a shared quote budget for the other ICMPv6 error types.
