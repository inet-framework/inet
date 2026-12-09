// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdeSatellitePathLoss.h"

#include <algorithm>

#include "inet/common/geometry/common/Wgs84.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"

namespace inet::physicallayer {

Define_Module(VdeSatellitePathLoss);

namespace {

bool isSatellite(const IRadio *radio)
{
    for (auto module = dynamic_cast<const cModule *>(radio); module != nullptr; module = module->getParentModule())
        if (module->getProperties()->get("vdesSatellite") != nullptr)
            return true;
    return false;
}

class BlockedSatellitePath : public IReceptionPathLoss
{
  public:
    virtual double computePathLoss(Hz) const override { return 0; }
    virtual std::ostream& printToStream(std::ostream& stream, int, int) const override
    {
        return stream << "BlockedSatellitePath";
    }
};

} // namespace

bool VdeSatellitePathLoss::isVisible(const Coord& source, const Coord& destination)
{
    // A micrometer absorbs floating-point error in constructed range-boundary inputs.
    if (source.distance(destination) > MAXIMUM_SLANT_RANGE + 1e-6)
        return false;
    const auto scale = [](const Coord& value) {
        return Coord(value.x / wgs84::SEMI_MAJOR_AXIS, value.y / wgs84::SEMI_MAJOR_AXIS, value.z / wgs84::SEMI_MINOR_AXIS);
    };
    const auto first = scale(source);
    const auto delta = scale(destination) - first;
    const auto squaredLength = delta.squareLength();
    const auto along = squaredLength == 0 ? 0. : std::clamp(-(first * delta) / squaredLength, 0., 1.);
    // The squared-norm tolerance corresponds to less than a millimeter at the ellipsoid surface.
    return (first + delta * along).squareLength() >= 1 - 1e-10;
}

Ptr<const IReceptionPathLoss> VdeSatellitePathLoss::computeReceptionPathLoss(const IRadio *receiver,
    const ITransmission *transmission, const IArrival *arrival) const
{
    if (isSatellite(receiver) || isSatellite(transmission->getTransmitterRadio())) {
        if (transmission->getMedium()->getPropagation()->getPropagationSpeed() != mps(299792458))
            throw cRuntimeError("The VDE-SAT range profile requires propagation at 299792458 m/s");
        if (!isVisible(transmission->getStartPosition(), arrival->getStartPosition()))
            return makeShared<BlockedSatellitePath>();
    }
    return FreeSpacePathLoss::computeReceptionPathLoss(receiver, transmission, arrival);
}

} // namespace inet::physicallayer
