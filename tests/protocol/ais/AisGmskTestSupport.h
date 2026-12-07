// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISGMSKTESTSUPPORT_H
#define __INET_AISGMSKTESTSUPPORT_H

#include "AisTestSupport.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/ais/AisFrameCodec.h"
#include "inet/physicallayer/wireless/ais/AisReceiver.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"

namespace inet::aistest {

class ObservedAisReceiver : public physicallayer::AisReceiver
{
  public:
    struct Decision {
        int transmission;
        simtime_t trainingStart;
        double wantedDbm;
        double acquisition;
        double per;
        bool success;
        uint64_t draws;
    };

    mutable std::vector<Decision> decisions;

  protected:
    bool computeIsReceptionSuccessful(const physicallayer::IListening *listening, const physicallayer::IReception *reception,
        physicallayer::IRadioSignal::SignalPart part, const physicallayer::IInterference *interference, const physicallayer::ISnir *snir) const override
    {
        const auto firstDraw = getRNG(0)->getNumbersDrawn();
        const bool success = AisReceiver::computeIsReceptionSuccessful(listening, reception, part, interference, snir);
        if (par("receptionModel").stdstringValue() == "gmsk") {
            const auto probability = computeGmskProbability(reception, snir);
            const auto analog = check_and_cast<const physicallayer::ScalarReceptionAnalogModel *>(reception->getAnalogModel());
            decisions.push_back({reception->getTransmission()->getId(), probability.trainingStart,
                math::mW2dBmW(analog->getPower().get() * 1000), probability.acquisition,
                probability.packetErrorRate, success, getRNG(0)->getNumbersDrawn() - firstDraw});
        }
        return success;
    }
};

class GmskObservationProbe : public ObservationProbe
{
  protected:
    static constexpr int AIS1 = 161975000;
    static constexpr int AIS2 = 162025000;
    static constexpr std::string_view POSITION = "043a2ca3a4000578149ba59dc3e293b62f98000000";
    static constexpr std::string_view VOYAGE = "143a2ca3a800000000304c3000005c54d4803050140000000000000000460a0785144018f078805208f48000000000000000000000";
    static constexpr std::string_view OTHER_VOYAGE = "143a2f4a7000000000304c3000004cf5542204d4052000000000000000460a0785144018f078805208f48000000000000000000000";

    cModule *station(const char *name) const { return getParentModule()->getSubmodule(name); }

    const physicallayer::IRadio *radio(const char *stationName, int channel) const
    {
        return check_and_cast<const physicallayer::IRadio *>(station(stationName)->getSubmodule("radio")->getSubmodule("receiver", channel));
    }

    const ObservedAisReceiver *receiver(const char *stationName, int channel) const
    {
        return check_and_cast<const ObservedAisReceiver *>(radio(stationName, channel)->getReceiver());
    }

    static Ptr<Chunk> bytes(std::string_view hex)
    {
        ASSERT(hex.size() % 2 == 0);
        std::vector<uint8_t> result;
        for (size_t i = 0; i < hex.size(); i += 2)
            result.push_back(std::stoi(std::string(hex.substr(i, 2)), nullptr, 16));
        return makeShared<BytesChunk>(result);
    }

    void sendReport(const char *stationName, std::string_view hex, int channel)
    {
        auto packet = new Packet("AIS test payload", bytes(hex));
        packet->setKind(channel);
        sendDirect(packet, station(stationName)->getSubmodule("mac")->gate("scriptedIn"));
    }

    void sendFrame(const char *stationName, const Ptr<const Chunk>& frame, int frequency)
    {
        using namespace physicallayer;
        auto packet = new Packet("AIS test burst", frame);
        packet->addTag<PacketProtocolTag>()->setProtocol(&ais::aisFrameProtocol);
        auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(Hz(frequency));
        band->setBandwidth(Hz(25000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        sendDirect(packet, station(stationName)->getSubmodule("radio")->gate("transmitIn"));
    }
};

} // namespace inet::aistest

#endif
