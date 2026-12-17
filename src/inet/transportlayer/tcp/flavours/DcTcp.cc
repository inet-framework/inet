//
// Copyright (C) 2020 Marcel Marek
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "inet/transportlayer/tcp/flavours/DcTcp.h"

#include <algorithm> // min,max

#include "inet/transportlayer/tcp/Tcp.h"
#include "inet/transportlayer/tcp/TcpSimsignals.h"

namespace inet {
namespace tcp {

Define_Module(DcTcp);

simsignal_t DcTcp::loadSignal = cComponent::registerSignal("load"); // will record load
simsignal_t DcTcp::calcLoadSignal = cComponent::registerSignal("calcLoad"); // will record total number of RTOs
simsignal_t DcTcp::markingProbSignal = cComponent::registerSignal("markingProb"); // will record marking probability

std::string DcTcpFamilyStateVariables::str() const
{
    std::stringstream out;
    out << TcpClassicAlgorithmBaseStateVariables::str();
    out << " dctcpAlpha=" << dctcpAlpha;
    out << " dctcp_windEnd=" << dctcp_windEnd;
    out << " dctcp_bytesAcked=" << dctcp_bytesAcked;
    out << " dctcp_bytesMarked=" << dctcp_bytesMarked;
    out << " dctcpGamma=" << dctcpGamma;

    return out.str();
}

std::string DcTcpFamilyStateVariables::detailedInfo() const
{
    std::stringstream out;
    out << TcpClassicAlgorithmBaseStateVariables::detailedInfo();
    out << " dctcpAlpha=" << dctcpAlpha;
    out << " dctcp_windEnd=" << dctcp_windEnd;
    out << " dctcp_bytesAcked=" << dctcp_bytesAcked;
    out << " dctcp_bytesMarked=" << dctcp_bytesMarked;
    out << " dctcpGamma=" << dctcpGamma;
    return out.str();
}

DcTcp::DcTcp() : TcpReno(),
    state((DcTcpStateVariables *&)TcpAlgorithm::state)
{
}

void DcTcp::initializeAlgorithm()
{
    TcpReno::initializeAlgorithm();
    double g = par("g");
    if (!(g > 0 && g <= 1))
        throw cRuntimeError("g must be more than 0 and at most 1, but it is %g", g);
    state->dctcpGamma = g;
}

bool DcTcp::processEce(uint32_t numBytesAcked)
{
    // DCTCP replaces the halving of RFC 3168 with a reduction in proportion to the
    // fraction of marked bytes (RFC 8257 section 3.3). A return value of true tells
    // the shared ACK path not to grow cwnd at this ACK: the cut or an ECN-Echo ACK.
    if (!state || !state->ect)
        return false;

    // an ACK with ECE, or with AccECN one that reports new CE marks, is an ECN-Echo ACK
    bool eceAck = state->gotEce;
    countBytes(numBytesAcked);

    // Applying DcTcp style cwnd update only if there was congestion and the window has not yet been reduced during current interval
    if (state->dctcp_bytesMarked && !state->sndCwr) {
        state->sndCwr = true;

        // RFC 8257 3.3.9
        state->snd_cwnd = state->snd_cwnd * (1 - state->dctcpAlpha / 2);

        conn->emit(cwndSignal, state->snd_cwnd);

        uint32_t flight_size = std::min(state->snd_cwnd, state->snd_wnd); // FIXME - Does this formula computes the amount of outstanding data?
        state->ssthresh = std::max(3 * flight_size / 4, 2 * state->snd_mss);

        conn->emitSsthresh(state->ssthresh);
        return true;
    }

    // RFC 8257 section 3.4: DCTCP grows its window "in the same way as conventional TCP",
    // and section 3.3 changes only the size of the cut of RFC 3168, so an ECN-Echo ACK after
    // the cut does not grow cwnd either (rfc3168.txt:970-972); Linux grows no cwnd in its
    // CWR state (tcp_cong_control())
    return eceAck;
}

void DcTcp::ackedInFastRecovery(uint32_t numBytesAcked)
{
    // RFC 8257 section 3.3 counts the acknowledged and the marked bytes at each ACK,
    // and Linux updates alpha at each ACK (dctcp_update_alpha()); only the cut of
    // cwnd waits until no recovery runs
    if (state->ect) {
        EV_INFO << "DCTCP: counting the " << numBytesAcked << " acknowledged bytes in a fast recovery\n";
        countBytes(numBytesAcked);
    }
}

void DcTcp::countBytes(uint32_t numBytesAcked)
{
    // RFC 8257 3.3.2
    state->dctcp_bytesAcked += numBytesAcked;

    // RFC 8257 3.3.3. With AccECN (RFC 9768), the AccECN option gives the marked bytes;
    // before an option with the ECEB field arrives, the new CE marks of this ACK times
    // the MSS do. With classic ECN, each byte that an ACK with ECE acknowledges counts
    // as marked.
    if (state->accEcnNegotiated) {
        uint32_t cePkts = state->deliveredCePkts - state->dctcp_deliveredCePktsMark;
        uint32_t ceBytes = state->deliveredCeBytes - state->dctcp_deliveredCeBytesMark;
        state->dctcp_deliveredCePktsMark = state->deliveredCePkts;
        state->dctcp_deliveredCeBytesMark = state->deliveredCeBytes;
        state->gotEce = false;
        uint32_t marked = state->accEcnCebSeen ? ceBytes : cePkts * state->snd_mss;
        state->dctcp_bytesMarked += marked;
        if (marked > 0)
            EV_INFO << "DCTCP: " << marked << " bytes newly marked (AccECN " << (state->accEcnCebSeen ? "option" : "ACE field")
                    << "), " << state->dctcp_bytesMarked << " bytes marked in this window\n";
        conn->emit(markingProbSignal, marked > 0 ? 1 : 0);
    }
    else if (state->gotEce) {
        state->dctcp_bytesMarked += numBytesAcked;
        conn->emit(markingProbSignal, 1);
    }
    else {
        conn->emit(markingProbSignal, 0);
    }

    // RFC 8257 3.3.4
    if (state->snd_una > state->dctcp_windEnd) {
        // RFC 8257 3.3.5
        double ratio;

        ratio = ((double)state->dctcp_bytesMarked / state->dctcp_bytesAcked);
        conn->emit(loadSignal, ratio);

        // RFC 8257 3.3.6
        // DCTCP.Alpha = DCTCP.Alpha * (1 - g) + g * M
        state->dctcpAlpha = state->dctcpAlpha * (1 - state->dctcpGamma) + state->dctcpGamma * ratio;
        conn->emit(calcLoadSignal, state->dctcpAlpha);
        EV_INFO << "DCTCP: end of a window of data: " << state->dctcp_bytesMarked << " of " << state->dctcp_bytesAcked
                << " bytes marked, alpha=" << state->dctcpAlpha << "\n";

        // RFC 8257 3.3.7
        state->dctcp_windEnd = state->snd_nxt;

        // RFC 8257 3.3.8
        state->dctcp_bytesAcked = state->dctcp_bytesMarked = 0;
        state->sndCwr = false;
    }
}

bool DcTcp::shouldMarkAck()
{
    // RFC 8257 3.2 page 6
    // When sending an ACK, the ECE flag MUST be set if and only if DCTCP.CE is true.
    return state->dctcp_ce;
}

void DcTcp::processEcnInEstablished()
{
    if (state && state->ect) {
        // RFC 8257 3.2.1
        if (state->gotCeIndication && !state->dctcp_ce) {
            state->dctcp_ce = true;
            state->ack_now = true;
        }

        // RFC 8257 3.2.2
        if (!state->gotCeIndication && state->dctcp_ce) {
            state->dctcp_ce = false;
            state->ack_now = true;
        }
    }
}

} // namespace tcp
} // namespace inet

