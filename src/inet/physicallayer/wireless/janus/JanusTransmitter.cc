// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/janus/JanusTransmitter.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/janus/JanusHeaderSerializer.h"
#include "inet/mobility/contract/IMobility.h"
#include "inet/physicallayer/wireless/generic/GenericTransmission.h"
#include "inet/physicallayer/wireless/janus/JanusPhyProfile.h"

namespace inet::physicallayer {

Define_Module(JanusTransmitter);

void JanusTransmitter::initialize(int stage)
{
    TransmitterBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        Hz bandwidth(par("bandwidth"));
        if (!std::isfinite(bandwidth.get()) || bandwidth <= Hz(0))
            throw cRuntimeError("JANUS transmitter bandwidth must be finite and positive");
        preambleDuration = janus::janusChipDuration(bandwidth, janus::preambleChips);
        dataDuration = janus::janusChipDuration(bandwidth, janus::encodedDataChips);
    }
}

const ITransmission *JanusTransmitter::createTransmission(const IRadio *radio, const Packet *packet, simtime_t startTime) const
{
    auto protocol = packet->findTag<PacketProtocolTag>();
    if (packet->getDataLength() != b(64) || protocol == nullptr || protocol->getProtocol() != &janus::janusProtocol)
        throw cRuntimeError("JANUS transmitter requires a tagged 64-bit baseline packet");
    const auto mobility = radio->getAntenna()->getMobility();
    const auto position = mobility->getCurrentPosition();
    const auto orientation = mobility->getCurrentAngularPosition();
    auto analog = getAnalogModel()->createAnalogModel(preambleDuration, SIMTIME_ZERO, dataDuration,
        Hz(NaN), Hz(NaN), W(NaN));
    return new GenericTransmission(radio, packet, startTime, startTime + preambleDuration + dataDuration,
        preambleDuration, SIMTIME_ZERO, dataDuration, position, position, orientation, orientation,
        nullptr, nullptr, nullptr, nullptr, analog);
}

} // namespace inet::physicallayer
