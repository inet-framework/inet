// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESOCKET_H
#define __INET_VDESOCKET_H

#include "inet/common/socket/SocketBase.h"
#include "inet/linklayer/vdes/ter/VdeServiceRequest_m.h"
#include "inet/linklayer/vdes/ter/VdeTerMessage_m.h"

namespace inet {
class Protocol;
}

namespace inet::vdes::sat {
class VdeSatShortDelivery;
}

namespace inet::vdes::ter {

class VdeTerSegmentData;

class INET_API VdeSocket : public SocketBase
{
  public:
    class Callback
    {
      public:
        virtual ~Callback() = default;
        virtual void socketBound(VdeServiceResult result) = 0;
        virtual void socketClosed() = 0;
        virtual void sendCompleted(uint64_t requestId, VdeServiceResult result) = 0;
        virtual void shortDataReceived(const VdeTerShortData& data) = 0;
        virtual void segmentReceived(const VdeTerSegmentData&) {}
        virtual void satelliteShortDataReceived(const sat::VdeSatShortDelivery&) {}
    };

  private:
    enum State { UNBOUND, BINDING, BOUND, CLOSING };
    State state = UNBOUND;
    uint64_t nextRequestId = 0;
    const Protocol *serviceProtocol = nullptr;
    Callback *callback = nullptr;

    void submit(VdeServiceRequest *request);
    uint64_t sendData(uint32_t destination, const std::vector<uint8_t>& payload, VdeDeliveryMode mode, simtime_t expiry, uint32_t source = 0);

  public:
    void setCallback(Callback *value) { callback = value; }
    void setServiceProtocol(const Protocol& protocol) { serviceProtocol = &protocol; }
    void bind();
    uint64_t sendShortData(uint32_t destination, const std::vector<uint8_t>& payload,
        VdeDeliveryMode mode = VDE_SHORT_UNACKNOWLEDGED, simtime_t expiry = SIMTIME_ZERO, uint32_t source = 0);
    uint64_t page(uint32_t ship, simtime_t expiry = SIMTIME_ZERO);
    uint64_t requestUplink(uint32_t controller, simtime_t expiry = SIMTIME_ZERO);
    uint64_t sendSegment(uint32_t destination, const std::vector<uint8_t>& payload, simtime_t expiry = SIMTIME_ZERO, uint32_t source = 0);
    virtual bool isOpen() const override { return state == BOUND; }
    virtual void send(Packet *packet) override;
    virtual void close() override;
    virtual void destroy() override;
    virtual void processMessage(cMessage *message) override;
};

} // namespace inet::vdes::ter

#endif
