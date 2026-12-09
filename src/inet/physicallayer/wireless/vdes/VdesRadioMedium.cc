// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdesRadioMedium.h"

#include "inet/common/ModuleAccess.h"

namespace inet::physicallayer {

Define_Module(VdesRadioMedium);

bool VdesRadioMedium::usesSameEquipment(const IRadio *receiver, const ITransmission *transmission) const
{
    const auto receiverNode = findContainingNode(dynamic_cast<const cModule *>(receiver));
    if (!receiverNode || !receiverNode->hasPar("vdesEquipment") || !receiverNode->par("vdesEquipment").boolValue())
        return false;
    const auto transmitter = getRadio(transmission->getTransmitterRadioId());
    return receiverNode == findContainingNode(dynamic_cast<const cModule *>(transmitter));
}

bool VdesRadioMedium::isPotentialReceiver(const IRadio *receiver, const ITransmission *transmission) const
{
    return !usesSameEquipment(receiver, transmission) && RadioMedium::isPotentialReceiver(receiver, transmission);
}

bool VdesRadioMedium::isInterferingTransmission(const ITransmission *transmission, const IListening *listening) const
{
    return !usesSameEquipment(listening->getReceiverRadio(), transmission) &&
           RadioMedium::isInterferingTransmission(transmission, listening);
}

bool VdesRadioMedium::isInterferingTransmission(const ITransmission *transmission, const IReception *reception) const
{
    return !usesSameEquipment(reception->getReceiverRadio(), transmission) &&
           RadioMedium::isInterferingTransmission(transmission, reception);
}

} // namespace inet::physicallayer
