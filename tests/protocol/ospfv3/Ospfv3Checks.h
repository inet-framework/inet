//
// Helpers for the OSPFv3 standards tests: read an OSPFv3 packet and its LSAs from their octets on
// the wire, compute the checksum of the packet with the IPv6 pseudo-header and the LS checksum, and
// turn a rule into an assertion that reports what the packet held
// (doc/project/evidence/protocol/ospfv3/checks.md).
//
// How a packet is read. The checks read the fields of a packet "from its octets, in the order of
// transmission". The helpers serialize the OSPFv3 chunk of a frame and decode the packet header,
// the body of each packet type and each LSA by the formats of RFC 5340 Appendix A, so a field that
// the serializer writes in the wrong place fails a check, and a field that a chunk holds but the
// wire does not carry never passes one.
//
// How a rule for every packet is checked. A guard calls a collector of the test, which records the
// first violation of each observation with the values that it found, and never matches. The last
// step prints every violation and then judges the observations in order, so that the report of a
// failure holds every observation that failed.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_PROTOCOLTEST_OSPFV3CHECKS_H
#define __INET_PROTOCOLTEST_OSPFV3CHECKS_H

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
#include "inet/networklayer/ipv6/Ipv6Header.h"
#include "inet/routing/ospfv3/Ospfv3Packet_m.h"

