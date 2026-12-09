// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/mobility/base/MovingMobilityBase.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace inet::vdes::sat {

class VdesSatelliteTrajectory : public MovingMobilityBase
{
  private:
    struct Sample
    {
        simtime_t time;
        Coord position;
    };

    std::vector<Sample> samples;
    double maximumSpeed = 0;

    static double field(const cXMLElement& element, const char *name)
    {
        const auto text = element.getAttribute(name);
        if (text == nullptr || *text == '\0')
            throw cRuntimeError("Satellite trajectory sample is missing %s", name);
        char *end = nullptr;
        const auto value = std::strtod(text, &end);
        if (end == text || *end != '\0' || !std::isfinite(value))
            throw cRuntimeError("Invalid satellite trajectory sample %s", name);
        return value;
    }

  protected:
    virtual void initialize(int stage) override
    {
        MovingMobilityBase::initialize(stage);
        if (stage != INITSTAGE_LOCAL)
            return;
        for (const auto sample : par("trajectory").xmlValue()->getChildrenByTagName("sample")) {
            const auto time = SimTime(field(*sample, "time"));
            const Coord position(field(*sample, "x"), field(*sample, "y"), field(*sample, "z"));
            if (time < SIMTIME_ZERO || (!samples.empty() && time <= samples.back().time))
                throw cRuntimeError("Satellite trajectory requires strictly increasing nonnegative sample times");
            if (!samples.empty())
                maximumSpeed = std::max(maximumSpeed, position.distance(samples.back().position) / (time - samples.back().time).dbl());
            samples.push_back({time, position});
        }
        if (samples.empty())
            throw cRuntimeError("Satellite trajectory requires at least one ECEF sample");
    }

    virtual void setInitialPosition() override { move(); }

    virtual void move() override
    {
        const auto now = simTime();
        const auto next = std::upper_bound(samples.begin(), samples.end(), now, [](simtime_t time, const Sample& sample) {
            return time < sample.time;
        });
        nextChange = next == samples.end() ? SimTime(-1) : next->time;
        stationary = next == samples.end();
        if (next == samples.begin() || next == samples.end()) {
            lastPosition = next == samples.begin() ? samples.front().position : samples.back().position;
            lastVelocity = Coord::ZERO;
        }
        else {
            const auto& previous = *std::prev(next);
            lastVelocity = (next->position - previous.position) / (next->time - previous.time).dbl();
            lastPosition = previous.position + lastVelocity * (now - previous.time).dbl();
        }
    }

  public:
    virtual double getMaxSpeed() const override { return maximumSpeed; }
};

Define_Module(VdesSatelliteTrajectory);

} // namespace inet::vdes::sat
