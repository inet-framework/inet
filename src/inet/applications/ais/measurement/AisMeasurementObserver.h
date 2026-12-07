// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISMEASUREMENTOBSERVER_H
#define __INET_AISMEASUREMENTOBSERVER_H

#include <fstream>
#include <set>
#include <vector>

#include "inet/common/SimpleModule.h"

namespace inet::physicallayer {
class IRadio;
}

namespace inet::ais {

class AisVesselTracker;

class INET_API AisMeasurementObserver : public SimpleModule, public cListener
{
  protected:
    std::ofstream output;
    std::set<int> transmitterIds;
    std::vector<const physicallayer::IRadio *> arrivalRadios;
    std::vector<std::pair<int, uint32_t>> trackingSources;
    std::vector<std::pair<int, const AisVesselTracker *>> trackers;
    cMessage *sampleTimer = nullptr;
    simtime_t sampleInterval;

    int numInitStages() const override { return NUM_INIT_STAGES; }
    void initialize(int stage) override;
    void finish() override;
    void handleMessage(cMessage *message) override;
    void receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details) override;

  public:
    ~AisMeasurementObserver() override;
};

} // namespace inet::ais

#endif
