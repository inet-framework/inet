// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_EXTERNALSEGMENTMOBILITY_H
#define __INET_EXTERNALSEGMENTMOBILITY_H

#include "inet/mobility/base/MovingMobilityBase.h"

namespace inet {

class INET_API ExternalSegmentMobility : public MovingMobilityBase
{
  public:
    struct BoundaryState {
        Coord position;
        Coord velocity;
        double yawDeg = 0;
    };

    struct Segment {
        BoundaryState state;
        simtime_t start;
        simtime_t end;
    };

  protected:
    Segment segment;
    double maxSpeed = 0;

    virtual void initialize(int stage) override;
    virtual void setInitialPosition() override;
    virtual void initializeOrientation() override;
    virtual void move() override;

    Coord positionAt(simtime_t time) const;
    void validateSegment(const Segment& candidate) const;

  public:
    virtual double getMaxSpeed() const override { return maxSpeed; }

    BoundaryState getBoundaryState() const;
    Segment prepareSegment(const Coord& velocity, double yawDeg, simtime_t duration) const;
    // Install only a value returned by prepareSegment() for this module and tick.
    void installSegment(const Segment& prepared);
    void publishSegment();
};

} // namespace inet

#endif
