// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_JANUSINTERVALS_H
#define __INET_JANUSINTERVALS_H

#include <optional>

#include "inet/linklayer/janus/JanusHeader_m.h"

namespace inet::janus {

struct JanusSchedule
{
    bool repeat;
    uint8_t index;
    simtime_t interval;
};

INET_API std::optional<JanusSchedule> decodeJanusSchedule(const JanusHeader& header);

} // namespace inet::janus

#endif
