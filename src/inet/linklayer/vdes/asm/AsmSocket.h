// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMSOCKET_H
#define __INET_ASMSOCKET_H

#include "inet/common/socket/SocketBase.h"
#include "inet/linklayer/vdes/asm/AsmServiceRequest_m.h"

namespace inet::vdes::asm_ {

class INET_API AsmSocket : public SocketBase
{
  public:
    class Callback
    {
      public:
        virtual ~Callback() = default;
        virtual void socketBound(AsmServiceResult result) = 0;
        virtual void socketClosed() = 0;
        virtual void broadcastCompleted(uint64_t requestId, AsmServiceResult result) = 0;
        virtual void broadcastReceived(const Packet& packet) = 0;
    };

  private:
    enum State { UNBOUND, BINDING, BOUND, CLOSING };
    State state = UNBOUND;
    uint64_t nextRequestId = 0;
    Callback *callback = nullptr;

    void submit(AsmServiceRequest *request);
    uint64_t submitBroadcast(AsmServiceRequest *request, uint16_t applicationId,
        const std::vector<uint8_t>& data, uint8_t priority, simtime_t expiry);

  public:
    void setCallback(Callback *value) { callback = value; }
    void bind();
    uint64_t broadcast(uint16_t applicationId, const std::vector<uint8_t>& data, uint8_t priority = 0,
        simtime_t expiry = SIMTIME_ZERO, uint8_t messageId = 2, uint8_t encapsulatedMessageId = 8,
        bool requireDesignatedAccess = false);
    uint64_t scheduledBroadcast(uint16_t applicationId, const std::vector<uint8_t>& data, uint8_t priority = 0,
        simtime_t expiry = SIMTIME_ZERO, bool coded = false, bool recurring = false, bool repeat = false);
    uint64_t sendAddressed(uint32_t destinationId, uint16_t applicationId, const std::vector<uint8_t>& data,
        bool scheduled = false, uint8_t priority = 0, simtime_t expiry = SIMTIME_ZERO, bool coded = false);
    uint64_t sendGeographic(const AsmGeographicArea& area, uint16_t applicationId, const std::vector<uint8_t>& data,
        uint8_t priority = 0, simtime_t expiry = SIMTIME_ZERO, bool coded = false);
    virtual bool isOpen() const override { return state == BOUND; }
    virtual void send(Packet *packet) override;
    virtual void close() override;
    virtual void destroy() override;
    virtual void processMessage(cMessage *message) override;
};

} // namespace inet::vdes::asm_

#endif
