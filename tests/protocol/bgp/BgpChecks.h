//
// Helpers for the BGP-4 standards tests: read the BGP messages from the octets of the TCP payload on
// the wire, and turn a rule into an assertion that reports what a message held
// (doc/project/evidence/protocol/bgp/checks.md).
//
// How a message is read. BGP runs over TCP, so one message can cross segments, and one segment can
// carry several messages. The helpers serialize the payload of each TCP segment that a router sends,
// put the octets of each connection in the order of their sequence numbers, and cut the stream into
// messages by the Length field of the header (RFC 4271 §4.1). A segment that the sender sends again
// adds nothing. The message fields are decoded by the formats of RFC 4271 §4, RFC 4760 and RFC 5492,
// so a field that the serializer writes in the wrong place fails a check, and a field that a chunk
// holds but the wire does not carry never passes one.
//
// How a rule for every message is checked. A guard calls a collector of the test, which records the
// first violation of each observation with the values that it found, and never matches. The last
// step prints every violation and then judges the observations in order, so that the report of a
// failure holds every observation that failed.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_PROTOCOLTEST_BGPCHECKS_H
#define __INET_PROTOCOLTEST_BGPCHECKS_H

#include <algorithm>
#include <cstdint>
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
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#include "inet/networklayer/ipv6/Ipv6Header.h"
#include "inet/transportlayer/tcp_common/TcpHeader_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"

