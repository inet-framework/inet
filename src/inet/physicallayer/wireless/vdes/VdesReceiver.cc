// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdesReceiver.h"

#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::physicallayer {

Define_Module(VdesReceiver);

const IReceptionResult *VdesReceiver::computeReceptionResult(const IListening *listening, const IReception *reception,
    const IInterference *interference, const ISnir *snir,
    const std::vector<const IReceptionDecision *> *decisions) const
{
    const auto analog = check_and_cast<const ScalarReceptionAnalogModel *>(reception->getAnalogModel());
    const auto result = GenericReceiver::computeReceptionResult(listening, reception, interference, snir, decisions);
    auto packet = const_cast<Packet *>(result->getPacket());
    auto band = packet->addTagIfAbsent<SignalBandInd>();
    band->setCenterFrequency(analog->getCenterFrequency());
    band->setBandwidth(analog->getBandwidth());
    return result;
}

} // namespace inet::physicallayer
