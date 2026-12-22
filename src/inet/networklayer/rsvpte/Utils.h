//
// Copyright (C) 2005 Vojtech Janota
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_UTILS_H
#define __INET_UTILS_H

#include <vector>

#include "inet/networklayer/rsvpte/IntServ_m.h"

namespace inet {

INET_API EroVector routeToEro(const Ipv4AddressVector& rro);
INET_API std::string vectorToString(const Ipv4AddressVector& vec);
INET_API std::string vectorToString(const Ipv4AddressVector& vec, const char *delim);
INET_API std::string vectorToString(const EroVector& vec);
INET_API std::string vectorToString(const EroVector& vec, const char *delim);

/**
 * TODO documentation
 */
INET_API void removeDuplicates(std::vector<int>& vec);

/**
 * TODO documentation
 */
INET_API void append(std::vector<int>& dest, const std::vector<int>& src);

/**
 * TODO function appears to be unused
 */
INET_API cModule *getPayloadOwner(cPacket *msg);

//void prepend(EroVector& dest, const EroVector& src, bool reverse);

} // namespace inet

#endif

