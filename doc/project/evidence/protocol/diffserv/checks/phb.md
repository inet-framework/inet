# DiffServ checks — the per-hop behaviors

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc2597/catalog.md](../../../standard/rfc2597/catalog.md)

The check of the order of an AF microflow, RFC 2597 §2. The common mockup and the rules are in [`checks.md`](../checks.md).

## The order of an AF microflow

Checks: **RFC2597-AFG-12** (must), **AFG-18** (must not); covers **RFC2597-AFG-1**, **AFG-2** (description).

### Requirement

RFC 2597 §2: within each AF class, a DS node accepts all three drop precedence codepoints. A DS node does not reorder the AF packets of one microflow when they belong to the same AF class, whatever their drop precedence.

### Scenario constants

- The mockup, but L2 has 4 Mbps. H1 sends one stream to the port 1000, one datagram every 1 ms, from 1 second to 1.1 seconds: 8 Mbps, twice the rate of L2, so that the datagrams wait in R.
- The conditioner of R is the srTCM of the check of the srTCM in Color-Blind mode, so the one microflow has the codepoints AF11, AF12 and AF13. The queue of R on L2 has an AF class for each of AF1 to AF4, an EF queue and a BE queue, with the recommended codepoints.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the datagrams on L2 and at H2 until 1.4 seconds.

### Expected observations

1. R forwards the microflow on L2 with the codepoints AF11, AF12 and AF13, and some datagrams wait in R. This confirms the stimulus.
2. Datagrams of each of the three codepoints arrive at H2 (RFC2597-AFG-12).
3. The datagrams arrive at H2 in the order in which H1 sent them (RFC2597-AFG-18).
