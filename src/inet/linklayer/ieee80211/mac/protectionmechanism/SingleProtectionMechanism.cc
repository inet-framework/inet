//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (TXOP continuation admission and response duration estimates)
//

#include "inet/linklayer/ieee80211/mac/protectionmechanism/SingleProtectionMechanism.h"

#include "inet/common/ModuleAccess.h"
#include "inet/linklayer/ieee80211/mac/aggregation/MpduAggregation.h"
#include "inet/linklayer/ieee80211/mac/rateselection/RateSelection.h"
#include "inet/linklayer/ieee80211/mac/recipient/RecipientAckProcedure.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211VhtMode.h"

namespace inet {
namespace ieee80211 {
Define_Module(SingleProtectionMechanism);

void SingleProtectionMechanism::initialize(int stage)
{
    ModeSetModuleBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        rateSelection = check_and_cast<IQosRateSelection *>(getModuleByPath(par("rateSelectionModule")));
    }
}

simtime_t SingleProtectionMechanism::computePendingFrameDuration(const physicallayer::IIeee80211Mode *mode, b length, const Ptr<const Ieee80211DataOrMgmtHeader>& header) const
{
    auto vhtMode = dynamic_cast<const physicallayer::Ieee80211VhtMode *>(mode);
    if (vhtMode && dynamicPtrCast<const Ieee80211DataHeader>(header) && par("vhtSingleMpdu").boolValue())
        return mode->getDuration(MpduAggregation::getVhtSingleMpduPsduLength(B(length), *vhtMode->getDataMode()));
    return mode->getDuration(length);
}

//
// For an RTS that is not part of a dual clear-to-send (CTS) exchange, the Duration/ID field is set
// to the estimated time, in microseconds, required to transmit the pending frame, plus one CTS
// frame, plus one ACK or BlockAck frame if required, plus any NDPs required, plus explicit
// feedback if required, plus applicable IFS durations.
//
simtime_t SingleProtectionMechanism::computeRtsDurationField(Packet *rtsPacket, const Ptr<const Ieee80211RtsFrame>& rtsFrame, Packet *pendingPacket, const Ptr<const Ieee80211DataOrMgmtHeader>& pendingHeader, TxopProcedure *txop, IRecipientQosAckPolicy *ackPolicy)
{
    // TODO We assume that the RTS frame is not part of a dual clear-to-send
    auto pendingFrameMode = rateSelection->computeMode(pendingPacket, pendingHeader, txop);
    simtime_t pendingFrameDuration = computePendingFrameDuration(pendingFrameMode, pendingPacket->getDataLength(), pendingHeader);
    simtime_t ctsFrameDuration = rateSelection->computeResponseCtsFrameMode(rtsPacket, rtsFrame, ResponseQueryRole::PREDICT)->getDuration(LENGTH_CTS);
    simtime_t durationId = ctsFrameDuration + modeSet->getSifsTime() + pendingFrameDuration + modeSet->getSifsTime();
    if (auto dataOrMgmtHeader = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(pendingHeader)) {
        if (ackPolicy->isAckNeeded(dataOrMgmtHeader)) {
            RateSelection::setFrameMode(pendingPacket, dataOrMgmtHeader, pendingFrameMode); // KLUDGE
            simtime_t ackFrameDuration = rateSelection->computeResponseAckFrameMode(pendingPacket, dataOrMgmtHeader, ResponseQueryRole::PREDICT)->getDuration(LENGTH_ACK);
            durationId += ackFrameDuration + modeSet->getSifsTime();
        }
    }
    return durationId;
}

//
// For all CTS frames sent by STAs as the first frame in the exchange under EDCA and with the
// receiver address (RA) matching the MAC address of the transmitting STA, the Duration/ID
// field is set to one of the following:
//  i) If there is a response frame, the estimated time required to transmit the pending frame,
//     plus one SIFS interval, plus the response frame (ACK or BlockAck), plus any NDPs
//     required, plus explicit feedback if required, plus an additional SIFS interval
//  ii) If there is no response frame, the time required to transmit the pending frame, plus one
//      SIFS interval
//
simtime_t SingleProtectionMechanism::computeCtsDurationField(const Ptr<const Ieee80211CtsFrame>& ctsFrame)
{
    throw cRuntimeError("Self CTS is not supported");
}

//
// For a BlockAckReq frame, the Duration/ID field is set to the estimated time required to
// transmit one ACK or BlockAck frame, as applicable, plus one SIFS interval.
//
simtime_t SingleProtectionMechanism::computeBlockAckReqDurationField(Packet *packet, const Ptr<const Ieee80211BlockAckReq>& blockAckReq)
{
    // TODO ACK or BlockAck frame, as applicable
    if (dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq) || dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(blockAckReq)) {
        simtime_t blockAckFrameDuration = rateSelection->computeResponseBlockAckFrameMode(packet, blockAckReq, ResponseQueryRole::PREDICT)->getDuration(
            dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(blockAckReq) ? LENGTH_COMPRESSED_BLOCKACK : LENGTH_BASIC_BLOCKACK);
        simtime_t blockAckReqDurationPerId = blockAckFrameDuration + modeSet->getSifsTime();
        return blockAckReqDurationPerId;
    }
    else
        throw cRuntimeError("Compressed and Multi-Tid Block Ack Requests are not supported");
}

