//
// Helpers for the SCTP standards tests: read an SCTP packet from its octets on the wire, find its
// chunks and their fields, compute the CRC32c of the packet, and turn a rule into an assertion that
// reports what the packet held (doc/project/evidence/protocol/sctp/checks.md).
//
// How a packet is read. The checks read the fields of an SCTP packet "from its octets, in the order
// of transmission" (checks.md, "Rules every check obeys"). The helpers serialize the SctpHeader
// chunk of a frame and decode the common header and each chunk by the formats of RFC 9260 §3, so a
// field that the serializer writes in the wrong place fails a check, and a field that a chunk holds
// but the wire does not carry never passes one.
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

#ifndef __INET_PROTOCOLTEST_SCTPCHECKS_H
#define __INET_PROTOCOLTEST_SCTPCHECKS_H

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
#include "inet/transportlayer/sctp/SctpHeader.h"

namespace inet {
namespace protocoltest {

// Chunk types (RFC 9260 §3.2).
const int SCTP_DATA = 0, SCTP_INIT = 1, SCTP_INIT_ACK = 2, SCTP_SACK = 3, SCTP_HEARTBEAT = 4, SCTP_HEARTBEAT_ACK = 5,
          SCTP_ABORT = 6, SCTP_SHUTDOWN = 7, SCTP_SHUTDOWN_ACK = 8, SCTP_ERROR = 9, SCTP_COOKIE_ECHO = 10,
          SCTP_COOKIE_ACK = 11, SCTP_SHUTDOWN_COMPLETE = 14;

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

// One chunk on the wire: the type, the flags, the Chunk Length, and the value (the octets after
// the 4-octet chunk header, Chunk Length - 4 of them, without the padding).
struct SctpChunkWire
{
    int type = -1, flags = 0, length = 0;
    size_t offset = 0;            // of the chunk in the packet
    std::vector<uint8_t> value;
};

// One SCTP packet on the wire.
struct SctpWire
{
    bool ok = false;
    int srcPort = -1, dstPort = -1;
    uint32_t vtag = 0, checksum = 0;
    std::vector<uint8_t> octets;
    std::vector<SctpChunkWire> chunks;
    bool paddingZero = true;      // every padding octet is 0
    bool lengthsFit = true;       // the chunks fill the packet exactly, each padded to 4 octets
};

inline SctpWire decodeSctp(const Ptr<const sctp::SctpHeader>& h)
{
    SctpWire w;
    if (h == nullptr)
        return w;
    MemoryOutputStream stream;
    Chunk::serialize(stream, h);
    w.octets = stream.getData();
    const auto& o = w.octets;
    if (o.size() < 12)
        return w;
    w.ok = true;
    w.srcPort = u16(o, 0);
    w.dstPort = u16(o, 2);
    w.vtag = u32(o, 4);
    w.checksum = u32(o, 8);
    size_t i = 12;
    while (i + 4 <= o.size()) {
        SctpChunkWire c;
        c.offset = i;
        c.type = o[i];
        c.flags = o[i + 1];
        c.length = u16(o, i + 2);
        if (c.length < 4 || i + c.length > o.size()) {
            w.lengthsFit = false;
            break;
        }
        c.value.assign(o.begin() + i + 4, o.begin() + i + c.length);
        size_t padded = (c.length + 3) & ~size_t(3);
        for (size_t k = i + c.length; k < i + padded && k < o.size(); k++)
            if (o[k] != 0)
                w.paddingZero = false;
        w.chunks.push_back(c);
        i += padded;
    }
    if (i != o.size())
        w.lengthsFit = false;
    return w;
}

// The SCTP packet that a frame carries, decoded.
inline SctpWire sctpOf(const Packet *p) { return decodeSctp(firstChunk<sctp::SctpHeader>(p)); }

inline bool isSctp(const Packet *p) { return firstChunk<sctp::SctpHeader>(p) != nullptr; }

inline const SctpChunkWire *chunkOf(const SctpWire& w, int type, int k = 0)
{
    for (auto& c : w.chunks)
        if (c.type == type && k-- == 0)
            return &c;
    return nullptr;
}

inline bool hasChunk(const Packet *p, int type) { auto w = sctpOf(p); return w.ok && chunkOf(w, type) != nullptr; }

// The first chunk of the packet is of this type.
inline bool firstChunkIs(const Packet *p, int type) { auto w = sctpOf(p); return w.ok && !w.chunks.empty() && w.chunks[0].type == type; }

inline std::string chunkName(int type)
{
    switch (type) {
        case SCTP_DATA: return "DATA";
        case SCTP_INIT: return "INIT";
        case SCTP_INIT_ACK: return "INIT ACK";
        case SCTP_SACK: return "SACK";
        case SCTP_HEARTBEAT: return "HEARTBEAT";
        case SCTP_HEARTBEAT_ACK: return "HEARTBEAT ACK";
        case SCTP_ABORT: return "ABORT";
        case SCTP_SHUTDOWN: return "SHUTDOWN";
        case SCTP_SHUTDOWN_ACK: return "SHUTDOWN ACK";
        case SCTP_ERROR: return "ERROR";
        case SCTP_COOKIE_ECHO: return "COOKIE ECHO";
        case SCTP_COOKIE_ACK: return "COOKIE ACK";
        case SCTP_SHUTDOWN_COMPLETE: return "SHUTDOWN COMPLETE";
        default: return "type " + std::to_string(type);
    }
}

inline std::string chunkList(const SctpWire& w)
{
    std::ostringstream s;
    for (size_t i = 0; i < w.chunks.size(); i++)
        s << (i ? ", " : "") << chunkName(w.chunks[i].type);
    return w.ok ? s.str() : std::string("no SCTP packet");
}

// ------------------------------------------------------------------ chunk fields (RFC 9260 §3.3)

// DATA (§3.3.1): the flags I (8), U (4), B (2), E (1); TSN, Stream Identifier, Stream Sequence
// Number, Payload Protocol Identifier, then the user data.
inline uint32_t dataTsn(const SctpChunkWire& c) { return u32(c.value, 0); }
inline int dataSid(const SctpChunkWire& c) { return u16(c.value, 4); }
inline int dataSsn(const SctpChunkWire& c) { return u16(c.value, 6); }
inline uint32_t dataPpid(const SctpChunkWire& c) { return u32(c.value, 8); }
inline int dataUserLength(const SctpChunkWire& c) { return (int)c.value.size() - 12; }
inline bool flagU(const SctpChunkWire& c) { return c.flags & 0x04; }
inline bool flagB(const SctpChunkWire& c) { return c.flags & 0x02; }
inline bool flagE(const SctpChunkWire& c) { return c.flags & 0x01; }

// INIT and INIT ACK (§3.3.2, §3.3.3): Initiate Tag, a_rwnd, Number of Outbound Streams, Number of
// Inbound Streams, Initial TSN, then the parameters.
inline uint32_t initTag(const SctpChunkWire& c) { return u32(c.value, 0); }
inline uint32_t initArwnd(const SctpChunkWire& c) { return u32(c.value, 4); }
inline int initOutStreams(const SctpChunkWire& c) { return u16(c.value, 8); }
inline int initInStreams(const SctpChunkWire& c) { return u16(c.value, 10); }
inline uint32_t initTsn(const SctpChunkWire& c) { return u32(c.value, 12); }

// A parameter or an error cause (§3.2.1, §3.3.10): type, length, value.
struct SctpTlv
{
    int type = -1, length = 0;
    std::vector<uint8_t> value;
};

inline std::vector<SctpTlv> tlvsFrom(const std::vector<uint8_t>& o, size_t start)
{
    std::vector<SctpTlv> out;
    size_t i = start;
    while (i + 4 <= o.size()) {
        SctpTlv t;
        t.type = u16(o, i);
        t.length = u16(o, i + 2);
        if (t.length < 4 || i + t.length > o.size())
            break;
        t.value.assign(o.begin() + i + 4, o.begin() + i + t.length);
        out.push_back(t);
        i += (t.length + 3) & ~size_t(3);
    }
    return out;
}

inline std::vector<SctpTlv> initParameters(const SctpChunkWire& c) { return tlvsFrom(c.value, 16); }

inline const SctpTlv *tlvOf(const std::vector<SctpTlv>& ts, int type)
{
    for (auto& t : ts)
        if (t.type == type)
            return &t;
    return nullptr;
}

// SACK (§3.3.4): Cumulative TSN Ack, a_rwnd, Number of Gap Ack Blocks, Number of Duplicate TSNs,
// the blocks (start and end offsets), and the duplicate TSNs.
inline uint32_t sackCumTsn(const SctpChunkWire& c) { return u32(c.value, 0); }
inline uint32_t sackArwnd(const SctpChunkWire& c) { return u32(c.value, 4); }
inline int sackGaps(const SctpChunkWire& c) { return u16(c.value, 8); }
inline int sackDups(const SctpChunkWire& c) { return u16(c.value, 10); }

// SHUTDOWN (§3.3.8): Cumulative TSN Ack.
inline uint32_t shutdownCumTsn(const SctpChunkWire& c) { return u32(c.value, 0); }

// ERROR and ABORT: the error causes.
inline std::vector<SctpTlv> causesOf(const SctpChunkWire& c) { return tlvsFrom(c.value, 0); }

// ------------------------------------------------------------------ CRC32c (RFC 9260 §6.8, Appendix A)

// The CRC32c of the octets of the packet with the Checksum field set to 0: the reflected
// polynomial 0x82F63B78, the initial value and the final XOR 0xFFFFFFFF.
inline uint32_t crc32cOfPacket(const std::vector<uint8_t>& octets)
{
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < octets.size(); i++) {
        uint8_t b = (i >= 8 && i < 12) ? 0 : octets[i];
        crc ^= b;
        for (int k = 0; k < 8; k++)
            crc = (crc >> 1) ^ (0x82F63B78 & (0 - (crc & 1)));
    }
    return ~crc;
}

// ------------------------------------------------------------------ more of the wire

// The parameters of an INIT or INIT ACK chunk fill its value after the fixed fields: each
// Parameter Length is at least 4, and each parameter is padded with zero octets to a multiple of
// 4. The Chunk Length counts the padding of every parameter except the last one (RFC 9260 §3.2),
// so the last parameter can end at the end of the value with its padding outside it.
inline bool paramsFit(const SctpChunkWire& c, size_t start)
{
    const auto& o = c.value;
    size_t i = start;
    while (i < o.size()) {
        if (i + 4 > o.size())
            return false;
        size_t len = u16(o, i + 2);
        if (len < 4 || i + len > o.size())
            return false;
        size_t padded = (len + 3) & ~size_t(3);
        size_t end = std::min(i + padded, o.size());
        for (size_t k = i + len; k < end; k++)
            if (o[k] != 0)
                return false;
        if (i + padded >= o.size())
            return true;
        i += padded;
    }
    return true;
}

inline uint32_t swap32(uint32_t v) { return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24); }

