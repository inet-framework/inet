//
// Helpers for the TCP level 3 tests: change a segment that a PacketTap holds, and compute
// the checksum that RFC 9293 defines for a segment on the wire.
//
// A change to a TCP header invalidates the checksum of the segment. Every helper here that
// changes a header therefore computes the checksum again, as a deliberate rewriter on the
// path would; otherwise the receiver would drop the segment for the checksum and never
// reach the rule under test.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_PROTOCOLTEST_TCPMUTATIONS_H
#define __INET_PROTOCOLTEST_TCPMUTATIONS_H

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "PacketEvent.h"
#include "PacketField.h"
#include "inet/common/checksum/Checksum.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/PacketFilter.h"
#include "inet/networklayer/common/IpProtocolId_m.h"
#include "inet/networklayer/ipv4/IcmpHeader_m.h"
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#ifdef INET_WITH_IPv6
#include "inet/networklayer/icmpv6/Icmpv6Header_m.h"
#include "inet/networklayer/ipv6/Ipv6Header.h"
#endif
#include "inet/transportlayer/common/TransportPseudoHeader_m.h"
#include "inet/transportlayer/tcp_common/TcpHeader.h"
#include "inet/transportlayer/tcp_common/TcpHeader_m.h"

namespace inet {
namespace protocoltest {

// The TCP header chunk lives in its own namespace; the helpers and the tests that include
// this file name it without a qualifier.
using inet::tcp::TcpHeader;

// Removes the chunks in front of the first chunk of type T, hands a mutable copy of that
// chunk to fn, and puts everything back. The frame a tap holds starts with the link-layer
// header; the header under test sits behind it.
template<typename T>
inline void rewriteHeader(Packet *frame, std::function<void(T&)> fn)
{
    std::vector<Ptr<Chunk>> prefix;
    while (true) {
        const auto& front = frame->peekAtFront<Chunk>();
        if (dynamicPtrCast<const T>(front) != nullptr)
            break;
        prefix.push_back(frame->removeAtFront<Chunk>(front->getChunkLength()));
    }
    auto header = frame->removeAtFront<T>();
    fn(*header);
    frame->insertAtFront(header);
    for (auto it = prefix.rbegin(); it != prefix.rend(); ++it)
        frame->insertAtFront(*it);
}

// Rewrites a field of the IPv4 header and keeps the header checksum valid.
inline void rewriteIpv4Header(Packet *frame, std::function<void(Ipv4Header&)> fn)
{
    rewriteHeader<Ipv4Header>(frame, [&](Ipv4Header& header) {
        fn(header);
        header.updateChecksum();
    });
}

// The IPv4 header of a frame, read without changing it.
inline Ptr<const Ipv4Header> ipv4HeaderOf(const Packet *frame)
{
    std::unique_ptr<Packet> copy(frame->dup());
    while (true) {
        const auto& front = copy->peekAtFront<Chunk>();
        if (dynamicPtrCast<const Ipv4Header>(front) != nullptr)
            return copy->peekAtFront<Ipv4Header>();
        copy->removeAtFront<Chunk>(front->getChunkLength());
    }
}

// The checksum that RFC 9293 defines for the segment in this frame: the one's complement sum
// over a pseudo header of the two addresses, the protocol and the length, then the TCP header
// with a zero checksum field, then the data.
inline uint16_t expectedTcpChecksum(const Packet *frame)
{
    std::unique_ptr<Packet> copy(frame->dup());
    while (true) {
        const auto& front = copy->peekAtFront<Chunk>();
        if (dynamicPtrCast<const Ipv4Header>(front) != nullptr)
            break;
        copy->removeAtFront<Chunk>(front->getChunkLength());
    }
    auto ipv4 = copy->removeAtFront<Ipv4Header>();
    B segmentLength = ipv4->getTotalLengthField() - ipv4->getHeaderLength();
    auto tcp = copy->removeAtFront<TcpHeader>();
    const auto& data = copy->peekDataAt(B(0), segmentLength - tcp->getChunkLength(), Chunk::PF_ALLOW_EMPTY | Chunk::PF_ALLOW_INCORRECT);

    auto pseudoHeader = makeShared<TransportPseudoHeader>();
    pseudoHeader->setSrcAddress(ipv4->getSrcAddress());
    pseudoHeader->setDestAddress(ipv4->getDestAddress());
    pseudoHeader->setNetworkProtocolId(Protocol::ipv4.getId());
    pseudoHeader->setProtocolId(IP_PROT_TCP);
    pseudoHeader->setPacketLength(segmentLength);
    pseudoHeader->setChunkLength(B(12));

    // The header of the copy carries a zero checksum, and it is marked as computed so that it
    // can be serialized at all; a header the sender only declared correct refuses to
    // serialize. Neither change touches the frame on the wire.
    tcp->setChecksum(0);
    tcp->setChecksumMode(CHECKSUM_COMPUTED);

    MemoryOutputStream stream;
    Chunk::serialize(stream, pseudoHeader);
    Chunk::serialize(stream, tcp);
    if (data->getChunkLength() > b(0))
        Chunk::serialize(stream, data);
    return internetChecksum(stream.getData());
}

// The checksum that RFC 9293 defines for the segment in this IPv4 frame, built here byte by byte,
// not by the pseudo-header serializer and the checksum code of the model, so that a fault in
// either gives a different value. The value is the 16-bit ones' complement of the ones'
// complement sum of the 16-bit words of the pseudo header, the TCP header with a zero checksum
// field and the data; an odd last octet is padded with zeros on its right (rfc9293.txt:407-415).
// The pseudo header is 12 octets: the source and the destination address in network byte
// order, a zero octet, the protocol number from the IP header, and the TCP Length, the TCP
// header length plus the data length in octets (rfc9293.txt:417-448).
inline uint16_t expectedTcpChecksumIpv4(const Packet *frame)
{
    std::unique_ptr<Packet> copy(frame->dup());
    while (dynamicPtrCast<const Ipv4Header>(copy->peekAtFront<Chunk>()) == nullptr)
        copy->removeAtFront<Chunk>(copy->peekAtFront<Chunk>()->getChunkLength());
    auto ipv4 = copy->removeAtFront<Ipv4Header>();
    B segmentLength = ipv4->getTotalLengthField() - ipv4->getHeaderLength();
    auto tcp = copy->removeAtFront<TcpHeader>();
    const auto& data = copy->peekDataAt(B(0), segmentLength - tcp->getChunkLength(), Chunk::PF_ALLOW_EMPTY | Chunk::PF_ALLOW_INCORRECT);

    std::vector<uint8_t> bytes;
    for (const Ipv4Address& address : {ipv4->getSrcAddress(), ipv4->getDestAddress()})
        for (int shift = 24; shift >= 0; shift -= 8)
            bytes.push_back((address.getInt() >> shift) & 0xFF);
    uint32_t length = (uint32_t)segmentLength.get();
    bytes.insert(bytes.end(), {0, (uint8_t)ipv4->getProtocolId(), (uint8_t)((length >> 8) & 0xFF), (uint8_t)(length & 0xFF)});

    // The header of the copy carries a zero checksum, and it is marked as computed so that it
    // can be serialized at all. Neither change touches the frame on the wire.
    tcp->setChecksum(0);
    tcp->setChecksumMode(CHECKSUM_COMPUTED);
    MemoryOutputStream stream;
    Chunk::serialize(stream, tcp);
    if (data->getChunkLength() > b(0))
        Chunk::serialize(stream, data);
    const auto& segment = stream.getData();
    bytes.insert(bytes.end(), segment.begin(), segment.end());

    uint32_t sum = 0;
    for (size_t i = 0; i < bytes.size(); i += 2)
        sum += (bytes[i] << 8) | (i + 1 < bytes.size() ? bytes[i + 1] : 0);
    while (sum >> 16)
        sum = (sum & 0xFFFF) + (sum >> 16);
    return (uint16_t)~sum;
}

#ifdef INET_WITH_IPv6
// The checksum that RFC 9293 defines for the segment in this IPv6 frame: the one's complement of
// the one's complement sum (RFC 1071) over the pseudo header of RFC 8200 section 8.1, then the
// TCP header with a zero checksum field, then the data. The pseudo header is the source and the
// destination address (16 bytes each), the Upper-Layer Packet Length (32 bits), 24 zero bits and
// the Next Header value of TCP, 6 (rfc8200.txt:1473-1490); the length is the Payload Length of
// the IPv6 header less the extension headers (rfc8200.txt:1510-1519). The pseudo header and the
// sum are built here byte by byte, not by the serializer and the checksum code of the model,
// so that a wrong pseudo header of the model gives a different value.
inline uint16_t expectedTcpChecksumIpv6(const Packet *frame)
{
    std::unique_ptr<Packet> copy(frame->dup());
    while (dynamicPtrCast<const Ipv6Header>(copy->peekAtFront<Chunk>()) == nullptr)
        copy->removeAtFront<Chunk>(copy->peekAtFront<Chunk>()->getChunkLength());
    auto ipv6 = copy->removeAtFront<Ipv6Header>();
    B segmentLength = ipv6->getPayloadLength();
    while (dynamicPtrCast<const TcpHeader>(copy->peekAtFront<Chunk>()) == nullptr) {
        B extensionLength = copy->peekAtFront<Chunk>()->getChunkLength();
        segmentLength -= extensionLength;
        copy->removeAtFront<Chunk>(extensionLength);
    }
    auto tcp = copy->removeAtFront<TcpHeader>();
    const auto& data = copy->peekDataAt(B(0), segmentLength - tcp->getChunkLength(), Chunk::PF_ALLOW_EMPTY | Chunk::PF_ALLOW_INCORRECT);

    std::vector<uint8_t> bytes;
    for (const Ipv6Address& address : {ipv6->getSrcAddress(), ipv6->getDestAddress()})
        for (int i = 0; i < 4; i++)
            for (int shift = 24; shift >= 0; shift -= 8)
                bytes.push_back((address.words()[i] >> shift) & 0xFF);
    uint32_t length = (uint32_t)segmentLength.get();
    for (int shift = 24; shift >= 0; shift -= 8)
        bytes.push_back((length >> shift) & 0xFF);
    bytes.insert(bytes.end(), {0, 0, 0, 6});

    // The header of the copy carries a zero checksum, and it is marked as computed so that it
    // can be serialized at all. Neither change touches the frame on the wire.
    tcp->setChecksum(0);
    tcp->setChecksumMode(CHECKSUM_COMPUTED);
    MemoryOutputStream stream;
    Chunk::serialize(stream, tcp);
    if (data->getChunkLength() > b(0))
        Chunk::serialize(stream, data);
    const auto& segment = stream.getData();
    bytes.insert(bytes.end(), segment.begin(), segment.end());

    uint32_t sum = 0;
    for (size_t i = 0; i < bytes.size(); i += 2)
        sum += (bytes[i] << 8) | (i + 1 < bytes.size() ? bytes[i + 1] : 0);
    while (sum >> 16)
        sum = (sum & 0xFFFF) + (sum >> 16);
    return (uint16_t)~sum;
}
#endif

// The checksum field of the TCP header of a frame, as it stands.
inline uint16_t tcpChecksumField(const Packet *frame)
{
    std::unique_ptr<Packet> copy(frame->dup());
    while (true) {
        const auto& front = copy->peekAtFront<Chunk>();
        if (dynamicPtrCast<const TcpHeader>(front) != nullptr)
            break;
        copy->removeAtFront<Chunk>(front->getChunkLength());
    }
    return copy->peekAtFront<TcpHeader>()->getChecksum();
}

// Rewrites a field of the TCP header and computes the checksum of the segment again, so that
// the change is the only thing the receiver can object to.
inline void rewriteTcpHeader(Packet *frame, std::function<void(TcpHeader&)> fn)
{
    rewriteHeader<TcpHeader>(frame, [&](TcpHeader& header) { fn(header); });
    uint16_t checksum = expectedTcpChecksum(frame);
    rewriteHeader<TcpHeader>(frame, [checksum](TcpHeader& header) {
        header.setChecksum(checksum);
        header.setChecksumMode(CHECKSUM_COMPUTED);
    });
}

// Replaces the checksum of the TCP header with a value that is wrong for the segment, and
// changes nothing else.
inline void corruptTcpChecksum(Packet *frame)
{
    rewriteHeader<TcpHeader>(frame, [](TcpHeader& header) {
        header.setChecksum(static_cast<uint16_t>(~header.getChecksum()));
    });
}

// The sequence number of the TCP header of a frame.
inline uint32_t tcpSequenceNumberOf(const Packet *frame)
{
    std::unique_ptr<Packet> copy(frame->dup());
    while (true) {
        const auto& front = copy->peekAtFront<Chunk>();
        if (dynamicPtrCast<const TcpHeader>(front) != nullptr)
            break;
        copy->removeAtFront<Chunk>(front->getChunkLength());
    }
    return copy->peekAtFront<TcpHeader>()->getSequenceNo();
}

// Turns the segment into a reset that carries the given sequence number and no data. The
// length fields of both headers follow, so that the frame stays a well-formed datagram. Only
// the data of the segment is removed: what follows it in the frame is the trailer of the
// link layer, which must stay where it is.
inline void makeReset(Packet *frame, uint32_t sequenceNumber)
{
    const auto& ipv4 = ipv4HeaderOf(frame);
    B segmentLength = ipv4->getTotalLengthField() - ipv4->getHeaderLength();

    std::vector<Ptr<Chunk>> prefix;
    while (true) {
        const auto& front = frame->peekAtFront<Chunk>();
        if (dynamicPtrCast<const TcpHeader>(front) != nullptr)
            break;
        prefix.push_back(frame->removeAtFront<Chunk>(front->getChunkLength()));
    }
    auto header = frame->removeAtFront<TcpHeader>();
    B dataLength = segmentLength - header->getChunkLength();
    if (dataLength > B(0))
        frame->removeAtFront<Chunk>(dataLength);
    header->setRstBit(true);
    header->setSynBit(false);
    header->setFinBit(false);
    header->setPshBit(false);
    header->setSequenceNo(sequenceNumber);
    B tcpHeaderLength = header->getChunkLength();
    frame->insertAtFront(header);
    for (auto it = prefix.rbegin(); it != prefix.rend(); ++it)
        frame->insertAtFront(*it);
    rewriteIpv4Header(frame, [tcpHeaderLength](Ipv4Header& h) {
        h.setTotalLengthField(h.getHeaderLength() + tcpHeaderLength);
    });
    uint16_t checksum = expectedTcpChecksum(frame);
    rewriteHeader<TcpHeader>(frame, [checksum](TcpHeader& h) {
        h.setChecksum(checksum);
        h.setChecksumMode(CHECKSUM_COMPUTED);
    });
}

// Removes the data of the segment, and keeps its header, so that the receiver gets an ACK
// without data. The total length of the IPv4 header follows, and both checksums are computed
// again; the trailer of the link layer stays where it is.
inline void removeTcpData(Packet *frame)
{
    const auto& ipv4 = ipv4HeaderOf(frame);
    B segmentLength = ipv4->getTotalLengthField() - ipv4->getHeaderLength();

    std::vector<Ptr<Chunk>> prefix;
    while (true) {
        const auto& front = frame->peekAtFront<Chunk>();
        if (dynamicPtrCast<const TcpHeader>(front) != nullptr)
            break;
        prefix.push_back(frame->removeAtFront<Chunk>(front->getChunkLength()));
    }
    auto header = frame->removeAtFront<TcpHeader>();
    B dataLength = segmentLength - header->getChunkLength();
    if (dataLength > B(0))
        frame->removeAtFront<Chunk>(dataLength);
    B tcpHeaderLength = header->getChunkLength();
    frame->insertAtFront(header);
    for (auto it = prefix.rbegin(); it != prefix.rend(); ++it)
        frame->insertAtFront(*it);
    rewriteIpv4Header(frame, [tcpHeaderLength](Ipv4Header& h) {
        h.setTotalLengthField(h.getHeaderLength() + tcpHeaderLength);
    });
    uint16_t checksum = expectedTcpChecksum(frame);
    rewriteHeader<TcpHeader>(frame, [checksum](TcpHeader& h) {
        h.setChecksum(checksum);
        h.setChecksumMode(CHECKSUM_COMPUTED);
    });
}

// The data length of a TCP segment, in octets: the IPv4 total length less the two header
// lengths. All three are byte-unit fields, so the subtraction is ordinary arithmetic. The
// packet must carry its IPv4 header, so this reads a frame at an interface and not a segment
// at the TCP module.
inline double tcpSegmentDataLength(const Packet *packet)
{
    return evalPacketField(packet, "ipv4.totalLengthField").doubleValueInUnit("B")
         - evalPacketField(packet, "ipv4.headerLength").doubleValueInUnit("B")
         - evalPacketField(packet, "tcp.headerLength").doubleValueInUnit("B");
}

// The TCP header of a frame or of a segment, whatever chunks come in front of it.
inline Ptr<const TcpHeader> tcpHeaderOf(const Packet *packet)
{
    std::unique_ptr<Packet> copy(packet->dup());
    while (true) {
        const auto& front = copy->peekAtFront<Chunk>();
        if (dynamicPtrCast<const TcpHeader>(front) != nullptr)
            return copy->peekAtFront<TcpHeader>();
        copy->removeAtFront<Chunk>(front->getChunkLength());
    }
}

// The TCP header that an ICMPv4 error quotes, as the TCP of the host reads it. The error
// carries "the internet header plus the first 64 bits of the original datagram's data"
// (RFC 792), so only the ports and the sequence number of the quoted header are known. The
// packet is a frame or a datagram that carries the ICMP error, at the host that gets it.
inline Ptr<const TcpHeader> quotedTcpHeaderOf(const Packet *packet)
{
    std::unique_ptr<Packet> copy(packet->dup());
    while (dynamicPtrCast<const IcmpHeader>(copy->peekAtFront<Chunk>()) == nullptr)
        copy->removeAtFront<Chunk>(copy->peekAtFront<Chunk>()->getChunkLength());
    copy->popAtFront<IcmpHeader>();
    copy->popAtFront<Ipv4Header>();
    return copy->peekAtFront<TcpHeader>(b(-1), Chunk::PF_ALLOW_INCOMPLETE);
}

#ifdef INET_WITH_IPv6
// The TCP header that an ICMPv6 error quotes, as the TCP of the host reads it. The error
// carries "as much of invoking packet as possible without the ICMPv6 packet exceeding the
// minimum IPv6 MTU" (RFC 4443 section 3), so the quoted header of a SYN is whole. The packet is
// a frame or a datagram that carries the ICMPv6 error, at the host that gets it.
inline Ptr<const TcpHeader> quotedTcpHeaderOfIcmpv6(const Packet *packet)
{
    std::unique_ptr<Packet> copy(packet->dup());
    while (dynamicPtrCast<const Icmpv6Header>(copy->peekAtFront<Chunk>()) == nullptr)
        copy->removeAtFront<Chunk>(copy->peekAtFront<Chunk>()->getChunkLength());
    copy->popAtFront<Icmpv6Header>();
    copy->popAtFront<Ipv6Header>();
    return copy->peekAtFront<TcpHeader>(b(-1), Chunk::PF_ALLOW_INCOMPLETE);
}
#endif

// The value of the MSS option of a segment (RFC 9293 section 3.2), or 0 when it has none.
inline uint32_t tcpMssOptionOf(const Packet *packet)
{
    const auto& header = tcpHeaderOf(packet);
    for (size_t i = 0; i < header->getHeaderOptionArraySize(); i++)
        if (auto mss = dynamic_cast<const inet::tcp::TcpOptionMaxSegmentSize *>(header->getHeaderOption(i)))
            return mss->getMaxSegmentSize();
    return 0;
}

// The number of options of a kind in a segment: inet::tcp::TCPOPTION_NO_OPERATION,
// TCPOPTION_SACK_PERMITTED, TCPOPTION_TIMESTAMP, ...
inline int tcpOptionCount(const Packet *packet, int kind)
{
    const auto& header = tcpHeaderOf(packet);
    int count = 0;
    for (size_t i = 0; i < header->getHeaderOptionArraySize(); i++)
        if (header->getHeaderOption(i)->getKind() == kind)
            count++;
    return count;
}

// The shift count of the Window Scale option of a segment (RFC 7323 section 2.2), or -1 when
// it has none.
inline int tcpWindowScaleOptionOf(const Packet *packet)
{
    const auto& header = tcpHeaderOf(packet);
    for (size_t i = 0; i < header->getHeaderOptionArraySize(); i++)
        if (auto option = dynamic_cast<const inet::tcp::TcpOptionWindowScale *>(header->getHeaderOption(i)))
            return option->getWindowScale();
    return -1;
}

// True if the first SACK block of the segment is a D-SACK block (RFC 2883 section 4): a block
// that reports data below the cumulative acknowledgment, or a part of the second block.
inline bool hasDsackBlock(const Packet *packet)
{
    const auto& header = tcpHeaderOf(packet);
    for (size_t i = 0; i < header->getHeaderOptionArraySize(); i++) {
        auto sack = dynamic_cast<const inet::tcp::TcpOptionSack *>(header->getHeaderOption(i));
        if (sack == nullptr || sack->getSackItemArraySize() == 0)
            continue;
        const auto& first = sack->getSackItem(0);
        if (inet::tcp::seqLE(first.getEnd(), header->getAckNo()))
            return true;
        if (sack->getSackItemArraySize() > 1) {
            const auto& second = sack->getSackItem(1);
            return inet::tcp::seqGE(first.getStart(), second.getStart()) && inet::tcp::seqLE(first.getEnd(), second.getEnd());
        }
        return false;
    }
    return false;
}

// True if one SACK block of the segment (RFC 2018 section 3: the left edge is the first
// sequence number of the block, the right edge the sequence number after its last byte)
// covers the sequence numbers from start up to end, end excluded.
inline bool hasSackBlockCovering(const Packet *packet, uint32_t start, uint32_t end)
{
    const auto& header = tcpHeaderOf(packet);
    for (size_t i = 0; i < header->getHeaderOptionArraySize(); i++)
        if (auto sack = dynamic_cast<const inet::tcp::TcpOptionSack *>(header->getHeaderOption(i)))
            for (size_t j = 0; j < sack->getSackItemArraySize(); j++) {
                const auto& block = sack->getSackItem(j);
                if (inet::tcp::seqLE(block.getStart(), start) && inet::tcp::seqGE(block.getEnd(), end))
                    return true;
            }
    return false;
}

// Replaces the first option of a kind (inet::tcp::TCPOPTION_SACK, TCPOPTION_TCP_FASTOPEN, ...)
// with NOP options of the same length, so that the receiver learns nothing from it; the
// lengths of the headers stay the same. A segment without such an option stays as it is.
inline void hideTcpOption(Packet *frame, int kind)
{
    rewriteTcpHeader(frame, [kind](TcpHeader& header) {
        for (size_t i = 0; i < header.getHeaderOptionArraySize(); i++) {
            auto option = header.getHeaderOption(i);
            if (option->getKind() != kind)
                continue;
            int length = option->getLength();
            header.eraseHeaderOption(i);
            for (int j = 0; j < length; j++)
                header.insertHeaderOption(i, new inet::tcp::TcpOptionNop());
            return;
        }
    });
}

// The cookie of the Fast Open option of a segment (RFC 7413 section 4.1.1), in hexadecimal: ""
// for a cookie request, and "-" when the segment has no such option. With exp, the
// experimental option (kind 254, RFC 7413 appendix A), else kind 34.
inline std::string tcpFastOpenCookieOf(const Packet *packet, bool exp = false)
{
    const auto& header = tcpHeaderOf(packet);
    for (size_t i = 0; i < header->getHeaderOptionArraySize(); i++) {
        auto option = header->getHeaderOption(i);
        std::vector<uint8_t> cookie;
        if (auto fastOpen = dynamic_cast<const inet::tcp::TcpOptionTcpFastOpen *>(option); fastOpen && !exp)
            for (size_t k = 0; k < fastOpen->getCookieArraySize(); k++)
                cookie.push_back(fastOpen->getCookie(k));
        else if (auto fastOpenExp = dynamic_cast<const inet::tcp::TcpOptionTcpFastOpenExp *>(option); fastOpenExp && exp)
            for (size_t k = 0; k < fastOpenExp->getCookieArraySize(); k++)
                cookie.push_back(fastOpenExp->getCookie(k));
        else
            continue;
        std::string hex;
        for (uint8_t byte : cookie)
            hex += opp_stringf("%02x", byte);
        return hex;
    }
    return "-";
}

// Changes the first byte of the cookie of the Fast Open option (kind 34) of a segment, as a
// forged cookie would carry it. A segment without a cookie stays as it is.
inline void forgeFastOpenCookie(Packet *frame)
{
    rewriteTcpHeader(frame, [](TcpHeader& header) {
        for (size_t i = 0; i < header.getHeaderOptionArraySize(); i++)
            if (auto option = dynamic_cast<inet::tcp::TcpOptionTcpFastOpen *>(header.getHeaderOptionForUpdate(i)))
                if (option->getCookieArraySize() > 0)
                    option->setCookie(0, option->getCookie(0) ^ 0xff);
    });
}

// Adds delta to the TSval of the Timestamps option of the segment (RFC 7323 section 3.2), as a
// forged or a late segment would carry it. A segment without the option stays as it is.
inline void addToTsval(Packet *frame, uint32_t delta)
{
    rewriteTcpHeader(frame, [delta](TcpHeader& header) {
        for (size_t i = 0; i < header.getHeaderOptionArraySize(); i++)
            if (auto option = dynamic_cast<inet::tcp::TcpOptionTimestamp *>(header.getHeaderOptionForUpdate(i)))
                option->setSenderTimestamp(option->getSenderTimestamp() + delta);
    });
}

// The octets that the options of a segment occupy, counted from the options themselves and
// padded to a whole number of 32-bit words (RFC 9293 section 3.1). The header length field of
// a correct segment is 20 octets more than this.
inline double tcpOptionsLength(const Packet *packet)
{
    const auto& header = tcpHeaderOf(packet);
    unsigned int length = 0;
    for (size_t i = 0; i < header->getHeaderOptionArraySize(); i++)
        length += header->getHeaderOption(i)->getLength();
    return (length + 3) / 4 * 4;
}

// True when the packet matches a PacketFilter expression; an expression that does not apply
// to the packet is a non-match, never an error.
inline bool matchesExpression(const Packet *packet, const char *expression)
{
    PacketFilter filter;
    filter.setExpression(expression);
    try {
        return filter.matches(packet);
    }
    catch (const std::exception&) {
        return false;
    }
}

} // namespace protocoltest
} // namespace inet

#endif
