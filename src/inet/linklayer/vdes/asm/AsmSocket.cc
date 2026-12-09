// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmSocket.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"

namespace inet::vdes::asm_ {

void AsmSocket::submit(AsmServiceRequest *request)
{
    request->addTag<PacketProtocolTag>()->setProtocol(&asmProtocol);
    sendOut(request);
}

void AsmSocket::bind()
{
    if (state != UNBOUND)
        throw cRuntimeError("ASM socket is already binding, bound or closing");
    state = BINDING;
    isOpen_ = true;
    submit(new AsmServiceRequest("ASM bind"));
}

uint64_t AsmSocket::broadcast(uint16_t applicationId, const std::vector<uint8_t>& data, uint8_t priority,
    simtime_t expiry, uint8_t messageId, uint8_t encapsulatedMessageId, bool requireDesignatedAccess)
{
    if (!isOpen())
        throw cRuntimeError("ASM broadcast needs a bound socket");
    auto request = new AsmServiceRequest("ASM broadcast");
    request->setMessageId(messageId);
    request->setEncapsulatedMessageId(encapsulatedMessageId);
    request->setRequireDesignatedAccess(requireDesignatedAccess);
    return submitBroadcast(request, applicationId, data, priority, expiry);
}

uint64_t AsmSocket::scheduledBroadcast(uint16_t applicationId, const std::vector<uint8_t>& data, uint8_t priority,
    simtime_t expiry, bool coded, bool recurring, bool repeat)
{
    if (!isOpen())
        throw cRuntimeError("ASM broadcast needs a bound socket");
    auto request = new AsmServiceRequest("ASM scheduled broadcast");
    request->setMessageId(1);
    request->setCoded(coded);
    request->setRecurring(recurring);
    request->setRepeatScheduledBroadcast(repeat);
    return submitBroadcast(request, applicationId, data, priority, expiry);
}

uint64_t AsmSocket::sendAddressed(uint32_t destinationId, uint16_t applicationId, const std::vector<uint8_t>& data,
    bool scheduled, uint8_t priority, simtime_t expiry, bool coded)
{
    if (!isOpen())
        throw cRuntimeError("ASM addressed send needs a bound socket");
    auto request = new AsmServiceRequest("ASM addressed message");
    request->setDestinationId(destinationId);
    request->setMessageId(scheduled ? 3 : 4);
    request->setCoded(coded);
    return submitBroadcast(request, applicationId, data, priority, expiry);
}

uint64_t AsmSocket::sendGeographic(const AsmGeographicArea& area, uint16_t applicationId,
    const std::vector<uint8_t>& data, uint8_t priority, simtime_t expiry, bool coded)
{
    if (!isOpen())
        throw cRuntimeError("ASM geographical send needs a bound socket");
    auto request = new AsmServiceRequest("ASM geographical message");
    request->setGeographicArea(area);
    request->setMessageId(6);
    request->setCoded(coded);
    return submitBroadcast(request, applicationId, data, priority, expiry);
}

uint64_t AsmSocket::submitBroadcast(AsmServiceRequest *request, uint16_t applicationId,
    const std::vector<uint8_t>& data, uint8_t priority, simtime_t expiry)
{
    const auto requestId = ++nextRequestId;
    request->setOperation(ASM_BROADCAST);
    request->setRequestId(requestId);
    request->setApplicationId(applicationId);
    request->setPriority(priority);
    request->setExpiry(expiry);
    request->setApplicationDataArraySize(data.size());
    for (size_t i = 0; i < data.size(); i++)
        request->setApplicationData(i, data[i]);
    submit(request);
    return requestId;
}

void AsmSocket::send(Packet *)
{
    throw cRuntimeError("Use AsmSocket::broadcast() to submit ASM data");
}

void AsmSocket::close()
{
    if (state != BOUND)
        return;
    state = CLOSING;
    auto request = new AsmServiceRequest("ASM close");
    request->setOperation(ASM_CLOSE);
    submit(request);
}

void AsmSocket::destroy()
{
    state = UNBOUND;
    isOpen_ = false;
}

void AsmSocket::processMessage(cMessage *message)
{
    const std::unique_ptr<cMessage> owned(message);
    if (!belongsToSocket(message))
        throw cRuntimeError("Message belongs to a different ASM socket");
    if (const auto indication = dynamic_cast<const AsmServiceIndication *>(message)) {
        switch (indication->getOperation()) {
            case ASM_BIND:
                if (state == BINDING) {
                    state = indication->getResult() == ASM_SUCCESS ? BOUND : UNBOUND;
                    isOpen_ = state == BOUND;
                    if (callback != nullptr)
                        callback->socketBound(indication->getResult());
                }
                break;
            case ASM_CLOSE:
                if (state == CLOSING) {
                    destroy();
                    if (callback != nullptr)
                        callback->socketClosed();
                }
                break;
            case ASM_BROADCAST:
                if (callback != nullptr && (state == BOUND || state == CLOSING))
                    callback->broadcastCompleted(indication->getRequestId(), indication->getResult());
                break;
        }
    }
    else if (callback != nullptr && (state == BOUND || state == CLOSING))
        callback->broadcastReceived(*check_and_cast<Packet *>(message));
}

} // namespace inet::vdes::asm_
