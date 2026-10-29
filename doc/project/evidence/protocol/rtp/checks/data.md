# RTP checks — the RTP data packets

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc3550/catalog.md](../../../standard/rfc3550/catalog.md)

The check of the fixed header of the RTP data packets, RFC 3550 §5.1. The common mockup and the rules are in [`checks.md`](../checks.md).

## The RTP header

Checks: **RFC3550-HDR-1**, **HDR-4**, **HDR-11**, **HDR-16**, **HDR-23**, **HDR-35**, **HDR-44**, **HDR-50** (description), **HDR-29** (must), **RFC3551-PT-1** (description); covers **RFC3550-HDR-2**, **HDR-3**, **HDR-5**, **HDR-8**, **HDR-10**, **HDR-12**, **HDR-15**, **HDR-22**, **HDR-27**, **HDR-28**, **HDR-33**, **HDR-37**, **HDR-41**, **HDR-43**, **HDR-48**, **MUX-2** (description), **HDR-20**, **MUX-4** (should not), **RFC3551-PT-8** (description), **PT-9** (must not).

### Requirement

RFC 3550 §5.1: an RTP packet has a fixed header of twelve octets, and a CSRC list of CC identifiers follows only when a mixer inserts it. The sender sets the version to 2, increments the sequence number by one for each RTP data packet that it sends, and puts its SSRC into each packet. The timestamp reflects the sampling instant of the first octet of the payload, from a clock that increments monotonically and linearly in time, and packets that the sender generates at once, such as the packets of one video frame, have equal timestamps. RFC 3551 §6, Table 5: the static payload type 32 is MPV, a video encoding with a clock rate of 90000 Hz.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the end systems.
3. Observe the RTP packets of A until 50 seconds.

### Expected observations

1. A sends RTP packets to B, B receives each of them, and each frame takes more than one packet. This confirms the stimulus.
2. Every RTP packet has the version 2 (RFC3550-HDR-4).
3. Every RTP packet has the CSRC count 0, so its fixed header of twelve octets has no CSRC list after it (RFC3550-HDR-1, HDR-11, HDR-50).
4. The sequence number of each RTP packet is the sequence number of the packet before it plus one, modulo 65536 (RFC3550-HDR-23).
5. Every RTP packet has the same SSRC (RFC3550-HDR-44).
6. The packets of one frame, which A sends at once, have equal timestamps (RFC3550-HDR-35).
7. The timestamp grows linearly with the sampling instants of the frames: each frame has the timestamp of the frame before it plus the same increment, 3600 at 90000 Hz and 25 frames per second (RFC3550-HDR-29).
8. Every RTP packet has the payload type 32, the static payload type of MPV, and its timestamp clock is the 90000 Hz of MPV, as observation 7 shows (RFC3551-PT-1, RFC3550-HDR-16).