namespace inet {
namespace protocoltest {

// Packet types (RFC 5340 A.3.1) and LS types (A.4.2.1).
const int OSPF_HELLO = 1, OSPF_DD = 2, OSPF_LSR = 3, OSPF_LSU = 4, OSPF_LSACK = 5;
const int LSA_ROUTER = 0x2001, LSA_NETWORK = 0x2002, LSA_LINK = 0x0008, LSA_INTRA_AREA_PREFIX = 0x2009;
// The flags of a Database Description packet (A.3.3), the Options bits (A.2), the link types of a
// Router-LSA (A.4.3).
const int DD_I = 4, DD_M = 2, DD_MS = 1;
const int OPT_V6 = 0x01, OPT_E = 0x02, OPT_X = 0x04, OPT_N = 0x08, OPT_R = 0x10, OPT_DC = 0x20;
const int LINK_P2P = 1, LINK_TRANSIT = 2, LINK_VIRTUAL = 4;

inline std::string num(double v) { std::ostringstream s; s << v; return s.str(); }
inline std::string hex(uint32_t v) { std::ostringstream s; s << "0x" << std::hex << v; return s.str(); }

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
inline uint32_t u24(const std::vector<uint8_t>& o, size_t i) { return (u8(o, i) << 16) | u16(o, i + 1); }
inline uint32_t u32(const std::vector<uint8_t>& o, size_t i) { return (u16(o, i) << 16) | u16(o, i + 2); }
inline std::string rid(uint32_t a) { return Ipv4Address(a).str(false); }
inline Ipv6Address addr6(const std::vector<uint8_t>& o, size_t i) { return Ipv6Address(u32(o, i), u32(o, i + 4), u32(o, i + 8), u32(o, i + 12)); }

// ------------------------------------------------------------------ the IPv6 header

inline Ptr<const Ipv6Header> ipOf(const Packet *p) { return firstChunk<Ipv6Header>(p); }
inline Ipv6Address ipSrc(const Packet *p) { auto h = ipOf(p); return h ? h->getSrcAddress() : Ipv6Address(); }
inline Ipv6Address ipDst(const Packet *p) { auto h = ipOf(p); return h ? h->getDestAddress() : Ipv6Address(); }
inline int ipHopLimit(const Packet *p) { auto h = ipOf(p); return h ? h->getHopLimit() : -1; }
inline int ipNextHeader(const Packet *p) { auto h = ipOf(p); return h ? (int)h->getProtocolId() : -1; }
inline bool ipDstIs(const Packet *p, const char *a) { return ipDst(p) == Ipv6Address(a); }

// ------------------------------------------------------------------ one LSA on the wire

// An LSA: its 20-octet header (A.4.2) and, in a Link State Update, its body. `octets` holds the
// whole LSA as the packet carries it; for a header in a Database Description or a Link State
// Acknowledgment packet, the 20 octets of the header only.
struct LsaWire
{
    int age = 0, type = 0, checksum = 0, length = 0;
    uint32_t id = 0, adv = 0, seq = 0;
    std::vector<uint8_t> octets;
};

inline LsaWire lsaAt(const std::vector<uint8_t>& o, size_t i, bool whole)
{
    LsaWire l;
    l.age = u16(o, i);
    l.type = u16(o, i + 2);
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
    std::string n = l.type == LSA_ROUTER ? "Router-LSA" : l.type == LSA_NETWORK ? "Network-LSA" : l.type == LSA_LINK ? "Link-LSA" : l.type == LSA_INTRA_AREA_PREFIX ? "Intra-Area-Prefix-LSA" : "LSA of type " + hex(l.type);
    return n + " " + num(l.id) + " of " + rid(l.adv);
}

// A Router-LSA (A.4.3): the flags, the Options and the link descriptions of 16 octets.
struct RouterLink
{
    int type = 0, metric = 0;
    uint32_t ifId = 0, nbrIfId = 0, nbrRid = 0;
};

inline int routerLsaFlags(const LsaWire& l) { return u8(l.octets, 20); }
inline uint32_t routerLsaOptions(const LsaWire& l) { return u24(l.octets, 21); }
inline std::vector<RouterLink> routerLinks(const LsaWire& l)
{
    std::vector<RouterLink> links;
    for (size_t i = 24; i + 16 <= l.octets.size() && (int)(i + 16) <= l.length; i += 16) {
        RouterLink r;
        r.type = u8(l.octets, i);
        r.metric = u16(l.octets, i + 2);
        r.ifId = u32(l.octets, i + 4);
        r.nbrIfId = u32(l.octets, i + 8);
        r.nbrRid = u32(l.octets, i + 12);
        links.push_back(r);
    }
    return links;
}

// A Network-LSA (A.4.4): a reserved octet, the Options, the attached routers.
inline uint32_t networkLsaOptions(const LsaWire& l) { return u24(l.octets, 21); }
inline std::vector<uint32_t> networkLsaRouters(const LsaWire& l)
{
    std::vector<uint32_t> r;
    for (size_t i = 24; i + 4 <= l.octets.size() && (int)(i + 4) <= l.length; i += 4)
        r.push_back(u32(l.octets, i));
    return r;
}

// A prefix (A.4.1): PrefixLength, PrefixOptions, a 16-bit field, the Address Prefix in 32-bit words.
struct Prefix
{
    int length = 0, options = 0, field = 0;
    Ipv6Address prefix;
    size_t words = 0;
};

inline std::vector<Prefix> prefixesAt(const std::vector<uint8_t>& o, size_t i, size_t count, size_t end)
{
    std::vector<Prefix> v;
    for (size_t k = 0; k < count && i + 4 <= end; k++) {
        Prefix p;
        p.length = u8(o, i);
        p.options = u8(o, i + 1);
        p.field = u16(o, i + 2);
        p.words = (p.length + 31) / 32;
        uint32_t w[4] = { 0, 0, 0, 0 };
        for (size_t j = 0; j < p.words && j < 4; j++)
            w[j] = u32(o, i + 4 + 4 * j);
        p.prefix = Ipv6Address(w[0], w[1], w[2], w[3]);
        v.push_back(p);
        i += 4 + 4 * p.words;
    }
    return v;
}

// A Link-LSA (A.4.9): Rtr Priority, Options, the link-local address, the prefixes.
inline int linkLsaPriority(const LsaWire& l) { return u8(l.octets, 20); }
inline uint32_t linkLsaOptions(const LsaWire& l) { return u24(l.octets, 21); }
inline Ipv6Address linkLsaAddress(const LsaWire& l) { return addr6(l.octets, 24); }
inline uint32_t linkLsaPrefixCount(const LsaWire& l) { return u32(l.octets, 40); }
inline std::vector<Prefix> linkLsaPrefixes(const LsaWire& l) { return prefixesAt(l.octets, 44, linkLsaPrefixCount(l), std::min<size_t>(l.octets.size(), l.length)); }

// An Intra-Area-Prefix-LSA (A.4.10): the number of prefixes, the Referenced fields, the prefixes,
// each with its Metric in the 16-bit field.
inline int iapPrefixCount(const LsaWire& l) { return u16(l.octets, 20); }
inline int iapRefType(const LsaWire& l) { return u16(l.octets, 22); }
inline uint32_t iapRefId(const LsaWire& l) { return u32(l.octets, 24); }
inline uint32_t iapRefAdv(const LsaWire& l) { return u32(l.octets, 28); }
inline std::vector<Prefix> iapPrefixes(const LsaWire& l) { return prefixesAt(l.octets, 32, iapPrefixCount(l), std::min<size_t>(l.octets.size(), l.length)); }

// ------------------------------------------------------------------ one OSPFv3 packet on the wire

struct OspfWire
{
    bool ok = false;
    int version = 0, type = 0, length = 0, checksum = 0, instance = 0, reserved = 0;
    uint32_t router = 0, area = 0;
    std::vector<uint8_t> octets;
};

inline OspfWire decodeOspf(const Ptr<const ospfv3::Ospfv3Packet>& h)
{
    OspfWire w;
    if (h == nullptr)
        return w;
    MemoryOutputStream stream;
    Chunk::serialize(stream, h);
    w.octets = stream.getData();
    const auto& o = w.octets;
    if (o.size() < 16)
        return w;
    w.ok = true;
    w.version = o[0];
    w.type = o[1];
    w.length = u16(o, 2);
    w.router = u32(o, 4);
    w.area = u32(o, 8);
    w.checksum = u16(o, 12);
    w.instance = o[14];
    w.reserved = o[15];
    return w;
}

inline OspfWire ospfOf(const Packet *p) { return decodeOspf(firstChunk<ospfv3::Ospfv3Packet>(p)); }
inline bool isOspf(const Packet *p) { return firstChunk<ospfv3::Ospfv3Packet>(p) != nullptr; }
inline bool isOspfType(const Packet *p, int type) { auto w = ospfOf(p); return w.ok && w.type == type; }

inline std::string packetName(int type)
{
    static const char *names[] = { "?", "Hello", "Database Description", "Link State Request", "Link State Update", "Link State Acknowledgment" };
    return type >= 1 && type <= 5 ? names[type] : "packet of type " + num(type);
}

// The checksum of the packet (A.3.1): the IPv6 upper-layer checksum over the IPv6 pseudo-header —
// source, destination, upper-layer length, next header 89 — and the whole OSPF packet. A correct
// one gives the sum 0xFFFF.
inline bool packetChecksumOk(const Packet *p, const OspfWire& w)
{
    const auto& o = w.octets;
    if (!w.ok || (int)o.size() < w.length || ipOf(p) == nullptr)
        return false;
    uint32_t sum = 0;
    for (auto a : { ipSrc(p), ipDst(p) })
        for (int k = 0; k < 4; k++)
            sum += (a.words()[k] >> 16) + (a.words()[k] & 0xFFFF);
    sum += (w.length >> 16) + (w.length & 0xFFFF) + 89;
    for (int i = 0; i + 1 < w.length; i += 2)
        sum += (o[i] << 8) | o[i + 1];
    if (w.length % 2)
        sum += o[w.length - 1] << 8;
    while (sum >> 16)
        sum = (sum & 0xFFFF) + (sum >> 16);
    return sum == 0xFFFF;
}

// Hello (A.3.2).
inline uint32_t helloInterfaceId(const OspfWire& w) { return u32(w.octets, 16); }
inline int helloPriority(const OspfWire& w) { return u8(w.octets, 20); }
inline uint32_t helloOptions(const OspfWire& w) { return u24(w.octets, 21); }
inline int helloInterval(const OspfWire& w) { return u16(w.octets, 24); }
inline int helloDeadInterval(const OspfWire& w) { return u16(w.octets, 26); }
inline uint32_t helloDr(const OspfWire& w) { return u32(w.octets, 28); }
inline uint32_t helloBdr(const OspfWire& w) { return u32(w.octets, 32); }
inline std::vector<uint32_t> helloNeighbors(const OspfWire& w)
{
    std::vector<uint32_t> n;
    for (int i = 36; i + 4 <= w.length && i + 4 <= (int)w.octets.size(); i += 4)
        n.push_back(u32(w.octets, i));
    return n;
}

// Database Description (A.3.3).
inline int ddReserved1(const OspfWire& w) { return u8(w.octets, 16); }
inline uint32_t ddOptions(const OspfWire& w) { return u24(w.octets, 17); }
inline int ddMtu(const OspfWire& w) { return u16(w.octets, 20); }
inline int ddReserved2(const OspfWire& w) { return u8(w.octets, 22); }
inline int ddFlags(const OspfWire& w) { return u8(w.octets, 23); }
inline uint32_t ddSeq(const OspfWire& w) { return u32(w.octets, 24); }
inline std::vector<LsaWire> lsaHeadersFrom(const OspfWire& w, size_t start)
{
    std::vector<LsaWire> h;
    for (size_t i = start; i + 20 <= (size_t)w.length && i + 20 <= w.octets.size(); i += 20)
        h.push_back(lsaAt(w.octets, i, false));
    return h;
}
inline std::vector<LsaWire> ddHeaders(const OspfWire& w) { return lsaHeadersFrom(w, 28); }

// Link State Request (A.3.4): 16 zero bits, LS type, Link State ID, Advertising Router.
struct LsrEntry { uint32_t zero = 0, type = 0, id = 0, adv = 0; };
inline std::vector<LsrEntry> lsrEntries(const OspfWire& w)
{
    std::vector<LsrEntry> e;
    for (size_t i = 16; i + 12 <= (size_t)w.length && i + 12 <= w.octets.size(); i += 12)
        e.push_back({ u16(w.octets, i), u16(w.octets, i + 2), u32(w.octets, i + 4), u32(w.octets, i + 8) });
    return e;
}

// Link State Update (A.3.5).
inline uint32_t lsuCount(const OspfWire& w) { return u32(w.octets, 16); }
inline std::vector<LsaWire> lsuLsas(const OspfWire& w)
{
    std::vector<LsaWire> l;
    size_t i = 20;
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
inline std::vector<LsaWire> lsackHeaders(const OspfWire& w) { return lsaHeadersFrom(w, 16); }

// ------------------------------------------------------------------ collect, then judge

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

inline std::map<std::string, long>& counters()
{
    static std::map<std::string, long> c;
    return c;
}

} // namespace protocoltest
} // namespace inet

#endif
