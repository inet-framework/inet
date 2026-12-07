//
// Copyright (C) 2006 OpenSim Ltd.
// Copyright (C) 2001 Eric Wu and Steve Woon, Monash University, Melbourne, Australia
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (HT management elements and DSSS channel advertisement)
//

//
// Required for MacAddress declarations
//
import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;
import inet.linklayer.ieee80211.mac.Ieee80211Frame;
import inet.linklayer.common.MacAddress;

namespace inet::ieee80211;

//
// Capability Information field format. This structure is not used
// by the model, because its fields are related to features not supported by
// this model (PCF, privacy, and beacons in ad-hoc mode); the frame formats
// carry the field as the plain 16-bit capabilityInformation value instead.
// It is only provided here for completeness.
//
struct Ieee80211CapabilityInformation
{
    bool ESS;
    bool IBSS;
    bool CFPollable;
    bool CFPollRequest;
    bool privacy;
    bool DelayedBlockAck;
    bool InmediateBlockAck;
}

//
// Additional parameters for handover decisions
// (Not part of standard, for experimental purposes)
//
struct Ieee80211HandoverParameters
{
    @packetData;
    double avgBackoffTime;
    double avgWaitTime;
    double avgErrorRate;
    double estAvailBW;
}

//
// 802.11 reason code; values correspond to the standard.
//
enum Ieee80211ReasonCode
{

    RC_UNSPECIFIED = 1;
    RC_PREV_AUTH_EXPIRED = 2;
    RC_DEAUTH_MS_LEAVING = 3;
    RC_DISASS_INACTIVITY = 4;
    RC_DISASS_TOO_MANY_MS = 5;
    RC_NONAUTH_CLASS2 = 6;
    RC_NONASS_CLASS3 = 7;
    RC_DIASS_MS_LEAVING = 8;
    RC_NONAUTH_ASS_REQUEST = 9;
    RC_MESH_PEERING_CANCELLED = 52;
    RC_MESH_MAX_PEERS = 53;
    RC_MESH_CONFIGURATION_POLICY_VIOLATION = 54;
    RC_MESH_CLOSE_RCVD = 55;
    RC_MESH_MAX_RETRIES = 56;
    RC_MESH_CONFIRM_TIMEOUT = 57;
    RC_MESH_INVALID_GTK = 58;
    RC_MESH_INCONSISTENT_PARAMETERS = 59;
    RC_MESH_INVALID_SECURITY_CAPABILITY = 60;
    RC_MESH_PATH_ERROR_NO_PROXY_INFORMATION = 61;
    RC_MESH_PATH_ERROR_NO_FORWARDING_INFORMATION = 62; // IEEE Std 802.11-2024, Table 9-79
    RC_MESH_PATH_ERROR_DESTINATION_UNREACHABLE = 63;
    RC_MAC_ADDRESS_ALREADY_EXISTS_IN_MBSS = 64;
    RC_MESH_CHANNEL_SWITCH_REGULATORY_REQUIREMENTS = 65;
    RC_MESH_CHANNEL_SWITCH_UNSPECIFIED = 66;
}

//
// 802.11 status code; values correspond to the standard.
//
enum Ieee80211StatusCode
{

    SC_SUCCESSFUL = 0;
    SC_UNSPECIFIED = 1;
    SC_UNSUP_CAP = 10;
    SC_REASS_DENIED = 11;
    SC_ASS_DENIED_UNKNOWN = 12;
    SC_AUTH_ALG0_UNSUP = 13;
    SC_AUTH_OUT_OF_SEQ = 14;
    SC_AUTH_CHALLENGE_FAIL = 15;
    SC_AUTH_TIMEOUT = 16;
    SC_ASS_TOO_MANY_MS = 17;
    SC_DATARATE_UNSUP = 18;
    SC_AUTH_REJECT_ANTI_CLOGING = 76;
    SC_AUTH_REJECT_FINITE_CYC_GROUP_UNS = 77;
    SC_TBTT_REQUEST = 78;
}

enum Ieee80211HwmpCode
{
    IE11S_GANN = 125;
    IE11S_RANN = 126;
    IE11S_PREQ = 130;
    IE11S_PREP = 131;
    IE11S_PERR = 132;
}

