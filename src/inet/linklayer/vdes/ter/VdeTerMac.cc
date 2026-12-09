// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
#include "inet/linklayer/vdes/ter/VdeTerSlotMap.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::ter {

using units::values::Hz;

Define_Module(VdeTerMac);

namespace {

bool validBand(uint8_t linkId, Hz frequency, Hz bandwidth)
{
    const auto bulletin = linkId == 11;
    const auto lower = bulletin ? getVdeTerBbscFrequency(VdeTerLeg::LOWER) : getVdeTerDataFrequency(VdeTerLeg::LOWER);
    const auto upper = bulletin ? getVdeTerBbscFrequency(VdeTerLeg::UPPER) : getVdeTerDataFrequency(VdeTerLeg::UPPER);
    return (frequency == lower || frequency == upper) && bandwidth == physicallayer::getVdesPhyMode(linkId).bandwidth;
}

} // namespace

void VdeTerMac::handleMessage(cMessage *message)
{
    auto packet = check_and_cast<Packet *>(message);
    if (packet->arrivedOn("scriptedIn"))
        transmitScripted(packet);
    else
        receiveFrame(packet);
}

void VdeTerMac::transmitScripted(Packet *packet)
{
    const std::unique_ptr<Packet> owned(packet);
    const auto message = packet->peekAtFront<VdeTerMessage>();
    const auto id = message->getMessageType() == 20 ? 11 : 17;
    const auto& mode = physicallayer::getVdesPhyMode(id);
    const auto band = packet->getTag<SignalBandReq>();
    if (!validBand(id, band->getCenterFrequency(), band->getBandwidth()))
        throw cRuntimeError("Invalid VDE-TER band for Link ID %d", id);

    auto wire = new Packet(packet->getName(), encodeVdeTerFrame(mode.linkId, message));
    wire->copyTags(*packet);
    wire->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
    send(wire, "radioOut");
}

void VdeTerMac::receiveFrame(Packet *packet)
{
    const std::unique_ptr<Packet> owned(packet);
    if (const auto message = decodeVdeTerFrame(*packet)) {
        const auto band = packet->findTag<SignalBandInd>();
        const auto mode = packet->peekAtFront<BytesChunk>(B(1))->getByte(0);
        if (band && validBand(mode, band->getCenterFrequency(), band->getBandwidth())) {
            auto indication = new Packet(packet->getName(), message);
            indication->copyTags(*packet);
            send(indication, "decodedOut");
        }
    }
}

} // namespace inet::vdes::ter