namespace inet {
namespace protocoltest {

// Message types (RFC 4271 §4.1), path attribute type codes (§4.3, §5, RFC 4760), optional parameter
// and capability codes (RFC 5492, RFC 4760 §8, RFC 6793).
const int BGP_OPEN = 1, BGP_UPDATE = 2, BGP_NOTIFICATION = 3, BGP_KEEPALIVE = 4;
const int ATTR_ORIGIN = 1, ATTR_AS_PATH = 2, ATTR_NEXT_HOP = 3, ATTR_MED = 4, ATTR_LOCAL_PREF = 5,
          ATTR_ATOMIC_AGGREGATE = 6, ATTR_AGGREGATOR = 7, ATTR_MP_REACH = 14, ATTR_MP_UNREACH = 15, ATTR_AS4_PATH = 17;
const int ATTR_FLAG_OPTIONAL = 0x80, ATTR_FLAG_TRANSITIVE = 0x40, ATTR_FLAG_PARTIAL = 0x20, ATTR_FLAG_EXTENDED = 0x10;
const int PARAM_CAPABILITIES = 2;
const int CAP_MULTIPROTOCOL = 1, CAP_FOUR_OCTET_AS = 65;
const int AS_SET = 1, AS_SEQUENCE = 2;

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

// ------------------------------------------------------------------ the IPv4 and TCP headers

inline Ptr<const Ipv4Header> ipOf(const Packet *p) { return firstChunk<Ipv4Header>(p); }
inline Ptr<const tcp::TcpHeader> tcpOf(const Packet *p) { return firstChunk<tcp::TcpHeader>(p); }
inline Ptr<const UdpHeader> udpOf(const Packet *p) { return firstChunk<UdpHeader>(p); }
inline Ptr<const Ipv6Header> ip6Of(const Packet *p) { return firstChunk<Ipv6Header>(p); }
// The IP addresses and the TTL or Hop Limit of a packet, for IPv4 and IPv6.
inline L3Address ipSrc(const Packet *p) { if (auto h = ipOf(p)) return h->getSrcAddress(); if (auto h = ip6Of(p)) return h->getSrcAddress(); return L3Address(); }
inline L3Address ipDst(const Packet *p) { if (auto h = ipOf(p)) return h->getDestAddress(); if (auto h = ip6Of(p)) return h->getDestAddress(); return L3Address(); }
inline int ipTtl(const Packet *p) { if (auto h = ipOf(p)) return h->getTimeToLive(); if (auto h = ip6Of(p)) return h->getHopLimit(); return -1; }

// The name of a TCP connection, in the direction of the segment: "src:port>dst:port".
inline std::string connOf(const Packet *p)
{
    auto t = tcpOf(p);
    if (!t)
        return "";
    return ipSrc(p).str() + ":" + num(t->getSrcPort()) + ">" + ipDst(p).str() + ":" + num(t->getDestPort());
}

// The octets of the TCP payload of a segment: the chunks after the TCP header, up to the length that
// the IP header gives. The chunks of the link layer after the payload (padding, FCS) stay out.
inline std::vector<uint8_t> payloadOf(const Packet *p)
{
    std::vector<uint8_t> out;
    auto ip = ipOf(p);
    auto ip6 = ip6Of(p);
    auto t = tcpOf(p);
    if ((!ip && !ip6) || !t)
        return out;
    long want = ip ? (long)B(ip->getTotalLengthField()).get() - (long)B(ip->getHeaderLength()).get() - (long)B(t->getHeaderLength()).get()
                   : 40 + (long)ip6->getPayloadLength().get() - (long)B(ip6->getChunkLength()).get() - (long)B(t->getHeaderLength()).get();
    bool after = false;
    for (auto& c : chunksOf(p)) {
        if ((long)out.size() >= want)
            break;
        if (dynamicPtrCast<const tcp::TcpHeader>(c)) {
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

// ------------------------------------------------------------------ the messages

struct Prefix
{
    uint32_t address = 0;
    int length = 0;
    bool operator<(const Prefix& o) const { return address != o.address ? address < o.address : length < o.length; }
    bool operator==(const Prefix& o) const { return address == o.address && length == o.length; }
};
inline std::string str(const Prefix& x) { return addr(x.address) + "/" + num(x.length); }

struct Attribute
{
    int flags = 0, type = 0;
    size_t offset = 0;     // of the flags octet, in the message
    std::vector<uint8_t> value;
};

struct Capability
{
    int code = 0;
    std::vector<uint8_t> value;
};

struct BgpMsg
{
    double time = 0;              // the time of the segment that completed the message
    int sender = -1;              // the collector index of the interface that sent it
    std::string conn;
    L3Address src, dst;
    int srcPort = 0, dstPort = 0;
    std::vector<uint8_t> octets;  // the whole message, header included
    int type = 0;
    uint32_t length = 0;
};

inline bool markerOk(const BgpMsg& m) { for (int i = 0; i < 16; i++) if (u8(m.octets, i) != 0xFF) return false; return m.octets.size() >= 19; }

// OPEN (RFC 4271 §4.2)
inline int openVersion(const BgpMsg& m) { return u8(m.octets, 19); }
inline uint32_t openMyAs(const BgpMsg& m) { return u16(m.octets, 20); }
inline uint32_t openHoldTime(const BgpMsg& m) { return u16(m.octets, 22); }
inline uint32_t openBgpId(const BgpMsg& m) { return u32(m.octets, 24); }
inline uint32_t openOptLength(const BgpMsg& m) { return u8(m.octets, 28); }
// The Optional Parameters, as (type, value); false when the lengths do not add up.
inline bool openParams(const BgpMsg& m, std::vector<std::pair<int, std::vector<uint8_t>>>& out)
{
    size_t i = 29, end = 29 + openOptLength(m);
    while (i + 2 <= end) {
        int type = u8(m.octets, i), len = u8(m.octets, i + 1);
        if (i + 2 + len > end)
            return false;
        out.push_back({type, std::vector<uint8_t>(m.octets.begin() + i + 2, m.octets.begin() + i + 2 + len)});
        i += 2 + len;
    }
    return i == end && end == m.octets.size();
}
// The capabilities of every Capabilities Optional Parameter (RFC 5492 §4).
inline std::vector<Capability> openCapabilities(const BgpMsg& m)
{
    std::vector<Capability> out;
    std::vector<std::pair<int, std::vector<uint8_t>>> params;
    openParams(m, params);
    for (auto& p : params) {
        if (p.first != PARAM_CAPABILITIES)
            continue;
        size_t i = 0;
        while (i + 2 <= p.second.size()) {
            Capability c;
            c.code = u8(p.second, i);
            int len = u8(p.second, i + 1);
            c.value.assign(p.second.begin() + std::min(p.second.size(), i + 2), p.second.begin() + std::min(p.second.size(), i + 2 + len));
            out.push_back(c);
            i += 2 + len;
        }
    }
    return out;
}

// UPDATE (RFC 4271 §4.3)
inline std::vector<Prefix> prefixesAt(const std::vector<uint8_t>& o, size_t from, size_t to, bool *ok = nullptr)
{
    std::vector<Prefix> out;
    size_t i = from;
    bool good = true;
    while (i < to) {
        Prefix x;
        x.length = u8(o, i);
        size_t n = (x.length + 7) / 8;
        if (x.length > 32 || i + 1 + n > to) {
            good = false;
            break;
        }
        for (size_t k = 0; k < 4; k++)
            x.address = (x.address << 8) | (k < n ? u8(o, i + 1 + k) : 0);
        out.push_back(x);
        i += 1 + n;
    }
    if (ok)
        *ok = good && i == to;
    return out;
}
inline uint32_t withdrawnLength(const BgpMsg& m) { return u16(m.octets, 19); }
inline uint32_t attributesLength(const BgpMsg& m) { return u16(m.octets, 21 + withdrawnLength(m)); }
inline std::vector<Prefix> withdrawnRoutes(const BgpMsg& m) { return prefixesAt(m.octets, 21, 21 + withdrawnLength(m)); }
inline size_t attributesStart(const BgpMsg& m) { return 23 + withdrawnLength(m); }
inline std::vector<Attribute> attributes(const BgpMsg& m, bool *ok = nullptr)
{
    std::vector<Attribute> out;
    size_t i = attributesStart(m), end = i + attributesLength(m);
    bool good = end <= m.octets.size();
    while (good && i + 3 <= end) {
        Attribute a;
        a.offset = i;
        a.flags = u8(m.octets, i);
        a.type = u8(m.octets, i + 1);
        bool ext = a.flags & ATTR_FLAG_EXTENDED;
        size_t len = ext ? u16(m.octets, i + 2) : u8(m.octets, i + 2);
        size_t start = i + (ext ? 4 : 3);
        if (start + len > end) {
            good = false;
            break;
        }
        a.value.assign(m.octets.begin() + start, m.octets.begin() + start + len);
        out.push_back(a);
        i = start + len;
    }
    if (ok)
        *ok = good && i == end;
    return out;
}
inline const Attribute *attribute(const std::vector<Attribute>& v, int type) { for (auto& a : v) if (a.type == type) return &a; return nullptr; }
inline std::vector<Prefix> nlri(const BgpMsg& m, bool *ok = nullptr) { return prefixesAt(m.octets, attributesStart(m) + attributesLength(m), m.octets.size(), ok); }
inline bool hasRoutes(const BgpMsg& m) { return m.type == BGP_UPDATE && !nlri(m).empty(); }
// The AS_PATH of an UPDATE: its segments as (type, AS numbers), with two-octet AS numbers.
inline std::vector<std::pair<int, std::vector<uint32_t>>> asPathSegments(const Attribute& a, int asSize = 2)
{
    std::vector<std::pair<int, std::vector<uint32_t>>> out;
    size_t i = 0;
    while (i + 2 <= a.value.size()) {
        int type = u8(a.value, i), n = u8(a.value, i + 1);
        std::vector<uint32_t> as;
        for (int k = 0; k < n; k++)
            as.push_back(asSize == 4 ? u32(a.value, i + 2 + 4 * k) : u16(a.value, i + 2 + 2 * k));
        out.push_back({type, as});
        i += 2 + asSize * n;
    }
    return out;
}
inline std::vector<uint32_t> asSequence(const BgpMsg& m)
{
    std::vector<uint32_t> out;
    auto attrs = attributes(m);
    if (auto a = attribute(attrs, ATTR_AS_PATH))
        for (auto& s : asPathSegments(*a))
            out.insert(out.end(), s.second.begin(), s.second.end());
    return out;
}
inline uint32_t nextHop(const BgpMsg& m) { auto attrs = attributes(m); auto a = attribute(attrs, ATTR_NEXT_HOP); return a && a->value.size() == 4 ? u32(a->value, 0) : 0; }
inline int origin(const BgpMsg& m) { auto attrs = attributes(m); auto a = attribute(attrs, ATTR_ORIGIN); return a && a->value.size() == 1 ? (int)u8(a->value, 0) : -1; }
inline long localPref(const BgpMsg& m) { auto attrs = attributes(m); auto a = attribute(attrs, ATTR_LOCAL_PREF); return a && a->value.size() == 4 ? (long)u32(a->value, 0) : -1; }

// MP_REACH_NLRI and MP_UNREACH_NLRI (RFC 4760 §3, §4), with IPv6 prefixes of up to 128 bits.
struct MpPrefix { Ipv6Address address; int length = 0; };
inline std::string str(const MpPrefix& x) { return x.address.str() + "/" + num(x.length); }
struct MpAttr
{
    int afi = 0, safi = 0, reserved = -1;
    std::vector<uint8_t> nextHop;
    std::vector<MpPrefix> prefixes;
    bool ok = false;
};
inline std::vector<MpPrefix> mpPrefixesAt(const std::vector<uint8_t>& o, size_t i, bool& ok)
{
    std::vector<MpPrefix> out;
    ok = true;
    while (i < o.size()) {
        MpPrefix x;
        x.length = u8(o, i);
        size_t n = (x.length + 7) / 8;
        if (x.length > 128 || i + 1 + n > o.size()) {
            ok = false;
            break;
        }
        uint32_t w[4] = { 0, 0, 0, 0 };
        for (size_t k = 0; k < n; k++)
            w[k / 4] |= u8(o, i + 1 + k) << (24 - 8 * (k % 4));
        x.address = Ipv6Address(w[0], w[1], w[2], w[3]);
        out.push_back(x);
        i += 1 + n;
    }
    return out;
}
inline MpAttr mpReach(const Attribute& a)
{
    MpAttr r;
    const auto& v = a.value;
    if (v.size() < 5)
        return r;
    r.afi = u16(v, 0);
    r.safi = u8(v, 2);
    size_t nhl = u8(v, 3);
    if (4 + nhl + 1 > v.size())
        return r;
    r.nextHop.assign(v.begin() + 4, v.begin() + 4 + nhl);
    r.reserved = u8(v, 4 + nhl);
    r.prefixes = mpPrefixesAt(v, 5 + nhl, r.ok);
    return r;
}
inline MpAttr mpUnreach(const Attribute& a)
{
    MpAttr r;
    const auto& v = a.value;
    if (v.size() < 3)
        return r;
    r.afi = u16(v, 0);
    r.safi = u8(v, 2);
    r.prefixes = mpPrefixesAt(v, 3, r.ok);
    return r;
}
inline Ipv6Address ipv6At(const std::vector<uint8_t>& o, size_t i) { return Ipv6Address(u32(o, i), u32(o, i + 4), u32(o, i + 8), u32(o, i + 12)); }

// NOTIFICATION (RFC 4271 §4.5)
inline int notificationCode(const BgpMsg& m) { return u8(m.octets, 19); }
inline int notificationSubcode(const BgpMsg& m) { return u8(m.octets, 20); }

inline std::string typeName(int t)
{
    switch (t) {
        case BGP_OPEN: return "OPEN";
        case BGP_UPDATE: return "UPDATE";
        case BGP_NOTIFICATION: return "NOTIFICATION";
        case BGP_KEEPALIVE: return "KEEPALIVE";
        default: return "type " + num(t);
    }
}
inline std::string prefixes(const std::vector<Prefix>& v) { std::string s; for (auto& x : v) s += (s.empty() ? "" : ",") + str(x); return "{" + s + "}"; }
inline std::string asList(const std::vector<uint32_t>& v) { std::string s; for (auto x : v) s += (s.empty() ? "" : " ") + num(x); return "(" + s + ")"; }

// A one-line description of a message, for the exploration and for the reports.
inline std::string describe(const BgpMsg& m)
{
    std::ostringstream s;
    s << typeName(m.type) << " len=" << m.length << " " << m.conn;
    if (m.type == BGP_OPEN) {
        s << " ver=" << openVersion(m) << " as=" << openMyAs(m) << " hold=" << openHoldTime(m) << " id=" << addr(openBgpId(m)) << " optlen=" << openOptLength(m) << " caps=";
        for (auto& c : openCapabilities(m))
            s << c.code << "/" << c.value.size() << ",";
    }
    else if (m.type == BGP_UPDATE) {
        s << " withdrawn=" << prefixes(withdrawnRoutes(m)) << " attrs=";
        for (auto& a : attributes(m)) {
            s << "[t" << a.type << " f" << hex(a.flags) << " l" << a.value.size();
            if (a.type == ATTR_ORIGIN) s << " " << u8(a.value, 0);
            if (a.type == ATTR_AS_PATH) for (auto& g : asPathSegments(a)) s << " seg" << g.first << asList(g.second);
            if (a.type == ATTR_NEXT_HOP) s << " " << addr(u32(a.value, 0));
            if (a.type == ATTR_LOCAL_PREF || a.type == ATTR_MED) s << " " << u32(a.value, 0);
            if (a.type == ATTR_MP_REACH || a.type == ATTR_MP_UNREACH) {
                auto r = a.type == ATTR_MP_REACH ? mpReach(a) : mpUnreach(a);
                s << " afi=" << r.afi << " safi=" << r.safi << " ok=" << r.ok;
                if (a.type == ATTR_MP_REACH) {
                    s << " nh=" << r.nextHop.size() << ":" << (r.nextHop.size() >= 16 ? ipv6At(r.nextHop, 0).str() : std::string("?"));
                    if (r.nextHop.size() == 32) s << "," << ipv6At(r.nextHop, 16).str();
                    s << " res=" << r.reserved;
                }
                for (auto& x : r.prefixes) s << " " << str(x);
            }
            s << "]";
        }
        s << " nlri=" << prefixes(nlri(m));
    }
    else if (m.type == BGP_NOTIFICATION)
        s << " code=" << notificationCode(m) << " sub=" << notificationSubcode(m);
    return s.str();
}

// ------------------------------------------------------------------ the streams

struct Stream
{
    bool known = false;               // the SYN was seen
    uint32_t next = 0;                // the sequence number of the next octet of the stream
    std::map<uint32_t, std::vector<uint8_t>> early;  // segments after a gap, by sequence number
    std::vector<uint8_t> buffer;      // the octets in order that no complete message holds yet
};

inline std::map<std::string, Stream>& streams() { static std::map<std::string, Stream> s; return s; }
inline std::set<long>& seenPackets() { static std::set<long> s; return s; }

// The TCP segments that the routers sent: the time, the sender, the connection and the flags.
struct Segment { double time; int sender; std::string conn; bool syn, fin, rst, ack; size_t payload; };
inline std::vector<Segment>& segments() { static std::vector<Segment> s; return s; }

// Feed a frame that a router sends: return the BGP messages that this segment completes. A frame is
// fed once; a second call with the same packet returns nothing.
inline std::vector<BgpMsg> bgpMessagesOf(const Packet *p, int sender)
{
    std::vector<BgpMsg> out;
    auto t = tcpOf(p);
    if (!t || !seenPackets().insert(p->getId()).second)
        return out;
    auto data = payloadOf(p);
    std::string conn = connOf(p);
    segments().push_back({simTime().dbl(), sender, conn, t->getSynBit(), t->getFinBit(), t->getRstBit(), t->getAckBit(), data.size()});
    Stream& st = streams()[conn];
    if (t->getSynBit()) {
        st = Stream();
        st.known = true;
        st.next = t->getSequenceNo() + 1;
        return out;
    }
    if (!st.known || data.empty())
        return out;
    uint32_t seq = t->getSequenceNo();
    if ((int32_t)(seq - st.next) > 0) {
        st.early[seq] = data;
        return out;
    }
    auto add = [&](uint32_t s, const std::vector<uint8_t>& d) {
        uint32_t skip = st.next - s;
        if (skip < d.size()) {
            st.buffer.insert(st.buffer.end(), d.begin() + skip, d.end());
            st.next = s + d.size();
        }
    };
    add(seq, data);
    for (auto it = st.early.begin(); it != st.early.end() && (int32_t)(it->first - st.next) <= 0; it = st.early.erase(it))
        add(it->first, it->second);
    while (st.buffer.size() >= 19) {
        uint32_t len = u16(st.buffer, 16);
        if (len < 19 || st.buffer.size() < len)
            break;
        BgpMsg m;
        m.time = simTime().dbl();
        m.sender = sender;
        m.conn = conn;
        m.src = ipSrc(p);
        m.dst = ipDst(p);
        m.srcPort = t->getSrcPort();
        m.dstPort = t->getDestPort();
        m.octets.assign(st.buffer.begin(), st.buffer.begin() + len);
        m.type = u8(m.octets, 18);
        m.length = len;
        st.buffer.erase(st.buffer.begin(), st.buffer.begin() + len);
        out.push_back(m);
    }
    return out;
}

// Every message that the collectors have seen, in the order of the run.
inline std::vector<BgpMsg>& messages() { static std::vector<BgpMsg> v; return v; }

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

// A counter by name.
inline std::map<std::string, long>& counters()
{
    static std::map<std::string, long> c;
    return c;
}

} // namespace protocoltest
} // namespace inet

#endif
