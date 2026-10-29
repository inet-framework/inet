//
// Helpers for the AODV standards tests: read the AODV messages from the octets of the UDP payload on
// the air, and turn a rule into an assertion that reports what a message held
// (doc/project/evidence/protocol/aodv/checks.md).
//
// How a message is read. AODV runs over UDP port 654 (RFC 3561 §1). The helpers serialize the payload
// of each UDP datagram that a node sends to the port, up to the length that the IP header gives, and
// decode its fields by the formats of RFC 3561 §5. So a field that the serializer writes in the wrong
// place fails a check, and a field that a chunk holds but the air does not carry never passes one.
//
// How a rule for every message is checked. A guard calls a collector of the test, which records the
// first violation of each observation with the values that it found, and never matches. The last
// step prints every violation and then judges the observations in order, so that the report of a
// failure holds every observation that failed.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_PROTOCOLTEST_AODVCHECKS_H
#define __INET_PROTOCOLTEST_AODVCHECKS_H

#include <cstdint>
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
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"

namespace inet {
namespace protocoltest {

// The message types (RFC 3561 §5) and the UDP port (§1).
const int AODV_RREQ = 1, AODV_RREP = 2, AODV_RERR = 3, AODV_RREP_ACK = 4;
const int AODV_PORT = 654;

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
inline uint32_t ipSrc(const Packet *p) { auto h = ipOf(p); return h ? h->getSrcAddress().getInt() : 0; }
inline uint32_t ipDst(const Packet *p) { auto h = ipOf(p); return h ? h->getDestAddress().getInt() : 0; }
inline int ipTtl(const Packet *p) { auto h = ipOf(p); return h ? h->getTimeToLive() : -1; }

// The octets of the UDP payload of a datagram: the chunks after the UDP header, up to the length that
// the IP header gives. The chunks of the link layer after the payload stay out.
inline std::vector<uint8_t> payloadOf(const Packet *p)
{
    std::vector<uint8_t> out;
    auto h = ipOf(p);
    auto u = udpOf(p);
    if (!h || !u)
        return out;
    long want = (long)B(h->getTotalLengthField()).get() - (long)B(h->getHeaderLength()).get() - 8;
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

// ------------------------------------------------------------------ the messages

struct AodvMsg
{
    double time = 0;
    int sender = -1;             // the index of the node in the mockup
    uint32_t src = 0, dst = 0;   // the IP addresses of the datagram
    int ttl = -1;                // the IP TTL
    int srcPort = 0, dstPort = 0;
    std::vector<uint8_t> o;      // the octets of the message
    int type() const { return u8(o, 0); }
};

// RREQ (RFC 3561 §5.1)
inline bool rreqJ(const AodvMsg& m) { return u8(m.o, 1) & 0x80; }
inline bool rreqR(const AodvMsg& m) { return u8(m.o, 1) & 0x40; }
inline bool rreqG(const AodvMsg& m) { return u8(m.o, 1) & 0x20; }
inline bool rreqD(const AodvMsg& m) { return u8(m.o, 1) & 0x10; }
inline bool rreqU(const AodvMsg& m) { return u8(m.o, 1) & 0x08; }
inline uint32_t rreqReserved(const AodvMsg& m) { return ((u8(m.o, 1) & 0x07) << 8) | u8(m.o, 2); }
inline uint32_t rreqHops(const AodvMsg& m) { return u8(m.o, 3); }
inline uint32_t rreqId(const AodvMsg& m) { return u32(m.o, 4); }
inline uint32_t rreqDest(const AodvMsg& m) { return u32(m.o, 8); }
inline uint32_t rreqDestSeq(const AodvMsg& m) { return u32(m.o, 12); }
inline uint32_t rreqOrig(const AodvMsg& m) { return u32(m.o, 16); }
inline uint32_t rreqOrigSeq(const AodvMsg& m) { return u32(m.o, 20); }

// RREP (§5.2)
inline bool rrepR(const AodvMsg& m) { return u8(m.o, 1) & 0x80; }
inline bool rrepA(const AodvMsg& m) { return u8(m.o, 1) & 0x40; }
inline uint32_t rrepReserved(const AodvMsg& m) { return ((u8(m.o, 1) & 0x3f) << 3) | (u8(m.o, 2) >> 5); }
inline uint32_t rrepPrefix(const AodvMsg& m) { return u8(m.o, 2) & 0x1f; }
inline uint32_t rrepHops(const AodvMsg& m) { return u8(m.o, 3); }
inline uint32_t rrepDest(const AodvMsg& m) { return u32(m.o, 4); }
inline uint32_t rrepDestSeq(const AodvMsg& m) { return u32(m.o, 8); }
inline uint32_t rrepOrig(const AodvMsg& m) { return u32(m.o, 12); }
inline uint32_t rrepLifetime(const AodvMsg& m) { return u32(m.o, 16); }

// RERR (§5.3): the unreachable destinations, each an address and its sequence number.
inline bool rerrN(const AodvMsg& m) { return u8(m.o, 1) & 0x80; }
inline uint32_t rerrReserved(const AodvMsg& m) { return ((u8(m.o, 1) & 0x7f) << 8) | u8(m.o, 2); }
inline uint32_t rerrCount(const AodvMsg& m) { return u8(m.o, 3); }
inline std::vector<std::pair<uint32_t, uint32_t>> rerrDests(const AodvMsg& m)
{
    std::vector<std::pair<uint32_t, uint32_t>> v;
    for (size_t i = 4; i + 8 <= m.o.size(); i += 8)
        v.push_back({u32(m.o, i), u32(m.o, i + 4)});
    return v;
}

// RREP-ACK (§5.4)
inline uint32_t rackReserved(const AodvMsg& m) { return u8(m.o, 1); }

inline std::string describe(const AodvMsg& m)
{
    std::ostringstream s;
    s << "ip " << addr(m.src) << ">" << addr(m.dst) << " ttl=" << m.ttl << " len=" << m.o.size() << " ";
    switch (m.type()) {
        case AODV_RREQ:
            s << "RREQ flags=" << (rreqJ(m) ? "J" : "") << (rreqR(m) ? "R" : "") << (rreqG(m) ? "G" : "") << (rreqD(m) ? "D" : "") << (rreqU(m) ? "U" : "")
              << " res=" << rreqReserved(m) << " hops=" << rreqHops(m) << " id=" << rreqId(m) << " dest=" << addr(rreqDest(m)) << "/" << rreqDestSeq(m)
              << " orig=" << addr(rreqOrig(m)) << "/" << rreqOrigSeq(m);
            break;
        case AODV_RREP:
            s << "RREP flags=" << (rrepR(m) ? "R" : "") << (rrepA(m) ? "A" : "") << " res=" << rrepReserved(m) << " prefix=" << rrepPrefix(m)
              << " hops=" << rrepHops(m) << " dest=" << addr(rrepDest(m)) << "/" << rrepDestSeq(m) << " orig=" << addr(rrepOrig(m)) << " life=" << rrepLifetime(m);
            break;
        case AODV_RERR:
            s << "RERR flags=" << (rerrN(m) ? "N" : "") << " res=" << rerrReserved(m) << " count=" << rerrCount(m) << " dests=";
            for (auto& d : rerrDests(m))
                s << addr(d.first) << "/" << d.second << " ";
            break;
        case AODV_RREP_ACK:
            s << "RREP-ACK res=" << rackReserved(m);
            break;
        default:
            s << "type " << m.type();
    }
    return s.str();
}

// Every AODV message that a node sent, in the order of the sends.
inline std::vector<AodvMsg>& messages()
{
    static std::vector<AodvMsg> v;
    return v;
}

// Reads the AODV message of a datagram that node k sends; false for any other packet.
inline bool feedAodv(const Packet *p, int k)
{
    auto u = udpOf(p);
    if (!u || (u->getDestPort() != AODV_PORT && u->getSrcPort() != AODV_PORT))
        return false;
    AodvMsg m;
    m.time = simTime().dbl();
    m.sender = k;
    m.src = ipSrc(p);
    m.dst = ipDst(p);
    m.ttl = ipTtl(p);
    m.srcPort = u->getSrcPort();
    m.dstPort = u->getDestPort();
    m.o = payloadOf(p);
    messages().push_back(m);
    return true;
}

// The AODV messages of a type that node k sent; k < 0 for every node.
inline std::vector<AodvMsg> of(int k, int type)
{
    std::vector<AodvMsg> v;
    for (auto& m : messages())
        if ((k < 0 || m.sender == k) && m.type() == type)
            v.push_back(m);
    return v;
}

// ------------------------------------------------------------------ data datagrams

struct Datagram
{
    double time = 0;
    std::string place;           // "A sent", "B sent", "D received", ...
    uint32_t src = 0, dst = 0;
    int ttl = -1;
    std::string name;
};

inline std::vector<Datagram>& datagrams()
{
    static std::vector<Datagram> v;
    return v;
}

// Records a datagram of the application traffic (any UDP port other than 654).
inline bool recordData(const Packet *p, const std::string& place)
{
    auto u = udpOf(p);
    if (!u || u->getDestPort() == AODV_PORT || u->getSrcPort() == AODV_PORT)
        return false;
    Datagram d;
    d.time = simTime().dbl();
    d.place = place;
    d.src = ipSrc(p);
    d.dst = ipDst(p);
    d.ttl = ipTtl(p);
    d.name = p->getName();
    datagrams().push_back(d);
    return true;
}

inline std::vector<Datagram> dataAt(const std::string& place)
{
    std::vector<Datagram> v;
    for (auto& d : datagrams())
        if (d.place == place)
            v.push_back(d);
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
