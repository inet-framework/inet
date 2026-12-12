// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_TEST_WIFICARRIERSENSEAUDIT_H
#define __INET_TEST_WIFICARRIERSENSEAUDIT_H

#include "inet/common/Simsignals.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Frame_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Radio.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Transmission.h"

namespace inet::ieee80211 {

class WifiCarrierSenseAudit : public cSimpleModule, public cListener
{
    using IRadio = physicallayer::IRadio;
    IRadio *host1 = nullptr;
    IRadio *host2 = nullptr;
    simtime_t firstStart = -1;
    simtime_t firstEnd = -1;
    simtime_t secondStart = -1;
    simtime_t sensedStart = -1;
    simtime_t sensedEnd = -1;
    bool simultaneous = false;
    bool requireEnergyOnly = false;

  protected:
    using cListener::finish;
    using cListener::receiveSignal;

    void initialize() override
    {
        simultaneous = par("simultaneous");
        requireEnergyOnly = par("energyOnly");
        auto firstRadio = getModuleByPath("^.host1.wlan[0].radio");
        auto secondRadio = getModuleByPath("^.host2.wlan[0].radio");
        host1 = check_and_cast<IRadio *>(firstRadio);
        host2 = check_and_cast<IRadio *>(secondRadio);
        firstRadio->subscribe(transmissionStartedSignal, this);
        secondRadio->subscribe(transmissionStartedSignal, this);
        secondRadio->subscribe(IRadio::receptionStateChangedSignal, this);
    }

    void receiveSignal(cComponent *source, simsignal_t id, cObject *object, cObject *) override
    {
        auto tx = check_and_cast<const physicallayer::Ieee80211Transmission *>(object);
        auto packet = tx->getPacket();
        auto phy = physicallayer::Ieee80211Radio::peekIeee80211PhyHeaderAtFront(packet);
        auto header = packet->peekAt<Ieee80211MacHeader>(phy->getChunkLength());
        if (header->getType() != ST_DATA)
            return;
        if (dynamic_cast<IRadio *>(source) == host1 && firstStart < SIMTIME_ZERO) {
            firstStart = tx->getStartTime();
            firstEnd = tx->getEndTime();
        }
        else if (dynamic_cast<IRadio *>(source) == host2 && secondStart < SIMTIME_ZERO)
            secondStart = tx->getStartTime();
    }

    void receiveSignal(cComponent *, simsignal_t, intval_t state, cObject *) override
    {
        if (simultaneous || firstStart < SIMTIME_ZERO || sensedEnd >= SIMTIME_ZERO)
            return;
        if (sensedStart < SIMTIME_ZERO && (state == IRadio::RECEPTION_STATE_BUSY || state == IRadio::RECEPTION_STATE_RECEIVING))
            sensedStart = simTime();
        if (sensedStart >= SIMTIME_ZERO && requireEnergyOnly && state == IRadio::RECEPTION_STATE_RECEIVING)
            throw cRuntimeError("A signal below sensitivity must affect carrier sense without being decoded");
        if (sensedStart >= SIMTIME_ZERO && state == IRadio::RECEPTION_STATE_IDLE)
            sensedEnd = simTime();
    }

    void finish() override
    {
        if (firstStart < SIMTIME_ZERO || secondStart < SIMTIME_ZERO)
            throw cRuntimeError("Each station must put its selected DATA PPDU on the medium");
        if (simultaneous) {
            if (firstStart != secondStart || firstEnd <= secondStart)
                throw cRuntimeError("The simultaneous stations must begin their DATA before the other signal arrives");
        }
        else {
            const auto flight = SimTime(2, SIMTIME_US);
            const auto difs = SimTime(28, SIMTIME_US);
            if (sensedStart != firstStart + flight || sensedEnd != firstEnd + flight ||
                    secondStart < sensedEnd + difs)
                throw cRuntimeError("The second station must sense the selected PPDU through its actual end and defer by DIFS");
        }
        EV_INFO << "Selected carrier-sense timings verified.\n";
    }
};

Define_Module(WifiCarrierSenseAudit);

} // namespace inet::ieee80211

#endif
