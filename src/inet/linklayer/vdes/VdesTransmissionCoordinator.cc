// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"

#include <algorithm>

#include "inet/linklayer/ais/AisMac.h"
#include "inet/linklayer/vdes/asm/AsmMac.h"
#include "inet/linklayer/vdes/sat/VdeSatMac.h"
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
        const auto asmPath = par("asmMacModule").stdstringValue();
        if (!asmPath.empty())
            asmMac = check_and_cast<asm_::AsmMac *>(getModuleByPath(asmPath.c_str()));
        const auto terPath = par("terMacModule").stdstringValue();
        if (!terPath.empty())
            terMac = check_and_cast<ter::VdeTerMac *>(getModuleByPath(terPath.c_str()));
        const auto satPath = par("satMacModule").stdstringValue();
        if (!satPath.empty())
            satMac = check_and_cast<sat::VdeSatMac *>(getModuleByPath(satPath.c_str()));
        historyRetention = par("historyRetention");
        idealCrossServiceIsolation = par("idealCrossServiceIsolation");
        latePriorityConflict = registerSignal("latePriorityConflict");
    }
}

bool VdesTransmissionCoordinator::canAccess(Service service, simtime_t start, simtime_t end) const
{
    if (!history.empty() && history.back().overlaps(start, end))
        return false;
    if (service != Service::AIS && terMac != nullptr &&
        (terMac->protectsBbsc(start, end) || terMac->protectsReply(start, end)))
        return false;
    if (service != Service::AIS && satMac != nullptr && satMac->protectsBulletin(start, end))
        return false;
    if (service == Service::SAT && terMac != nullptr && terMac->hasEquipmentCommitment(start, end))
        return false;
    if (service > Service::ASM && asmMac != nullptr && asmMac->hasEquipmentCommitment(start, end))
        return false;
    return service == Service::AIS || aisMac == nullptr || !aisMac->hasEquipmentCommitment(start, end);
}

bool VdesTransmissionCoordinator::hasNearbyAisBase(uint32_t mmsi) const
{
    return aisMac != nullptr && aisMac->hasNearbyEquipmentBase(mmsi);
}

bool VdesTransmissionCoordinator::canUseSharedSatelliteUplink(simtime_t start, simtime_t end) const
{
    return canAccess(Service::SAT, start, end) && (!terMac || !terMac->protectsSharedSatelliteUplink(start, end));
}

int VdesTransmissionCoordinator::getAsmCandidateTier(simtime_t start, simtime_t end, bool otherAsmFree) const
{
    if (!canAccess(Service::ASM, start, end))
        return 0;
    const auto terOccupied = terMac != nullptr && terMac->observesDataOccupancy(start, end);
    if (aisMac == nullptr)
        return otherAsmFree ? (terOccupied ? 2 : 1) : 3;
    using State = ais::AisMac::EquipmentSlotState;
    const auto a = aisMac->getEquipmentSlotState(0, start, end);
    const auto b = aisMac->getEquipmentSlotState(1, start, end);
    if (a == State::UNAVAILABLE || b == State::UNAVAILABLE)
        return 0;
    if (a == State::AVAILABLE && b == State::AVAILABLE)
        return 5;
    if (a == State::AVAILABLE || b == State::AVAILABLE)
        return 4;
    return otherAsmFree ? (terOccupied ? 2 : 1) : 3;
}

int VdesTransmissionCoordinator::getTerCandidateTier(simtime_t start, simtime_t end) const
{
    if (!canAccess(Service::TER, start, end) || (terMac != nullptr && terMac->observesDataOccupancy(start, end)))
        return 0;
    using AisState = ais::AisMac::EquipmentSlotState;
    using AsmState = asm_::AsmMac::EquipmentSlotState;
    const auto ais1 = aisMac == nullptr ? AisState::FREE : aisMac->getEquipmentSlotState(0, start, end);
    const auto ais2 = aisMac == nullptr ? AisState::FREE : aisMac->getEquipmentSlotState(1, start, end);
    const auto asm1 = asmMac == nullptr ? AsmState::FREE : asmMac->getEquipmentSlotState(0, start, end);
    const auto asm2 = asmMac == nullptr ? AsmState::FREE : asmMac->getEquipmentSlotState(1, start, end);
    if (ais1 == AisState::UNAVAILABLE || ais2 == AisState::UNAVAILABLE ||
        asm1 == AsmState::UNAVAILABLE || asm2 == AsmState::UNAVAILABLE)
        return 0;
    const int reusable = (ais1 == AisState::AVAILABLE) + (ais2 == AisState::AVAILABLE);
    if (reusable != 0)
        return 3 + reusable;
    return 1 + (asm1 == AsmState::AVAILABLE) + (asm2 == AsmState::AVAILABLE);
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
