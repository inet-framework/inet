//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211Channel.h"

namespace inet {

namespace physicallayer {

Ieee80211Channel::Ieee80211Channel(const IIeee80211Band *band, int channelNumber) :
    band(band),
    channelNumber(channelNumber)
{
}

Ieee80211Channel::Ieee80211Channel(const IIeee80211Band *band, int channelNumber, Hz operatingWidth, int secondaryChannelOffset) :
    band(band), channelNumber(channelNumber), operatingWidth(operatingWidth), secondaryChannelOffset(secondaryChannelOffset)
{
    if (operatingWidth == MHz(20) && secondaryChannelOffset != 0)
        throw cRuntimeError("A 20 MHz IEEE 802.11 channel has no secondary channel");
    if (operatingWidth != MHz(20))
        getCenterFrequencyForBandwidth(operatingWidth, operatingWidth);
    if (operatingWidth == MHz(40))
        this->secondaryChannelOffset = resolveSecondaryChannelOffset();
}

int Ieee80211Channel::defaultHt40SecondaryChannelOffset(const IIeee80211Band *band, int channelNumber)
{
    // The mapped 5 GHz band has a unique secondary for each primary.
    switch (band->getStandardChannelNumber(channelNumber)) {
        case 36:
        case 44:
            return 1;
        case 40:
        case 48:
            return 3;
        default:
            return 0;
    }
}

int Ieee80211Channel::resolveSecondaryChannelOffset() const
{
    int offset = secondaryChannelOffset != 0 ? secondaryChannelOffset : defaultHt40SecondaryChannelOffset(band, channelNumber);
    if (offset == 0)
        throw cRuntimeError("HT40 in band '%s' requires an explicit secondary channel offset", band->getName());
    return offset;
}

Hz Ieee80211Channel::getCenterFrequencyForBandwidth(Hz operatingWidth, Hz ppduWidth) const
{
    if ((operatingWidth != MHz(20) && operatingWidth != MHz(40)) ||
        (ppduWidth != MHz(20) && ppduWidth != MHz(40)) || ppduWidth > operatingWidth)
        throw cRuntimeError("Invalid IEEE 802.11 operating or PPDU width");
    if (operatingWidth == MHz(20))
        return getCenterFrequency();
    int primary = band->getStandardChannelNumber(channelNumber);
    int offset = resolveSecondaryChannelOffset();
    if (!band->isHt40OperationSupported(channelNumber, offset))
        throw cRuntimeError("Unsupported HT40 secondary channel offset %d for primary channel %d", offset, primary);
    if (ppduWidth == MHz(20))
        return getCenterFrequency();
    int secondary = band->getChannelIndex(primary + (offset == 1 ? 4 : -4));
    return (getCenterFrequency() + band->getCenterFrequency(secondary)) / 2;
}

std::ostream& Ieee80211Channel::printToStream(std::ostream& stream, int level, int evFlags) const
{
    stream << "Ieee80211Channel";
    if (level <= PRINT_LEVEL_TRACE)
        stream << EV_FIELD(band, printFieldToString(band, level + 1, evFlags));
    if (level <= PRINT_LEVEL_INFO)
        stream << EV_FIELD(channelNumber);
    return stream;
}

} // namespace physicallayer

} // namespace inet

