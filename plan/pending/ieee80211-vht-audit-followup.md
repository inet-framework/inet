# Negotiated VHT audit follow-up

> **Kind:** plan · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [testing rules](../../doc/project/rule/testing.md)

This follow-up to [INET PR #1615](https://github.com/inet-framework/inet/pull/1615) records protocol checks for the negotiated infrastructure profile.

The bonded association step uses [Ac_VhtBondedOperation.test](../../tests/protocol/wifi/11ac/Ac_VhtBondedOperation.test) and its [reviewer document](../../tests/protocol/wifi/11ac/vht-bonded-operation.md). It checks that an infrastructure station commits its operating width after joining, uses that width for DATA, and returns to primary-channel discovery after association loss. The parent stays on the discovery width.

1. **Reject inconsistent static bandwidth signals at the receiver.** Extend [WifiBondedRtsCts.test](../../tests/protocol/wifi/common/WifiBondedRtsCts.test) and its [reviewer document](../../tests/protocol/wifi/bonded-rts-cts.md). An associated STA sends a valid primary-20 RTS with CBW80 in SERVICE just after a secondary-channel pulse, within the AP's PIFS history. The old receiver lets a clear primary-only snapshot authorize an 80 MHz CTS. The receiver must withhold the bandwidth indication when the decoded width disagrees with that of the received waveform. The AP must withhold CTS for the first RTS, then respond to the valid retry and deliver the datagram. The other six runs exercise ordinary width signaling, NAV, PIFS and follow-up access.
2. **Check the protected TXOP deadline at the receiver.** Add [WifiVhtTxopReservationGrid.test](../../tests/protocol/wifi/common/WifiVhtTxopReservationGrid.test) with its [reviewer document](../../tests/protocol/wifi/vht-txop-reservation-grid.md). The existing [module fixture](../../tests/module/Ieee80211AmpduExchange_1.test) covers local transmission completion. The protocol case reads the RTS and DATA Duration/ID at the AP and reconstructs the transmitted endpoint under fractional propagation. A protected VHT80 aggregate must complete within a positive multiple-protection TXOP even when CTS arrives before the configured propagation bound. All three runs must observe a protected multi-member aggregate and deliver all 60 datagrams. This adds evidence for the earlier TXOP rounding correction.

Run both fixtures in debug and release with seed set 0.

```sh
make -C src -j6 MODE=debug
make -C src -j6 MODE=release
for mode in debug release; do
    opp_run_protocol_tests --load . -p inet -m "$mode" --no-build \
        -w '^tests/protocol/wifi$' \
        -f 'WifiVhtTxopReservationGrid\.test$|WifiBondedRtsCts\.test$'
done
```

The tests cover the configured single-user infrastructure cases and their observed timing. Wider statistical and chart verification of the shared PHY prerequisite is tracked separately in the pull request.
