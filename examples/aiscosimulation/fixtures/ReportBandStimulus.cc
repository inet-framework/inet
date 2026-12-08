// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/ais/AisFrameCodec.h"
#include "inet/linklayer/ais/AisMessageSerializer.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

using namespace inet;

class ReportBandStimulus : public cSimpleModule
{
    cMessage *timer = nullptr;
    int step = 0;

    Ptr<Chunk> bytes(const char *hex)
    {
        std::string text(hex);
        std::vector<uint8_t> result;
        for (size_t i = 0; i < text.size(); i += 2)
            result.push_back(std::stoi(text.substr(i, 2), nullptr, 16));
        return makeShared<BytesChunk>(result);
    }

    void scripted(const char *hex)
    {
        auto packet = new Packet("scripted report", bytes(hex));
        packet->setKind(1);
        sendDirect(packet, getParentModule()->getSubmodule("shore")->getSubmodule("mac")->gate("scriptedIn"));
    }

    virtual void initialize() override
    {
        timer = new cMessage("band stimulus");
        scheduleAt(SimTime(0.05), timer);
    }

    virtual void handleMessage(cMessage *message) override
    {
        if (message != timer) {
            delete message;
            return;
        }
        switch (step++) {
            case 0:
                scripted("10004b59107eac3b000205265c07704c0040000000");
                scheduleAt(SimTime(0.20), timer);
                break;
            case 1:
                scripted("58004b59104304320815e07a76027b0f2940000000");
                scheduleAt(SimTime(0.30), timer);
                break;
            case 2: {
                Packet payload("position", bytes("043a2ca3a4000578149ba59dc3e293b62f98000000"));
                auto frame = ais::encodeAisFrame(ais::decodeAisPayload(payload));
                auto packet = new Packet("regional burst", frame);
                packet->addTag<PacketProtocolTag>()->setProtocol(&ais::aisFrameProtocol);
                auto band = packet->addTag<SignalBandReq>();
                band->setCenterFrequency(Hz(156625000));
                band->setBandwidth(Hz(25000));
                packet->addTag<SignalPowerReq>()->setPower(W(12.5));
                sendDirect(packet, getParentModule()->getSubmodule("emitter")->getSubmodule("radio")->gate("transmitIn"));
                scheduleAt(SimTime(0.35), timer);
                break;
            }
            case 3: {
                auto report = makeShared<ais::AisClassAPositionReport>();
                report->setMmsi(244009999);
                auto packet = new Packet("fallback report", report);
                packet->addTag<SignalBandInd>()->setCenterFrequency(Hz(161975000));
                auto timing = packet->addTag<SignalTimeInd>();
                timing->setStartTime(SimTime(0.32));
                timing->setEndTime(SimTime(0.34));
                auto reporting = getParentModule()->getSubmodule("ship", 0)->getSubmodule("reporting");
                reporting->emit(reporting->registerSignal("reportReceived"), packet);
                delete packet;
                break;
            }
        }
    }

  public:
    virtual ~ReportBandStimulus() { cancelAndDelete(timer); }
};

Define_Module(ReportBandStimulus);
