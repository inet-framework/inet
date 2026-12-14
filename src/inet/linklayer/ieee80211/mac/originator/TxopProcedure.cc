//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (TXOP duration calculation and protection timing)
//


#include "inet/linklayer/ieee80211/mac/originator/TxopProcedure.h"

namespace inet {
namespace ieee80211 {

using namespace inet::physicallayer;
using PhyType = Ieee80211ModeSet::PhyType;

simsignal_t TxopProcedure::txopStartedSignal = cComponent::registerSignal("txopStarted");
simsignal_t TxopProcedure::txopEndedSignal = cComponent::registerSignal("txopEnded");

Define_Module(TxopProcedure);

void TxopProcedure::initialize(int stage)
{
    ModeSetModuleBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        limit = par("txopLimit");
        const char *protection = par("protectionMechanism");
        if (!strcmp(protection, "single"))
            configuredProtectionMechanism = SINGLE_PROTECTION;
        else if (!strcmp(protection, "multiple"))
            configuredProtectionMechanism = MULTIPLE_PROTECTION;
        else
            throw cRuntimeError("Invalid protectionMechanism: %s", protection);
        WATCH(start);
        WATCH(protectionMechanism);
        WATCH(reservationEnd);
    }
}

// IEEE Std 802.11-2024, Table 9-194 selects the default TXOP limit by the
// PHY type clause. The existing INET values are retained for compatibility;
// full Table 9-194/9-195 modernization is a separate change.
s TxopProcedure::getTxopLimit(PhyType phyType, AccessCategory ac)
{
    switch (ac) {
        case AC_BK: return s(0);
        case AC_BE: return s(0);
        case AC_VI:
            switch (phyType) {
                case PhyType::HR_DSSS: return ms(6.016);
                case PhyType::OFDM:
                case PhyType::ERP:
                case PhyType::HT:
                case PhyType::VHT: return ms(3.008);
                default: throw cRuntimeError("Unknown PHY type = %d", static_cast<int>(phyType));
            }
        case AC_VO:
            switch (phyType) {
                case PhyType::HR_DSSS: return ms(3.264);
                case PhyType::OFDM:
                case PhyType::ERP:
                case PhyType::HT:
                case PhyType::VHT: return ms(1.504);
                default: throw cRuntimeError("Unknown PHY type = %d", static_cast<int>(phyType));
            }
        default: throw cRuntimeError("Unknown access category = %d", ac);
    }
}

TxopProcedure::ProtectionMechanism TxopProcedure::selectProtectionMechanism(AccessCategory ac) const
{
    return configuredProtectionMechanism;
}

simtime_t TxopProcedure::getStart() const
{
    return start;
}

simtime_t TxopProcedure::getLimit() const
{
    return limit;
}

simtime_t TxopProcedure::getFullLimit(AccessCategory ac)
{
    return limit == -1 ? getTxopLimit(modeSet->getPhyType(), ac).get<s>() : limit;
}

void TxopProcedure::startTxop(AccessCategory ac)
{
    Enter_Method("startTxop");
    if (start != -1)
        throw cRuntimeError("Txop is already running");
    if (limit == -1) {
        limit = getTxopLimit(modeSet->getPhyType(), ac).get<s>();
    }
    // The STA selects between single and multiple protection when it transmits the first frame of a TXOP.
    // All subsequent frames transmitted by the STA in the same TXOP use the same class of duration settings.
    protectionMechanism = selectProtectionMechanism(ac);
    reservationEnd = SIMTIME_ZERO;
    start = simTime();
    emit(txopStartedSignal, this);
    EV_INFO << "Txop started: limit = " << limit << ".\n";
}

void TxopProcedure::endTxop()
{
    Enter_Method("endTxop");
    emit(txopEndedSignal, this);
    start = -1;
    reservationEnd = SIMTIME_ZERO;
    protectionMechanism = ProtectionMechanism::UNDEFINED_PROTECTION;
    EV_INFO << "Txop ended.\n";
}

simtime_t TxopProcedure::getRemaining() const
{
    if (start == -1)
        throw cRuntimeError("Txop has not started yet");
    auto now = simTime();
    return now > start + limit ? 0 : start + limit - now;
}

simtime_t TxopProcedure::getDuration() const
{
    if (start == -1)
        throw cRuntimeError("Txop has not started yet");
    return simTime() - start;
}

void TxopProcedure::recordTransmittedDuration(simtime_t duration)
{
    Enter_Method("recordTransmittedDuration");
    reservationEnd = std::max(reservationEnd, simTime() + duration);
}

bool TxopProcedure::canEncodeRtsReservation(simtime_t projectedStart) const
{
    // Legacy RTS airtime is integral in microseconds. Its field can preserve the
    // old endpoint on this grid without exceeding the remaining TXOP.
    auto unit = SimTime(1, SIMTIME_US).raw();
    auto lower = std::max(SIMTIME_ZERO, reservationEnd - projectedStart).raw();
    auto upper = (start + limit - projectedStart).raw();
    return upper >= 0 && lower / unit + (lower % unit != 0) <= upper / unit;
}

// FIXME implement!
bool TxopProcedure::isFinalFragment(const Ptr<const Ieee80211MacHeader>& header) const
{
    return false;
}

// FIXME implement!
bool TxopProcedure::isTxopInitiator(const Ptr<const Ieee80211MacHeader>& header) const
{
    return false;
}

// FIXME implement!
bool TxopProcedure::isTxopTerminator(const Ptr<const Ieee80211MacHeader>& header) const
{
    return false;
}

Register_ResultFilter("txopDuration", TxopDurationFilter);

void TxopDurationFilter::receiveSignal(cResultFilter *prev, simtime_t_cref t, cObject *object, cObject *details)
{
    fire(this, t, check_and_cast<TxopProcedure *>(object)->getDuration(), details);
}

} // namespace ieee80211
} // namespace inet
