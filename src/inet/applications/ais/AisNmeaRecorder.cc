// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/ais/AisNmeaRecorder.h"

#include <cmath>

#include "inet/applications/ais/AisNmeaEncoder.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/BitsChunk.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::ais {


Define_Module(AisNmeaRecorder);

void AisNmeaRecorder::initialize(int stage)
{
    SimpleModule::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        sentenceEncodedSignal = registerSignal("sentenceEncoded");
        receivedSignal = registerSignal("reportReceived");
        transmittedSignal = registerSignal("reportTransmitted");
        const char *path = par("outputFile");
        if (*path) {
            output.exceptions(std::ios::failbit | std::ios::badbit);
            output.open(path, std::ios::binary);
        }
        WATCH(emittedSentences);
        WATCH(unsupportedBandReports);
    }
    else if (stage == INITSTAGE_LAST) {
        auto station = getModuleByPath(par("stationModule"));
        if (!station || !(reporting = station->getSubmodule("reporting")) || !(mac = station->getSubmodule("mac")))
            throw cRuntimeError("stationModule must identify an AIS station with reporting and mac modules");
        reporting->subscribe(receivedSignal, this);
        if (par("recordOwnReports").boolValue())
            mac->subscribe(transmittedSignal, this);
    }
}

void AisNmeaRecorder::finish()
{
    if (output.is_open()) {
        output.flush();
        output.close();
    }
    recordScalar("emittedSentences", emittedSentences);
    recordScalar("unsupportedBandReports", unsupportedBandReports);
}

void AisNmeaRecorder::handleMessage(cMessage *message)
{
    throw cRuntimeError("Unexpected message %s", message->getName());
}

void AisNmeaRecorder::receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details)
{
    Enter_Method_Silent();
    auto packet = check_and_cast<const Packet *>(value);
    auto band = packet->findTag<SignalBandInd>();
    const bool own = signal == transmittedSignal;
    double frequency = band ? band->getCenterFrequency().get() : NaN;
    if (!band || !std::isfinite(frequency) || (!own && (!std::isfinite(band->getBandwidth().get()) || band->getBandwidth().get() <= 0)) ||
        (frequency != 161975000 && frequency != 162025000)) {
        if (++unsupportedBandReports == 1)
            EV_WARN << "Skipping AIS reports with an unsupported or unverified band" << EV_ENDL;
        return;
    }
    auto sentences = AisNmeaEncoder::encode(packet->peekDataAsBits()->getBits(), own, frequency == 161975000 ? 'A' : 'B', sequenceId);
    for (const auto& sentence : sentences) {
        if (output.is_open())
            output.write(sentence.data(), sentence.size());
        emit(sentenceEncodedSignal, sentence.c_str());
        ++emittedSentences;
    }
    if (sentences.size() > 1)
        sequenceId = (sequenceId + 1) % 10;
}

} // namespace inet::ais
