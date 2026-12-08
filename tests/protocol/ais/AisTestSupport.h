// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISTESTSUPPORT_H
#define __INET_AISTESTSUPPORT_H

#include "inet/linklayer/ais/AisMessageSerializer.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::aistest {

class ObservationProbe : public cSimpleModule, public cListener
{
  protected:
    struct Observation {
        std::string station;
        bool transmit;
        simtime_t time;
        simtime_t frameStart;
        int frequency;
        Ptr<const ais::AisMessage> report;
        double bandwidth;
        simtime_t frameEnd;
    };

    std::vector<Observation> observations;
    simsignal_t transmitted;
    simsignal_t received;

    virtual void initialize() override
    {
        transmitted = registerSignal("reportTransmitted");
        received = registerSignal("reportReceived");
        getParentModule()->subscribe(transmitted, this);
        getParentModule()->subscribe(received, this);
    }

    virtual void receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *) override
    {
        const auto packet = check_and_cast<Packet *>(value);
        const auto band = packet->getTag<SignalBandInd>();
        const auto timing = packet->findTag<SignalTimeInd>();
        observations.push_back({source->getParentModule()->getFullName(), signal == transmitted,
            simTime(), timing ? timing->getStartTime() : simTime(),
            int(band->getCenterFrequency().get()), packet->peekAtFront<ais::AisMessage>(),
            band->getBandwidth().get(), timing ? timing->getEndTime() : simTime()});
    }

    std::vector<Observation> select(const char *station, bool transmit, int firstId, int lastId) const
    {
        std::vector<Observation> result;
        for (const auto& event : observations)
            if (event.station == station && event.transmit == transmit &&
                event.report->getMessageId() >= unsigned(firstId) && event.report->getMessageId() <= unsigned(lastId))
                result.push_back(event);
        return result;
    }

    virtual void verify() const = 0;

    using cListener::finish;

    virtual void finish() override
    {
        verify();
        EV << "AIS protocol observations passed\n";
    }
};

} // namespace inet::aistest

#endif