//
// For a BlockAck frame that is not sent in response to a BlockAckReq or an implicit Block Ack
// request, the Duration/ID field is set to the estimated time required to transmit an ACK frame
// plus a SIFS interval.
//
simtime_t SingleProtectionMechanism::computeBlockAckDurationField(const Ptr<const Ieee80211BlockAck>& blockAck)
{
    throw cRuntimeError("Unimplemented");
}

//
// For management frames, non-QoS data frames (i.e., with bit 7 of the Frame Control field equal
// to 0), and individually addressed data frames with the Ack Policy subfield equal to Normal Ack
// only, the Duration/ID field is set to one of the following:
//
//  i) If the frame is the final fragment of the TXOP, the estimated time required for the
//     transmission of one ACK frame (including appropriate IFS values)
//  ii) Otherwise, the estimated time required for the transmission of one ACK frame, plus the
//      time required for the transmission of the following MPDU and its response if required,
//      plus applicable IFS durations.
//
// For individually addressed QoS data frames with the Ack Policy subfield equal to No Ack or
// Block Ack, for management frames of subtype Action No Ack, and for group addressed
// frames, the Duration/ID field is set to one of the following:
//
//  i) If the frame is the final fragment of the TXOP, 0
//  ii) Otherwise, the estimated time required for the transmission of the following frame and its
//      response frame, if required (including appropriate IFS values)
//
simtime_t SingleProtectionMechanism::computeDataOrMgmtFrameDurationField(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader, Packet *pendingPacket, const Ptr<const Ieee80211DataOrMgmtHeader>& pendingHeader, TxopProcedure *txop, IRecipientQosAckPolicy *ackPolicy)
{
    bool mgmtFrame = false;
    bool mgmtFrameWithNoAck = false;
    bool groupAddressed = dataOrMgmtHeader->getReceiverAddress().isMulticast();
    if (dynamicPtrCast<const Ieee80211MgmtHeader>(dataOrMgmtHeader)) {
        mgmtFrame = true;
        mgmtFrameWithNoAck = false; // FIXME ack policy?
    }
    bool nonQoSData = dataOrMgmtHeader->getType() == ST_DATA;
    bool individuallyAddressedDataWithNormalAck = false;
    bool individuallyAddressedDataWithNoAckOrBlockAck = false;
    if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(dataOrMgmtHeader)) {
        individuallyAddressedDataWithNormalAck = !groupAddressed && dataHeader->getAckPolicy() == AckPolicy::NORMAL_ACK;
        individuallyAddressedDataWithNoAckOrBlockAck = !groupAddressed && (dataHeader->getAckPolicy() == AckPolicy::NO_ACK || dataHeader->getAckPolicy() == AckPolicy::BLOCK_ACK);
    }
    if (!groupAddressed && (mgmtFrame || nonQoSData || individuallyAddressedDataWithNormalAck)) {
        simtime_t ackFrameDuration = rateSelection->computeResponseAckFrameMode(packet, dataOrMgmtHeader, ResponseQueryRole::PREDICT)->getDuration(LENGTH_ACK);
        if (txop->isFinalFragment(dataOrMgmtHeader)) {
            return ackFrameDuration + modeSet->getSifsTime();
        }
        else {
            simtime_t ackFrameDuration = rateSelection->computeResponseAckFrameMode(packet, dataOrMgmtHeader, ResponseQueryRole::PREDICT)->getDuration(LENGTH_ACK);
            simtime_t duration = ackFrameDuration + modeSet->getSifsTime();
            if (pendingHeader) {
                auto pendingFrameMode = rateSelection->computeMode(pendingPacket, pendingHeader, txop);
                simtime_t pendingFrameDuration = computePendingFrameDuration(pendingFrameMode, pendingPacket->getDataLength(), pendingHeader);
                duration += pendingFrameDuration + modeSet->getSifsTime();
                if (ackPolicy->isAckNeeded(pendingHeader)) {
                    RateSelection::setFrameMode(pendingPacket, pendingHeader, pendingFrameMode); // KLUDGE
                    simtime_t ackToPendingFrameDuration = rateSelection->computeResponseAckFrameMode(pendingPacket, pendingHeader, ResponseQueryRole::PREDICT)->getDuration(LENGTH_ACK);
                    duration += ackToPendingFrameDuration + modeSet->getSifsTime();
                }
            }
            return duration;
        }
    }
    if (individuallyAddressedDataWithNoAckOrBlockAck || mgmtFrameWithNoAck || groupAddressed) {
        if (txop->isFinalFragment(dataOrMgmtHeader))
            return 0;
        else {
            simtime_t duration = 0;
            if (pendingHeader) {
                auto pendingFrameMode = rateSelection->computeMode(pendingPacket, pendingHeader, txop);
                simtime_t pendingFrameDuration = computePendingFrameDuration(pendingFrameMode, pendingPacket->getDataLength(), pendingHeader);
                duration = pendingFrameDuration + modeSet->getSifsTime();
                if (ackPolicy->isAckNeeded(pendingHeader)) {
                    RateSelection::setFrameMode(pendingPacket, pendingHeader, pendingFrameMode); // KLUDGE
                    simtime_t ackToPendingFrameDuration = rateSelection->computeResponseAckFrameMode(pendingPacket, pendingHeader, ResponseQueryRole::PREDICT)->getDuration(LENGTH_ACK);
                    duration += ackToPendingFrameDuration + modeSet->getSifsTime();
                }
            }
            return duration;
        }
    }
    throw cRuntimeError("Unknown frame");
}

