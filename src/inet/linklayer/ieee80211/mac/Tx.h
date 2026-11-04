//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TX_H
#define __INET_TX_H

#include "inet/common/SimpleModule.h"
#include "inet/linklayer/ieee80211/mac/contract/ITx.h"

namespace inet {
namespace ieee80211 {

class Ieee80211Mac;
class IRx;

/**
 * The default implementation of ITx.
 */
class INET_API Tx : public SimpleModule, public ITx
{
  protected:
    ITx::ICallback *txCallback = nullptr;
    ITx::IAggregateCallback *aggregateCallback = nullptr;
    Ieee80211Mac *mac = nullptr;
    IRx *rx = nullptr;
    Packet *frame = nullptr;
    cMessage *endIfsTimer = nullptr;
    cMessage *startDeadlineTimer = nullptr;
    simtime_t transmissionStartTime;
    int64_t transmissionRequestId = -1;
    // Aggregate requests are local to this Tx. Ordinary frame message IDs are nonnegative.
    int64_t nextAggregateRequestId = -2;
    bool transmitting = false;
    bool updateLocalNav = false;

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessage(cMessage *msg) override;
    void scheduleTransmissionStart(int64_t id, simtime_t ifs, int64_t *requestId);
    void clearPendingTransmission();

  public:
    Tx() {}
    ~Tx();

    virtual void transmitFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, bool updateLocalNav, ITx::ICallback *txCallback, int64_t *requestId = nullptr) override;
    virtual void transmitFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, simtime_t ifs, bool updateLocalNav, ITx::ICallback *txCallback, int64_t *requestId = nullptr) override;
    virtual bool cancelPendingTransmission(int64_t requestId) override;
    virtual bool startPendingTransmission(int64_t requestId) override;
    void transmitAggregate(simtime_t ifs, IAggregateCallback *callback) override;
    bool cancelPendingAggregate(IAggregateCallback *callback) override;
    void finalizeMpdu(Packet *packet) override;
    [[nodiscard]] bool hasTransmission() const override { return txCallback != nullptr || aggregateCallback != nullptr; }
    virtual void radioTransmissionFinished() override;
};

} // namespace ieee80211
} // namespace inet

#endif
