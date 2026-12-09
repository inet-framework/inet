// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdesReceiver.h"

#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::physicallayer {

Define_Module(VdesReceiver);

bool VdesReceiver::computeIsReceptionSuccessful(const IListening *listening, const IReception *reception,
    IRadioSignal::SignalPart part, const IInterference *interference, const ISnir *snir) const
{
    if (!GenericReceiver::computeIsReceptionSuccessful(listening, reception, part, interference, snir))
        return false;
    const auto packet = reception->getTransmission()->getPacket();
    const auto& mode = getVdesPhyMode(19);
    if (ignoreInterference || packet->getDataLength() != B(1 + mode.informationBytes) ||
        packet->peekAtFront<BytesChunk>(B(1))->getByte(0) != mode.linkId)
        return true;
    // M.2092-2 Table 8 gives the nominal AWGN symbol threshold for Link ID 19.
    const auto symbolSnir = snir->getMean() * mode.bandwidth.get() / mode.symbolRate;
    return symbolSnir >= std::pow(10., 10.2 / 10);
}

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