simtime_t SingleProtectionMechanism::computeDurationField(const Ptr<const Ieee80211MacHeader>& header,
        simtime_t responseDuration, simtime_t nextFrameDuration, bool finalFrame)
{
    // IEEE Std 802.11-2024, 9.2.5.2(a)(1), (5), (8), and (9).
    auto sifs = modeSet->getSifsTime();
    if (dynamicPtrCast<const Ieee80211RtsFrame>(header))
        return sifs + responseDuration + sifs + nextFrameDuration;
    if (dynamicPtrCast<const Ieee80211BlockAckReq>(header))
        return sifs + responseDuration;
    if (auto dataOrMgmt = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header)) {
        simtime_t duration = finalFrame ? SIMTIME_ZERO : sifs + nextFrameDuration;
        if (!dataOrMgmt->getReceiverAddress().isMulticast()) {
            auto data = dynamicPtrCast<const Ieee80211DataHeader>(header);
            if (!data || data->getType() == ST_DATA || data->getAckPolicy() == AckPolicy::NORMAL_ACK)
                duration += sifs + responseDuration;
        }
        return duration;
    }
    throw cRuntimeError("Unsupported single protection holder frame");
}

simtime_t SingleProtectionMechanism::computeDurationField(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, Packet *pendingPacket, const Ptr<const Ieee80211DataOrMgmtHeader>& pendingHeader, TxopProcedure *txop, IRecipientQosAckPolicy *ackPolicy)
{
    if (auto rtsFrame = dynamicPtrCast<const Ieee80211RtsFrame>(header))
        return computeRtsDurationField(packet, rtsFrame, pendingPacket, pendingHeader, txop, ackPolicy);
    else if (auto ctsFrame = dynamicPtrCast<const Ieee80211CtsFrame>(header))
        return computeCtsDurationField(ctsFrame);
    else if (auto blockAckReq = dynamicPtrCast<const Ieee80211BlockAckReq>(header))
        return computeBlockAckReqDurationField(packet, blockAckReq);
    else if (auto blockAck = dynamicPtrCast<const Ieee80211BlockAck>(header))
        return computeBlockAckDurationField(blockAck);
    else if (auto dataOrMgmtHeader = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header))
        return computeDataOrMgmtFrameDurationField(packet, dataOrMgmtHeader, pendingPacket, pendingHeader, txop, ackPolicy);
    else
        throw cRuntimeError("Unknown frame type");
}

} /* namespace ieee80211 */
} /* namespace inet */
