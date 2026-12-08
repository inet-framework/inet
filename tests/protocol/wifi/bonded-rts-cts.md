# Static VHT RTS and CTS

This document covers B4, `ieee80211: add: protect static-width VHT exchanges with RTS and CTS`, and [WifiBondedRtsCts.test](common/WifiBondedRtsCts.test). IEEE 802.11-2024 §§10.3.2.9 and 11.38.5 require the responder to apply the static bandwidth, its pre-RTS secondary-channel history, and the relevant NAV. Before this path existed, the model did not carry that history or the duplicate width through the exchange. The change connects the radio's reception snapshot to CTS policy, normalizes the signaled address, and validates the CTS width before continuing protected DATA.

RTS and CTS carry the static bandwidth in the first seven scrambled SERVICE bits, so the receiving radio derives its bandwidth indication from the received PHY header. IEEE Std 802.11-2024 Tables 17-7, 17-8 and 17-12 define the bits. The OFDM bandwidth SERVICE unit test checks the serialized values and decoding for each supported width.

A station associates with an AP on the 80 MHz block centered on channel 42 and sends a datagram large enough to require RTS. The fixture checks the transmitted bandwidth-signaling address and FCS, the 80 MHz indication and the AP's secondary idle history. It observes a normalized CTS receiver address, 24 Mb/s per copy, 28 µs airtime, and a Duration/ID reduction of 44 µs including SIFS.

```mermaid
sequenceDiagram
    participant S as Station
    participant A as AP
    Note over A: Snapshot secondary CCA before RTS starts
    S->>A: Duplicate RTS, 80 MHz, 24 Mb/s per copy
    Note over A: Check snapshot and NAV holder
    A-->>S: Duplicate CTS after SIFS, 80 MHz
    S->>A: Protected DATA
```

The second run changes the first CTS's PHY width to 20 MHz while preserving its address, timing and MAC bytes. The next transmission must be another RTS. DATA proceeds after the next, correctly wide CTS.

In the third run, a secondary-channel pulse near the AP ends less than one PIFS before the AP starts receiving the first RTS. The AP receives a valid 80 MHz RTS and its PHY reports the busy secondary history. The station receives no CTS for that RTS and retries after the pulse clears. The AP then returns an 80 MHz CTS and the datagram is delivered.

Two further runs seed the AP's received NAV shortly before the RTS. When the saved holder is the station sending the RTS, the AP responds during the reservation. When the holder is another associated station, the AP withholds the first CTS; the sender retries and succeeds after the reservation expires. These runs exercise CTS policy with a controlled attributed NAV. The separate `Ieee80211BondedNav_1` module fixture tests how received frames establish and clear that attribution.

Run 5 queues a small and a large uplink datagram together. Both use VHT80; only the larger frame crosses the RTS threshold. With a 5 ms TXOP available, the first DATA reserves just its ACK. The larger frame's bandwidth-signaling RTS starts in a later grant, receives the matching CTS, and the uplink is delivered.

Run 6 covers the follow-up `ieee80211: fix: reject static bandwidth signals that disagree with the waveform`. A pulse ends less than one PIFS before the AP starts receiving the first RTS. The sender's test MAC limits that RTS waveform to 20 MHz and keeps its 80 MHz SERVICE request. The AP receives a valid MAC FCS on the primary channel. The previous receiver forwarded the 80 MHz request with a clear 20 MHz snapshot, and the station received an unexpected CTS at 1.000072 s. With the fix, the PHY withholds the width indication for the inconsistent request. The AP stays silent, and the station retries at 80 MHz and completes delivery.

```mermaid
sequenceDiagram
    participant S as Station
    participant A as AP
    Note over A: Secondary pulse ends within pre-RTS PIFS
    S->>A: Primary-20 RTS with CBW80 in SERVICE
    Note over A: Waveform and signaled bandwidth disagree
    Note over S,A: No CTS for the inconsistent RTS
    S->>A: Retry with 80 MHz waveform and CBW80
    A-->>S: 80 MHz CTS after SIFS
    S->>A: Protected DATA
```

All seven runs use the full AP/STA management path, a dimensional medium, a 5 GHz primary of channel 36 and seed set 0. The width cases observe the next RTS and delivery. The NAV runs seed an attributed NAV, and the separate module fixture injects received frames for placement and attribution, including a retune. The current PHY ordinarily rejects a secondary-only 20 MHz frame before MAC delivery.

For focused execution after a fresh build, run `opp_run_protocol_tests --load . -p inet -m debug --no-build -w '^tests/protocol/wifi$' -f 'WifiBondedRtsCts\.test$'`; repeat with `-m release`. The NAV control uses `opp_run_module_tests` with `Ieee80211BondedNav_1\.test` as its filter. The pre-fix secondary-placement injection sets NAV incorrectly; the guard leaves that NAV idle when trustworthy band metadata identifies a wholly secondary frame. The module fixture also verifies that missing or invalid band metadata retains the previous behavior. The protocol cases do not claim independent statistical coverage or a full 802.11 conformance assessment.
