// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/mobility/single/ExternalSegmentMobility.h"

#include <cmath>
#include <limits>

namespace inet {

Define_Module(ExternalSegmentMobility);

void ExternalSegmentMobility::initialize(int stage)
{
    MovingMobilityBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        maxSpeed = par("maxSpeed");
        const auto ticks = par("initialDurationTicks").intValue();
        if (ticks <= 0 || !std::isfinite(maxSpeed) || maxSpeed < 0 || updateInterval < SIMTIME_ZERO)
            throw cRuntimeError("Invalid external segment duration, speed limit or update interval");
        segment = {
            {Coord(par("initialX"), par("initialY"), par("initialZ")),
             Coord(par("initialVelocityX"), par("initialVelocityY"), 0), par("initialYaw").doubleValue()},
            SIMTIME_ZERO, SimTime::fromRaw(ticks)};
        validateSegment(segment);
        segment.state.yawDeg = std::fmod(segment.state.yawDeg, 360.0);
        stationary = false;
        lastAngularVelocity = Quaternion::IDENTITY;
    }
}

void ExternalSegmentMobility::setInitialPosition()
{
    lastPosition = segment.state.position;
    lastVelocity = segment.state.velocity;
    lastUpdate = simTime();
}

void ExternalSegmentMobility::initializeOrientation()
{
    lastOrientation = Quaternion(EulerAngles(deg(segment.state.yawDeg), deg(0), deg(0)));
}

void ExternalSegmentMobility::validateSegment(const Segment& candidate) const
{
    auto inside = [](double position, double lower, double upper) {
        return std::isfinite(lower) && std::isfinite(upper) && lower <= position && position <= upper;
    };
    auto insideBounds = [&](const Coord& p) {
        return inside(p.x, constraintAreaMin.x, constraintAreaMax.x) &&
               inside(p.y, constraintAreaMin.y, constraintAreaMax.y) &&
               inside(p.z, constraintAreaMin.z, constraintAreaMax.z);
    };
    const auto& state = candidate.state;
    const auto speed = std::hypot(state.velocity.x, state.velocity.y);
    if (!std::isfinite(state.yawDeg) || !std::isfinite(speed) || speed > maxSpeed || state.velocity.z != 0)
        throw cRuntimeError("Invalid external segment velocity or orientation");
    if (!insideBounds(state.position) ||
        !insideBounds(state.position + state.velocity * (candidate.end - candidate.start).dbl()))
        throw cRuntimeError("External segment lies outside its finite mobility constraints");
}

Coord ExternalSegmentMobility::positionAt(simtime_t time) const
{
    if (time < segment.start || time > segment.end)
        throw cRuntimeError("Time is outside the installed external motion segment");
    return segment.state.position + segment.state.velocity * (time - segment.start).dbl();
}

void ExternalSegmentMobility::move()
{
    lastPosition = positionAt(simTime());
    lastVelocity = segment.state.velocity;
}

ExternalSegmentMobility::BoundaryState ExternalSegmentMobility::getBoundaryState() const
{
    Enter_Method_Silent();
    const auto now = simTime();
    if (now != segment.start && now != segment.end)
        throw cRuntimeError("External motion snapshot requires a segment boundary");
    return {positionAt(now), segment.state.velocity, segment.state.yawDeg};
}

ExternalSegmentMobility::Segment ExternalSegmentMobility::prepareSegment(const Coord& velocity, double yawDeg, simtime_t duration) const
{
    Enter_Method_Silent();
    const auto now = simTime();
    if (now != segment.end || duration <= SIMTIME_ZERO || duration.raw() > std::numeric_limits<int64_t>::max() - now.raw())
        throw cRuntimeError("Invalid duration or boundary for the next external motion segment");
    Segment candidate{{positionAt(now), velocity, yawDeg}, now, now + duration};
    validateSegment(candidate);
    candidate.state.yawDeg = std::fmod(candidate.state.yawDeg, 360.0);
    return candidate;
}

void ExternalSegmentMobility::installSegment(const Segment& prepared)
{
    Enter_Method_Silent();
    ASSERT(prepared.start == simTime() && prepared.start == segment.end);
    segment = prepared;
    lastPosition = segment.state.position;
    lastVelocity = segment.state.velocity;
    lastUpdate = simTime();
    initializeOrientation();
}

void ExternalSegmentMobility::publishSegment()
{
    Enter_Method_Silent();
    emitMobilityStateChangedSignal();
}

} // namespace inet
