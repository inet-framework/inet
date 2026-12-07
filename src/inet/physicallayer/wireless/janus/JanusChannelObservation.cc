// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/janus/JanusChannelObservation.h"

#include "inet/common/math/Functions.h"
#include "inet/mobility/contract/IMobility.h"
#include "inet/physicallayer/wireless/common/analogmodel/dimensional/DimensionalNoise.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"

namespace inet::janus {

using namespace physicallayer;
using namespace math;

W measureJanusChannelPower(const IRadio& radio, simtime_t start, simtime_t end)
{
    if (start >= end)
        throw cRuntimeError("JANUS channel observation requires a positive duration");
    const auto position = radio.getAntenna()->getMobility()->getCurrentPosition();
    const auto medium = radio.getMedium();
    auto listening = std::unique_ptr<const IListening>(radio.getReceiver()->createListening(&radio, start, end, position, position));
    auto interference = std::unique_ptr<const IInterference>(medium->computeInterference(&radio, listening.get()));
    auto noise = std::unique_ptr<const INoise>(medium->getAnalogModel()->computeNoise(listening.get(), interference.get()));
    const auto dimensionalNoise = check_and_cast<const DimensionalNoise *>(noise.get());
    const Point<simsec> first{simsec(start)};
    const Point<simsec> last{simsec(end)};
    auto inBandPower = integrate<WpHz, Domain<simsec, Hz>, 0b10, W, Domain<simsec>>(dimensionalNoise->getPower());
    return inBandPower->getMean(Interval<simsec>(first, last, 0b1, 0b0, 0b0));
}

} // namespace inet::janus
