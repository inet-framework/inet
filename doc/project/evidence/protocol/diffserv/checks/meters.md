# DiffServ checks — the three color meters

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc2697/catalog.md](../../../standard/rfc2697/catalog.md), [rfc2698/catalog.md](../../../standard/rfc2698/catalog.md)

The checks of the single rate three color meter of RFC 2697 and of the two rate three color meter of RFC 2698, in Color-Blind and in Color-Aware mode, with the marker after them. The common mockup and the rules are in [`checks.md`](../checks.md).

Each check computes the color of each packet by the algorithm of the RFC, from the time at which the meter gets the packet, its size B, and the configured parameters, with the token buckets full at time 0. The rates and the sizes count octets of IP datagrams. A marker after the meter codes the color as the drop precedence of AF1: green as AF11, yellow as AF12 and red as AF13.

## The srTCM in Color-Blind mode

Checks: **RFC2475-COND-3**, **METER-1**, **METER-2**, **PROF-2**, **PROF-4** (description), **RFC2697-SRMET-3**, **SRMET-4**, **SRMET-5**, **SRMET-6**, **SRMET-7**, **SRMET-8**, **SRMET-9**, **SRMET-10**, **SRMET-14**, **SRMRK-1** (description), **SRMRK-2** (may), **RFC2475-COND-5** (must); covers **RFC2697-SRCFG-1**, **SRCFG-2**, **SRCFG-3**, **SRMET-1**, **SRMET-2** (description), **RFC2475-COND-4** (may).

### Requirement

RFC 2697 §2 to §4 and RFC 2475 §2.3.2 and §2.3.3: the meter has two token buckets, C of the size CBS and E of the size EBS, full at time 0. CIR times per second, the meter increments Tc by one if Tc is less than CBS, else Te by one if Te is less than EBS, else neither. In Color-Blind mode, a packet of B octets that arrives at time t is green if Tc(t) − B ≥ 0, and Tc falls by B; else yellow if Te(t) − B ≥ 0, and Te falls by B; else red, and neither count falls. The meter passes the color to the marker, which codes it in the DS field of the packet. The DS codepoint of each packet that leaves the conditioner of a boundary node has an appropriate value.

### Scenario constants

- The mockup. H1 sends one stream to the port 1000, one datagram every 1 ms, from 1 second to 1.05 seconds: 8 Mbps.
- The meter of R is a srTCM in Color-Blind mode with the CIR 4 Mbps, 500000 octets per second, the CBS 3000 octets and the EBS 3000 octets.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the datagrams at R on L1 and on L2 until 1.2 seconds.

### Expected observations

1. R receives 50 datagrams on L1 and forwards each on L2, and the algorithm gives the stream green, yellow and red packets. This confirms the stimulus.
2. Each datagram leaves with AF11, AF12 or AF13, the codepoint of a color (RFC2697-SRMRK-1, SRMRK-2, RFC2475-COND-5).
3. Each datagram that the algorithm makes green leaves with AF11 (RFC2697-SRMET-3, SRMET-4, SRMET-5, SRMET-7, SRMET-8, RFC2475-COND-3, METER-1).
4. Each datagram that the algorithm makes yellow leaves with AF12 (RFC2697-SRMET-6, SRMET-9, RFC2475-METER-2, PROF-2).
5. Each datagram that the algorithm makes red leaves with AF13 (RFC2697-SRMET-10, SRMET-14, RFC2475-PROF-4).

## The srTCM in Color-Aware mode

Checks: **RFC2697-SRMET-11**, **SRMET-12**, **SRMET-13** (description).

### Requirement

RFC 2697 §3: in Color-Aware mode, the meter assumes that a preceding entity has precolored the stream. A packet precolored green is green if Tc(t) − B ≥ 0, and Tc falls by B; else a packet precolored green or yellow is yellow if Te(t) − B ≥ 0, and Te falls by B; else the packet is red, and neither count falls.

### Scenario constants

