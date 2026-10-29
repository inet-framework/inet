# DiffServ checks — classifiers and traffic conditioners

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc2475/catalog.md](../../../standard/rfc2475/catalog.md)

The check of the MF classifier of RFC 2475 §2.3.1, and of a traffic conditioner with a classifier and a marker, §2.3.3. The common mockup and the rules are in [`checks.md`](../checks.md).

## The MF classifier

Checks: **RFC2475-CLS-3**, **COND-2** (description), **COND-7** (may); covers **RFC2475-CLS-5** (must), **COND-6** (may).

### Requirement

RFC 2475 §2.3.1 and §2.3.3: an MF classifier selects packets by the value of a combination of one or more header fields, such as the source address, the destination address, the DS field, the protocol, and the source and destination port numbers. The classifier steers the packets that match a rule to an element of a traffic conditioner. When no traffic profile is in effect, a packet may pass only through a classifier and a marker.

### Scenario constants

- The mockup. H1 sends four streams, to the ports 1000, 2000, 3000 and 4000, one datagram every 10 ms of each, from 1 second to 1.05 seconds.
- The MF classifier of R has three rules: the destination address of H2, the protocol UDP and the port 1000 to a marker for AF11; the port 2000 to a marker for AF21; and the destination address of H2 and the port 3000 to a marker for AF31. All other packets go to a marker for BE.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the datagrams on L2 until 1.2 seconds.

### Expected observations

1. R forwards the datagrams of the four streams on L2. This confirms the stimulus.
2. The datagrams to the port 1000, which match a rule of three fields, leave with AF11, 001010 (RFC2475-CLS-3).
3. The datagrams to the port 2000, which match a rule of one field, leave with AF21, 010010 (RFC2475-COND-2).
4. The datagrams to the port 3000, which match a rule of two fields, leave with AF31, 011010 (RFC2475-CLS-3).
5. The datagrams to the port 4000, which match no rule, leave with BE, 000000: the classifier and the marker alone condition the traffic (RFC2475-COND-7).
