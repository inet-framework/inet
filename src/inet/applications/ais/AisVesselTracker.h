// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISVESSELTRACKER_H
#define __INET_AISVESSELTRACKER_H

#include <map>
#include <optional>

#include "inet/applications/base/ApplicationBase.h"
#include "inet/common/geometry/common/GeographicCoordinateSystem.h"

namespace inet::ais {

class INET_API AisVesselTracker : public ApplicationBase, public cListener
{
  public:
    enum class VesselClass { UNKNOWN, CLASS_A, CLASS_B };
    enum class Freshness { UNAVAILABLE = 0, FRESH = 1, STALE = 2, EXPIRED = 3 };

    struct INET_API DynamicObservation {
        int32_t latitude;
        int32_t longitude;
        uint32_t speed;
        uint32_t course;
        simtime_t received;

        bool hasValidPosition() const;
        GeoCoord getPosition() const;
    };

    struct INET_API Vessel {
        VesselClass vesselClass = VesselClass::UNKNOWN;
        simtime_t firstReceived;
        std::optional<DynamicObservation> lastDynamic;
        std::optional<DynamicObservation> lastPosition;
        std::optional<simtime_t> lastStaticReceived;
        std::string name;
        std::string callSign;
        std::string destination;
        uint32_t imoNumber = 0;
        uint32_t shipType = 0;
        uint32_t dimensions = 0;
        uint32_t positionFixingDevice = 0;
        uint32_t estimatedTimeOfArrival = 1596;
        uint32_t draught = 0;
        uint64_t manufacturerId = 0;

        simtime_t getLastReceived() const;
    };

  protected:
    std::map<uint32_t, Vessel> vessels;
    simtime_t staleAfter;
    simtime_t expireAfter;
    simtime_t retentionTime;
    simtime_t predictionHorizon;
    simtime_t nextCleanup;
    bool predictConstantVelocity = false;

    void initialize(int stage) override;
    void handleStartOperation(LifecycleOperation *operation) override;
    void handleStopOperation(LifecycleOperation *operation) override;
    void handleCrashOperation(LifecycleOperation *operation) override;
    void handleMessageWhenUp(cMessage *message) override;
    void receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details) override;

  public:
    ~AisVesselTracker() override;
    std::optional<Vessel> getVessel(uint32_t mmsi) const;
    Freshness getFreshness(const Vessel& vessel) const;
    std::optional<GeoCoord> predictPosition(const Vessel& vessel) const;
};

} // namespace inet::ais

#endif