inline std::string hex32(uint32_t v) { std::ostringstream s; s << "0x" << std::hex << v; return s.str(); }

// The IPv4 header of the frame.
inline Ipv4Address ipSrc(const Packet *p) { auto h = firstChunk<Ipv4Header>(p); return h ? h->getSrcAddress() : Ipv4Address(); }
inline Ipv4Address ipDst(const Packet *p) { auto h = firstChunk<Ipv4Header>(p); return h ? h->getDestAddress() : Ipv4Address(); }
inline int ipTotalLength(const Packet *p) { auto h = firstChunk<Ipv4Header>(p); return h ? (int)B(h->getTotalLengthField()).get() : -1; }
inline bool ipDstIs(const Packet *p, const char *a) { return ipDst(p) == Ipv4Address(a); }

// The IPv4 addresses that the IP Address parameters (Type 5) of an INIT or INIT ACK chunk name.
inline std::vector<Ipv4Address> ipv4Parameters(const SctpChunkWire& c)
{
    std::vector<Ipv4Address> out;
    for (auto& t : initParameters(c))
        if (t.type == 5 && t.value.size() == 4)
            out.push_back(Ipv4Address(u32(t.value, 0)));
    return out;
}

inline bool listsAddress(const SctpChunkWire& c, const char *a)
{
    for (auto& x : ipv4Parameters(c))
        if (x == Ipv4Address(a))
            return true;
    return false;
}

// True the first time that a guard or a step sees this packet, so that a collector that both a
// guard and a step call counts each packet once.
inline bool firstTime(const Packet *p)
{
    static std::set<long> done;
    return p != nullptr && done.insert(p->getId()).second;
}

// ------------------------------------------------------------------ collect, then judge

// A rule for every packet: a collector records the first violation of an observation, with the
// values, and never matches; a step at the end judges each observation in order, and prints all
// that it found first, so that the report holds every violation.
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
