// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISBINARYBROADCASTAPP_H
#define __INET_AISBINARYBROADCASTAPP_H

#include "inet/applications/base/ApplicationBase.h"
#include "inet/linklayer/ais/AisSocket.h"

namespace inet::ais {

class INET_API AisBinaryBroadcastApp : public ApplicationBase, public AisSocket::Callback
{
  private:
    AisSocket socket;
    cMessage *sendTimer = nullptr;

  protected:
    int numInitStages() const override { return NUM_INIT_STAGES; }
    void initialize(int stage) override;
    void handleMessageWhenUp(cMessage *message) override;
    void handleStartOperation(LifecycleOperation *operation) override;
    void handleStopOperation(LifecycleOperation *operation) override;
    void handleCrashOperation(LifecycleOperation *operation) override;
    void socketBound(AisServiceResult result) override;
    void socketClosed() override {}
    void broadcastCompleted(uint64_t requestId, AisServiceResult result) override;
    void broadcastReceived(const AisBinaryBroadcast& message, int frequency) override;

  public:
    ~AisBinaryBroadcastApp() override;
};

} // namespace inet::ais

#endif
