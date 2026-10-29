//
// Helpers for the OSPFv2 standards tests: read an OSPFv2 packet and its LSAs from their octets on
// the wire, compute the two checksums of RFC 2328, and turn a rule into an assertion that reports
// what the packet held (doc/project/evidence/protocol/ospfv2/checks.md).
//
// How a packet is read. The checks read the fields of a packet "from its octets, in the order of
// transmission". The helpers serialize the OSPFv2 chunk of a frame and decode the packet header,
// the body of each packet type and each LSA by the formats of RFC 2328 Appendix A, so a field that
// the serializer writes in the wrong place fails a check, and a field that a chunk holds but the
// wire does not carry never passes one.
//
// How a rule for every packet is checked. A guard calls a collector of the test, which records the
// first violation of each observation with the values that it found, and never matches. The last
// step prints every violation and then judges the observations in order, so that the report of a
// failure holds every observation that failed.
//
// How an assertion reports. A failing assertion throws with a sentence that names the rule and the
// value it found; the tester prints it as "the predicate raised: ...".
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_PROTOCOLTEST_OSPFV2CHECKS_H
#define __INET_PROTOCOLTEST_OSPFV2CHECKS_H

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
#include "inet/routing/ospfv2/Ospfv2Packet_m.h"

namespace inet {
namespace protocoltest {

// Packet types (RFC 2328 A.3.1) and LS types (A.4.1).
const int OSPF_HELLO = 1, OSPF_DD = 2, OSPF_LSR = 3, OSPF_LSU = 4, OSPF_LSACK = 5;
const int LSA_ROUTER = 1, LSA_NETWORK = 2, LSA_SUMMARY_NET = 3, LSA_SUMMARY_ASBR = 4, LSA_EXTERNAL = 5;
// The flags of a Database Description packet (A.3.3) and the link types of a Router-LSA (A.4.2).
const int DD_I = 4, DD_M = 2, DD_MS = 1;
const int LINK_P2P = 1, LINK_TRANSIT = 2, LINK_STUB = 3, LINK_VIRTUAL = 4;

inline std::string num(double v) { std::ostringstream s; s << v; return s.str(); }

// For an assertion: true, or a throw that names the rule and what the packet held.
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

template<typename T>
Ptr<const T> firstChunk(const Packet *p)
{
    if (p == nullptr || p->getTotalLength() == b(0))
        return nullptr;
    std::vector<Ptr<const Chunk>> out;
    flattenInto(p->peekAll(), out);
    for (auto& c : out)
        if (auto t = dynamicPtrCast<const T>(c))
            return t;
    return nullptr;
}

// ------------------------------------------------------------------ octets

inline uint32_t u8(const std::vector<uint8_t>& o, size_t i) { return i < o.size() ? o[i] : 0; }
inline uint32_t u16(const std::vector<uint8_t>& o, size_t i) { return (u8(o, i) << 8) | u8(o, i + 1); }
inline uint32_t u32(const std::vector<uint8_t>& o, size_t i) { return (u16(o, i) << 16) | u16(o, i + 2); }
inline std::string addr(uint32_t a) { return Ipv4Address(a).str(false); }

// ------------------------------------------------------------------ the IPv4 header

inline Ptr<const Ipv4Header> ipOf(const Packet *p) { return firstChunk<Ipv4Header>(p); }
inline Ipv4Address ipSrc(const Packet *p) { auto h = ipOf(p); return h ? h->getSrcAddress() : Ipv4Address(); }
inline Ipv4Address ipDst(const Packet *p) { auto h = ipOf(p); return h ? h->getDestAddress() : Ipv4Address(); }
inline int ipTtl(const Packet *p) { auto h = ipOf(p); return h ? h->getTimeToLive() : -1; }
inline int ipProtocol(const Packet *p) { auto h = ipOf(p); return h ? h->getProtocolId() : -1; }
inline int ipTos(const Packet *p) { auto h = ipOf(p); return h ? h->getTypeOfService() : -1; }
inline bool ipDstIs(const Packet *p, const char *a) { return ipDst(p) == Ipv4Address(a); }

// ------------------------------------------------------------------ one LSA on the wire

// An LSA: its 20-octet header (A.4.1) and, in a Link State Update, its body. `octets` holds the
// whole LSA as the packet carries it; for a header in a Database Description or a Link State
// Acknowledgment packet, the 20 octets of the header only.
struct LsaWire
{
    int age = 0, options = 0, type = 0, checksum = 0, length = 0;
    uint32_t id = 0, adv = 0, seq = 0;
    size_t offset = 0;              // of the LSA in the OSPF packet
    std::vector<uint8_t> octets;
};

inline LsaWire lsaAt(const std::vector<uint8_t>& o, size_t i, bool whole)
{
    LsaWire l;
    l.offset = i;
    l.age = u16(o, i);
    l.options = u8(o, i + 2);
    l.type = u8(o, i + 3);
    l.id = u32(o, i + 4);
    l.adv = u32(o, i + 8);
    l.seq = u32(o, i + 12);
    l.checksum = u16(o, i + 16);
    l.length = u16(o, i + 18);
    size_t n = whole ? l.length : 20;
    size_t end = std::min(o.size(), i + n);
    l.octets.assign(o.begin() + std::min(i, o.size()), o.begin() + end);
    return l;
}

// The Fletcher checksum of RFC 2328 §12.1.7, over the LSA without the LS age: a correct one gives
// the sums 0 and 0 (RFC 905 Annex B).
inline bool lsaChecksumOk(const LsaWire& l)
{
    if ((int)l.octets.size() < l.length || l.length < 20)
        return false;
    uint32_t c0 = 0, c1 = 0;
    for (int i = 2; i < l.length; i++) {
        c0 = (c0 + l.octets[i]) % 255;
        c1 = (c1 + c0) % 255;
    }
    return c0 == 0 && c1 == 0 && l.checksum != 0;
}

inline std::string lsaName(const LsaWire& l)
{
    static const char *names[] = { "?", "Router-LSA", "Network-LSA", "Summary-LSA (IP network)", "Summary-LSA (ASBR)", "AS-external-LSA" };
    return (l.type >= 1 && l.type <= 5 ? std::string(names[l.type]) : "LSA of type " + num(l.type)) + " " + addr(l.id) + " of " + addr(l.adv);
}

// A Router-LSA (A.4.2): the flags V, E and B, and its links.
struct RouterLink
{
    uint32_t id = 0, data = 0;
    int type = 0, tosCount = 0, metric = 0;
};

inline int routerLsaFlags(const LsaWire& l) { return u8(l.octets, 20); }
inline std::vector<RouterLink> routerLinks(const LsaWire& l)
{
    std::vector<RouterLink> links;
    int n = u16(l.octets, 22);
    size_t i = 24;
    for (int k = 0; k < n && i + 12 <= l.octets.size(); k++) {
        RouterLink r;
        r.id = u32(l.octets, i);
        r.data = u32(l.octets, i + 4);
        r.type = u8(l.octets, i + 8);
        r.tosCount = u8(l.octets, i + 9);
        r.metric = u16(l.octets, i + 10);
        links.push_back(r);
        i += 12 + 4 * r.tosCount;
    }
    return links;
}
inline int routerLinkCount(const LsaWire& l) { return u16(l.octets, 22); }

// A Network-LSA (A.4.3): the network mask and the attached routers.
inline uint32_t networkLsaMask(const LsaWire& l) { return u32(l.octets, 20); }
inline std::vector<uint32_t> networkLsaRouters(const LsaWire& l)
{
    std::vector<uint32_t> r;
    for (size_t i = 24; i + 4 <= l.octets.size(); i += 4)
        r.push_back(u32(l.octets, i));
    return r;
}

// ------------------------------------------------------------------ one OSPFv2 packet on the wire

struct OspfWire
{
    bool ok = false;
    int version = 0, type = 0, length = 0, checksum = 0, auType = 0;
    uint32_t router = 0, area = 0;
    std::vector<uint8_t> octets;
};

inline OspfWire decodeOspf(const Ptr<const ospfv2::Ospfv2Packet>& h)
{
    OspfWire w;
    if (h == nullptr)
        return w;
    MemoryOutputStream stream;
    Chunk::serialize(stream, h);
    w.octets = stream.getData();
    const auto& o = w.octets;
    if (o.size() < 24)
        return w;
    w.ok = true;
    w.version = o[0];
    w.type = o[1];
    w.length = u16(o, 2);
    w.router = u32(o, 4);
    w.area = u32(o, 8);
    w.checksum = u16(o, 12);
    w.auType = u16(o, 14);
    return w;
}

inline OspfWire ospfOf(const Packet *p) { return decodeOspf(firstChunk<ospfv2::Ospfv2Packet>(p)); }
inline bool isOspf(const Packet *p) { return firstChunk<ospfv2::Ospfv2Packet>(p) != nullptr; }
inline bool isOspfType(const Packet *p, int type) { auto w = ospfOf(p); return w.ok && w.type == type; }

inline std::string packetName(int type)
{
    static const char *names[] = { "?", "Hello", "Database Description", "Link State Request", "Link State Update", "Link State Acknowledgment" };
    return type >= 1 && type <= 5 ? names[type] : "packet of type " + num(type);
}

// The checksum of the packet (A.3.1): the 16-bit one's complement of the one's complement sum of
// the packet, without the 64-bit Authentication field. A correct one gives the sum 0xFFFF.
inline bool packetChecksumOk(const OspfWire& w)
{
    const auto& o = w.octets;
    if (!w.ok || (int)o.size() < w.length)
        return false;
    uint32_t sum = 0;
    for (int i = 0; i + 1 < w.length; i += 2)
        if (i < 16 || i >= 24)
            sum += (o[i] << 8) | o[i + 1];
    if (w.length % 2)
        sum += o[w.length - 1] << 8;
    while (sum >> 16)
        sum = (sum & 0xFFFF) + (sum >> 16);
    return sum == 0xFFFF;
}

// Hello (A.3.2).
inline uint32_t helloMask(const OspfWire& w) { return u32(w.octets, 24); }
inline int helloInterval(const OspfWire& w) { return u16(w.octets, 28); }
inline int helloOptions(const OspfWire& w) { return u8(w.octets, 30); }
inline int helloPriority(const OspfWire& w) { return u8(w.octets, 31); }
inline uint32_t helloDeadInterval(const OspfWire& w) { return u32(w.octets, 32); }
inline uint32_t helloDr(const OspfWire& w) { return u32(w.octets, 36); }
inline uint32_t helloBdr(const OspfWire& w) { return u32(w.octets, 40); }
inline std::vector<uint32_t> helloNeighbors(const OspfWire& w)
{
    std::vector<uint32_t> n;
    for (int i = 44; i + 4 <= w.length && i + 4 <= (int)w.octets.size(); i += 4)
        n.push_back(u32(w.octets, i));
    return n;
}

// Database Description (A.3.3).
inline int ddMtu(const OspfWire& w) { return u16(w.octets, 24); }
inline int ddOptions(const OspfWire& w) { return u8(w.octets, 26); }
inline int ddFlags(const OspfWire& w) { return u8(w.octets, 27); }
inline uint32_t ddSeq(const OspfWire& w) { return u32(w.octets, 28); }
inline std::vector<LsaWire> lsaHeadersFrom(const OspfWire& w, size_t start)
{
    std::vector<LsaWire> h;
    for (size_t i = start; i + 20 <= (size_t)w.length && i + 20 <= w.octets.size(); i += 20)
        h.push_back(lsaAt(w.octets, i, false));
    return h;
}
inline std::vector<LsaWire> ddHeaders(const OspfWire& w) { return lsaHeadersFrom(w, 32); }

// Link State Request (A.3.4): LS type, Link State ID, Advertising Router, 12 octets each.
struct LsrEntry { uint32_t type = 0, id = 0, adv = 0; };
inline std::vector<LsrEntry> lsrEntries(const OspfWire& w)
{
    std::vector<LsrEntry> e;
    for (size_t i = 24; i + 12 <= (size_t)w.length && i + 12 <= w.octets.size(); i += 12)
        e.push_back({ u32(w.octets, i), u32(w.octets, i + 4), u32(w.octets, i + 8) });
    return e;
}

// Link State Update (A.3.5): the number of LSAs, then the LSAs, each by its length.
inline uint32_t lsuCount(const OspfWire& w) { return u32(w.octets, 24); }
inline std::vector<LsaWire> lsuLsas(const OspfWire& w)
{
    std::vector<LsaWire> l;
    size_t i = 28;
    for (uint32_t k = 0; k < lsuCount(w) && i + 20 <= w.octets.size(); k++) {
        auto a = lsaAt(w.octets, i, true);
        l.push_back(a);
        if (a.length < 20)
            break;
        i += a.length;
    }
    return l;
}

// Link State Acknowledgment (A.3.6).
inline std::vector<LsaWire> lsackHeaders(const OspfWire& w) { return lsaHeadersFrom(w, 24); }

// ------------------------------------------------------------------ collect, then judge

// True the first time that a guard or a step sees this packet, so that a collector that both a
// guard and a step call counts each packet once.
inline bool firstTime(const Packet *p)
{
    static std::set<long> done;
    return p != nullptr && done.insert(p->getId()).second;
}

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
