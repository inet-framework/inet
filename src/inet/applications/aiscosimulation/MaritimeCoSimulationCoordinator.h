// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_MARITIMECOSIMULATIONCOORDINATOR_H
#define __INET_MARITIMECOSIMULATIONCOORDINATOR_H

#include <string>
#include <vector>
#include "inet/common/SimpleModule.h"
#include "inet/mobility/single/ExternalSegmentMobility.h"

namespace inet {

class INET_API MaritimeCoSimulationCoordinator : public SimpleModule, public cListener
{
  protected:
    struct Vessel {
        std::string id;
        ExternalSegmentMobility *mobility;
        int64_t mmsi = 0;
        cModule *reporting = nullptr;
    };
    std::vector<Vessel> vessels;
    cMessage *barrier = nullptr;
    int socketFd = -1;
    int64_t step = 0;
    int64_t steps = 0;
    int64_t currentStep = 0;
    double timeout = 0;
    std::string pending;
    std::vector<std::string> reports;

    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessage(cMessage *message) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details) override;
    std::string readLine(int64_t deadline);
    void writeAll(const std::string& data, int64_t deadline);
    int64_t deadline() const;
    std::string stateLines() const;
    void exchange(bool final);

  public:
    virtual ~MaritimeCoSimulationCoordinator();
};

} // namespace inet

#endif
