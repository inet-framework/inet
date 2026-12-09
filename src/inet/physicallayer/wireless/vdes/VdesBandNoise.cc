// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdesBandNoise.h"

#include "inet/common/math/Functions.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarNoise.h"
#include "inet/physicallayer/wireless/common/radio/packetlevel/BandListening.h"

namespace inet::physicallayer {

Define_Module(VdesBandNoise);

const INoise *VdesBandNoise::computeNoise(const IListening *listening) const
{
    const auto band = check_and_cast<const BandListening *>(listening);
    const auto start = listening->getStartTime();
    const auto end = listening->getEndTime();
    const auto width = band->getBandwidth();
    const auto noisePower = power * (width.get() / bandwidth.get());
    const auto function = makeShared<math::Boxcar1DFunction<W, simtime_t>>(start, end, noisePower);
    return new ScalarNoise(start, end, band->getCenterFrequency(), width, function);
}

} // namespace inet::physicallayer
