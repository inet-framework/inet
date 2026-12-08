// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisFrameCodec.h"

#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/common/packet/serializer/BitsChunkSerializer.h"
#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::ais {

const Protocol aisFrameProtocol("aisFrame", "AIS VHF frame");

namespace {

class AisVhfFrameSerializer : public BitsChunkSerializer
{
  public:
    virtual const Ptr<Chunk> deserialize(MemoryInputStream& stream, const std::type_info& typeInfo) const override
    {
        return makeShared<AisVhfFrame>(*staticPtrCast<BitsChunk>(BitsChunkSerializer::deserialize(stream, typeid(BitsChunk))));
    }
};

// M.1371-6 A2-3.2.2.6. Reflected HDLC polynomial with an all-ones initial value.
uint16_t computeFcs(const std::vector<uint8_t>& bytes, size_t count)
{
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < count; ++i) {
        crc ^= bytes[i];
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ ((crc & 1) ? 0x8408 : 0);
    }
    return crc ^ 0xFFFF;
}

void appendOctet(std::vector<bool>& bits, uint8_t byte)
{
    for (int i = 0; i < 8; ++i)
        bits.push_back(byte & (1 << i));
}

bool validFlag(const std::vector<bool>& bits, size_t offset)
{
    for (int i = 0; i < 8; ++i)
        if (bits[offset + i] != bool(0x7E & (1 << i)))
            return false;
    return true;
}

} // namespace

Register_Class(AisVhfFrame);
Register_Serializer(AisVhfFrame, AisVhfFrameSerializer);

const ChunkTemporarySharedPtr *AisVhfFrame::getDecodedMessage() const
{
    if (!isComplete() || !isCorrect() || !isProperlyRepresented())
        return nullptr;
    const Packet frame("AIS VHF frame", makeShared<BitsChunk>(getBits()));
    const auto message = decodeAisFrame(frame);
    return message ? new ChunkTemporarySharedPtr(message) : nullptr;
}

Ptr<BitsChunk> encodeAisFrame(const Ptr<const AisMessage>& message)
{
    Packet payload("AIS payload", message);
    auto bytes = payload.peekDataAsBytes()->getBytes();
    const auto fcs = computeFcs(bytes, bytes.size());
    bytes.push_back(fcs & 0xFF);
    bytes.push_back(fcs >> 8);

    std::vector<bool> bits;
    for (int i = 0; i < 24; ++i)
        bits.push_back(i % 2);
    appendOctet(bits, 0x7E);

    // A2-3.3.7 sends each octet least-significant bit first before stuffing.
    int ones = 0;
    for (auto byte : bytes) {
        for (int i = 0; i < 8; ++i) {
            const bool bit = byte & (1 << i);
            bits.push_back(bit);
            ones = bit ? ones + 1 : 0;
            if (ones == 5) {
                bits.push_back(false);
                ones = 0;
            }
        }
    }
    appendOctet(bits, 0x7E);

    bool level = false;
    for (size_t i = 0; i < bits.size(); ++i) {
        level ^= !bits[i];
        bits[i] = level;
    }
    return makeShared<BitsChunk>(bits);
}

Ptr<const AisMessage> decodeAisFrame(const Packet& frame)
{
    // Training, two flags, FCS and the 56-bit minimum Message 8 payload.
    if (frame.hasBitError() || frame.getDataLength() < b(112) ||
        frame.getDataLength() > b(5 * AIS_BITS_PER_SLOT))
        return nullptr;

    auto bits = frame.peekDataAsBits()->getBits();
    // The bit before the burst is unavailable. Decode only observed NRZI transitions.
    bool previousLevel = bits.front();
    for (size_t i = 1; i < bits.size(); ++i) {
        const bool level = bits[i];
        bits[i] = level == previousLevel;
        previousLevel = level;
    }
    // M.1371-6 A2-2.5 permits either starting bit in the alternating training sequence.
    for (int i = 2; i < 24; ++i)
        if (bits[i] == bits[i - 1])
            return nullptr;
    if (!validFlag(bits, 24) || !validFlag(bits, bits.size() - 8))
        return nullptr;

    std::vector<uint8_t> bytes;
    uint8_t octet = 0;
    int offset = 0;
    int ones = 0;
    for (size_t i = 32; i < bits.size() - 8; ++i) {
        const bool bit = bits[i];
        if (ones == 5) {
            if (bit)
                return nullptr;
            ones = 0;
            continue;
        }
        if (bit)
            octet |= 1 << offset;
        if (++offset == 8) {
            bytes.push_back(octet);
            offset = 0;
            octet = 0;
        }
        ones = bit ? ones + 1 : 0;
    }
    if (offset != 0 || ones == 5 || bytes.size() < 2)
        return nullptr;

    const auto payloadLength = bytes.size() - 2;
    const auto fcs = uint16_t(bytes[payloadLength] | (bytes[payloadLength + 1] << 8));
    if (computeFcs(bytes, payloadLength) != fcs)
        return nullptr;
    bytes.resize(payloadLength);
    Packet payload("AIS payload", makeShared<BytesChunk>(bytes));
    auto message = decodeAisPayload(payload);
    if (frame.getDataLength() > b(2 * AIS_BITS_PER_SLOT) &&
        (!dynamicPtrCast<const AisBinaryBroadcast>(message) || !fitsAisSlots(frame.getDataLength(), 5, false)))
        return nullptr;
    return message;
}

bool fitsAisSlots(b encodedLength, int slots, bool carrierSense)
{
    // Reserve the fixed start buffer and end guard. Stuffing is already in encodedLength.
    const auto overhead = carrierSense ? 20 + 3 + 3 + 2 : 8 + 14 + 6;
    return encodedLength + b(overhead) <= b(slots * AIS_BITS_PER_SLOT);
}

} // namespace inet::ais
