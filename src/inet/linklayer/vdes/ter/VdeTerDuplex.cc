// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

namespace inet::vdes::ter {

bool VdeTerMac::usesDuplexAccess() const
{
    return role == Role::SHORE ? shoreDuplex : activeDuplex;
}

VdeTerMap VdeTerMac::ascMap() const
{
    const auto data = dataMap();
    return usesDuplexAccess() ? VdeTerMap::DEFAULT_UPPER :
        data == VdeTerMap::SHARING_SIMPLEX ? data : VdeTerMap::CONTROLLED_SIMPLEX;
}

VdeTerMap VdeTerMac::racMap(uint32_t peer) const
{
    if (usesDuplexAccess() && role == Role::SHIP && peer != 0 && peer != accessController)
        return VdeTerMap::DEFAULT_UPPER;
    return dataMap();
}

VdeTerMap VdeTerMac::sessionDataMap(bool downlink) const
{
    if (usesDuplexAccess())
        return downlink ? VdeTerMap::DEFAULT_UPPER : VdeTerMap::DEFAULT_LOWER;
    return dataMap();
}

VdeTerMap VdeTerMac::sessionReplyMap(bool downlink) const
{
    if (usesDuplexAccess())
        return downlink ? VdeTerMap::DEFAULT_LOWER : VdeTerMap::DEFAULT_UPPER;
    return dataMap();
}

units::values::Hz VdeTerMac::frequencyOf(VdeTerMap map)
{
    return getVdeTerDataFrequency(map == VdeTerMap::DEFAULT_UPPER ? VdeTerLeg::UPPER : VdeTerLeg::LOWER);
}

} // namespace inet::vdes::ter
