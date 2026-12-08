//
// Copyright (C) 2020 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (association, HT capability, and operational rate state)
//


#ifndef __INET_IEEE80211MIB_H
#define __INET_IEEE80211MIB_H

#include <memory>

#include "inet/common/SimpleModule.h"
#include "inet/linklayer/common/MacAddress.h"
#include "inet/linklayer/ieee80211/mib/Ieee80211HtCapabilities.h"
#include "inet/linklayer/ieee80211/mib/Ieee80211RateSet.h"
#include "inet/linklayer/ieee80211/mib/Ieee80211VhtCapabilities.h"

namespace inet {

namespace physicallayer {
class Ieee80211ModeSet;
class IIeee80211Band;
}

namespace ieee80211 {

class INET_API Ieee80211Mib : public SimpleModule
{
  public:
    // Emitted after a committed rate, HT capability, or channel-operation change.
    // The value is true. There are no details or ownership transfers.
    static simsignal_t rateStateChangedSignal;
    static simsignal_t bssStateChangedSignal;

    enum Mode {
        INFRASTRUCTURE,
        INDEPENDENT,
        MESH
    };

    enum BssStationType {
        ACCESS_POINT,
        STATION
    };

    enum BssMemberStatus {
        NOT_AUTHENTICATED,
        AUTHENTICATED,
        ASSOCIATED
    };

    class INET_API BssData {
      public:
        std::string ssid;
        MacAddress bssid;
    };

    class INET_API BssStationData {
      public:
        BssStationType stationType = static_cast<BssStationType>(-1);
        bool isAssociated = false;
    };

    class INET_API BssAccessPointData {
      public:
        std::map<MacAddress, BssMemberStatus> stations;
        std::map<MacAddress, short> associationIds;
    };

    class INET_API PeerHtState {
      public:
        bool valid = false;
        Ieee80211HtCapabilities advertisedCapabilities;
        std::shared_ptr<const Ieee80211NegotiatedHtCapabilities> negotiatedCapabilities;
    };

    struct PeerVhtState {
        Ieee80211VhtCapabilities advertisedCapabilities;
        Ieee80211VhtOperation operation;
    };

  public:
    MacAddress address;
    Mode mode = static_cast<Mode>(-1);
    bool qos = false;
    bool infrastructureManagementExchangesFrames = false;

  private:
    BssData bssData;
    BssStationData bssStationData;
    BssAccessPointData bssAccessPointData;

    // This is a deliberately model-backed subset, not a full Annex C HT MIB implementation.
    bool localHtCapabilitiesValid = false;
    Ieee80211HtCapabilities localHtCapabilities;
    uint64_t vhtCapabilityGeneration = 0;
    bool localVhtCapabilitiesValid = false;
    Ieee80211VhtCapabilities localVhtCapabilities;
    Ieee80211VhtOperation localVhtOperation;

  private:
    Ieee80211HtOperation htOperation;
    bool localCapabilitiesPrepared = false;
    bool primaryChannelAvailable = false;
    bool bssActive = false;
    bool htOperationPresent = false;
    const physicallayer::IIeee80211Band *operationBand = nullptr;
    bool stateChangePending = false;
    bool rateChangePending = false;
    bool publishingStateChange = false;

    void checkStateMutation() const;
    std::map<MacAddress, short> associationIdReservations;
    std::map<MacAddress, PeerHtState> peerHtStates;
    Ieee80211RateSetState localRateSet;
    Ieee80211RateSetState bssRateSet;
    std::map<MacAddress, Ieee80211RateSetState> peerRateSets;
    bool updateBssAndPeerRateSets(const Ieee80211RateSetState& bssRateSet,
            const MacAddress& peerAddress, const Ieee80211RateSetState& peerRateSet);
    std::map<MacAddress, PeerVhtState> peerVhtStates;
    int appliedChannel = -1;
    Hz appliedOperatingWidth = Hz(0);
    int associatedChannel = -1;
    Hz associatedOperatingWidth = Hz(0);

  protected:
    virtual void initialize(int stage) override;

