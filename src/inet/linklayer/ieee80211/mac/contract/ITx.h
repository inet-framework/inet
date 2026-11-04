//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (deferred radio commands and NAV reservation contracts)
//


#ifndef __INET_ITX_H
#define __INET_ITX_H

#include "inet/common/packet/Packet.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Frame_m.h"

namespace inet {
namespace ieee80211 {

/**
 * Abstract interface for unconditionally transmitting a frame immediately
 * or after waiting for a specified inter-frame space (usually SIFS).
 */
class INET_API ITx
{
  public:
    class INET_API ICallback {
      public:
        virtual ~ICallback() {}

        // Tx has committed to radio handoff. The packet copy is borrowed for this call.
        virtual void transmissionStarted(const Packet& packet) = 0;
        virtual void transmissionComplete(Packet *packet, const Ptr<const Ieee80211MacHeader>& header) = 0;
        // Tx releases the pending request before reporting an expired readiness deadline.
        virtual void transmissionStartFailed() = 0;
    };

    class INET_API IAggregateCallback : public ICallback {
      public:
        // The caller validates and finalizes members at the actual submission boundary.
        virtual Packet *prepareAggregateTransmission() = 0;
        virtual void aggregateTransmissionCancelled() = 0;
    };

  public:
    virtual ~ITx() {}

    /**
     * The caller retains the frame. Tx sets its addresses and FCS. Tx retains a copy until completion.
     * If requested, Tx supplies a distinct submission ID before invoking the MAC start hook,
     * including when the caller submits the same packet again.
     * With updateLocalNav=true, Tx extends local NAV from the encoded duration after the completion callback.
     * With updateLocalNav=false, Tx does not update local NAV.
     * Custom callers select this flag by the required local NAV effect, independently of whether the frame is a holder frame.
     *
     * Model simplification: DCF (distributed coordination function) holders pass true to use local NAV for their reservations.
     * HCF (hybrid coordination function) holders pass false because HCF publishes successful reservations through separate TXNAV.
     * HCF calls IRx::successfulFrameTransmitted() with the holder PPDU end and encoded duration when the exchange establishes success.
     * Recipient responses pass false in both coordination functions.
     * For example, HCF DATA does not update local NAV at transmission completion.
     * When HCF accepts its ACK, HCF publishes TXNAV from the DATA transmission end and encoded duration.
     *
     * Tx retains this choice through IFS and transmission, independently of the transmitted frame type.
     * Tx saves the completed choice before the callback, which can accept another transmission.
     * For example, a recipient CTS carries its duration without a local NAV update.
     *
     * IEEE Std 802.11-2024, 10.3.2.4 defines NAV updates from received frames.
     * A received frame addressed to the station does not update its NAV.
     * Clause 10.23.2.2 defines TXNAV, the transmitted reservation timer, from holder transmissions, except PS-Poll frames.
     * Clause 10.3.2.9 defines CTS responses when NAV indicates idle, with holder and PHY conditions.
     * The CTS policy does not apply the exception for received reservations from the same TXOP holder.
     */
    virtual void transmitFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, bool updateLocalNav, ICallback *callback, int64_t *requestId = nullptr) = 0;
    virtual void transmitFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, simtime_t ifs, bool updateLocalNav, ICallback *callback, int64_t *requestId = nullptr) = 0;
    // Withdraw the identified request before radio handoff. Notify the MAC for radio cleanup.
    // Explicit withdrawal has no caller callback.
    virtual bool cancelPendingTransmission(int64_t requestId) = 0;
    // Hand the identified request to the radio at its admitted start time.
    // Stale, early, late and repeated notifications return false.
    // If the MAC deferred the start and the deadline expires, Tx reports transmissionStartFailed().
    virtual bool startPendingTransmission(int64_t requestId) = 0;
    virtual void transmitAggregate(simtime_t ifs, IAggregateCallback *callback) = 0;
    // Cancellation removes only a delayed request. It cannot cancel a submitted PPDU.
    virtual bool cancelPendingAggregate(IAggregateCallback *callback) = 0;
    virtual void finalizeMpdu(Packet *packet) = 0;
    /**
     * The query returns true while Tx retains an accepted frame,
     * including any wait before transmission and the transmission itself.
     * Tx clears this state before it calls ICallback::transmissionComplete(),
     * so the callback can release pending radio commands.
     * The query returns false when Tx holds no accepted transmission.
     * For example, an accepted ACK with a SIFS delay keeps this query true until transmission ends.
     */
    [[nodiscard]] virtual bool hasTransmission() const = 0;
    virtual void radioTransmissionFinished() = 0;
};

} // namespace ieee80211
} // namespace inet

#endif
