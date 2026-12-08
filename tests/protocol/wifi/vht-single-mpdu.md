# VHT single MPDU exchanges

Two stations use a VHT20 infrastructure BSS with one spatial stream and long guard interval. The test sends a UDP datagram through the AP with aggregation setup disabled. It checks the DATA received by the AP, including the EOF-tagged delimiter, the MPDU FCS and the PSDU padding. For the 100-byte MPDU at MCS 7, the PSDU is 127 bytes and the PPDU lasts 56 µs. Five EOF delimiters and three padding octets follow the MPDU. The BSS basic rate set contains 6 and 12 Mb/s. In the Normal Ack run, the ACK uses 12 Mb/s, starts after a 16 µs SIFS and lasts 32 µs.

A custom originator policy selects No Ack in two separate runs. The AP receives the frame and forwards the datagram without returning an ACK to the sender. One run first protects the DATA with RTS and CTS.

The malformed-envelope run follows a valid exchange with a clean PHY reception whose EOF-tagged member is followed by a second nonempty member. It checks successful PHY header and content indications, rejection by the production MAC, no ACK and no second datagram delivery. Each retry retains the malformed envelope.

A failed-header run targets the SIG-A decision at 20–28 µs. It checks that the PHY reports an unsuccessful header and incomplete content, with no ACK or delivered datagram.

The tight-grant run queues 88-byte and 85-byte MPDUs at VHT20 MCS 0 with a 448 µs TXOP limit and a 44 µs response bound. Their framed exchanges cannot both fit in one grant. The first Duration/ID reserves its ACK, and the second MPDU is transmitted without Retry in a fresh grant.

Two A-MSDU runs queue packets before contention with a 3895-byte S-MPDU limit. A fitting pair forms a 3895-byte MPDU and a third MSDU follows separately. Increasing the second MSDU by one byte prevents the pair from fitting, so both MSDUs are sent in separate S-MPDUs. The test checks the received MPDU lengths, aggregation flag and UDP deliveries.

IEEE Std 802.11-2024 clauses 9.7.1, 10.12.6 and 10.12.7 define VHT delimiters and padding. Clause 10.6.6.5.2 defines response-rate selection. The fixture injects the basic rate set after association to exercise the 12 Mb/s response with 24 Mb/s also supported by the PHY.
