// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERASSIGNMENT_H
#define __INET_VDETERASSIGNMENT_H

#include "inet/common/INETDefs.h"
#include "inet/linklayer/vdes/ter/VdeTerSlotMap.h"

namespace inet::vdes::ter {

struct VdeTerAssignment
{
    uint32_t controller;
    uint32_t vessel;
    uint8_t transmitChannel;
    uint8_t receiveChannel;
    uint8_t linkId;
    int tdmaChannel;
    int64_t activation;
    int64_t expiry;
    bool downlink = false;
    bool broadcast = false;
    bool autonomous = false;
    VdeTerMap dataMap = VdeTerMap::CONTROLLED_SIMPLEX;
    VdeTerMap replyMap = VdeTerMap::CONTROLLED_SIMPLEX;

    bool isActive(int64_t frame) const { return activation <= frame && frame < expiry; }
    bool overlaps(int64_t first, int64_t end) const { return activation < end && first < expiry; }
};

} // namespace inet::vdes::ter

#endif
