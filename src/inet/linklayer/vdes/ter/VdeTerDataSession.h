// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERDATASESSION_H
#define __INET_VDETERDATASESSION_H

#include <array>
#include <map>
#include <optional>
#include <set>
#include <vector>

#include "inet/linklayer/vdes/ter/VdeTerAssignment.h"
#include "inet/linklayer/vdes/ter/VdeTerSlotMap.h"
#include "inet/linklayer/vdes/ter/VdeTerUnsignedSegment.h"

namespace inet::vdes::ter {

struct VdeTerTransmitSession
{
    struct Fragment
    {
        int attempts = 0;
        bool confirmed = false;
        bool retry = false;
    };

    struct Position
    {
        int64_t slot;
        int ordinal;
        bool sent = false;
    };

    struct Frame
    {
        std::vector<Position> positions;
        size_t next = 0;
        bool continuation = false;
        bool acknowledgment = false;
        bool checked = false;
    };

    uint64_t requestId;
    int socket;
    simtime_t expiry;
    VdeTerAssignment grant;
    std::vector<uint8_t> segment;
    std::vector<Fragment> fragments;
    std::map<int64_t, Frame> frames;
    std::optional<int64_t> missedSince;
    std::optional<int64_t> missingRenewal;
    std::optional<int64_t> renewalSlot;
    uint32_t originalSource = 0;

    uint32_t peer() const { return grant.downlink ? grant.vessel : grant.controller; }
};

struct VdeTerReceiveSession
{
    struct Frame
    {
        int64_t replySlot;
        uint8_t count = 0;
        uint16_t received = 0;
        std::array<int, VdeTerSlot::FRAME_SLOTS_PER_CHANNEL - 1> ordinals{};
        bool continuation = false;
        bool replied = false;

        Frame(int64_t replySlot, uint8_t count) : replySlot(replySlot), count(count) { ordinals.fill(-1); }
    };

    uint32_t originalSource;
    uint32_t originalDestination;
    int64_t latestFrame;
    int firstMissing = 0;
    bool delivered = false;
    std::optional<VdeTerUnsignedSegment> header;
    std::map<int, std::vector<uint8_t>> fragments;
    std::map<int64_t, Frame> frames;
    std::map<int, unsigned> requestedRetries;
    std::optional<VdeTerAssignment> receiveGrant;
    std::set<int64_t> receiveGrantFrames;
    bool broadcast = false;
};

} // namespace inet::vdes::ter

#endif
