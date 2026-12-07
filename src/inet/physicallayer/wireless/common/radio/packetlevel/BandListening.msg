//
// Copyright (C) 2020 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

import inet.common.Units;

cplusplus {{
#include "inet/physicallayer/wireless/common/radio/packetlevel/BandListening.h"

namespace omnetpp {

inline any_ptr toAnyPtr(const inet::physicallayer::BandListening *ptr)
{
    if (auto object = as_cObject(ptr))
        return any_ptr(object);
    return any_ptr(ptr);
}

template<>
inline inet::physicallayer::BandListening *fromAnyPtr(any_ptr ptr)
{
    using inet::physicallayer::BandListening;
    using inet::physicallayer::IListening;
    // WirelessSignal exposes an IListening pointer, and Qtenv selects this descriptor by dynamic type.
    if (ptr.contains<IListening>())
        return check_and_cast_nullable<BandListening *>(ptr.get<IListening>());
    if (ptr.contains<cObject>())
        return check_and_cast_nullable<BandListening *>(ptr.get<cObject>());
    return ptr.get<BandListening>();
}

} // namespace omnetpp
}}

namespace inet::physicallayer;

class BandListening
{
    @existingClass;
    @castFunction(false);
    @descriptor(readonly);
    Hz centerFrequency;
    Hz bandwidth;
}
