//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (per-receiver retry accounting and Block Ack recovery)
//


#include "inet/linklayer/ieee80211/mac/originator/QosRecoveryProcedure.h"

#include "inet/common/stlutils.h"
#include "inet/linklayer/ieee80211/mac/contract/IRtsPolicy.h"

namespace inet {
namespace ieee80211 {

Define_Module(QosRecoveryProcedure);

inline std::ostream& operator<<(std::ostream& os, const std::pair<Tid, SequenceControlField>& p) { return os << p.first << "#" << p.second; }

void QosRecoveryProcedure::initialize(int stage)
{
    if (stage == INITSTAGE_LAST) {
        auto rtsPolicy = check_and_cast<IRtsPolicy *>(getModuleByPath(par("rtsPolicyModule")));
        cwCalculator = check_and_cast<IEdcaCwCalculator *>(getModuleByPath(par("cwCalculatorModule")));
        rtsThreshold = rtsPolicy->getRtsThreshold();
        shortRetryLimit = par("shortRetryLimit");
        longRetryLimit = par("longRetryLimit");
        WATCH(rtsThreshold);
        WATCH(shortRetryCounter);
        WATCH(longRetryCounter);
    }
}

QosRecoveryProcedure::RetryKey QosRecoveryProcedure::getRetryKey(const Ptr<const Ieee80211DataHeader>& header) const
{
    // IEEE Std 802.11-2024, 10.23.2.12.1: disposal resolves only this DATA's retry state.
    return {header->getReceiverAddress(), {header->getTid(),
        SequenceControlField(header->getSequenceNumber().get(), header->getFragmentNumber())}};
}

void QosRecoveryProcedure::incrementCounter(const Ptr<const Ieee80211DataHeader>& header, std::map<RetryKey, int>& retryCounter)
{
    auto id = getRetryKey(header);
    if (containsKey(retryCounter, id))
        retryCounter[id]++;
    else
        retryCounter[id] = 1;
}

void QosRecoveryProcedure::txopCompleted()
{
    cwCalculator->resetCw();
}

void QosRecoveryProcedure::edcaTransmissionFailed()
{
    cwCalculator->incrementCw();
}

void QosRecoveryProcedure::ackFrameReceived(Packet *packet, const Ptr<const Ieee80211DataHeader>& ackedHeader)
{
    dropFrame(ackedHeader);
}

//
// After dropping a frame because it reached its retry limit we need to clear the
// retry counters
//
void QosRecoveryProcedure::retryLimitReached(Packet *packet, const Ptr<const Ieee80211DataHeader>& header)
{
    EV_WARN << "Retry limit reached for " << *packet << ".\n";
    dropFrame(header);
    emit(retryLimitReachedSignal, packet);
}

void QosRecoveryProcedure::dropFrame(const Ptr<const Ieee80211DataHeader>& header)
{
    clearRetryCounters(getRetryKey(header));
}

void QosRecoveryProcedure::clearRetryCounters(const RetryKey& id)
{
    // Resolve all retry state for this DATA identity.
    shortRetryCounter.erase(id);
    longRetryCounter.erase(id);
}

void QosRecoveryProcedure::dataFrameTransmissionFailed(Packet *packet, const Ptr<const Ieee80211DataHeader>& failedHeader)
{
    edcaTransmissionFailed();
    // EDCA counts DATA failures and associated RTS failures for the same MSDU.
    incrementCounter(failedHeader, shortRetryCounter);
}

//
// If RTS transmission fails, also charge the protected DATA's short retry count.
//
void QosRecoveryProcedure::rtsFrameTransmissionFailed(const Ptr<const Ieee80211DataHeader>& protectedHeader)
{
    edcaTransmissionFailed();
    incrementCounter(protectedHeader, shortRetryCounter);
}

//
// The EDCA frame retry count uses dot11ShortRetryLimit regardless of frame length.
//
bool QosRecoveryProcedure::isRetryLimitReached(Packet *packet, const Ptr<const Ieee80211DataHeader>& failedHeader)
{
    return getRc(packet, failedHeader, shortRetryCounter) >= shortRetryLimit;
}

int QosRecoveryProcedure::getRetryCount(Packet *packet, const Ptr<const Ieee80211DataHeader>& header)
{
    return getRc(packet, header, shortRetryCounter);
}

int QosRecoveryProcedure::getRetryCountOrZero(Packet *packet, const Ptr<const Ieee80211DataHeader>& header) const
{
    auto it = shortRetryCounter.find(getRetryKey(header));
    return it == shortRetryCounter.end() ? 0 : it->second;
}

int QosRecoveryProcedure::getTotalRetryCount(const Ptr<const Ieee80211DataHeader>& header) const
{
    // EDCA counts RTS and DATA failures together for the protected MPDU.
    auto it = shortRetryCounter.find(getRetryKey(header));
    return it == shortRetryCounter.end() ? 0 : it->second;
}

bool QosRecoveryProcedure::isRtsFrameRetryLimitReached(Packet *packet, const Ptr<const Ieee80211DataHeader>& protectedHeader)
{
    return getRc(packet, protectedHeader, shortRetryCounter) >= shortRetryLimit;
}

int QosRecoveryProcedure::getRc(Packet *packet, const Ptr<const Ieee80211DataHeader>& header, std::map<RetryKey, int>& retryCounter)
{
    auto id = getRetryKey(header);
    auto it = retryCounter.find(id);
    if (it != retryCounter.end())
        return it->second;
    else
        throw cRuntimeError("The retry counter entry doesn't exist for message id: %" PRId64, packet->getId());
}

bool QosRecoveryProcedure::isMulticastFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header)
{
    if (auto oneAddressHeader = dynamicPtrCast<const Ieee80211OneAddressHeader>(header))
        return oneAddressHeader->getReceiverAddress().isMulticast();
    return false;
}

} /* namespace ieee80211 */
} /* namespace inet */
