// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/ais/AisTransmitter.h"

#include "inet/linklayer/ais/AisFrameCodec.h"
#include "inet/mobility/contract/IMobility.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/generic/GenericTransmission.h"

namespace inet::physicallayer {

Define_Module(AisTransmitter);

const ITransmission *AisTransmitter::createTransmission(const IRadio *radio, const Packet *packet, simtime_t startTime) const
{
    const auto band = packet->getTag<SignalBandReq>();
    const auto power = packet->getTag<SignalPowerReq>();
    const auto ramp = ais::aisBitTime(par("rampUpBits").intValue());
    const auto duration = ais::aisBitTime(packet->getDataLength().get<b>());
    auto mobility = radio->getAntenna()->getMobility();
    const auto position = mobility->getCurrentPosition();
    const auto orientation = mobility->getCurrentAngularPosition();
    auto analog = getAnalogModel()->createAnalogModel(ramp, SIMTIME_ZERO, duration,
        band->getCenterFrequency(), band->getBandwidth(), power->getPower());
    return new GenericTransmission(radio, packet, startTime, startTime + ramp + duration,
        ramp, SIMTIME_ZERO, duration, position, position, orientation, orientation,
        nullptr, nullptr, nullptr, nullptr, analog);
}

} // namespace inet::physicallayer
