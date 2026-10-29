# DiffServ — English check procedures

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [rfc2474/catalog.md](../../standard/rfc2474/catalog.md), [rfc2475/catalog.md](../../standard/rfc2475/catalog.md), [rfc2597/catalog.md](../../standard/rfc2597/catalog.md), [rfc3246/catalog.md](../../standard/rfc3246/catalog.md), [rfc2697/catalog.md](../../standard/rfc2697/catalog.md), [rfc2698/catalog.md](../../standard/rfc2698/catalog.md), [rfc3260/catalog.md](../../standard/rfc3260/catalog.md), [features.md](features.md)

Step 5 artifact of the standards test workflow. The procedures come from the specification only. They name no simulation model and no code. This file holds the common mockup, the rules every check obeys, the index, and the statements that no check of this pass reaches. The checks themselves live in one file per feature group under [`checks/`](checks); the section names are the anchors that the coverage ledger links to.

## Common mockup

**The nodes and the links.** Two hosts, H1 and H2, and one DS boundary node, R, on two point-to-point links: L1 between H1 and R, and L2 between R and H2. L1 has 10 Mbps. L2 has 10 Mbps, unless a check gives it less, so that packets wait in R. Each node has one IPv4 address on each link, and routes to the others.

**The traffic conditioner.** R has a traffic conditioner for the packets that it receives on L1, before it forwards them on L2. Each check gives the classifier, the meter and the markers of the conditioner. A marker of the conditioner writes the codepoint of a named PHB: AF11 to AF43, EF, CS1 to CS7, or BE, the Default PHB.

**The traffic.** H1 sends UDP datagrams to H2, in one or more streams, each to a UDP port of its own. Each datagram has 1000 octets of IP datagram: an IPv4 header of 20 octets, a UDP header of 8 octets and 972 octets of data. A check gives the interval, the start and the end of each stream, and the DS field that H1 writes, which is 0 unless the check says otherwise.

## Rules every check obeys

- **An observation names the place of a packet.** "At R on L1" means the IPv4 datagram that R receives from H1, at the time the conditioner gets it; "on L2" means the datagram that R sends to H2; "at H2" means the datagram that H2 receives.
- **The DS field is read from the octets of the IPv4 header**: the DSCP is the six most significant bits of the second octet, and the CU bits are its two least significant bits (RFC 2474 §3, RFC 3260 §4).
- **The size B of a packet for a meter is the length of the IPv4 datagram**, its header included, and no link specific header (RFC 2697 §2, RFC 2698 §2).
- **One observation confirms the stimulus.** Each procedure has an observation that shows the situation the rule needs before the observation that checks the rule.
- **A rule for "every packet" holds for the whole observation**, until the end that the check gives.

## Index

