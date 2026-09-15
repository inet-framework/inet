//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "inet/linklayer/ieee80211/mac/framesequence/TxOpFs.h"

#include "inet/linklayer/ieee80211/mac/framesequence/PrimitiveFrameSequences.h"

namespace inet {
namespace ieee80211 {

/*
 * TODO add [ RTS CTS ] (txop-part-requiring-ack txop-part-providing-ack )|
 */
TxOpFs::TxOpFs() :
    // Excerpt from G.3 EDCA and HCCA sequences
    // txop-sequence =
    //   ( ( ( RTS CTS ) | CTS + self ) Data + individual + QoS +( block-ack | no-ack ) ) |
    //   [ RTS CTS ] (txop-part-requiring-ack txop-part-providing-ack )|
    //   [ RTS CTS ] (Management | ( Data + QAP )) + individual ACK |
    //   [ RTS CTS ] (BlockAckReq BlockAck ) |
    //   ht-txop-sequence;
    AlternativesFs({new SequentialFs({new OptionalFs(new RtsCtsFs(), OPTIONALFS_PREDICATE(isRtsCtsNeeded)),
                                      new DataFs()}),
                    new SequentialFs({new OptionalFs(new RtsCtsFs(), OPTIONALFS_PREDICATE(isRtsCtsNeeded)),
                                      new DataFs(),
                                      new AckFs()}), // TODO should be in txop-part-requiring-ack
                    new SequentialFs({new OptionalFs(new RtsCtsFs(), OPTIONALFS_PREDICATE(isBlockAckReqRtsCtsNeeded)),
                                      new BlockAckReqBlockAckFs()}),
                    new SequentialFs({new OptionalFs(new RtsCtsFs(), OPTIONALFS_PREDICATE(isRtsCtsNeeded)),
                                      new AlternativesFs({new ManagementAckFs(), new ManagementFs(),
                                                          /* TODO DATA + QAP*/},
                                                         ALTERNATIVESFS_SELECTOR(selectMgmtOrDataQap))})},
                   ALTERNATIVESFS_SELECTOR(selectTxOpSequence))
{
}

int TxOpFs::selectMgmtOrDataQap(AlternativesFs *frameSequence, FrameSequenceContext *context)
{
    auto header = context->getInProgressFrames()->getFrameToTransmit()->peekAtFront<Ieee80211MgmtHeader>();
    return context->getQoSContext()->ackPolicy->isAckNeeded(header) ? 0 : 1;
}

int TxOpFs::selectTxOpSequence(AlternativesFs *frameSequence, FrameSequenceContext *context)
{
    auto qos = context->getQoSContext();
    if (context->hasOpeningBasicBarRetry() ||
        qos->ackPolicy->isBlockAckReqNeeded(context->getInProgressFrames(), qos->txopProcedure, qos->blockAckAgreementHandler))
        return 2;
    auto frameToTransmit = context->getDataFrameToTransmit();
    const auto& macHeader = frameToTransmit->peekAtFront<Ieee80211MacHeader>();
    if (dynamicPtrCast<const Ieee80211MgmtHeader>(macHeader))
        return 3;
    else {
        auto dataHeaderToTransmit = dynamicPtrCast<const Ieee80211DataHeader>(macHeader);
        OriginatorBlockAckAgreement *agreement = nullptr;
        if (context->getQoSContext()->blockAckAgreementHandler)
            agreement = context->getQoSContext()->blockAckAgreementHandler->getAgreement(dataHeaderToTransmit->getReceiverAddress(), dataHeaderToTransmit->getTid());
        auto ackPolicy = BLOCK_ACK;
        // HCF has already checked the ACK policy and airtime of the reversible opening.
        if (!qos->openingBasicData || qos->openingBasicData->packet.get() != frameToTransmit) {
            ackPolicy = qos->ackPolicy->computeAckPolicy(frameToTransmit, dataHeaderToTransmit, agreement);
            if (ackPolicy == BLOCK_ACK && context->getNumSteps() == 0 && qos->basicOpeningFits && !qos->basicOpeningFits(frameToTransmit))
                ackPolicy = NORMAL_ACK;
        }
        auto updatedHeader = frameToTransmit->removeAtFront<Ieee80211DataHeader>();
        updatedHeader->setAckPolicy(ackPolicy);
        frameToTransmit->insertAtFront(updatedHeader);
        if (context->getNumSteps() == 0)
            qos->zeroLimitBasicProtection = agreement && agreement->getIsAddbaResponseReceived() &&
                context->usesZeroLimitBasicProtection(updatedHeader);
        if (ackPolicy == AckPolicy::BLOCK_ACK)
            return 0;
        else if (ackPolicy == AckPolicy::NORMAL_ACK)
            return 1;
        else
            throw cRuntimeError("Unknown AckPolicy");
    }
}

bool TxOpFs::isRtsCtsNeeded(OptionalFs *frameSequence, FrameSequenceContext *context)
{
    auto protectedFrame = context->getDataFrameToTransmit();
    auto qos = context->getQoSContext();
    if (protectedFrame->getId() == qos->plannedBasicDataId)
        return false; // The previous exchange reserved a direct DATA transmission.
    auto header = protectedFrame->peekAtFront<Ieee80211MacHeader>();
    auto data = dynamicPtrCast<const Ieee80211DataHeader>(header);
    if (qos->zeroLimitBasicProtection && context->usesZeroLimitBasicProtection(data)) {
        if (context->getNumSteps() != 0)
            return false;
        qos->zeroLimitBasicProtection = context->isRtsNeededForBasicBlockAckOpening(protectedFrame, header);
        return qos->zeroLimitBasicProtection;
    }
    // IEEE Std 802.11-2012, 9.21.3 and Annex G: protect opening Basic DATA by default.
    if (context->getNumSteps() == 0 && qos->basicOpeningFits && data && data->getAckPolicy() == BLOCK_ACK)
        return context->isRtsNeededForBasicBlockAckOpening(protectedFrame, header);
    // IEEE Std 802.11-2024, 10.23.2.9(a)(1) and (c)(1): a zero-limit fragment burst shares one protection exchange.
    if (context->getQoSContext()->txopProcedure->getLimit() == 0 &&
        context->isFragmentContinuation(protectedFrame, context->getNumSteps()))
        return false;
    return context->getRtsPolicy()->isRtsNeeded(protectedFrame, header);
}

bool TxOpFs::isBlockAckReqRtsCtsNeeded(OptionalFs *frameSequence, FrameSequenceContext *context)
{
    return false; // FIXME QosRtsPolicy should handle this case
}

} // namespace ieee80211
} // namespace inet
