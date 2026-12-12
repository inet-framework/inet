//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_IEEE80211CHANNEL_H
#define __INET_IEEE80211CHANNEL_H

#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211Band.h"

namespace inet {

namespace physicallayer {

class INET_API Ieee80211Channel : public IPrintableObject
{
  protected:
    const IIeee80211Band *band;
    int channelNumber;
    Hz operatingWidth = MHz(20);
    int secondaryChannelOffset = 0;

    int resolveSecondaryChannelOffset() const;

  public:
    Ieee80211Channel(const IIeee80211Band *band, int channelNumber);
    Ieee80211Channel(const IIeee80211Band *band, int channelNumber, Hz operatingWidth, int secondaryChannelOffset = 0);

    virtual std::ostream& printToStream(std::ostream& stream, int level, int evFlags = 0) const override;

    virtual const IIeee80211Band *getBand() const { return band; }
    virtual int getChannelNumber() const { return channelNumber; }
    Hz getOperatingWidth() const { return operatingWidth; }
    int getSecondaryChannelOffset() const { return secondaryChannelOffset; }
    virtual Hz getCenterFrequency() const { return band->getCenterFrequency(channelNumber); }

    static int defaultHt40SecondaryChannelOffset(const IIeee80211Band *band, int channelNumber);

    // Resolve a primary-aligned PPDU within a contiguous operating channel.
    Hz getCenterFrequencyForBandwidth(Hz operatingWidth, Hz ppduWidth) const;
};

} // namespace physicallayer

} // namespace inet

#endif