| Check | File | Statements |
| --- | --- | --- |
| [The recommended codepoints](checks/codepoints.md#the-recommended-codepoints) | `checks/codepoints.md` | RFC2475-MARK-1, RFC2474-CS-1, RFC2597-AFCP-2, AFCP-3, AFCP-4, AFCP-5, AFCP-6, AFCP-7, AFCP-8, AFCP-9, AFCP-10, AFCP-11, AFCP-12, AFCP-13, RFC3246-EFO-2; covers RFC2474-DSF-1, DSF-2, DSF-5, RFC3260-DSFC-1, DSFC-2, DSFC-4, DSFC-5, RFC2597-AFCP-1, RFC2474-DSF-12, DSF-23 |
| [The selection of the PHB by the DSCP](checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `checks/codepoints.md` | RFC2474-DSF-3, DSF-4, DSF-6, DSF-7, RFC2475-CLS-2, RFC3260-DSFC-6, DSFC-7; covers RFC2475-CLS-1, CLS-4, MARK-3, MARK-2, RFC2474-DSF-9, DSF-10, DSF-14 |
| [The MF classifier](checks/conditioning.md#the-mf-classifier) | `checks/conditioning.md` | RFC2475-CLS-3, COND-2, COND-7; covers RFC2475-CLS-5, COND-6 |
| [The srTCM in Color-Blind mode](checks/meters.md#the-srtcm-in-color-blind-mode) | `checks/meters.md` | RFC2475-COND-3, METER-1, METER-2, PROF-2, PROF-4, RFC2697-SRMET-3, SRMET-4, SRMET-5, SRMET-6, SRMET-7, SRMET-8, SRMET-9, SRMET-10, SRMET-14, SRMRK-1, SRMRK-2, RFC2475-COND-5; covers RFC2697-SRCFG-1, SRCFG-2, SRCFG-3, SRMET-1, SRMET-2, RFC2475-COND-4 |
| [The srTCM in Color-Aware mode](checks/meters.md#the-srtcm-in-color-aware-mode) | `checks/meters.md` | RFC2697-SRMET-11, SRMET-12, SRMET-13 |
| [The trTCM in Color-Blind mode](checks/meters.md#the-trtcm-in-color-blind-mode) | `checks/meters.md` | RFC2698-TRMET-3, TRMET-4, TRMET-5, TRMET-6, TRMET-7, TRMET-8, TRMRK-1, TRMRK-2; covers RFC2698-TRCFG-1, TRCFG-2, TRCFG-4, TRMET-1, TRMET-2 |
| [The trTCM in Color-Aware mode](checks/meters.md#the-trtcm-in-color-aware-mode) | `checks/meters.md` | RFC2698-TRMET-9, TRMET-10, TRMET-11 |
| [The order of an AF microflow](checks/phb.md#the-order-of-an-af-microflow) | `checks/phb.md` | RFC2597-AFG-12, AFG-18; covers RFC2597-AFG-1, AFG-2 |

## Statements this pass wrote no check for

The statements below are in no check of this pass. Each group says what a check would need.

**A rate, a delay or a loss over time**, level 4: a stream with a load over time, and a measure with a tolerance — the service rate, the delay and the jitter of EF, the limit of EF traffic, the forwarding resources of each AF class, the loss probability of each drop precedence, the active queue management of an AF class, and the shaper and the dropper — RFC2474-CS-2, CS-3, RFC2475-PROF-3, PROF-5, PROF-6, PROF-9, SHAPE-1, SHAPE-2, DROP-1, DROP-2, RFC2597-AFG-4 to AFG-11, AFG-13 to AFG-17, AFQ-1 to AFQ-10, RFC3246-EFI-1 to EFI-7, EFD-1 to EFD-10, EFD-14 to EFD-22, EFD-26, EFM-1 to EFM-9, EFM-11 to EFM-13, EFM-16, EFO-1, EFO-6 to EFO-8.

**An unknown codepoint, a fragment, or a configuration out of range**, level 3: a packet with an unrecognized codepoint, a fragment that an MF classifier cannot see the ports of, and a meter with parameters that the RFCs forbid — RFC2474-DSF-15 to DSF-17, RFC2475-CLS-6, CLS-7, RFC2697-SRCFG-4, SRCFG-5, RFC2698-TRCFG-3, TRCFG-5, TRCFG-6.

**A DS domain and its boundary**, a mockup with two DS domains, or a domain and a sender outside it — the protection of a domain by its boundary nodes, the treatment of in-profile and out-of-profile packets as they enter a domain, and the marking of EF at a boundary and in a tunnel — RFC2474-DSF-19 to DSF-22, RFC2475-PROF-7, PROF-8, PROF-10, RFC3246-EFO-3 to EFO-5.

**Rules for the implementer, the operator and the authors of documents, and choices that no observation can fail**, no observation can fail: the statements on the structure of the codepoint space, the configuration that the operator gives, the characterization that an implementation states, the freedom to implement a meter in another way, and the history of the TOS octet — RFC2474-DSF-8, DSF-11, DSF-13, DSF-18, RFC2475-PROF-1, PROF-11, COND-1, RFC2597-AFG-3, AFG-19, AFG-20, RFC3246-EFD-11 to EFD-13, EFD-23 to EFD-25, EFM-10, EFM-14, EFM-15, EFO-9, RFC2697-SRMET-15, RFC2698-TRMET-12, RFC3260-DSFC-3, DSFC-8, DSFC-9, TOS-1 to TOS-4.
