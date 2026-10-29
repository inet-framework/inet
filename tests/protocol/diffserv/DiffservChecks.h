//
// Helpers for the DiffServ standards tests: read the DS field from the octets of the IPv4 header of
// each packet, record the packets of the traffic by place, and turn a rule into an assertion that
// reports what a packet held (doc/project/evidence/protocol/diffserv/checks.md).
//
// How the DS field is read. The helpers serialize the IPv4 header chunk of a packet and take the
// second octet: its six high bits are the DSCP, and its two low bits the CU bits (RFC 2474 §3). So a
// codepoint that the serializer writes in the wrong place fails a check.
//
// How a rule for every packet is checked. A guard calls a collector of the test, which records the
// first violation of each observation with the values that it found, and never matches. The last
// step prints every violation and then judges the observations in order, so that the report of a
// failure holds every observation that failed.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_PROTOCOLTEST_DIFFSERVCHECKS_H
#define __INET_PROTOCOLTEST_DIFFSERVCHECKS_H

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

inline Ptr<const Ipv4Header> ipOf(const Packet *p) { return firstChunk<Ipv4Header>(p); }
inline Ptr<const UdpHeader> udpOf(const Packet *p) { return firstChunk<UdpHeader>(p); }

// The DS field of the IPv4 header, from its octets: the DSCP is its six high bits, the CU bits its
// two low bits; -1 when the packet has no IPv4 header.
inline int dsField(const Packet *p)
{
    auto h = ipOf(p);
    if (!h)
        return -1;
    MemoryOutputStream stream;
    Chunk::serialize(stream, h);
    return stream.getData().size() > 1 ? stream.getData()[1] : -1;
}

// A codepoint as six binary digits, for example 101110.
inline std::string bits6(int dscp)
{
    std::string s;
    for (int i = 5; i >= 0; i--)
        s += (dscp >> i) & 1 ? '1' : '0';
    return s;
}

// ------------------------------------------------------------------ the packets of the traffic

struct Seen
{
    double time = 0;
    int64_t ps = 0;              // the time in picoseconds
    std::string place;           // "R in", "R out", "H2 in", ...
    std::string name;            // the name of the datagram of the application
    int dsField = -1;            // the DS field octet
    int dstPort = 0;
    long bytes = 0;              // the length of the IPv4 datagram
    int dscp() const { return dsField < 0 ? -1 : dsField >> 2; }
    int cu() const { return dsField < 0 ? -1 : dsField & 3; }
};

inline std::vector<Seen>& seen()
{
    static std::vector<Seen> v;
    return v;
}

// Records a UDP datagram of the traffic at a place; false for every other packet.
inline bool record(const Packet *p, const std::string& place)
{
    auto h = ipOf(p);
    auto u = udpOf(p);
    if (!h || !u)
        return false;
    Seen s;
    s.time = simTime().dbl();
    s.ps = simTime().inUnit(SIMTIME_PS);
    s.place = place;
    s.name = p->getName();
    s.dsField = dsField(p);
    s.dstPort = u->getDestPort();
    s.bytes = B(h->getTotalLengthField()).get();
    seen().push_back(s);
    return false;
}

inline std::vector<Seen> atPlace(const std::string& place)
{
    std::vector<Seen> v;
    for (auto& s : seen())
        if (s.place == place)
            v.push_back(s);
    return v;
}

// The record of the datagram with a name at a place; nullptr when it is not there.
inline const Seen *find(const std::string& place, const std::string& name, int dstPort = -1)
{
    for (auto& s : seen())
        if (s.place == place && s.name == name && (dstPort < 0 || s.dstPort == dstPort))
            return &s;
    return nullptr;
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
