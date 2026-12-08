//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (EDCA TXOP protection and Block Ack exchange sequencing)
//

#include "inet/linklayer/ieee80211/mac/framesequence/HcfFs.h"

#include "inet/linklayer/ieee80211/mac/framesequence/PrimitiveFrameSequences.h"
#include "inet/linklayer/ieee80211/mac/framesequence/TxOpFs.h"

namespace inet {
namespace ieee80211 {

HcfFs::HcfFs() :
    // G.3 EDCA and HCCA sequences
    // hcf-sequence =
    //   ( [ CTS ] 1{( Data + group [+ QoS ] ) | Management + broadcast ) +pifs} |
    //   ( [ CTS ] 1{txop-sequence} ) |
    //   (* HC only, polled TXOP delivery *)
    //   ( [ RTS CTS ] non-cf-ack-piggybacked-qos-poll-sequence )
    //   (* HC only, polled TXOP delivery *)
    //   cf-ack-piggybacked-qos-poll-sequence |
    //   (* HC only, self TXOP delivery or termination *)
    //   Data + self + null + CF-Poll + QoS;
    AlternativesFs({new SequentialFs({new OptionalFs(new SelfCtsFs(), OPTIONALFS_PREDICATE(isSelfCtsNeeded)),
                                      new RepeatingFs(new AlternativesFs({new DataFs(), new ManagementFs()}, ALTERNATIVESFS_SELECTOR(selectDataOrManagementSequence)),
                                                      REPEATINGFS_PREDICATE(hasMoreTxOpsAndMulticast))}),
                    new SequentialFs({new OptionalFs(new SelfCtsFs(), OPTIONALFS_PREDICATE(isSelfCtsNeeded)),
                                      new RepeatingFs(new TxOpFs(), REPEATINGFS_PREDICATE(hasMoreTxOps))})},
                   ALTERNATIVESFS_SELECTOR(selectHcfSequence))
{
}

int HcfFs::selectHcfSequence(AlternativesFs *frameSequence, FrameSequenceContext *context)
{
    auto qos = context->getQoSContext();
    auto frameToTransmit = qos->blockAckAgreementHandler ? context->getInProgressFrames()->peekFrameToTransmit() :
        context->getInProgressFrames()->getFrameToTransmit();
    if (context->hasOpeningBasicBarRetry() ||
        qos->ackPolicy->isBlockAckReqNeeded(context->getInProgressFrames(), qos->txopProcedure, qos->blockAckAgreementHandler))
        return 1;
    return frameToTransmit && frameToTransmit->peekAtFront<Ieee80211MacHeader>()->getReceiverAddress().isMulticast() ? 0 : 1;
}

int HcfFs::selectDataOrManagementSequence(AlternativesFs *frameSequence, FrameSequenceContext *context)
{
    auto frameToTransmit = context->getInProgressFrames()->getFrameToTransmit();
    const auto& header = frameToTransmit->peekAtFront<Ieee80211MacHeader>();
    if (dynamicPtrCast<const Ieee80211DataHeader>(header))
        return 0;
    else if (dynamicPtrCast<const Ieee80211MgmtHeader>(header))
        return 1;
    else
        throw cRuntimeError("frameToTransmit must be either a Data or a Management frame");
}

bool HcfFs::isSelfCtsNeeded(OptionalFs *frameSequence, FrameSequenceContext *context)
{
    return false;
}

bool HcfFs::hasMoreTxOps(RepeatingFs *frameSequence, FrameSequenceContext *context)
{
    if (context->hasOpeningBasicBarRetry())
        return true;
    auto frames = context->getInProgressFrames();
    auto qos = context->getQoSContext();
    bool bar = qos->ackPolicy->isBlockAckReqNeeded(frames, qos->txopProcedure, qos->blockAckAgreementHandler);
    qos->preparedData.reset();
    // Check DATA before preparation or extraction; a due primary-only BAR has precedence.
    if (!bar && frameSequence->getCount() != 0 && qos->continuationWidthAllowed) {
        auto candidate = frames->peekFrameToTransmit();
        if (candidate && !qos->continuationWidthAllowed(candidate))
            return false;
    }
    if (bar && qos->blockAckVariant == BlockAckVariant::BASIC &&
        (qos->txopProcedure->getProtectionMechanism() == TxopProcedure::SINGLE_PROTECTION ||
         (qos->txopProcedure->getLimit() == 0 && qos->zeroLimitBasicReservationEnd > simTime())))
        // BAR has its own admission check, independent of the reserved DATA identity.
        // IEEE Std 802.11-2012, 9.19.2.2(f) and 9.19.2.4: a Basic BAR can follow protected DATA at zero limit.
        return frameSequence->getCount() == 0 || qos->txopProcedure->getRemaining() > 0 ||
            qos->zeroLimitBasicReservationEnd > simTime();
    if (qos->txopProcedure->getProtectionMechanism() == TxopProcedure::SINGLE_PROTECTION) {
        auto step = dynamic_cast<IReceiveStep *>(context->getLastStep());
        bool followsBasicReply = step && step->getCompletion() == IFrameSequenceStep::Completion::ACCEPTED &&
            dynamicPtrCast<const Ieee80211BasicBlockAck>(step->getReceivedFrame()->peekAtFront<Ieee80211MacHeader>());
        if (followsBasicReply || qos->plannedBasicDataId != -1) {
            auto next = frames->peekFrameToTransmit();
            return next && next->getId() == qos->plannedBasicDataId && qos->txopProcedure->getRemaining() > 0;
        }
    }
    if (!bar && frameSequence->getCount() != 0 && qos->txopProcedure->getLimit() == 0) {
        auto next = frames->peekFrameToTransmit();
        if (context->isFragmentContinuation(next, context->getNumSteps()) ||
            context->isProtectedBasicFragmentContinuation(next, context->getNumSteps()))
            return true;
    }
    if (!bar && qos->prepareData) {
        auto preparation = qos->prepareData(context);
        if (preparation == DataPreparationResult::READY)
            return true;
        if (preparation == DataPreparationResult::DEFERRED)
            return false;
    }
    bool hasFrameToTransmit = qos->blockAckAgreementHandler ?
        bar || frames->peekFrameToTransmit() != nullptr : frames->hasInProgressFrames();
    if (hasFrameToTransmit) {
        auto nextFrameToTransmit = qos->blockAckAgreementHandler ? frames->peekFrameToTransmit() : frames->getFrameToTransmit();
        if (frameSequence->getCount() == 0)
            return true;
        auto txop = qos->txopProcedure;
        // Basic single protection reserves only prepared MPDUs. Unextracted DATA starts a new TXOP.
        if (qos->blockAckAgreementHandler && txop->getProtectionMechanism() == TxopProcedure::SINGLE_PROTECTION &&
            !bar && !frames->containsFrame(nextFrameToTransmit))
            return false;
        if ((!bar && nextFrameToTransmit->peekAtFront<Ieee80211MacHeader>()->getReceiverAddress().isMulticast()) || txop->getRemaining() <= 0)
            return false;
        if (txop->getProtectionMechanism() == TxopProcedure::MULTIPLE_PROTECTION) {
            auto deadline = txop->getStart() + txop->getLimit();
            // IEEE Std 802.11-2024, 9.2.5.2(b)(4): decline a later exchange with an empty raw interval.
            if (txop->getReservationEnd() > deadline)
                return false;
            auto projectedStart = simTime() + context->getIfs();
            // IEEE Std 802.11-2024, 10.23.2.8 and 10.23.2.9: decline starts at or after the deadline.
            if (projectedStart >= deadline)
                return false;
            // BAR precedes DATA in TxOpFs and does not use RTS.
            if (!bar && context->getRtsPolicy()->isRtsNeeded(nextFrameToTransmit, nextFrameToTransmit->peekAtFront<Ieee80211MacHeader>()) &&
                !txop->canEncodeRtsReservation(projectedStart))
                return false;
        }
        return true;
    }
    return false;
}

bool HcfFs::hasMoreTxOpsAndMulticast(RepeatingFs *frameSequence, FrameSequenceContext *context)
{
    if (!hasMoreTxOps(frameSequence, context))
        return false;
    auto frame = context->getDataFrameToTransmit();
    return frame && frame->peekAtFront<Ieee80211MacHeader>()->getReceiverAddress().isMulticast();
}

} // namespace ieee80211
} // namespace inet
