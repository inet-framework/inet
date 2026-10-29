# DiffServ checks — the DS field and the codepoints

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc2474/catalog.md](../../../standard/rfc2474/catalog.md)

The checks of the DS field, the recommended codepoints and the selection of a PHB by the DSCP: RFC 2474 §3 and §4.2.2.1, RFC 2597 §6, RFC 3246 §2.7 and RFC 3260 §4. The common mockup and the rules are in [`checks.md`](../checks.md).

## The recommended codepoints

Checks: **RFC2475-MARK-1** (description), **RFC2474-CS-1** (description), **RFC2597-AFCP-2**, **AFCP-3**, **AFCP-4**, **AFCP-5**, **AFCP-6**, **AFCP-7**, **AFCP-8**, **AFCP-9**, **AFCP-10**, **AFCP-11**, **AFCP-12**, **AFCP-13**, **RFC3246-EFO-2** (should); covers **RFC2474-DSF-1**, **DSF-2**, **DSF-5**, **RFC3260-DSFC-1**, **DSFC-2**, **DSFC-4**, **DSFC-5**, **RFC2597-AFCP-1** (description), **RFC2474-DSF-12** (should), **DSF-23** (may).

### Requirement

RFC 2474 §3 and §4.2.2.1, RFC 2597 §6, RFC 3246 §2.7 and RFC 2475 §2.3.3.2: a marker sets the DS field of a packet to a codepoint. The DS field is the six most significant bits of the former IPv4 TOS octet. The recommended codepoint of AF11 is 001010, of AF12 001100, of AF13 001110, of AF21 010010, of AF22 010100, of AF23 010110, of AF31 011010, of AF32 011100, of AF33 011110, of AF41 100010, of AF42 100100 and of AF43 100110. The recommended codepoint of EF is 101110. The Class Selector codepoints are xxx000.

### Scenario constants

- The mockup. H1 sends 21 streams, to the UDP ports 1001 to 1020 and 999, one datagram every 50 ms of each, from 1 second to 1.06 seconds.
- The classifier of R sends the stream to the port 1000 + n to a marker for the n-th of AF11, AF12, AF13, AF21, AF22, AF23, AF31, AF32, AF33, AF41, AF42, AF43, EF, CS1, CS2, CS3, CS4, CS5, CS6 and CS7, and the stream to the port 999 to a marker for BE.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the datagrams at R on L1 and on L2 until 1.2 seconds.

### Expected observations

1. R receives the datagrams of each of the 21 streams on L1, with the DSCP 000000, and forwards them on L2. This confirms the stimulus.
2. The DSCP of each datagram on L2 is the codepoint of the PHB of its marker, and the CU bits are 00, as H1 sent them (RFC2475-MARK-1).
3. The DSCPs of the streams of AF11, AF12 and AF13 are 001010, 001100 and 001110 (RFC2597-AFCP-2, AFCP-3, AFCP-4).
4. The DSCPs of the streams of AF21, AF22 and AF23 are 010010, 010100 and 010110 (RFC2597-AFCP-5, AFCP-6, AFCP-7).
5. The DSCPs of the streams of AF31, AF32 and AF33 are 011010, 011100 and 011110 (RFC2597-AFCP-8, AFCP-9, AFCP-10).
6. The DSCPs of the streams of AF41, AF42 and AF43 are 100010, 100100 and 100110 (RFC2597-AFCP-11, AFCP-12, AFCP-13).
7. The DSCP of the stream of EF is 101110 (RFC3246-EFO-2).
8. The DSCP of the stream of CSn is n in its three high bits, followed by 000 (RFC2474-CS-1).

## The selection of the PHB by the DSCP

Checks: **RFC2474-DSF-3**, **DSF-4** (description), **DSF-6**, **DSF-7** (must), **RFC2475-CLS-2** (description), **RFC3260-DSFC-6** (must), **DSFC-7** (description); covers **RFC2475-CLS-1**, **CLS-4**, **MARK-3** (description), **MARK-2** (may), **RFC2474-DSF-9**, **DSF-10** (must), **DSF-14** (description).

### Requirement

RFC 2474 §3, RFC 2475 §2.3.1 and RFC 3260 §4: a BA classifier classifies packets by the DS codepoint only. A DS-compliant node selects the PHB by a match against the entire six-bit DSCP field, and ignores the value of the CU field. The two least significant bits of the TOS octet are not used by Diffserv.

### Scenario constants

- The mockup. H1 sends four streams, one datagram every 10 ms of each, from 1 second to 1.1 seconds: to the port 1000 with the DSCP 001010 (AF11), to the port 2000 with the DSCP 001100 (AF12), to the port 3000 with the DSCP 001010 and the CU bits 01, and to the port 4000 with the DSCP 101110 (EF).
- The BA classifier of R sends the packets of the codepoint AF11 to a marker for CS1, the packets of EF to a marker for CS2, and all other packets to a marker for CS7.

### Procedure

1. Build the mockup.
2. Start the nodes and the traffic.
3. Observe the datagrams at R on L1 and on L2 until 1.2 seconds.

### Expected observations

1. R receives the four streams on L1 with the DS fields that H1 wrote. This confirms the stimulus.
2. The datagrams with the DSCP 001010 leave with CS1, 001000, also those with the CU bits 01: the CU bits do not change the PHB (RFC2474-DSF-7, DSF-4).
3. The datagrams with the DSCP 001100, one bit away from 001010, leave with CS7, 111000, and not with CS1: the match is against the whole DSCP (RFC2474-DSF-6).
4. The datagrams with the DSCP 101110 leave with CS2, 010000: the classifier selects them by the DSCP alone (RFC2475-CLS-2, RFC3260-DSFC-6).
5. Each datagram leaves with the CU bits with which it came: 01 for the stream to the port 3000, and 00 for the others (RFC2474-DSF-3, RFC3260-DSFC-7).
