# VHT discovery and association

The primary-channel fixture enables VHT capabilities on an infrastructure AP and STA. The STA scans actively. At the receiving MAC, the test checks the Beacon, Probe Request, Probe Response, Association Request, and successful Association Response for their applicable VHT elements. It serializes and decodes each observed body and checks its length.

A second run observes two APs in one scan. The stronger AP advertises support for MCS 8 and requires it in its basic set. The weaker AP requires MCS 7. A station limited to MCS 7 in both directions marks the stronger AP ineligible and associates with the weaker one. The test checks the received power ordering, the selected BSSID and the committed peer state.

A third run gives the station an MCS 7 transmit map and an MCS 8 receive map. Both the AP and the station's test rate controller request MCS 8. The production selector submits the station's uplink at MCS 7 and the AP's downlink to that station at MCS 8.

A fourth run sends downlink DATA at MCS 8, lowers the station's receive map to MCS 7, and requests reassociation with the same AP. After reassociation, the AP commits the new map and submits the next downlink at MCS 7.

The parent sends a Probe Request without VHT Capabilities, which fails the first assertion. The module fixture exercises asymmetric MCS maps, reassociation and disassociation. The selector unit fixture exercises directional map limits, optional rate ceilings and HT fallback.
