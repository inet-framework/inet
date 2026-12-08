// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisSocket.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/ais/AisMessageSerializer.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::ais {

void AisSocket::sendRequest(AisServiceRequest *request)
{
    request->addTag<PacketProtocolTag>()->setProtocol(&aisProtocol);
    sendOut(request);
}

void AisSocket::bind()
{
    if (state != UNBOUND)
        throw cRuntimeError("AIS socket is already binding, bound or closing");
    state = BINDING;
    isOpen_ = true;
    sendRequest(new AisServiceRequest("AIS bind"));
}

uint64_t AisSocket::broadcast(uint32_t dac, uint32_t fi, const std::vector<uint8_t>& data)
{
    if (!isOpen())
        throw cRuntimeError("AIS broadcast needs a bound socket");
    auto request = new AisServiceRequest("AIS broadcast");
    const auto id = ++nextRequestId;
    request->setOperation(AIS_BROADCAST);
    request->setRequestId(id);
    request->setDac(dac);
    request->setFi(fi);
    request->setApplicationDataArraySize(data.size());
    for (size_t i = 0; i < data.size(); ++i)
        request->setApplicationData(i, data[i]);
    sendRequest(request);
    return id;
}

void AisSocket::send(Packet *packet)
{
    throw cRuntimeError("Use AisSocket::broadcast() to submit AIS data");
}

void AisSocket::close()
{
    if (state != BOUND)
        return;
    state = CLOSING;
    auto request = new AisServiceRequest("AIS close");
    request->setOperation(AIS_CLOSE);
    sendRequest(request);
}

void AisSocket::destroy()
{
    state = UNBOUND;
    isOpen_ = false;
}

void AisSocket::processMessage(cMessage *message)
{
    const std::unique_ptr<cMessage> owned(message);
    if (!belongsToSocket(message))
        throw cRuntimeError("Message belongs to a different AIS socket");
    if (const auto indication = dynamic_cast<const AisServiceIndication *>(message)) {
        switch (indication->getOperation()) {
            case AIS_BIND:
                if (state == BINDING) {
                    state = indication->getResult() == AIS_SUCCESS ? BOUND : UNBOUND;
                    isOpen_ = state == BOUND;
                    if (callback)
                        callback->socketBound(indication->getResult());
                }
                break;
            case AIS_CLOSE:
                if (state == CLOSING) {
                    destroy();
                    if (callback)
                        callback->socketClosed();
                }
                break;
            case AIS_BROADCAST:
                if (callback && (state == BOUND || state == CLOSING))
                    callback->broadcastCompleted(indication->getRequestId(), indication->getResult());
                break;
        }
    }
    else if (callback && (state == BOUND || state == CLOSING)) {
        const auto packet = check_and_cast<Packet *>(message);
        const auto frequency = packet->getTag<SignalBandInd>()->getCenterFrequency();
        callback->broadcastReceived(*packet->peekAtFront<AisBinaryBroadcast>(), frequency.get());
    }
}

} // namespace inet::ais
