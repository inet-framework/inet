// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATDATASESSION_H
#define __INET_VDESATDATASESSION_H

#include <map>
#include <optional>
#include <tuple>
#include <vector>

#include "inet/common/INETDefs.h"
#include "inet/linklayer/vdes/sat/VdeSatSlotMap.h"

namespace inet::vdes::sat {

struct VdeSatSegmentRequest
{
    uint64_t id;
    int socket;
    uint32_t source;
    uint32_t destination;
    simtime_t expiry;
    std::vector<uint8_t> segment;
};

struct VdeSatPendingUplink
{
    VdeSatSegmentRequest request;
    int solicitations = 0;
    std::optional<int64_t> grantSubframe;
    simtime_t deadline;
};

struct VdeSatDataSession
{
    using Key = std::tuple<uint32_t, uint8_t, bool>;

    struct Fragment
    {
        std::optional<int64_t> firstTransmission;
        bool confirmed = false;
        bool retry = false;
        unsigned transmissions = 0;
    };

    struct Row
    {
        VdeSatOpportunity resource;
        uint8_t mode;
        bool advertised = false;
        bool processed = false;
        bool acknowledged = false;
        size_t nextPosition = 0;
        std::vector<int> transmitted;
        std::vector<bool> received;
    };

    Key key;
    unsigned retries;
    uint8_t downlinkMode = 25;
    std::optional<VdeSatSegmentRequest> request;
    std::map<int64_t, Row> rows;
    std::vector<Fragment> fragments;
    std::optional<std::pair<uint32_t, uint32_t>> endpoints;
    std::optional<unsigned> lastFragment;
    std::map<unsigned, std::vector<uint8_t>> receivedFragments;
    std::optional<int64_t> pagedSubframe;
    simtime_t pageDeadline;
    unsigned pagesSent = 0;
    unsigned estimatedBytes = 0;
    unsigned positionsSinceAck = 0;
    unsigned missedAcks = 0;
    bool delivered = false;
    bool retired = false;
    simtime_t retireAt;
    simtime_t finalBroadcastEnd;

    uint32_t ship() const { return std::get<0>(key); }
    uint8_t id() const { return std::get<1>(key); }
    bool downlink() const { return std::get<2>(key); }
};

} // namespace inet::vdes::sat

#endif
