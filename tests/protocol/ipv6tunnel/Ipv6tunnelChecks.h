//
// Helpers for the IPv6 tunnel standards tests: read the IPv6 headers of a frame from the octets
// on the wire, find the original packet and its flow, read an ICMPv6 message and the packet that
// it carries, and turn a rule into an assertion that reports what the frame held
// (doc/project/evidence/protocol/ipv6tunnel/checks.md).
//
// How a header is read. The checks read the fields of an IPv6 header "from its octets, in the
// order of transmission" (checks.md, "Rules every check obeys"). The helpers serialize each
// Ipv6Header chunk and decode its 40 octets, so a field that the serializer writes in the wrong
// place fails a check, and a field that a chunk holds but the wire does not carry never passes
// one. The headers of a frame are counted from the outside: header 0 is the tunnel header of a
// tunnel packet, header 1 the header of the original packet.
//
// How one datagram is compared on two links. Each datagram of a flow carries its sequence number
// in its payload. A guard on the first link records a value by flow and sequence number, and
// never matches; a guard or a step on the second link reads the record.
//
// How an assertion reports. A failing assertion throws with a sentence that names the rule and
// the value it found; the tester prints it as "the predicate raised: ...".
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_PROTOCOLTEST_IPV6TUNNELCHECKS_H
#define __INET_PROTOCOLTEST_IPV6TUNNELCHECKS_H

#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "PacketEvent.h"
#include "inet/applications/base/ApplicationPacket_m.h"
#include "inet/common/MemoryOutputStream.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/SequenceChunk.h"
#include "inet/common/packet/chunk/SliceChunk.h"
#include "inet/networklayer/icmpv6/Icmpv6Header_m.h"
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#include "inet/networklayer/ipv6/Ipv6ExtensionHeaders_m.h"
#include "inet/networklayer/ipv6/Ipv6Header_m.h"
#include "inet/transportlayer/common/L4PortTag_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"

