//
// Helpers for the RTP standards tests: read the RTP and RTCP packets from the octets of the UDP payload
// on the link, and turn a rule into an assertion that reports what a packet held
// (doc/project/evidence/protocol/rtp/checks.md).
//
// How a packet is read. The helpers serialize the payload of each UDP datagram that an end system
// sends, up to the length that the UDP header gives, and decode its fields by the formats of RFC 3550
// §5 and §6: the RTP header on the even port of the session, and each packet of a compound RTCP packet
// on the odd port. So a field that the serializer writes in the wrong place fails a check, and a field
// that a chunk holds but the link does not carry never passes one.
//
// How a rule for every message is checked. A guard calls a collector of the test, which records the
// first violation of each observation with the values that it found, and never matches. The last
// step prints every violation and then judges the observations in order, so that the report of a
// failure holds every observation that failed.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_PROTOCOLTEST_RTPCHECKS_H
#define __INET_PROTOCOLTEST_RTPCHECKS_H

#include <cstdint>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "PacketEvent.h"
#include "inet/common/MemoryOutputStream.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/SequenceChunk.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"

namespace inet {
namespace protocoltest {

// The RTCP packet types (RFC 3550 §6.1, §12.1) and the SDES item types (§6.5, §12.2).
const int RTCP_SR = 200, RTCP_RR = 201, RTCP_SDES = 202, RTCP_BYE = 203, RTCP_APP = 204;
const int SDES_END = 0, SDES_CNAME = 1;

inline std::string num(double v) { std::ostringstream s; s << v; return s.str(); }
inline std::string hex(uint32_t v) { std::ostringstream s; s << "0x" << std::hex << v; return s.str(); }

// For an assertion: true, or a throw that names the rule and what the message held.
inline bool require(bool holds, const std::string& what)
{
    if (!holds)
        throw std::runtime_error(what);
    return true;
}

inline void flattenInto(const Ptr<const Chunk>& chunk, std::vector<Ptr<const Chunk>>& out)
{
    if (auto s = dynamicPtrCast<const SequenceChunk>(chunk)) {
        for (auto& e : s->getChunks())
            flattenInto(e, out);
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
Ptr<const T> firstChunk(const Packet *p)
{
    for (auto& c : chunksOf(p))
        if (auto t = dynamicPtrCast<const T>(c))
            return t;
    return nullptr;
}

// ------------------------------------------------------------------ octets

inline uint32_t u8(const std::vector<uint8_t>& o, size_t i) { return i < o.size() ? o[i] : 0; }
inline uint32_t u16(const std::vector<uint8_t>& o, size_t i) { return (u8(o, i) << 8) | u8(o, i + 1); }
inline uint32_t u32(const std::vector<uint8_t>& o, size_t i) { return (u16(o, i) << 16) | u16(o, i + 2); }
inline std::string addr(uint32_t a) { return Ipv4Address(a).str(false); }
inline uint32_t ip(const char *a) { return Ipv4Address(a).getInt(); }

// ------------------------------------------------------------------ the IPv4 and UDP headers

inline Ptr<const Ipv4Header> ipOf(const Packet *p) { return firstChunk<Ipv4Header>(p); }
inline Ptr<const UdpHeader> udpOf(const Packet *p) { return firstChunk<UdpHeader>(p); }
// The addresses of a datagram: from its IPv4 header, or from the address request of the UDP layer
// when the IPv4 layer has not added the header yet.
inline uint32_t ipSrc(const Packet *p)
{
    if (auto h = ipOf(p))
        return h->getSrcAddress().getInt();
    auto r = p->findTag<L3AddressReq>();
    return r && r->getSrcAddress().getType() == L3Address::IPv4 ? r->getSrcAddress().toIpv4().getInt() : 0;
}
inline uint32_t ipDst(const Packet *p)
{
    if (auto h = ipOf(p))
        return h->getDestAddress().getInt();
    auto r = p->findTag<L3AddressReq>();
    return r && r->getDestAddress().getType() == L3Address::IPv4 ? r->getDestAddress().toIpv4().getInt() : 0;
}
inline int ipTtl(const Packet *p) { auto h = ipOf(p); return h ? h->getTimeToLive() : -1; }

// The octets of the UDP payload of a datagram: the chunks after the UDP header, up to the length that
// the UDP header gives. The chunks of the link layer after the payload stay out.
inline std::vector<uint8_t> payloadOf(const Packet *p)
{
    std::vector<uint8_t> out;
    auto u = udpOf(p);
    if (!u)
        return out;
    long want = (long)B(u->getTotalLengthField()).get() - 8;
    bool after = false;
    for (auto& c : chunksOf(p)) {
        if ((long)out.size() >= want)
            break;
        if (dynamicPtrCast<const UdpHeader>(c)) {
            after = true;
            continue;
        }
        if (!after || c->getChunkLength() == b(0))
            continue;
        MemoryOutputStream stream;
        Chunk::serialize(stream, c);
        out.insert(out.end(), stream.getData().begin(), stream.getData().end());
    }
    if ((long)out.size() > want)
        out.resize(std::max(0L, want));
    return out;
}

// ------------------------------------------------------------------ the packets

struct RtpMsg
{
    double time = 0;
    int sender = -1;             // the index of the end system in the mockup
    uint32_t src = 0, dst = 0;   // the IP addresses of the datagram
    int srcPort = 0, dstPort = 0;
    std::vector<uint8_t> o;      // the octets of the UDP payload
    bool rtcp() const { return dstPort % 2 == 1; }
};

// The RTP header (RFC 3550 §5.1)
inline int rtpV(const RtpMsg& m) { return u8(m.o, 0) >> 6; }
inline int rtpP(const RtpMsg& m) { return (u8(m.o, 0) >> 5) & 1; }
inline int rtpX(const RtpMsg& m) { return (u8(m.o, 0) >> 4) & 1; }
inline int rtpCC(const RtpMsg& m) { return u8(m.o, 0) & 15; }
inline int rtpM(const RtpMsg& m) { return u8(m.o, 1) >> 7; }
inline int rtpPT(const RtpMsg& m) { return u8(m.o, 1) & 127; }
inline uint32_t rtpSeq(const RtpMsg& m) { return u16(m.o, 2); }
inline uint32_t rtpTs(const RtpMsg& m) { return u32(m.o, 4); }
inline uint32_t rtpSsrc(const RtpMsg& m) { return u32(m.o, 8); }

// One packet of a compound RTCP packet (§6.1): its octets begin at off.
struct RtcpPart
{
    size_t off = 0;
    int v = 0, p = 0, count = 0, pt = 0;
    uint32_t length = 0;         // the length field: 32-bit words minus one
    size_t bytes() const { return 4 * (length + 1); }
};

inline std::vector<RtcpPart> parts(const RtpMsg& m)
{
    std::vector<RtcpPart> v;
    size_t off = 0;
    while (off + 4 <= m.o.size()) {
        RtcpPart r;
        r.off = off;
        r.v = u8(m.o, off) >> 6;
        r.p = (u8(m.o, off) >> 5) & 1;
        r.count = u8(m.o, off) & 31;
        r.pt = u8(m.o, off + 1);
        r.length = u16(m.o, off + 2);
        v.push_back(r);
        off += r.bytes();
    }
    return v;
}

// The sender information of an SR (§6.4.1) and a report block of an SR or an RR.
struct Block { uint32_t ssrc = 0, fractionLost = 0, cumulativeLost = 0, highestSeq = 0, jitter = 0, lsr = 0, dlsr = 0; };
inline uint32_t partSsrc(const RtpMsg& m, const RtcpPart& r) { return u32(m.o, r.off + 4); }
inline uint32_t srNtpMsw(const RtpMsg& m, const RtcpPart& r) { return u32(m.o, r.off + 8); }
inline uint32_t srNtpLsw(const RtpMsg& m, const RtcpPart& r) { return u32(m.o, r.off + 12); }
inline uint32_t srRtpTs(const RtpMsg& m, const RtcpPart& r) { return u32(m.o, r.off + 16); }
inline uint32_t srPackets(const RtpMsg& m, const RtcpPart& r) { return u32(m.o, r.off + 20); }
inline uint32_t srOctets(const RtpMsg& m, const RtcpPart& r) { return u32(m.o, r.off + 24); }
inline std::vector<Block> blocks(const RtpMsg& m, const RtcpPart& r)
{
    std::vector<Block> v;
    size_t at = r.off + (r.pt == RTCP_SR ? 28 : 8);
    for (int i = 0; i < r.count && at + 24 <= r.off + r.bytes(); i++, at += 24) {
        Block b;
        b.ssrc = u32(m.o, at);
        b.fractionLost = u8(m.o, at + 4);
        b.cumulativeLost = (u8(m.o, at + 5) << 16) | u16(m.o, at + 6);
        b.highestSeq = u32(m.o, at + 8);
        b.jitter = u32(m.o, at + 12);
        b.lsr = u32(m.o, at + 16);
        b.dlsr = u32(m.o, at + 20);
        v.push_back(b);
    }
    return v;
}

// The chunks of an SDES packet (§6.5): the SSRC and the items (type, text) of each, read to the end of
// the packet and not to its source count, so that a wrong count shows. A chunk starts at start, from
// the start of the packet; padZero is false when an octet after the null item is not null.
struct SdesItem { int type = 0; std::string text; };
struct SdesChunk { uint32_t ssrc = 0; std::vector<SdesItem> items; bool ended = false, padZero = true; size_t start = 0, octets = 0; };
inline std::vector<SdesChunk> chunks(const RtpMsg& m, const RtcpPart& r)
{
    std::vector<SdesChunk> v;
    size_t at = r.off + 4, end = std::min(r.off + r.bytes(), m.o.size());
    while (at + 4 <= end) {
        SdesChunk c;
        c.start = at - r.off;
        c.ssrc = u32(m.o, at);
        at += 4;
        while (at < end) {
            int type = u8(m.o, at);
            if (type == SDES_END) {
                c.ended = true;
                at++;
                break;
            }
            int len = u8(m.o, at + 1);
            SdesItem it;
            it.type = type;
            for (int k = 0; k < len && at + 2 + k < end; k++)
                it.text += (char)u8(m.o, at + 2 + k);
            c.items.push_back(it);
            at += 2 + len;
        }
        while ((at - r.off) % 4 != 0 && at < end) {
            c.padZero = c.padZero && u8(m.o, at) == 0;
            at++;
        }
        c.octets = at - r.off - c.start;
        v.push_back(c);
    }
    return v;
}

// The SSRCs and the reason of a BYE packet (§6.6).
inline std::vector<uint32_t> byeSsrcs(const RtpMsg& m, const RtcpPart& r)
{
    std::vector<uint32_t> v;
    for (int i = 0; i < r.count; i++)
        v.push_back(u32(m.o, r.off + 4 + 4 * i));
    return v;
}

inline std::string typeName(int pt)
{
    switch (pt) {
        case RTCP_SR: return "SR";
        case RTCP_RR: return "RR";
        case RTCP_SDES: return "SDES";
        case RTCP_BYE: return "BYE";
        case RTCP_APP: return "APP";
        default: return "type " + num(pt);
    }
}

inline std::string describe(const RtpMsg& m)
{
    std::ostringstream s;
    s << addr(m.src) << ":" << m.srcPort << ">" << addr(m.dst) << ":" << m.dstPort << " len=" << m.o.size() << " ";
    if (!m.rtcp()) {
        s << "RTP V=" << rtpV(m) << " P=" << rtpP(m) << " X=" << rtpX(m) << " CC=" << rtpCC(m) << " M=" << rtpM(m) << " PT=" << rtpPT(m)
          << " seq=" << rtpSeq(m) << " ts=" << rtpTs(m) << " ssrc=" << hex(rtpSsrc(m));
        return s.str();
    }
    s << "RTCP";
    for (auto& r : parts(m)) {
        s << " [" << typeName(r.pt) << " V=" << r.v << " P=" << r.p << " count=" << r.count << " length=" << r.length;
        if (r.pt == RTCP_SR || r.pt == RTCP_RR || r.pt == RTCP_SDES || r.pt == RTCP_BYE)
            s << " ssrc=" << hex(partSsrc(m, r));
        if (r.pt == RTCP_SR)
            s << " ntp=" << srNtpMsw(m, r) << "." << srNtpLsw(m, r) << " rtpts=" << srRtpTs(m, r) << " pkts=" << srPackets(m, r) << " octets=" << srOctets(m, r);
        if (r.pt == RTCP_SR || r.pt == RTCP_RR)
            for (auto& b : blocks(m, r))
                s << " {" << hex(b.ssrc) << " lost=" << b.fractionLost << "/" << b.cumulativeLost << " hseq=" << b.highestSeq << " jit=" << b.jitter << " lsr=" << b.lsr << " dlsr=" << b.dlsr << "}";
        if (r.pt == RTCP_SDES)
            for (auto& c : chunks(m, r)) {
                s << " {" << hex(c.ssrc);
                for (auto& it : c.items)
                    s << " " << it.type << ":" << it.text;
                s << (c.ended ? " end" : " noend") << " " << c.octets << "o}";
            }
        s << "]";
    }
    return s.str();
}

// The ports of the RTP session: RTP on the even port, RTCP on the odd port above it.
const int RTP_PORT = 5004, RTCP_PORT = 5005;

// Reads the RTP or RTCP packet of a UDP datagram of the session at end system k; false for any other
// packet.
inline bool readRtp(const Packet *p, int k, RtpMsg& m)
{
    auto u = udpOf(p);
    if (!u || (u->getDestPort() != RTP_PORT && u->getDestPort() != RTCP_PORT))
        return false;
    m.time = simTime().dbl();
    m.sender = k;
    m.src = ipSrc(p);
    m.dst = ipDst(p);
    m.srcPort = u->getSrcPort();
    m.dstPort = u->getDestPort();
    m.o = payloadOf(p);
    return true;
}

// Every RTP and RTCP packet that an end system sent, in the order of the sends.
inline std::vector<RtpMsg>& messages()
{
    static std::vector<RtpMsg> v;
    return v;
}

inline bool feedRtp(const Packet *p, int k)
{
    RtpMsg m;
    if (!readRtp(p, k, m))
        return false;
    messages().push_back(m);
    return true;
}

// Every RTP and RTCP packet that an end system received, in the order of the arrivals; sender holds the
// index of the receiver.
inline std::vector<RtpMsg>& arrivals()
{
    static std::vector<RtpMsg> v;
    return v;
}

inline bool feedArrival(const Packet *p, int k)
{
    RtpMsg m;
    if (!readRtp(p, k, m))
        return false;
    arrivals().push_back(m);
    return true;
}

inline std::vector<RtpMsg> rtpOf(int k)
{
    std::vector<RtpMsg> v;
    for (auto& m : messages())
        if (m.sender == k && !m.rtcp())
            v.push_back(m);
    return v;
}

inline std::vector<RtpMsg> rtcpOf(int k)
{
    std::vector<RtpMsg> v;
    for (auto& m : messages())
        if (m.sender == k && m.rtcp())
            v.push_back(m);
    return v;
}

// ------------------------------------------------------------------ violations

inline std::map<int, std::string>& violations()
{
    static std::map<int, std::string> v;
    return v;
}

inline bool collect(int observation, bool violated, const std::string& what)
{
    if (violated && !violations().count(observation))
        violations()[observation] = what;
    return false;
}

inline bool printViolations()
{
    for (auto& v : violations())
        std::cout << "VIOLATION observation " << v.first << ": " << v.second << std::endl;
    return true;
}

inline bool judge(int observation, const std::string& rule)
{
    auto it = violations().find(observation);
    return require(it == violations().end(), it == violations().end() ? std::string() : it->second + " (" + rule + ")");
}

} // namespace protocoltest
} // namespace inet

#endif
