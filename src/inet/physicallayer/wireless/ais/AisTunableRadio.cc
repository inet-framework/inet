// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/ais/AisTunableRadio.h"

#include "inet/physicallayer/wireless/ais/AisReceiver.h"

namespace inet::physicallayer {

Define_Module(AisTunableRadio);

void AisTunableRadio::tune(Hz frequency)
{
    Enter_Method("tune()");
    const bool receiving = getRadioMode() == RADIO_MODE_RECEIVER;
    if (receiving)
        setRadioMode(RADIO_MODE_SLEEP);
    check_and_cast<AisReceiver *>(getSubmodule("receiver"))->setFrequency(frequency);
    emit(listeningChangedSignal, intval_t(0));
    if (receiving)
        setRadioMode(RADIO_MODE_RECEIVER);
}

} // namespace inet::physicallayer
