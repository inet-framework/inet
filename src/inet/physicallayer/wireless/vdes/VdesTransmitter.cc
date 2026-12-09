// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdesTransmitter.h"

#include "inet/mobility/contract/IMobility.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/generic/GenericTransmission.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::physicallayer {

Define_Module(VdesTransmitter);

const ITransmission *VdesTransmitter::createTransmission(const IRadio *radio, const Packet *packet, simtime_t startTime) const
{
    const auto id = packet->peekAtFront<BytesChunk>(B(1))->getByte(0);
    const auto& mode = getVdesPhyMode(id);
    const auto band = packet->getTag<SignalBandReq>();
    const auto power = packet->getTag<SignalPowerReq>();
    if (packet->getDataLength() != B(1 + mode.informationBytes) || band->getBandwidth() != mode.bandwidth)
        throw cRuntimeError("Packet size or bandwidth does not match VDES Link ID %u", static_cast<unsigned>(id));

    const auto duration = mode.getDuration();
    const auto mobility = radio->getAntenna()->getMobility();
    const auto position = mobility->getCurrentPosition();
    const auto orientation = mobility->getCurrentAngularPosition();
    auto analog = getAnalogModel()->createAnalogModel(SIMTIME_ZERO, SIMTIME_ZERO, duration,
        band->getCenterFrequency(), band->getBandwidth(), power->getPower());
    return new GenericTransmission(radio, packet, startTime, startTime + duration,
        SIMTIME_ZERO, SIMTIME_ZERO, duration, position, position, orientation, orientation,
        nullptr, nullptr, nullptr, nullptr, analog);
}

} // namespace inet::physicallayer