  public:
    const BssData& getBssData() const { return bssData; }
    const BssStationData& getBssStationData() const { return bssStationData; }
    const BssAccessPointData& getBssAccessPointData() const { return bssAccessPointData; }
    const Ieee80211HtCapabilities& getLocalHtCapabilities() const { return localHtCapabilities; }
    void configureBssRole(BssStationType stationType, const std::string& ssid = "");
    void setAssociated(bool associated);
    BssMemberStatus getPeerAssociationStatus(const MacAddress& address) const;
    void setPeerAssociationStatus(const MacAddress& address, BssMemberStatus status);
    void removePeerAssociation(const MacAddress& address);
    static const char *getModeStr(Ieee80211Mib::Mode mode);
    static const char *getStationTypeStr(Ieee80211Mib::BssStationType stationType);
    std::string getSsidStr() const;
    short reserveAssociationId(const MacAddress& address);
    short commitAssociationId(const MacAddress& address);
    void cancelAssociationIdReservation(const MacAddress& address);
    short allocateAssociationId(const MacAddress& address);
    void releaseAssociationId(const MacAddress& address);
    void clearAssociationIds();
    // Initialization/preparation only. A changed profile requires inactive BSS and no peers.
    void installLocalHtCapabilities(const Ieee80211HtCapabilities& capabilities, bool htSupported);
    bool hasPreparedLocalCapabilities() const { return localCapabilitiesPrepared; }
    bool isLocalHtCapable() const { return localHtCapabilitiesValid; }
    bool hasActiveBss() const { return bssActive; }
    bool hasHtOperation() const { return bssActive && htOperationPresent; }
    const physicallayer::IIeee80211Band *getOperationBand() const { return operationBand; }
    void commitBss(const std::string& ssid, const MacAddress& bssid, const physicallayer::IIeee80211Band *band,
            int channel, const Ieee80211HtOperation *operation, Hz operatingWidth = Hz(0));
    void clearBss();
    // Management publishes only after its required transaction/timer bookkeeping.
    // Synchronous observers may query state; nested mutation is rejected.
    void publishStateChange();
    bool hasPrimaryChannel() const { return primaryChannelAvailable; }
    int requirePrimaryChannel() const;
    void setAppliedOperatingChannel(int channel, Hz width);
    void setAssociatedOperatingChannel(int channel, Hz width);
    bool isBondedTuningApplied() const { return appliedOperatingWidth != Hz(0); }
    bool isAssociatedOperatingChannelApplied() const {
        return associatedOperatingWidth == Hz(0) ||
                (associatedChannel == appliedChannel && associatedOperatingWidth == appliedOperatingWidth);
    }
    const Ieee80211HtOperation& getHtOperation() const;
    bool relationshipAllowsHt(const MacAddress& address) const;
    const PeerHtState *findPeerCapabilities(const MacAddress& address) const;
    const PeerHtState *findPeerHtState(const MacAddress& address) const;
    void setPeerHtCapabilities(const MacAddress& address, const Ieee80211HtCapabilities& capabilities);
    void removePeerHtCapabilities(const MacAddress& address);
    void clearPeerHtCapabilities();

    // Views remain valid until the corresponding update or clear operation.
    const Ieee80211RateSetState& getLocalRateSet() const { return localRateSet; }
    const Ieee80211RateSetState& getBssRateSet() const { return bssRateSet; }
    const Ieee80211RateSetState *findPeerRateSet(const MacAddress& address) const;
    void setLocalRateSet(const Ieee80211RateSetState& rateSet);
    void setBssRateSet(const Ieee80211RateSetState& rateSet);
    void installBssAndPeerRateSets(const Ieee80211RateSetState& bssRateSet,
            const MacAddress& peerAddress, const Ieee80211RateSetState& peerRateSet);
    // Commit HT and rate state before notification. Null capabilities remove peer HT state.
    void installBssAndPeerState(const Ieee80211RateSetState& bssRateSet,
            const MacAddress& peerAddress, const Ieee80211RateSetState& peerRateSet,
            const Ieee80211HtCapabilities *capabilities, const Ieee80211VhtCapabilities *vhtCapabilities = nullptr,
            const Ieee80211VhtOperation *vhtOperation = nullptr);
    // Clear BSS rates and the selected peer's HT and rate state before notification.
    void clearBssAndPeerState(const MacAddress& peerAddress);
    // Clear BSS rates and all peer HT and rate state before notification.
    void clearBssAndAllPeerStates();
    // Clear AP station/AID tables, BSS rates, and peer state before notification.
    void clearAccessPointState();
    void clearBssRateSet();
    void removePeerRateSet(const MacAddress& address);
    void clearPeerRateSets();
    void installLocalVhtCapabilities(const Ieee80211VhtCapabilities& capabilities, bool supported);
    const Ieee80211VhtCapabilities& getLocalVhtCapabilities() const { return localVhtCapabilities; }
    const Ieee80211VhtOperation& getLocalVhtOperation() const { return localVhtOperation; }
    uint64_t getVhtCapabilityGeneration() const { return vhtCapabilityGeneration; }
    bool isVhtOperationSupported() const { return localVhtCapabilitiesValid; }
    const PeerVhtState *findPeerVhtState(const MacAddress& address) const;
    void setPeerVhtCapabilities(const MacAddress& address, const Ieee80211VhtCapabilities& capabilities, const Ieee80211VhtOperation& operation);
    void removePeerVhtCapabilities(const MacAddress& address);
    void removePeerCapabilities(const MacAddress& address);
    void clearPeerCapabilities();
};

} // namespace ieee80211

} // namespace inet

#endif
