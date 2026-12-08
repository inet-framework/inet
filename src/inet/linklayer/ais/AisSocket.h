// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISSOCKET_H
#define __INET_AISSOCKET_H

#include "inet/common/socket/SocketBase.h"
#include "inet/linklayer/ais/AisMessage_m.h"
#include "inet/linklayer/ais/AisServiceRequest_m.h"

namespace inet::ais {

class INET_API AisSocket : public SocketBase
{
  public:
    class Callback {
      public:
        virtual ~Callback() = default;
        virtual void socketBound(AisServiceResult result) = 0;
        virtual void socketClosed() = 0;
        virtual void broadcastCompleted(uint64_t requestId, AisServiceResult result) = 0;
        virtual void broadcastReceived(const AisBinaryBroadcast& message, int frequency) = 0;
    };

  private:
    enum State { UNBOUND, BINDING, BOUND, CLOSING };
    State state = UNBOUND;
    uint64_t nextRequestId = 0;
    Callback *callback = nullptr;

    void sendRequest(AisServiceRequest *request);

  public:
    void setCallback(Callback *value) { callback = value; }
    void bind();
    uint64_t broadcast(uint32_t dac, uint32_t fi, const std::vector<uint8_t>& data);
    bool isOpen() const override { return state == BOUND; }
    void send(Packet *packet) override;
    void close() override;
    void destroy() override;
    void processMessage(cMessage *message) override;
};

} // namespace inet::ais

#endif
