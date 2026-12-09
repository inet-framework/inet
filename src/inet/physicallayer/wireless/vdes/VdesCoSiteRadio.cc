// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdesCoSiteRadio.h"

#include <algorithm>

#include "inet/physicallayer/wireless/common/signal/WirelessSignal.h"

namespace inet::physicallayer {

Define_Module(VdesCoSiteRadio);

void VdesCoSiteRadio::initialize(int stage)
{
    AisTunableRadio::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        coordinator = check_and_cast<const IVdesOwnTransmissionState *>(getModuleByPath(par("transmissionCoordinatorModule")));
        const auto value = par("vdesService").intValue();
        if (value < 0 || value > 3)
            throw cRuntimeError("Invalid VDES reception service");
        service = static_cast<IVdesOwnTransmissionState::Service>(value);
        coSiteDrop = registerSignal("coSiteDrop");
    }
}

void VdesCoSiteRadio::endReception(cMessage *timer)
{
    if (std::find(attemptedReceptionTimers.begin(), attemptedReceptionTimers.end(), timer) != attemptedReceptionTimers.end()) {
        const auto signal = check_and_cast<const WirelessSignal *>(timer->getControlInfo());
        const auto arrival = signal->getArrival();
        if (coordinator->impairsReception(service, arrival->getStartTime(), arrival->getEndTime())) {
            abortReception(timer);
            emit(coSiteDrop, 1L);
        }
    }
    AisTunableRadio::endReception(timer);
}

} // namespace inet::physicallayer