//
// Structure to store supported rates
//
struct Ieee80211SupportedRatesElement
{
    short numRates; // number of rates (1..8)
    double rate[8]; // in Mbit/s; should be multiple of 500 kbit/s
    bool basicRate[8]; // BSS membership/basic-rate bit
}

// IEEE Std 802.11-2024, 9.4.2.11: overflow of Supported Rates.
struct Ieee80211ExtendedSupportedRatesElement
{
    short numRates; // number of rates (1..255)
    double rate[255]; // in Mbit/s; should be multiple of 500 kbit/s
    bool basicRate[255]; // BSS membership/basic-rate bit
}

// IEEE Std 802.11-2024, 9.4.2.54: modeled fields in the fixed 26-octet HT Capabilities body;
// only the reserved bits are left out, except for those of the A-MPDU Parameters field, which
// some devices do set.
struct Ieee80211HtCapabilitiesElement
{
    bool ldpc;
    bool supportedChannelWidth40Mhz;
    short smPowerSave = 3; // SM Power Save: 0 static, 1 dynamic, 3 disabled
    bool greenfield;
    bool shortGi20;
    bool shortGi40;
    bool txStbc;
    short rxStbc; // number of spatial streams Rx STBC is supported for (0..3)
    bool htDelayedBlockAck;
    bool maxAmsduLength7935; // Maximum A-MSDU Length: 7935 octets if set, 3839 otherwise
    bool dsssCckModeIn40Mhz;
    bool fortyMhzIntolerant;
    bool lsigTxopProtectionSupport;
    short maxAmpduLengthExponent;
    short minimumMpduStartSpacing; // A-MPDU Parameters: Minimum MPDU Start Spacing (0..7)
    uint8_t ampduParametersReserved; // A-MPDU Parameters: the reserved bits B5-B7, as a value (0..7)
    bool rxMcsSupported[77];
    short rxHighestSupportedDataRate; // in Mb/s (0..1023); 0: not specified
    bool txMcsSetDefined;
    bool txRxMcsSetNotEqual;
    short txMaxNss;
    bool txUnequalModulation;
    uint16_t htExtendedCapabilities; // HT Extended Capabilities field, subfields not modeled
    uint32_t transmitBeamformingCapabilities; // Transmit Beamforming Capabilities field, subfields not modeled
    uint8_t aselCapabilities; // ASEL Capabilities field, subfields not modeled
}

// IEEE Std 802.11-2024, 9.4.2.55: modeled fields in the fixed 22-octet HT Operation body;
// only the reserved bits are left out.
struct Ieee80211HtOperationElement
{
    short primaryChannel;
    short secondaryChannelOffset;
    bool staChannelWidth40Mhz;
    bool rifsMode;
    short protectionMode;
    bool nongreenfieldHtStasPresent;
    bool obssNonHtStasPresent;
    short channelCenterFrequencySegment2; // 0..255
    bool dualBeacon;
    bool dualCtsProtection;
    bool stbcBeacon;
    bool basicMcsSupported[77];
}

//
// Frame body base class used to hide various frame body types
//
// IEEE Std 802.11-2024, 9.4.2.156: modeled VHT Capabilities fields.
struct Ieee80211VhtCapabilitiesElement
{
    short maxMpduLengthCode = 0;
    short maxAmpduLengthExponent = 0;
    short supportedChannelWidthSet;
    bool shortGi80;
    bool shortGi160;
    short rxMaxMcs[8];
    short txMaxMcs[8];
    short rxHighestLongGiRateMbps;
    short txHighestLongGiRateMbps;
}

// IEEE Std 802.11-2024, 9.4.2.157: fixed five-octet VHT Operation body.
struct Ieee80211VhtOperationElement
{
    short channelWidth;
    short centerFrequencySegment0;
    short centerFrequencySegment1;
    short basicMaxMcs[8];
}