namespace inet {
namespace protocoltest {

const int NH_HOP_BY_HOP = 0;
const int NH_IPV4 = 4;
const int NH_UDP = 17;
const int NH_IPV6 = 41;
const int NH_FRAGMENT = 44;
const int NH_ICMPV6 = 58;
const int NH_DESTINATION_OPTIONS = 60;
const int IPV6_MINIMUM_LINK_MTU = 1280;

inline std::string num(double v) { std::ostringstream s; s << v; return s.str(); }

// For an assertion: true, or a throw that names the rule and what the frame held.
inline bool require(bool holds, const std::string& what)
{
    if (!holds)
        throw std::runtime_error(what);
    return true;
}

// The chunks of a frame in order, with nested sequences flattened. A slice at offset 0 is
// opened, so the headers at the start of a first fragment are visible; a slice at a later
// offset stays closed.
inline void flattenInto(const Ptr<const Chunk>& chunk, std::vector<Ptr<const Chunk>>& out)
{
    if (auto s = dynamicPtrCast<const SequenceChunk>(chunk)) {
        for (auto& e : s->getChunks())
            flattenInto(e, out);
    }
    else if (auto sl = dynamicPtrCast<const SliceChunk>(chunk)) {
        out.push_back(chunk);
        if (sl->getOffset() == b(0))
            flattenInto(sl->getChunk(), out);
    }
    else
        out.push_back(chunk);
}

inline std::vector<Ptr<const Chunk>> chunksOf(const Packet *p)
{
    std::vector<Ptr<const Chunk>> out;
    if (p != nullptr && p->getTotalLength() > b(0))
        flattenInto(p->peekAll(), out);
    return out;
}

template<typename T>
std::vector<Ptr<const T>> chunksOfType(const Packet *p)
{
    std::vector<Ptr<const T>> out;
    for (auto& c : chunksOf(p))
        if (auto t = dynamicPtrCast<const T>(c))
            out.push_back(t);
    return out;
}

template<typename T>
Ptr<const T> firstChunk(const Packet *p)
{
    for (auto& c : chunksOf(p))
        if (auto t = dynamicPtrCast<const T>(c))
            return t;
    return nullptr;
}

inline std::string chunkNames(const Packet *p)
{
    std::ostringstream o;
    bool first = true;
    for (auto& c : chunksOf(p)) {
        o << (first ? "" : ", ") << c->getClassName();
        first = false;
    }
    return o.str();
}

// ------------------------------------------------------------------ IPv6 headers on the wire

// One IPv6 header, decoded from its 40 octets (RFC 8200 §3).
struct Ip6Wire
{
    bool ok = false;
    int version = -1, trafficClass = -1, flowLabel = -1, payloadLength = -1, nextHeader = -1, hopLimit = -1;
    Ipv6Address src, dst;
};

inline Ip6Wire decodeIpv6(const Ptr<const Ipv6Header>& h)
{
    Ip6Wire w;
    if (h == nullptr)
        return w;
    MemoryOutputStream stream;
    Chunk::serialize(stream, h);
    const auto& o = stream.getData();
    if (o.size() < 40)
        return w;
    w.ok = true;
    w.version = o[0] >> 4;
    w.trafficClass = ((o[0] & 0x0f) << 4) | (o[1] >> 4);
    w.flowLabel = ((o[1] & 0x0f) << 16) | (o[2] << 8) | o[3];
    w.payloadLength = (o[4] << 8) | o[5];
    w.nextHeader = o[6];
    w.hopLimit = o[7];
    uint32_t a[4], d[4];
    for (int i = 0; i < 4; i++) {
        a[i] = (uint32_t(o[8 + 4 * i]) << 24) | (uint32_t(o[9 + 4 * i]) << 16) | (uint32_t(o[10 + 4 * i]) << 8) | o[11 + 4 * i];
        d[i] = (uint32_t(o[24 + 4 * i]) << 24) | (uint32_t(o[25 + 4 * i]) << 16) | (uint32_t(o[26 + 4 * i]) << 8) | o[27 + 4 * i];
    }
    w.src = Ipv6Address(a[0], a[1], a[2], a[3]);
    w.dst = Ipv6Address(d[0], d[1], d[2], d[3]);
    return w;
}

// The IPv6 headers of a frame, outermost first.
inline std::vector<Ptr<const Ipv6Header>> ipv6HeadersOf(const Packet *p) { return chunksOfType<Ipv6Header>(p); }

inline int ipv6HeaderCount(const Packet *p) { return (int)ipv6HeadersOf(p).size(); }

// Header k of the frame, from the outside: 0 is the tunnel header, 1 the original header.
inline Ip6Wire ip6(const Packet *p, int k)
{
    auto hs = ipv6HeadersOf(p);
    return k < (int)hs.size() ? decodeIpv6(hs[k]) : Ip6Wire();
}

inline bool hasAddress(const Ip6Wire& w, const char *src, const char *dst)
{
    return w.ok && w.src == Ipv6Address(src) && w.dst == Ipv6Address(dst);
}

// A tunnel packet from the entry point to the exit point: its outermost header names them.
inline bool isTunnelPacket(const Packet *p, const char *entry, const char *exit)
{
    return ipv6HeaderCount(p) >= 2 && hasAddress(ip6(p, 0), entry, exit);
}

// A tunnel packet: at least two IPv6 headers, the tunnel header first.
inline bool isTunneled(const Packet *p) { return ipv6HeaderCount(p) >= 2; }

inline std::string fields(const Ip6Wire& w)
{
    if (!w.ok)
        return "no IPv6 header";
    std::ostringstream o;
    o << "version " << w.version << ", traffic class " << w.trafficClass << ", flow label " << w.flowLabel
      << ", payload length " << w.payloadLength << ", next header " << w.nextHeader << ", hop limit " << w.hopLimit
      << ", " << w.src.str() << " -> " << w.dst.str();
    return o.str();
}

// The octets of a chunk on the wire.
inline int wireLength(const Ptr<const Chunk>& c) { return (int)B(c->getChunkLength()).get(); }

// The chunks of a frame in order, with nested sequences flattened and slices closed: the
// chunks that the frame carries on the wire, one after the other.
inline void flattenWireInto(const Ptr<const Chunk>& chunk, std::vector<Ptr<const Chunk>>& out)
{
    if (auto s = dynamicPtrCast<const SequenceChunk>(chunk)) {
        for (auto& e : s->getChunks())
            flattenWireInto(e, out);
    }
    else
        out.push_back(chunk);
}

// The length of the IPv6 packet that header k starts: the octets of the frame from header k on,
// without the Ethernet FCS. -1 when header k is not a chunk of the frame itself (for example an
// original header inside the slice of a fragment).
inline int ipv6PacketLength(const Packet *p, int k)
{
    auto hs = ipv6HeadersOf(p);
    if (p == nullptr || k >= (int)hs.size())
        return -1;
    std::vector<Ptr<const Chunk>> wire;
    if (p->getTotalLength() > b(0))
        flattenWireInto(p->peekAll(), wire);
    int total = 0;
    bool counting = false;
    for (auto& c : wire) {
        if (c == hs[k])
            counting = true;
        if (!counting)
            continue;
        if (std::string(c->getClassName()).find("EthernetFcs") != std::string::npos)
            continue;
        total += wireLength(c);
    }
    return counting ? total : -1;
}

// The extension headers that follow IPv6 header k, before the next IPv6 header or the
// transport header.
inline std::vector<Ptr<const Ipv6ExtensionHeader>> extensionHeadersAfter(const Packet *p, int k)
{
    std::vector<Ptr<const Ipv6ExtensionHeader>> out;
    auto hs = ipv6HeadersOf(p);
    if (k >= (int)hs.size())
        return out;
    bool after = false;
    for (auto& c : chunksOf(p)) {
        if (c == hs[k]) { after = true; continue; }
        if (!after)
            continue;
        if (auto e = dynamicPtrCast<const Ipv6ExtensionHeader>(c))
            out.push_back(e);
        else
            break;
    }
    return out;
}

inline Ptr<const Ipv6FragmentHeader> fragmentHeaderOf(const Packet *p) { return firstChunk<Ipv6FragmentHeader>(p); }

// A fragment of the IPv6 packet that header k starts: a Fragment header directly after header k.
inline bool isFragmentAfter(const Packet *p, int k)
{
    auto e = extensionHeadersAfter(p, k);
    return !e.empty() && dynamicPtrCast<const Ipv6FragmentHeader>(e[0]) != nullptr;
}

// The octets of the Destination Options header that follows IPv6 header k, or none.
inline std::vector<uint8_t> destinationOptionsAfter(const Packet *p, int k)
{
    for (auto& e : extensionHeadersAfter(p, k)) {
        if (auto d = dynamicPtrCast<const Ipv6DestinationOptionsHeader>(e)) {
            try {
                MemoryOutputStream stream;
                Chunk::serialize(stream, d);
                return stream.getData();
            }
            catch (std::exception& ex) {
                return {};
            }
        }
    }
    return {};
}

inline std::string octetsText(const std::vector<uint8_t>& o)
{
    if (o.empty())
        return "no Destination Options header";
    std::ostringstream s;
    for (size_t i = 0; i < o.size(); i++)
        s << (i ? ", " : "") << (int)o[i];
    return s.str();
}

// The Tun Encap Lim of the Tunnel Encapsulation Limit option (type 4, length 1) in the
// Destination Options header after IPv6 header k, or -1 (RFC 2473 §4.1.1).
inline int encapsulationLimitAfter(const Packet *p, int k)
{
    auto o = destinationOptionsAfter(p, k);
    size_t i = 2;
    while (i < o.size()) {
        if (o[i] == 0) { i++; continue; }
        if (i + 1 >= o.size())
            break;
        int type = o[i], len = o[i + 1];
        if (type == 4 && len == 1 && i + 2 < o.size())
            return o[i + 2];
        i += 2 + len;
    }
    return -1;
}

// ------------------------------------------------------------------ the original packet and its flow

// The flow of a datagram: the destination port of its UDP header, or -1.
inline int flowOf(const Packet *p)
{
    auto u = firstChunk<UdpHeader>(p);
    return u == nullptr ? -1 : u->getDestPort();
}

// The sequence number that the application wrote into the payload, or -1.
inline long seqOf(const Packet *p)
{
    auto a = firstChunk<ApplicationPacket>(p);
    return a == nullptr ? -1 : a->getSequenceNumber();
}

inline Ptr<const Icmpv6Header> icmpv6Of(const Packet *p);

// A frame that carries a datagram of the flow: its UDP header has the port, and it is not an
// ICMPv6 message about such a datagram.
inline bool carries(const Packet *p, int port) { return flowOf(p) == port && icmpv6Of(p) == nullptr; }

// A record of one value for each datagram of a flow, by the name of a link.
inline std::map<std::string, std::map<std::pair<int, long>, int>>& records()
{
    static std::map<std::string, std::map<std::pair<int, long>, int>> r;
    return r;
}

// Records the value and returns false, so that a guard that records never matches.
inline bool record(const char *link, const Packet *p, int value)
{
    records()[link][{flowOf(p), seqOf(p)}] = value;
    return false;
}

inline int recorded(const char *link, const Packet *p)
{
    auto& r = records()[link];
    auto it = r.find({flowOf(p), seqOf(p)});
    return it == r.end() ? -1000 : it->second;
}

// The host delivers a datagram to the application on this port.
inline int deliveredPort(const Packet *p)
{
    if (p == nullptr)
        return -1;
    auto tag = p->findTag<L4PortInd>();
    return tag == nullptr ? -1 : tag->getDestPort();
}

// ------------------------------------------------------------------ ICMPv6

inline Ptr<const Icmpv6Header> icmpv6Of(const Packet *p) { return firstChunk<Icmpv6Header>(p); }

// An ICMPv6 error message (type below 128) that the frame carries, or nullptr.
inline Ptr<const Icmpv6Header> icmpv6ErrorOf(const Packet *p)
{
    auto h = icmpv6Of(p);
    return (h != nullptr && h->getType() < 128) ? h : nullptr;
}

inline bool isIcmpv6(const Packet *p, int type) { auto h = icmpv6Of(p); return h != nullptr && h->getType() == type; }

inline int icmpv6Code(const Packet *p)
{
    auto h = icmpv6Of(p);
    if (auto m = dynamicPtrCast<const Icmpv6DestUnreachableMsg>(h)) return m->getCode();
    if (auto m = dynamicPtrCast<const Icmpv6TimeExceededMsg>(h)) return m->getCode();
    if (auto m = dynamicPtrCast<const Icmpv6ParamProblemMsg>(h)) return m->getCode();
    if (dynamicPtrCast<const Icmpv6PacketTooBigMsg>(h)) return dynamicPtrCast<const Icmpv6PacketTooBigMsg>(h)->getCode();
    return -1;
}

inline long icmpv6Mtu(const Packet *p)
{
    auto m = dynamicPtrCast<const Icmpv6PacketTooBigMsg>(icmpv6Of(p));
    return m == nullptr ? -1 : (long)m->getMTU();
}

inline long icmpv6Pointer(const Packet *p)
{
    auto m = dynamicPtrCast<const Icmpv6ParamProblemMsg>(icmpv6Of(p));
    return m == nullptr ? -1 : (long)m->getPointer();
}

// The IPv6 headers of the packet that an ICMPv6 message carries: the headers after the ICMPv6
// header, outermost first.
inline std::vector<Ip6Wire> invokingHeaders(const Packet *p)
{
    std::vector<Ip6Wire> out;
    bool after = false;
    for (auto& c : chunksOf(p)) {
        if (dynamicPtrCast<const Icmpv6Header>(c)) { after = true; continue; }
        if (!after)
            continue;
        if (auto h = dynamicPtrCast<const Ipv6Header>(c))
            out.push_back(decodeIpv6(h));
    }
    return out;
}

inline std::string invokingDescription(const Packet *p)
{
    std::ostringstream o;
    auto hs = invokingHeaders(p);
    o << hs.size() << " IPv6 header(s)";
    for (auto& h : hs)
        o << " [" << h.src.str() << " -> " << h.dst.str() << "]";
    return o.str();
}

} // namespace protocoltest
} // namespace inet

#endif
