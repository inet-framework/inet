// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_FIXEDACCESSTESTSUPPORT_H
#define __INET_FIXEDACCESSTESTSUPPORT_H

#include "inet/common/ModuleAccess.h"
#include "inet/linklayer/ais/AisMac.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"
#include "inet/linklayer/vdes/asm/AsmMac.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::test {

using namespace asm_;
using namespace physicallayer;

class FixedAccessProbe : public cSimpleModule, public cListener
{
  private:
    cMessage *inspect = nullptr;
    IRadioMedium *medium = nullptr;
    std::string scenario;
    int variant = 0;
    int inspection = 0;
    int advertisements = 0;
    std::vector<int64_t> broadcasts;
    VdesSlotClock clock;

    void verifyWireVector()
    {
        const auto frame = makeShared<AsmFatdmaMessage>();
        frame->setSourceId(244001001);
        AsmFatdmaBlock block;
        block.channel = 1;
        block.offset = 100;
        block.span = 2;
        block.timeout = 1;
        frame->setBlocks(0, block);
        // Independently packed Table 33 fields with a four-byte CRC-32/MPEG-2 trailer.
        const std::vector<uint8_t> expected{
            0x05, 0x70, 0x00, 0x74, 0x59, 0x47, 0x4a, 0x0c, 0x84, 0x21,
            0x80, 0x00, 0x00, 0x60, 0x00, 0x00, 0x18, 0x00, 0x00, 0x06,
            0x00, 0x00, 0x01, 0x80, 0x00, 0x00, 0x60, 0x00, 0x00, 0x18,
            0x00, 0x00, 0x00, 0xdb, 0x07, 0x75, 0x25
        };
        ASSERT(encodeAsmFatdmaFrame(frame)->getBytes() == expected);
        const Packet received("independent FATDMA vector", makeShared<BytesChunk>(expected));
        const auto decoded = decodeAsmFatdmaFrame(received);
        ASSERT(decoded && decoded->getBlocks(0).offset == 100 && decoded->getBlocks(0).span == 2);
        // This vector has a valid CRC and reserved increment code 14.
        auto invalid = expected;
        invalid[9] |= 0x1c;
        uint32_t crc = 0xffffffff;
        for (size_t i = 1; i < invalid.size() - 4; i++) {
            crc ^= uint32_t(invalid[i]) << 24;
            for (int bit = 0; bit < 8; bit++)
                crc = (crc << 1) ^ (crc & 0x80000000 ? 0x04c11db7 : 0);
        }
        for (int i = 0; i < 4; i++)
            invalid[invalid.size() - 4 + i] = crc >> (24 - 8 * i);
        const Packet malformed("invalid fixed increment", makeShared<BytesChunk>(invalid));
        ASSERT(!decodeAsmFatdmaFrame(malformed));
    }

    ais::AisMac *getAisMac(const char *node) const
    {
        return check_and_cast<ais::AisMac *>(getParentModule()->getSubmodule(node)->getSubmodule("aisMac"));
    }

  protected:
    using cListener::finish;
    using cListener::receiveSignal;

    virtual int numInitStages() const override { return NUM_INIT_STAGES; }

    virtual void initialize(int stage) override
    {
        if (stage != INITSTAGE_LAST)
            return;
        auto parent = getParentModule();
        scenario = par("scenario").stdstringValue();
        variant = par("variant");
        auto radioMedium = parent->getSubmodule("radioMedium");
        medium = check_and_cast<IRadioMedium *>(radioMedium);
        radioMedium->subscribe(IRadioMedium::signalAddedSignal, this);
        if (scenario == "fatdma") {
            verifyWireVector();
            inspect = new cMessage("inspect decoded reservations");
            scheduleAt(SimTime(9), inspect);
        }
    }

    virtual void handleMessage(cMessage *) override
    {
        auto peer = getParentModule()->getSubmodule("peer");
        auto mac = check_and_cast<AsmMac *>(peer->getSubmodule("asmMac"));
        if (inspection++ == 0) {
            ASSERT(getAisMac("peer")->hasNearbyEquipmentBase(244001001) == (variant != 2));
            ASSERT(mac->isFatdmaExcluded(400) == (variant != 2));
            ASSERT(mac->isFatdmaExcluded(401) == (variant != 2));
            ASSERT(!mac->isFatdmaExcluded(402) && !mac->isFatdmaExcluded(2650));
            scheduleAt(SimTime(69), inspect);
        }
        else
            ASSERT(mac->isFatdmaExcluded(2650) == (variant == 0));
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto radio = medium->getRadio(tx->getTransmitterRadioId());
        const auto node = findContainingNode(dynamic_cast<const cModule *>(radio));
        if (node == nullptr || strcmp(node->getName(), "first") != 0)
            return;
        const auto packet = tx->getPacket();
        if (strcmp(packet->getName(), "ASM Message 7") == 0) {
            const auto frame = decodeAsmFatdmaFrame(*packet);
            ASSERT(frame && frame->getBlocks(0).offset == 100 && frame->getBlocks(0).channel == 1);
            ASSERT(tx->getEndTime() - tx->getStartTime() == getVdesPhyMode(5).getDuration());
            advertisements++;
        }
        else if (strcmp(packet->getName(), "ASM broadcast") == 0)
            broadcasts.push_back(clock.slotAt(tx->getStartTime()));
    }

    virtual void finish() override
    {
        if (scenario == "fatdma") {
            ASSERT(advertisements == (variant == 1 ? 1 : 2));
            ASSERT(broadcasts == std::vector<int64_t>{400});
        }
        else if (scenario == "designated") {
            if (variant == 0)
                ASSERT(broadcasts == std::vector<int64_t>{250});
            else
                ASSERT(broadcasts.empty());
        }
        else {
            ASSERT(broadcasts.size() == 1);
            const auto slot = broadcasts.front();
            ASSERT(slot >= 2250 && slot < 2485);
            if (variant == 1) {
                ASSERT(getAisMac("first")->getEquipmentSlotState(0, clock.atSlot(2270), clock.atSlot(2271)) ==
                    ais::AisMac::EquipmentSlotState::UNAVAILABLE);
                ASSERT(slot % 10 >= 5);
            }
        }
        EV << "ASM fixed access observations passed\n";
    }

  public:
    virtual ~FixedAccessProbe() { cancelAndDelete(inspect); }
};

Define_Module(FixedAccessProbe);

} // namespace inet::vdes::test

#endif
