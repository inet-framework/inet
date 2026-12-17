//
// Copyright (C) 2022 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

import inet.common.INETDefs;
import inet.transportlayer.tcp.flavours.TcpClassicAlgorithmBaseState;

namespace inet::tcp;

///
/// State variables for DcTcp.
///
struct DcTcpFamilyStateVariables extends TcpClassicAlgorithmBaseStateVariables
{
    @descriptor(readonly);

    // DCTCP
    bool dctcp_ce = false;
    uint32_t dctcp_windEnd = snd_una;
    uint32_t dctcp_bytesAcked = 0;
    uint32_t dctcp_bytesMarked = 0; // amount of bytes marked
    uint32_t dctcp_deliveredCePktsMark = 0; // AccECN: deliveredCePkts at the previous ACK
    uint32_t dctcp_deliveredCeBytesMark = 0; // AccECN: deliveredCeBytes at the previous ACK
    double dctcpAlpha = 1; // DCTCP.Alpha, "initialized to 1" (RFC 8257 section 3.3), as Linux (dctcp_alpha_on_init = DCTCP_MAX_ALPHA)
    double dctcpGamma = 0.0625; // the estimation gain g of DCTCP.Alpha (RFC 8257 section 3.3), set from the parameter g of DcTcp
};

cplusplus(DcTcpFamilyStateVariables) {{
  public:
    virtual std::string str() const override;
    virtual std::string detailedInfo() const override;
}}

