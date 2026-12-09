// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESTRANSMISSIONCOORDINATOR_H
#define __INET_VDESTRANSMISSIONCOORDINATOR_H

#include <deque>

#include "inet/common/SimpleModule.h"
#include "inet/linklayer/ais/IAisTransmissionCoordinator.h"
#include "inet/physicallayer/wireless/vdes/IVdesOwnTransmissionState.h"

namespace inet::ais {
class AisMac;
}

namespace inet::vdes::ter {
class VdeTerMac;
}

namespace inet::vdes::sat {
class VdeSatMac;
}

namespace inet::vdes::asm_ {
class AsmMac;
}

namespace inet::vdes {

class INET_API VdesTransmissionCoordinator : public SimpleModule, public ais::IAisTransmissionCoordinator,
    public physicallayer::IVdesOwnTransmissionState
{
  public:
    struct TransmissionInterval
    {
        Service service;
        simtime_t start;
        simtime_t end;

        bool overlaps(simtime_t otherStart, simtime_t otherEnd) const
        {
            return start < otherEnd && otherStart < end;
        }
    };

    struct Conflict : cObject
    {
        TransmissionInterval requested;
        TransmissionInterval active;

        Conflict(TransmissionInterval requested, TransmissionInterval active) :
            requested(requested), active(active) {}
    };

  private:
    const ais::AisMac *aisMac = nullptr;
    const asm_::AsmMac *asmMac = nullptr;
    const ter::VdeTerMac *terMac = nullptr;
    const sat::VdeSatMac *satMac = nullptr;
    std::deque<TransmissionInterval> history;
    simtime_t historyRetention;
    bool idealCrossServiceIsolation = false;
    simsignal_t latePriorityConflict = SIMSIGNAL_NULL;

  protected:
    virtual void initialize(int stage) override;

  public:
    bool canAccess(Service service, simtime_t start, simtime_t end) const;
    bool canUseSharedSatelliteUplink(simtime_t start, simtime_t end) const;
    bool hasNearbyAisBase(uint32_t mmsi) const;
    int getAsmCandidateTier(simtime_t start, simtime_t end, bool otherAsmFree) const;
    int getTerCandidateTier(simtime_t start, simtime_t end) const;
    bool admit(Service service, simtime_t start, simtime_t end);
    virtual bool admitAis(simtime_t start, simtime_t end) override;
    virtual bool impairsReception(Service service, simtime_t start, simtime_t end) const override;
};

} // namespace inet::vdes

#endif
