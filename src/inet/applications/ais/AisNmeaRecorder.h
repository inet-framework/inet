// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISNMEARECORDER_H
#define __INET_AISNMEARECORDER_H

#include <fstream>

#include "inet/common/SimpleModule.h"

namespace inet::ais {

class INET_API AisNmeaRecorder : public SimpleModule, public cListener
{
  protected:
    std::ofstream output;
    cModule *reporting = nullptr;
    cModule *mac = nullptr;
    simsignal_t sentenceEncodedSignal;
    simsignal_t receivedSignal;
    simsignal_t transmittedSignal;
    int sequenceId = 0;
    long emittedSentences = 0;
    long unsupportedBandReports = 0;

    int numInitStages() const override { return NUM_INIT_STAGES; }
    void initialize(int stage) override;
    void finish() override;
    void handleMessage(cMessage *message) override;
    void receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details) override;

};

} // namespace inet::ais

#endif
