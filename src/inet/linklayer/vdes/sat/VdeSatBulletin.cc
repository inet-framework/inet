// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatBulletin.h"

#include "inet/common/MemoryInputStream.h"
#include "inet/common/MemoryOutputStream.h"

namespace inet::vdes::sat {

namespace {

void writePair(MemoryOutputStream& stream, const VdeSatChannelPair& pair)
{
    stream.writeUint16Be(pair.downlinkChannel);
    stream.writeUint16Be(pair.uplinkChannel);
    stream.writeNBitsOfUint64Be(pair.downlinkBandwidth, 4);
    stream.writeNBitsOfUint64Be(pair.uplinkBandwidth, 4);
    for (const auto length : pair.lengths)
        stream.writeNBitsOfUint64Be(length, 4);
    for (const auto function : pair.functions)
        stream.writeNBitsOfUint64Be(static_cast<uint8_t>(function), 4);
}

VdeSatChannelPair readPair(MemoryInputStream& stream)
{
    VdeSatChannelPair pair{};
    pair.downlinkChannel = stream.readUint16Be();
    pair.uplinkChannel = stream.readUint16Be();
    pair.downlinkBandwidth = stream.readNBitsToUint64Be(4);
    pair.uplinkBandwidth = stream.readNBitsToUint64Be(4);
    for (auto& length : pair.lengths)
        length = stream.readNBitsToUint64Be(4);
    for (auto& function : pair.functions)
        function = static_cast<VdeSatSlotFunction>(stream.readNBitsToUint64Be(4));
    return pair;
}

bool valid(const VdeSatChannelPair& pair)
{
    return pair.uplinkChannel != 0 && pair.downlinkChannel != 0 && pair.uplinkBandwidth >= 1 && pair.uplinkBandwidth <= 3 &&
        pair.downlinkBandwidth >= 1 && pair.downlinkBandwidth <= 3 && VdeSatSlotMap::expand(pair).has_value();
}

} // namespace

VdeSatBulletin VdeSatBulletin::makeDefault(const Ptr<const VdeSatSbbStart>& start)
{
    VdeSatBulletin board;
    board.start = start;
    for (size_t pair = 0; pair < board.pairs.size(); pair++)
        board.pairs[pair] = VdeSatChannelPair::defaultPair(pair);
    return board;
}

VdeSatBulletin::Fragments VdeSatBulletin::encode() const
{
    if (!start || start->getTotalBytes() != WIRE_BYTES)
        throw cRuntimeError("Invalid VDE-SAT bulletin length");
    Fragments fragments;
    fragments[0] = start;
    for (size_t index = 0; index < pairs.size(); index += 2) {
        if (!valid(pairs[index]) || !valid(pairs[index + 1]))
            throw cRuntimeError("Invalid VDE-SAT physical channel pair");
        MemoryOutputStream stream;
        writePair(stream, pairs[index]);
        writePair(stream, pairs[index + 1]);
        auto channels = makeShared<VdeSatSbbChannels>();
        channels->setMessageType(2 + index / 2);
        for (size_t byte = 0; byte < channels->getFieldsArraySize(); byte++)
            channels->setFields(byte, stream.getData().at(byte));
        fragments[1 + index / 2] = channels;
    }
    for (size_t half = 0; half < 2; half++) {
        auto part = makeShared<VdeSatSbbSignature>();
        part->setMessageType(5 + half);
        for (size_t byte = 0; byte < part->getSignatureArraySize(); byte++)
            part->setSignature(byte, signature[half * 32 + byte]);
        fragments[4 + half] = part;
    }
    return fragments;
}

std::optional<VdeSatBulletin> VdeSatBulletin::decode(const Fragments& fragments)
{
    VdeSatBulletin board;
    board.start = dynamicPtrCast<const VdeSatSbbStart>(fragments[0]);
    if (!board.start || board.start->getTotalBytes() != WIRE_BYTES)
        return std::nullopt;
    for (size_t index = 0; index < board.pairs.size(); index += 2) {
        const auto channels = dynamicPtrCast<const VdeSatSbbChannels>(fragments[1 + index / 2]);
        if (!channels || channels->getMessageType() != 2 + index / 2)
            return std::nullopt;
        std::vector<uint8_t> bytes(channels->getFieldsArraySize());
        for (size_t byte = 0; byte < bytes.size(); byte++)
            bytes[byte] = channels->getFields(byte);
        MemoryInputStream stream(bytes);
        for (size_t pair = index; pair <= index + 1; pair++) {
            board.pairs[pair] = readPair(stream);
            if (!valid(board.pairs[pair]))
                return std::nullopt;
        }
    }
    for (size_t half = 0; half < 2; half++) {
        const auto part = dynamicPtrCast<const VdeSatSbbSignature>(fragments[4 + half]);
        if (!part || part->getMessageType() != 5 + half)
            return std::nullopt;
        for (size_t byte = 0; byte < part->getSignatureArraySize(); byte++)
            board.signature[half * 32 + byte] = part->getSignature(byte);
    }
    return board;
}

} // namespace inet::vdes::sat
