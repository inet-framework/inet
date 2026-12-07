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

Ieee80211Channel::Ieee80211Channel(const IIeee80211Band *band, int channelNumber, Hz operatingWidth) :
    band(band), channelNumber(channelNumber), operatingWidth(operatingWidth)
{
    if (operatingWidth != MHz(20))
        getCenterFrequencyForBandwidth(operatingWidth, operatingWidth);
}

Hz Ieee80211Channel::getCenterFrequencyForBandwidth(Hz operatingWidth, Hz ppduWidth) const
{
    if ((operatingWidth != MHz(20) && operatingWidth != MHz(40) && operatingWidth != MHz(80)) ||
        (ppduWidth != MHz(20) && ppduWidth != MHz(40) && ppduWidth != MHz(80)) || ppduWidth > operatingWidth)
        throw cRuntimeError("Invalid IEEE 802.11 operating or PPDU width");
    if (operatingWidth == MHz(20))
        return getCenterFrequency();
    int primary = band->getStandardChannelNumber(channelNumber);
    // The mapped 5 GHz band supplies legal pairs and the complete 36-48 block.
    int pairStart = primary == 36 || primary == 40 ? 36 : 44;
    if ((primary != 36 && primary != 40 && primary != 44 && primary != 48) ||
        !band->isHt40OperationSupported(channelNumber, primary == pairStart ? 1 : 3))
        throw cRuntimeError("Unsupported IEEE 802.11 bonded primary channel %d", primary);
    if (operatingWidth == MHz(80)) {
        Hz first = band->getCenterFrequency(band->getChannelIndex(36));
        for (int channel : {40, 44, 48}) {
            Hz center = band->getCenterFrequency(band->getChannelIndex(channel));
            if (center - first != MHz(5 * (channel - 36)))
                throw cRuntimeError("Invalid IEEE 802.11 80 MHz channel geometry");
        }
        if (!band->isHt40OperationSupported(band->getChannelIndex(36), 1) ||
            !band->isHt40OperationSupported(band->getChannelIndex(44), 1))
            throw cRuntimeError("Invalid IEEE 802.11 80 MHz channel pairs");
    }
    if (ppduWidth == MHz(20))
        return getCenterFrequency();
    if (ppduWidth == MHz(40))
        return (band->getCenterFrequency(band->getChannelIndex(pairStart)) +
                band->getCenterFrequency(band->getChannelIndex(pairStart + 4))) / 2;
    return (band->getCenterFrequency(band->getChannelIndex(36)) +
            band->getCenterFrequency(band->getChannelIndex(48))) / 2;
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

