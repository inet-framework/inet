// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_JANUSCHANNELOBSERVATION_H
#define __INET_JANUSCHANNELOBSERVATION_H

#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"

namespace inet::janus {

// Average noise and interference power in the radio's listening band over [start, end).
INET_API units::values::W measureJanusChannelPower(const physicallayer::IRadio& radio, simtime_t start, simtime_t end);

} // namespace inet::janus

#endif
