//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/linklayer/ieee80211/mac/recipient/QosCtsPolicy.h"

#include "inet/common/ModuleAccess.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Tag_m.h"

namespace inet {
namespace ieee80211 {

Define_Module(QosCtsPolicy);

void QosCtsPolicy::initialize(int stage)
{
    ModeSetModuleBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        rx = check_and_cast<IRx *>(getModuleByPath(par("rxModule")));
        rateSelection = check_and_cast<IQosRateSelection *>(getModuleByPath(par("rateSelectionModule")));
    }
}

simtime_t QosCtsPolicy::computeCtsDuration(Packet *rtsPacket, const Ptr<const Ieee80211RtsFrame>& rtsFrame) const
{
    return rateSelection->computeResponseCtsFrameMode(rtsPacket, rtsFrame, ResponseQueryRole::RESPOND)->getDuration(LENGTH_CTS);
}

//
// For a CTS frame that is not part of a dual CTS sequence transmitted in response to an RTS frame, the
// Duration/ID field is set to the value obtained from the Duration/ID field of the RTS frame that elicited the
// response minus the time, in microseconds, between the end of the PPDU carrying the RTS frame and the end
// of the PPDU carrying the CTS frame.
//
simtime_t QosCtsPolicy::computeCtsDurationField(Packet *rtsPacket, const Ptr<const Ieee80211RtsFrame>& rtsFrame) const
{
    simtime_t duration = rtsFrame->getDurationField() - modeSet->getSifsTime() - computeCtsDuration(rtsPacket, rtsFrame);
    return duration < 0 ? 0 : duration;
}

//
// A STA that is addressed by an RTS frame shall transmit a CTS frame after
// a SIFS period if the NAV at the STA receiving the RTS frame indicates that
// the medium is idle.
//
bool QosCtsPolicy::isCtsNeeded(const Ptr<const Ieee80211RtsFrame>& rtsFrame) const
{
    return rx->isMediumFree();
}

bool QosCtsPolicy::isCtsNeeded(const Packet *rtsPacket, const Ptr<const Ieee80211RtsFrame>& rtsFrame) const
{
    auto indication = rtsPacket->findTag<physicallayer::Ieee80211BandwidthSignalingInd>();
    auto holder = rtsFrame->getTransmitterAddress();
    if (!holder.isMulticast())
        return isCtsNeeded(rtsFrame);
    if (!indication)
        return false;
    holder.setAddressByte(0, holder.getAddressByte(0) & 0xFE);
    // IEEE Std 802.11-2024, 10.3.2.9: static CTS uses the pre-RTS PIFS and the holder's NAV.
    return indication->getSecondaryIdleBeforeReception() && rx->permitsCtsFor(holder);
}

} /* namespace ieee80211 */
} /* namespace inet */

