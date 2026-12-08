#ifndef __INET_AISNMEAUDPAPP_H
#define __INET_AISNMEAUDPAPP_H

#include "inet/common/SimpleModule.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"

namespace inet {

class INET_API AisNmeaUdpApp : public SimpleModule, public cListener, public UdpSocket::ICallback
{
  protected:
    UdpSocket socket;
    int recorderId = -1;
    cMessage *timer = nullptr;
    simsignal_t sentenceSignal;
    simtime_t stopTime;
    int destinationPort = -1;

    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessage(cMessage *message) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, const char *value, cObject *details) override;
    virtual void socketDataArrived(UdpSocket *socket, Packet *packet) override;
    virtual void socketErrorArrived(UdpSocket *socket, Indication *indication) override;
    virtual void socketClosed(UdpSocket *socket) override {}

  public:
    virtual ~AisNmeaUdpApp();
};

} // namespace inet

#endif
