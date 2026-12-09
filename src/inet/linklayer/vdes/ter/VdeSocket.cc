// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeSocket.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/vdes/sat/VdeSatMessage_m.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragment_m.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"

namespace inet::vdes::ter {

void VdeSocket::submit(VdeServiceRequest *request)
{
    request->addTag<PacketProtocolTag>()->setProtocol(serviceProtocol ? serviceProtocol : &vdeTerProtocol);
    sendOut(request);
}

void VdeSocket::bind()
{
    if (state != UNBOUND)
        throw cRuntimeError("VDE socket is already bound or changing state");
    state = BINDING;
    isOpen_ = true;
    submit(new VdeServiceRequest("VDE bind"));
}

uint64_t VdeSocket::sendShortData(uint32_t destination, const std::vector<uint8_t>& payload, VdeDeliveryMode mode,
    simtime_t expiry, uint32_t source)
{
    return sendData(destination, payload, mode, expiry, source);
}

uint64_t VdeSocket::sendData(uint32_t destination, const std::vector<uint8_t>& payload, VdeDeliveryMode mode, simtime_t expiry, uint32_t source)
{
    if (state != BOUND)
        throw cRuntimeError("VDE data requires a bound socket");
    auto request = new VdeServiceRequest("VDE data");
    const auto id = ++nextRequestId;
    request->setOperation(VDE_SEND);
    request->setRequestId(id);
    request->setMode(mode);
    request->setDestinationId(destination);
    request->setSourceId(source);
    request->setExpiry(expiry);
    request->setPayloadArraySize(payload.size());
    for (size_t i = 0; i < payload.size(); i++)
        request->setPayload(i, payload[i]);
    submit(request);
    return id;
}

void VdeSocket::send(Packet *)
{
    throw cRuntimeError("Use VdeSocket::sendShortData() or VdeSocket::sendSegment() to submit VDE data");
}

uint64_t VdeSocket::requestUplink(uint32_t controller, simtime_t expiry)
{
    return sendData(controller, {}, VDE_ALLOCATE_UPLINK, expiry);
}

uint64_t VdeSocket::page(uint32_t ship, simtime_t expiry)
{
    return sendData(ship, {}, VDE_SATELLITE_PAGE, expiry);
}

uint64_t VdeSocket::sendSegment(uint32_t destination, const std::vector<uint8_t>& payload, simtime_t expiry, uint32_t source)
{
    return sendData(destination, payload, VDE_ALLOCATED_SEGMENT, expiry, source);
}

void VdeSocket::close()
{
    if (state != BOUND)
        return;
    state = CLOSING;
    auto request = new VdeServiceRequest("VDE close");
    request->setOperation(VDE_CLOSE);
    submit(request);
}

void VdeSocket::destroy()
{
    state = UNBOUND;
    isOpen_ = false;
}

void VdeSocket::processMessage(cMessage *message)
{
    const std::unique_ptr<cMessage> owned(message);
    if (!belongsToSocket(message))
        throw cRuntimeError("Message belongs to a different VDE socket");
    if (const auto indication = dynamic_cast<const VdeServiceIndication *>(message)) {
        switch (indication->getOperation()) {
            case VDE_BIND:
                if (state == BINDING) {
                    state = indication->getResult() == VDE_SUCCESS ? BOUND : UNBOUND;
                    isOpen_ = state == BOUND;
                    if (callback != nullptr)
                        callback->socketBound(indication->getResult());
                }
                break;
            case VDE_CLOSE:
                if (state == CLOSING) {
                    destroy();
                    if (callback != nullptr)
                        callback->socketClosed();
                }
                break;
            case VDE_SEND:
                if (callback != nullptr && (state == BOUND || state == CLOSING))
                    callback->sendCompleted(indication->getRequestId(), indication->getResult());
                break;
        }
    }
    else if (callback != nullptr && state == BOUND) {
        const auto packet = check_and_cast<Packet *>(message);
        const auto chunk = packet->peekAtFront();
        if (const auto segment = dynamicPtrCast<const VdeTerSegmentData>(chunk))
            callback->segmentReceived(*segment);
        else if (const auto data = dynamicPtrCast<const sat::VdeSatShortDelivery>(chunk))
            callback->satelliteShortDataReceived(*data);
        else
            callback->shortDataReceived(*packet->peekAtFront<VdeTerShortData>());
    }
}

} // namespace inet::vdes::ter
