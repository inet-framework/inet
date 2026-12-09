// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISREPORTING_H
#define __INET_AISREPORTING_H

#include "inet/common/SimpleModule.h"
#include "inet/common/geometry/common/GeographicCoordinateSystem.h"
#include "inet/linklayer/ais/AisMessageSerializer.h"
#include "inet/mobility/contract/IMobility.h"

namespace inet::ais {

class INET_API AisReporting : public SimpleModule
{
  public:
    struct Motion {
        int longitude = 108600000;
        int latitude = 54600000;
        double speedKnots = NaN;
        double course = NaN;
        double heading = NaN;
    };

  private:
    IMobility *mobility = nullptr;
    IGeographicCoordinateSystem *coordinates = nullptr;
    simsignal_t reportReceivedSignal;
    simsignal_t staticDataChangedSignal;

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessage(cMessage *message) override;
    virtual void handleParameterChange(const char *parameterName) override;

  public:
    Motion getMotion() const;
    Ptr<AisMessage> makeReport(int messageId, int part, uint32_t communicationState, bool itdma, bool carrierSense,
        bool assigned, bool lowPower, bool classA = false) const;
};

} // namespace inet::ais

#endif