- The mockup and the stream of the check of the srTCM in Color-Blind mode.
- The conditioner of R has two meters in a row. The first is the srTCM in Color-Blind mode of that check, and it precolors the stream. The second is a srTCM in Color-Aware mode with the CIR 8 Mbps, the CBS 20000 octets and the EBS 20000 octets, and a marker after it codes its colors as AF21, AF22 and AF23.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the datagrams at R on L1 and on L2 until 1.2 seconds.

### Expected observations

1. The first meter precolors the stream green, yellow and red. This confirms the stimulus.
2. Each datagram that the algorithm of the second meter makes green leaves with AF21 (RFC2697-SRMET-11).
3. Each datagram that the algorithm of the second meter makes yellow leaves with AF22: a yellow packet stays yellow, also with tokens in C (RFC2697-SRMET-12).
4. Each datagram that the algorithm of the second meter makes red leaves with AF23: a red packet stays red (RFC2697-SRMET-13).

## The trTCM in Color-Blind mode

Checks: **RFC2698-TRMET-3**, **TRMET-4**, **TRMET-5**, **TRMET-6**, **TRMET-7**, **TRMET-8**, **TRMRK-1** (description), **TRMRK-2** (may); covers **RFC2698-TRCFG-1**, **TRCFG-2**, **TRCFG-4**, **TRMET-1**, **TRMET-2** (description).

### Requirement

RFC 2698 §2 to §4: the meter has two token buckets, P of the size PBS and C of the size CBS, full at time 0. Tp grows by one PIR times per second up to PBS, and Tc grows by one CIR times per second up to CBS. In Color-Blind mode, a packet of B octets that arrives at time t is red if Tp(t) − B < 0; else yellow if Tc(t) − B < 0, and Tp falls by B; else green, and both Tp and Tc fall by B. The marker codes the color in the DS field.

### Scenario constants

- The mockup and the stream of the check of the srTCM in Color-Blind mode.
- The meter of R is a trTCM in Color-Blind mode with the CIR 2 Mbps, the CBS 3000 octets, the PIR 6 Mbps and the PBS 4000 octets.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the datagrams at R on L1 and on L2 until 1.2 seconds.

### Expected observations

1. R receives 50 datagrams on L1 and forwards each on L2, and the algorithm gives the stream green, yellow and red packets. This confirms the stimulus.
2. Each datagram leaves with AF11, AF12 or AF13, the codepoint of a color (RFC2698-TRMRK-1, TRMRK-2).
3. Each datagram that the algorithm makes green leaves with AF11 (RFC2698-TRMET-3, TRMET-4, TRMET-5, TRMET-8).
4. Each datagram that the algorithm makes yellow leaves with AF12 (RFC2698-TRMET-7).
5. Each datagram that the algorithm makes red leaves with AF13 (RFC2698-TRMET-6).

## The trTCM in Color-Aware mode

Checks: **RFC2698-TRMET-9**, **TRMET-10**, **TRMET-11** (description).

### Requirement

RFC 2698 §3: in Color-Aware mode, a packet precolored red, or a packet with Tp(t) − B < 0, is red; else a packet precolored yellow, or a packet with Tc(t) − B < 0, is yellow, and Tp falls by B; else the packet is green, and both Tp and Tc fall by B.

### Scenario constants

- The mockup and the stream of the check of the srTCM in Color-Blind mode.
- The conditioner of R has two meters in a row. The first is the trTCM in Color-Blind mode of the check before, and it precolors the stream. The second is a trTCM in Color-Aware mode with the CIR 8 Mbps, the CBS 20000 octets, the PIR 9 Mbps and the PBS 20000 octets, and a marker after it codes its colors as AF21, AF22 and AF23.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the datagrams at R on L1 and on L2 until 1.2 seconds.

### Expected observations

1. The first meter precolors the stream green, yellow and red. This confirms the stimulus.
2. Each datagram that the algorithm of the second meter makes red leaves with AF23: a red packet stays red (RFC2698-TRMET-9).
3. Each datagram that the algorithm of the second meter makes yellow leaves with AF22: a yellow packet stays yellow, also with tokens in C (RFC2698-TRMET-10).
4. Each datagram that the algorithm of the second meter makes green leaves with AF21 (RFC2698-TRMET-11).
