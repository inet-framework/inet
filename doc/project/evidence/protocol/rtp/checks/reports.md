# RTP checks — the sender and receiver reports

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc3550/catalog.md](../../../standard/rfc3550/catalog.md)

The checks of the SR and RR packets and of the report block, RFC 3550 §6.4. The common mockup and the rules are in [`checks.md`](../checks.md).

## The SR packet

Checks: **RFC3550-REP-3**, **SR-3**, **SR-7**, **SR-9**, **SR-10**, **SR-11**, **SR-12**, **SR-13**, **SR-19**, **SR-22**, **SR-24** (description), **SR-21** (must); covers **RFC3550-REP-1**, **REP-2**, **SR-1**, **SR-2**, **SR-8**, **SR-26**, **HDR-38**, **HDR-40**, **HDR-42**, **RTCPF-1** (description).

### Requirement

RFC 3550 §6.4 and §6.4.1: a participant sends an SR if it sent data packets since its last report or the report before, and an RR otherwise. An SR has the version 2, the packet type 200, a reception report count, and a length in 32-bit words minus one; its SSRC is that of the originator. The sender information holds the NTP timestamp of the wallclock time at which the SR is sent, an RTP timestamp of the same time, in the units and with the random offset of the timestamps of the data packets, calculated from the NTP timestamp, the number of RTP data packets sent, and the number of payload octets sent.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the end systems.
3. Observe the RTP and RTCP packets of A until 50 seconds.

### Expected observations

1. A sends compound RTCP packets before and after its RTP data packets, at least two of them with an SR. This confirms the stimulus.
2. The report packet of each compound packet of A is an SR if A sent RTP data packets since the report before its last report, and an RR otherwise: an RR before the first data packet, and an SR after it (RFC3550-REP-3).
3. Every SR has the version 2 and the packet type 200, a reception report count equal to its number of report blocks, and a length field of 6 plus 6 for each report block (RFC3550-SR-3, SR-7, SR-9, SR-10, SR-12).
4. The SSRC of every SR is the SSRC of the RTP packets of A (RFC3550-SR-11).
5. The NTP timestamps of two SRs differ by the time between their sends, to within 1 μs (RFC3550-SR-13).
6. The RTP timestamp of every SR is the timestamp that a data packet sampled at its NTP time would have: the timestamp of the first data packet plus 90000 times the time from that packet to the SR, to within one frame period of 3600 (RFC3550-SR-19, SR-21).
7. The sender's packet count of every SR is the number of RTP data packets that A sent before it (RFC3550-SR-22).
8. The sender's octet count of every SR is the number of payload octets, the UDP payload less the twelve octets of the fixed header, of the RTP data packets that A sent before it (RFC3550-SR-24).

## The report block of an RR

Checks: **RFC3550-RR-1**, **RR-2**, **REP-4**, **SR-29**, **SR-31**, **SR-35**, **SR-38**, **SR-46**, **SR-47**, **SR-48**, **SR-49** (description), **SR-43** (should), **SR-45** (must); covers **RFC3550-RR-3**, **REP-6**, **SR-27**, **SR-30**, **SR-34**, **SR-37**, **SR-39**, **SR-40**, **SR-41**, **SR-42**, **SR-44**, **RTCPF-2** (description).

### Requirement

RFC 3550 §6.4.1 and §6.4.2: an RR has the packet type 201 and no sender information. It holds a report block for each source from which the participant received RTP data packets since its last report. A report block holds the SSRC of the source; the fraction lost since the last report, the integer part of 256 times the packets lost divided by the packets expected; the cumulative number of packets lost, the packets expected less the packets received; the extended highest sequence number received; the interarrival jitter J, which the receiver calculates for each data packet with J = J + (|D| − J)/16, where D is the difference of the transit times of two consecutive packets in timestamp units; the middle 32 bits of the NTP timestamp of the last SR from the source, LSR; and the delay since the receipt of that SR, DLSR, in units of 1/65536 seconds. LSR and DLSR are zero when the receiver has received no SR from the source.

### Scenario constants

- The mockup, with no change. The link loses no packet.

### Procedure

1. Build the mockup.
2. Start the end systems.
3. Observe the RTP and RTCP packets of A and B, and the arrival of each packet of A at B, until 50 seconds.

### Expected observations

1. B receives the RTP packets of A and an SR of A, and then sends an RR with a report block. This confirms the stimulus.
2. Every RR has the packet type 201, and a length field of 1 plus 6 for each report block: it has no sender information (RFC3550-RR-1, RR-2).
3. Each RR of B has one report block, for the SSRC of A, if B received RTP packets of A since its last report, and no report block otherwise (RFC3550-REP-4, SR-29).
4. The fraction lost of each report block is 0, because no packet was lost (RFC3550-SR-31).
5. The cumulative number of packets lost of each report block is 0 (RFC3550-SR-35).
6. The extended highest sequence number of each report block is the sequence number of the last RTP packet of A that B received, with the cycle count 0 (RFC3550-SR-38).
7. The interarrival jitter of each report block is the value of the formula, from the arrival times at B and the timestamps of the packets of A, to within 1 unit plus 5 % of the value (RFC3550-SR-43, SR-45).
8. The LSR of each report block is 0 if B received no SR of A before it (RFC3550-SR-47), and otherwise the middle 32 bits of the NTP timestamp of the last SR of A that B received (RFC3550-SR-46).
9. The DLSR of each report block is 0 if B received no SR of A before it (RFC3550-SR-49), and otherwise the time from the arrival of the last SR of A at B to the sending of the RR, in units of 1/65536 seconds, to within 1 ms (RFC3550-SR-48).
