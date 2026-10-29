# RTP — English check procedures

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [rfc3550/catalog.md](../../standard/rfc3550/catalog.md), [rfc3551/catalog.md](../../standard/rfc3551/catalog.md), [features.md](features.md)

Step 5 artifact of the standards test workflow. The procedures come from the specification only. They name no simulation model and no code. This file holds the common mockup, the rules every check obeys, the index, and the statements that no check of this pass reaches. The checks themselves live in one file per feature group under [`checks/`](checks); the section names are the anchors that the coverage ledger links to.

## Common mockup

**The end systems and the link.** Two RTP end systems, A and B, on one point-to-point link of 10 Mbps with a delay of 1 ms, and no loss. Each has one IPv4 address. They are the two participants of one unicast RTP session, on the UDP port 5004 for RTP and 5005 for RTCP, with a session bandwidth of 8000 octets per second.

**The traffic.** A sends a stored video of payload type 32, MPEG video, which has a clock rate of 90000 Hz: 400 frames at 25 frames per second, of 46736, 12000, 12000 and 24000 bits in turn, 16 seconds of video. A sends each frame in RTP packets of at most 1424 octets of UDP payload. B only receives. Each participant has a CNAME of its own: `a@example.org` for A and `b@example.org` for B.

**The time line.** Both participants enter the session at 1 second. A sends its frames between about 4.7 seconds and 20.7 seconds. A leaves the session about 3 seconds after its last frame, and B about 30 seconds after it entered, so B stays in the session after A has left. Between these events, each participant sends compound RTCP packets at the interval that the session bandwidth gives, so the reports of A and B alternate with the data.

## Rules every check obeys

- **An observation names the sender of a packet.** "From A" means the RTP or RTCP packets that A sends on the link. The packets are read from the octets of the UDP payload, by the formats of RFC 3550 §5 and §6: an RTP packet on the port 5004, a compound RTCP packet on the port 5005.
- **The payload of an RTP packet is not read.** Its format is that of payload type 32, which is outside the in-scope set; a check uses only its length.
- **One observation confirms the stimulus.** Each procedure has an observation that shows the situation the rule needs before the observation that checks the rule.
- **A rule for "every packet" holds for the whole observation**, until 50 seconds.

## Index

| Check | File | Statements |
| --- | --- | --- |
| [The RTP header](checks/data.md#the-rtp-header) | `checks/data.md` | RFC3550-HDR-1, HDR-4, HDR-11, HDR-16, HDR-23, HDR-35, HDR-44, HDR-50, HDR-29, RFC3551-PT-1; covers RFC3550-HDR-2, HDR-3, HDR-5, HDR-8, HDR-10, HDR-12, HDR-15, HDR-22, HDR-27, HDR-28, HDR-33, HDR-37, HDR-41, HDR-43, HDR-48, MUX-2, HDR-20, MUX-4, RFC3551-PT-8, PT-9 |
| [The SR packet](checks/reports.md#the-sr-packet) | `checks/reports.md` | RFC3550-REP-3, SR-3, SR-7, SR-9, SR-10, SR-11, SR-12, SR-13, SR-19, SR-22, SR-24, SR-21; covers RFC3550-REP-1, REP-2, SR-1, SR-2, SR-8, SR-26, HDR-38, HDR-40, HDR-42, RTCPF-1 |
| [The report block of an RR](checks/reports.md#the-report-block-of-an-rr) | `checks/reports.md` | RFC3550-RR-1, RR-2, REP-4, SR-29, SR-31, SR-35, SR-38, SR-46, SR-47, SR-48, SR-49, SR-43, SR-45; covers RFC3550-RR-3, REP-6, SR-27, SR-30, SR-34, SR-37, SR-39, SR-40, SR-41, SR-42, SR-44, RTCPF-2 |
| [The compound RTCP packet](checks/rtcp.md#the-compound-rtcp-packet) | `checks/rtcp.md` | RFC3550-RTCPF-5, RTCPF-8, RTCPF-10, RTCPF-14, RTCPF-15, RTCPF-18, RR-4, SR-5, SR-6, RTCPF-21; covers RFC3550-RTCPF-3, RTCPF-6, SR-4, RTCPF-4, RTCPF-9, RTCPF-16, RTCPF-20, RTCPF-22 |
| [The SDES packet and the CNAME](checks/rtcp.md#the-sdes-packet-and-the-cname) | `checks/rtcp.md` | RFC3550-SDES-3, SDES-4, SDES-7, SDES-8, SDES-19, CNAME-1, SDES-14, SDES-16, CNAME-2, CNAME-3; covers RFC3550-SDES-1, SDES-2, SDES-6, SDES-9, SDES-12, SDES-13, SDES-15, SDES-17, SDES-22 |
| [The BYE packet](checks/rtcp.md#the-bye-packet) | `checks/rtcp.md` | RFC3550-BYE-1, BYE-2, BYE-3, BYE-4 |

## Statements this pass wrote no check for

The statements below are in no check of this pass. Each group says what a check would need.

**A crafted, lost or duplicate packet, and a collision**, level 3: a data packet of a payload type that the receiver does not know, an RTCP packet of an unknown type, an SDES or BYE packet with a count of zero, a data packet that the link loses, delays or duplicates, and two sources with the same SSRC or a source that changes its transport address — RFC3550-HDR-21, HDR-24, HDR-46, HDR-47, RTCPF-29, BYE-5, SR-23, SR-25, SR-28, SR-32, SR-33, SR-36, SDES-5, SDES-18.

**Random values, the report interval and a series of reports**, level 4: several runs with other seeds for the random initial values, a measure of the report interval with a tolerance, and a stream with loss over many report intervals for the analysis of consecutive reports — RFC3550-HDR-25, HDR-26, HDR-34, HDR-45, RTCPF-23, ANA-1 to ANA-13.

**Mixers, translators, many sources, encryption, padding, header extensions and the optional items**, level 5: a mixer or a translator, a session with more sources than one report packet holds or than one MTU carries, several media that share a reference clock, the encryption of RTCP, the padding of an RTP packet, a header extension, the extensions of the reports, the SDES items other than CNAME, and the reason of a BYE — RFC3550-HDR-6, HDR-7, HDR-9, HDR-39, HDR-49, HDR-51, HDR-52, PROF-7 to PROF-15, RTCPF-11 to RTCPF-13, RTCPF-17, RTCPF-19, RTCPF-24 to RTCPF-28, BYE-6 to BYE-12, REP-5, REP-7 to REP-9, SR-17, REPX-1 to REPX-5, SDES-20, SDES-21, ITEM-1 to ITEM-36.

**Payload type 10, which the model does not claim**, no check: the profile of the model has no payload type 10 since `8f1c13d673` — RFC3551-PT-12.

**Rules for the authors of profiles, the user and the receiver, and choices that no observation can fail**, no observation can fail: the rules for a profile and its payload types, the choices of a source to change its payload type or to send out of sampling order, the design of the sessions, the resolution and the accuracy of the clocks, the use of the reports by a receiver, the encoding of the text, and the CNAME, which the user gives as a parameter — RFC3550-HDR-13, HDR-14, HDR-17 to HDR-19, HDR-30 to HDR-32, HDR-36, MUX-1, MUX-3, MUX-5, MUX-6, PROF-1 to PROF-6, RTCPF-7, SR-14 to SR-16, SR-18, SR-20, SR-50, SDES-10, SDES-11, SDES-23, SDES-24, CNAME-4 to CNAME-14, RFC3551-PT-2 to PT-7, PT-10, PT-11.
