//
// Copyright (C) 2006 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

import inet.common.INETDefs;
import inet.common.TagBase;
import inet.common.Units;
import inet.physicallayer.wireless.ieee80211.mode.IIeee80211Mode;
import inet.physicallayer.wireless.ieee80211.mode.Ieee80211Channel;

cplusplus {{
#include <optional>
}}

namespace inet::physicallayer;

// PHY facts only. MAC delimiter and FCS checks still control acceptance.
class Ieee80211AmpduInd extends TagBase
{
    bool headerSuccessful = false;
    bool aggregation = false;
    bool contentComplete = false;
}

// Requests the VHT PSDU representation used by the aggregate or single-MPDU path.
class Ieee80211VhtPsduReq extends TagBase
{
    B psduLength;
    uint8_t groupId = 63;
    uint16_t partialAid = 0;
}

class Ieee80211VhtSignalInd extends TagBase
{
    uint8_t groupId;
    uint16_t partialAid;
}

// Requests static non-HT bandwidth signaling on a control PPDU.
class Ieee80211BandwidthSignalingReq extends TagBase
{
    Hz bandwidth;
}

class Ieee80211BandwidthSignalingInd extends TagBase
{
    Hz bandwidth;
    bool secondaryIdleBeforeReception = false;
}

//
// This is an abstract base class that should not be directly added as a tag.
//
class Ieee80211ModeTagBase extends TagBase
{
    const IIeee80211Mode *mode; // IEEE 802.11 transmission mode
}

//
// This request determines the IEEE 802.11 mode that should be used to transmit the packet.
// It may be present on a packet from the application to the phyisical layer.
// On the packet of a transmission, it specifies the mode that the radio used.
//
class Ieee80211ModeReq extends Ieee80211ModeTagBase
{
}

//
// This indication specifies the IEEE 802.11 mode that was used to receive the packet.
// It may be present on a packet from the phyiscal layer to the application.
//
class Ieee80211ModeInd extends Ieee80211ModeTagBase
{
    simtime_t signalExtensionDuration = -1; // Actual received extension in seconds; a negative value means unavailable.
}

//
// This is an abstract base class that should not be directly added as a tag.
//
class Ieee80211ChannelTagBase extends TagBase
{
    const Ieee80211Channel *channel @custom; // IEEE 802.11 band and channel
}

cplusplus(Ieee80211ChannelTagBase) {{
  private:
    std::optional<Ieee80211Channel> channelSnapshot;

  public:
    const Ieee80211Channel *getChannel() const { return channelSnapshot ? &*channelSnapshot : nullptr; }
    void setChannel(const Ieee80211Channel *channel) {
        if (channel)
            channelSnapshot = *channel;
        else
            channelSnapshot.reset();
    }
}}

cplusplus(Ieee80211ChannelTagBase::copy) {{
    channelSnapshot = other.channelSnapshot;
}}

//
// This request determines the IEEE 802.11 channel that should be used to transmit the packet.
// It may be present on a packet from the application to the phyisical layer.
// On the packet of a transmission, it specifies the channel that the radio used.
//
class Ieee80211ChannelReq extends Ieee80211ChannelTagBase
{
}

//
// This indication specifies the IEEE 802.11 channel that was used to receive the packet.
// It may be present on a packet from the phyiscal layer to the application.
//
class Ieee80211ChannelInd extends Ieee80211ChannelTagBase
{
}
