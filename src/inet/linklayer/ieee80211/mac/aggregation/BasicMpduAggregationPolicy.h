//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_BASICMPDUAGGREGATIONPOLICY_H
#define __INET_BASICMPDUAGGREGATIONPOLICY_H

#include "inet/common/SimpleModule.h"
#include "inet/linklayer/ieee80211/mac/contract/IMpduAggregationPolicy.h"

namespace inet {
namespace ieee80211 {

class INET_API BasicMpduAggregationPolicy : public IMpduAggregationPolicy, public SimpleModule
{
  protected:
    virtual void initialize() override;

  public:
    virtual std::vector<Packet *> *computeAggregateFrames(std::vector<Packet *> *frames) override;
    virtual bool isEnabled() const override { return false; }
    virtual bool supportsVht() const override { return false; }
    virtual std::vector<Packet *> selectFrames(const std::vector<Packet *>& candidates, const MpduAggregationLimits& limits) const override { return {}; }
};

} /* namespace ieee80211 */
} /* namespace inet */

#endif

