# Bonded infrastructure delivery

The stations scan and associate on the primary channel and apply the advertised block after association. In the 24 VHT runs, a UDP datagram crosses the AP at MCS 0–7 over 20, 40 and 80 MHz. An exact-mode rate controller requests each tuple through production peer rate selection.

The fixture checks the primary-20 Association Response and its center segment, then checks the PHY format, width, one spatial stream, long guard interval and MCS of received VHT DATA. In the VHT80 MCS 7 run, a station queues DATA as association completes while its retune is still pending. Its ACK finishes on primary 20 MHz before the queued DATA goes out at 80 MHz. The first delimiter identifies each PSDU as a VHT single MPDU. The BSSID gives an uplink Partial AID of 164. Downlink uses Group ID 63 and the recipient's committed AID plus 224.

Four runs use HT-only stations with a VHT AP. They cover HT20 in an 80 MHz BSS, HT40 with each secondary orientation, and HT40-capable stations in a 20 MHz BSS. The fixture checks actual DATA spectrum in both directions, 9 µs slots and 16 µs SIFS. The uplink ACK uses legacy OFDM at the DATA width. At 40 MHz it occupies both channels without bandwidth signaling.

An invalid Beacon advertises a VHT block whose center is inconsistent with its primary channel. The station receives the Beacon, stays on the primary and sends no Association Request. In the mixed protection case, an AP queues DATA for both a VHT40 and an HT40 peer. The opening RTS uses non-HT duplicate at 40 MHz with bandwidth signaling. The first DATA reserves through its own ACK. The HT40 successor uses an unmarked RTS in a fresh grant.
