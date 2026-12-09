// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"

#include <algorithm>

#include "inet/linklayer/ais/AisMac.h"
#include "inet/linklayer/vdes/ter/VdeTerMac.h"

namespace inet::vdes {

Define_Module(VdesTransmissionCoordinator);

void VdesTransmissionCoordinator::initialize(int stage)
{
    SimpleModule::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        const auto aisPath = par("aisMacModule").stdstringValue();
        if (!aisPath.empty())
            aisMac = check_and_cast<ais::AisMac *>(getModuleByPath(aisPath.c_str()));
        const auto terPath = par("terMacModule").stdstringValue();
        if (!terPath.empty())
            terMac = check_and_cast<ter::VdeTerMac *>(getModuleByPath(terPath.c_str()));
        historyRetention = par("historyRetention");
        idealCrossServiceIsolation = par("idealCrossServiceIsolation");
        latePriorityConflict = registerSignal("latePriorityConflict");
    }
}

bool VdesTransmissionCoordinator::canAccess(Service service, simtime_t start, simtime_t end) const
{
    if (!history.empty() && history.back().overlaps(start, end))
        return false;
    if (service == Service::ASM && terMac != nullptr && terMac->protectsBbsc(start, end))
        return false;
    return service == Service::AIS || aisMac == nullptr || !aisMac->hasEquipmentCommitment(start, end);
}

bool VdesTransmissionCoordinator::hasNearbyAisBase(uint32_t mmsi) const
{
    return aisMac != nullptr && aisMac->hasNearbyEquipmentBase(mmsi);
}

int VdesTransmissionCoordinator::getAsmCandidateTier(simtime_t start, simtime_t end, bool otherAsmFree) const
{
    if (!canAccess(Service::ASM, start, end))
        return 0;
    if (aisMac == nullptr)
        return otherAsmFree ? 1 : 3;
    using State = ais::AisMac::EquipmentSlotState;
    const auto a = aisMac->getEquipmentSlotState(0, start, end);
    const auto b = aisMac->getEquipmentSlotState(1, start, end);
    if (a == State::UNAVAILABLE || b == State::UNAVAILABLE)
        return 0;
    if (a == State::AVAILABLE && b == State::AVAILABLE)
        return 5;
    if (a == State::AVAILABLE || b == State::AVAILABLE)
        return 4;
    return otherAsmFree ? 1 : 3;
}

bool VdesTransmissionCoordinator::admit(Service service, simtime_t start, simtime_t end)
{
    Enter_Method_Silent();
    if (start != simTime() || end <= start)
        throw cRuntimeError("Equipment admission requires a positive RF interval starting now");
    while (!history.empty() && history.front().end <= start - historyRetention)
        history.pop_front();

    if (!canAccess(service, start, end)) {
        if (!history.empty() && history.back().overlaps(start, end) && service < history.back().service) {
            Conflict conflict({service, start, end}, history.back());
            emit(latePriorityConflict, &conflict);
        }
        return false;
    }
    history.push_back({service, start, end});
    return true;
}

bool VdesTransmissionCoordinator::admitAis(simtime_t start, simtime_t end)
{
    return admit(Service::AIS, start, end);
}

bool VdesTransmissionCoordinator::impairsReception(Service service, simtime_t start, simtime_t end) const
{
    return std::any_of(history.rbegin(), history.rend(), [&](const auto& interval) {
        return (!idealCrossServiceIsolation || service == interval.service) && interval.overlaps(start, end);
    });
}

} // namespace inet::vdes
