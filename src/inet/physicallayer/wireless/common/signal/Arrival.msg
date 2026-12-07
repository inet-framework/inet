//
// Copyright (C) 2020 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

import inet.common.geometry.Geometry;

cplusplus {{
#include "inet/physicallayer/wireless/common/signal/Arrival.h"

namespace omnetpp {

inline any_ptr toAnyPtr(const inet::physicallayer::Arrival *ptr)
{
    if (auto object = as_cObject(ptr))
        return any_ptr(object);
    return any_ptr(ptr);
}

template<>
inline inet::physicallayer::Arrival *fromAnyPtr(any_ptr ptr)
{
    using inet::physicallayer::Arrival;
    using inet::physicallayer::IArrival;
    // WirelessSignal exposes an IArrival pointer, and Qtenv selects this descriptor by dynamic type.
    if (ptr.contains<IArrival>())
        return check_and_cast_nullable<Arrival *>(ptr.get<IArrival>());
    if (ptr.contains<cObject>())
        return check_and_cast_nullable<Arrival *>(ptr.get<cObject>());
    return ptr.get<Arrival>();
}

} // namespace omnetpp
}}

namespace inet::physicallayer;

class Arrival
{
    @existingClass;
    @castFunction(false);
    @descriptor(readonly);
    simtime_t startTime;
    Coord startPosition;
    Quaternion startOrientation;
    simtime_t endTime;
    Coord endPosition;
    Quaternion endOrientation;
}