class Ieee80211MgmtFrame extends FieldsChunk
{
    bool extendedSupportedRatesPresent;
    Ieee80211ExtendedSupportedRatesElement extendedSupportedRates;
    bool htCapabilitiesPresent;
    Ieee80211HtCapabilitiesElement htCapabilities;
    bool htOperationPresent;
    Ieee80211HtOperationElement htOperation;
    bool vhtCapabilitiesPresent;
    Ieee80211VhtCapabilitiesElement vhtCapabilities;
    bool vhtOperationPresent;
    Ieee80211VhtOperationElement vhtOperation;
    // Information elements this model does not represent (TIM, Country, ERP, RSN,
    // vendor-specific, ...), each kept verbatim as Element ID, Length and body, in wire
    // order. Empty for the frames the simulation builds itself.
    uint8_t unmodelledElements[];
    // One entry per element in unmodelledElements: how many of the modelled elements
    // (SSID, Supported Rates, DSSS Parameter Set, Extended Supported Rates, HT
    // Capabilities, HT Operation, VHT Capabilities, VHT Operation) preceded it on the wire, so that it is written back
    // in its place among them.
    uint8_t unmodelledElementPositions[];
}

//
// Authentication frame body format.
//
// Note: the "isLast" field is not part of the standard.
// The authentication procedure is simulated by this model by exchanging
// a number of "dummy" authentication frames without real contents;
// the "isLast" field gets set by the AP to signal the STA that
// the authentication procedure has completed and it does not need to
// send any more Authentication frames.
//
class Ieee80211AuthenticationFrame extends Ieee80211MgmtFrame
{
    chunkLength = B(6); // add 2+len bytes for challenge text if present
    unsigned short sequenceNumber;
    Ieee80211StatusCode statusCode;
    bool isLast; // not part of the standard; see above
}

//
// De-authentication frame body format
//
class Ieee80211DeauthenticationFrame extends Ieee80211MgmtFrame
{
    chunkLength = B(2);
    Ieee80211ReasonCode reasonCode;
}

//
// Dis-association frame body format (same as De-authentication)
//
class Ieee80211DisassociationFrame extends Ieee80211MgmtFrame
{
    chunkLength = B(2);
    Ieee80211ReasonCode reasonCode;
}

//
// Probe request frame body format
//
class Ieee80211ProbeRequestFrame extends Ieee80211MgmtFrame
{
    string SSID;
    Ieee80211SupportedRatesElement supportedRates;
}

//
// Association request frame body format
//
class Ieee80211AssociationRequestFrame extends Ieee80211MgmtFrame
{
    uint16_t capabilityInformation = 0; // Capability Information field
    uint16_t listenInterval = 0; // Listen Interval field, in beacon intervals
    string SSID;
    Ieee80211SupportedRatesElement supportedRates;
}

//
// Re-association request frame body format (same as association)
//
class Ieee80211ReassociationRequestFrame extends Ieee80211AssociationRequestFrame
{
    MacAddress currentAP;
}

//
// Association response frame body format
//
class Ieee80211AssociationResponseFrame extends Ieee80211MgmtFrame
{
    uint16_t capabilityInformation = 0; // Capability Information field
    Ieee80211StatusCode statusCode;
    short aid;
    Ieee80211SupportedRatesElement supportedRates;
}

//
// Re-association response frame body format (same as AssociationResponse)
//
class Ieee80211ReassociationResponseFrame extends Ieee80211AssociationResponseFrame
{
}

//
// Beacon frame body format.
//
class Ieee80211BeaconFrame extends Ieee80211MgmtFrame
{
    bool hasTimestamp = false; // false: the serializer writes the current simulation time as the TSF value
    uint64_t timestamp = 0; // TSF timer value in microseconds (IEEE Std 802.11-2024, 9.4.1.10), used when hasTimestamp is set
    uint16_t capabilityInformation = 0; // Capability Information field
    string SSID;
    Ieee80211SupportedRatesElement supportedRates;
    simtime_t beaconInterval;
    int channelNumber = -1; // DSSS Parameter Set Current Channel (standard channel number, not an internal index); -1 means absent
    Ieee80211HandoverParameters handoverParameters;     //TODO is it a vendor-specific parameter in serializer?
}

//
// Probe response frame body format (same as Beacon)
//
class Ieee80211ProbeResponseFrame extends Ieee80211BeaconFrame
{
}
