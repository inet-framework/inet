//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "Ieee80211BitDomainTest.h"
#include "inet/common/BitVector.h"
#include "inet/common/ShortBitVector.h"
#include <fstream>

namespace inet {

Define_Module(Ieee80211BitDomainTest);

void Ieee80211BitDomainTest::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL)
    {
        convCoder = NULL;
        interleaver = NULL;
        scrambler = NULL;
        testType = par("testType");
        if (!strcmp(testType,"convCoder"))
            convCoder = getModuleFromPar<ConvolutionalCoderModule>(par("convolutionalCoderModule"), this);
        else if(!strcmp(testType, "interleaver"))
            interleaver = getModuleFromPar<Ieee80211OfdmInterleaverModule>(par("interleaverModule"), this);
        else if(!strcmp(testType, "scrambler"))
            scrambler = getModuleFromPar<AdditiveScramblerModule>(par("scramblerModule"), this);
        else if (!strcmp(testType, "all"))
        {
            convCoder = getModuleFromPar<ConvolutionalCoderModule>(par("convolutionalCoderModule"), this);
            interleaver = getModuleFromPar<Ieee80211OfdmInterleaverModule>(par("interleaverModule"), this);
            scrambler = getModuleFromPar<AdditiveScramblerModule>(par("scramblerModule"), this);
        }
        else
            throw cRuntimeError("Unknown (= %s) test type", testType);
    }
    else if (stage == INITSTAGE_LAST)
    {
        const char *testFile = par("testFile");
        fileStream = new std::ifstream(testFile);
        if (!fileStream->is_open())
            throw cRuntimeError("Cannot open the test file: %s", testFile);
        int numberOfRandomErrors = par("numberOfRandomErrors");
        if (!strcmp(testType,"convCoder"))
            testConvolutionalCoder(numberOfRandomErrors);
        else if(!strcmp(testType, "interleaver"))
            testInterleaver();
        else if(!strcmp(testType, "scrambler"))
            testScrambler();
        else if (!strcmp(testType, "all"))
            testIeee80211BitDomain();
    }
}

void Ieee80211BitDomainTest::testConvolutionalCoder(unsigned int numberOfRandomErrors) const
{
    srand(time(NULL));
    std::string strInput;
    while (*fileStream >> strInput)
    {
        BitVector input = BitVector(strInput.c_str());
        BitVector encoded;
        encoded = convCoder->encode(input);
        int numOfErrors = numberOfRandomErrors;
        while (numOfErrors--)
        {
            int pos = rand() % encoded.getSize();
            encoded.toggleBit(pos);
        }
        BitVector decoded = convCoder->decode(encoded).first;
        if (input != decoded)
            EV_DETAIL << "Convolutional Coder test has failed" << endl;
    }
}

void Ieee80211BitDomainTest::testScrambler() const
{
    std::string strInput;
    while (*fileStream >> strInput)
    {
        BitVector input = BitVector(strInput.c_str());
        BitVector scrambledInput = scrambler->scramble(input);
        if (input != scrambler->descramble(scrambledInput))
            EV_DETAIL << "Descrambling has failed" << endl;
    }
}

void Ieee80211BitDomainTest::testInterleaver() const
{
    std::string strInput;
    while (*fileStream >> strInput)
    {
        BitVector input = BitVector(strInput.c_str());
        BitVector interleavedInput = interleaver->interleave(input);
        if (interleaver->deinterleave(interleavedInput) != input)
            EV_DETAIL << "Deinterleaving has failed" << endl;
    }
}

void Ieee80211BitDomainTest::testIeee80211BitDomain() const
{
    const auto ownedObjects = cOwnedObject::getLiveObjectCount();
    std::ifstream expectedBits("expected-bits.txt");
    auto verifyBits = [&](const BitVector& actual, const char *description) {
        std::string expected;
        if (!(expectedBits >> expected) || actual != BitVector(expected.c_str()))
            throw cRuntimeError("The %s bits do not match the Annex L fixture", description);
    };
    std::string strInput;
    *fileStream >> strInput;
    BitVector input = BitVector(strInput.c_str());
    BitVector scrambledInput = scrambler->scramble(input);
    // The Annex L vector has 16 SERVICE bits followed by a 100-octet PSDU.
    constexpr int tailStart = 16 + 100 * 8;
    constexpr int tailLength = 6;
    for (int i = tailStart; i < tailStart + tailLength; i++)
        scrambledInput.setBit(i, false);
    verifyBits(scrambledInput, "scrambled DATA with zero tail");
    BitVector bccEncodedInput = convCoder->encode(scrambledInput);
    verifyBits(bccEncodedInput, "BCC-encoded DATA");
    BitVector interleavedInput = interleaver->interleave(bccEncodedInput);
    verifyBits(interleavedInput, "interleaved DATA");
    BitVector deinterleavedInput = interleaver->deinterleave(interleavedInput);
    if (bccEncodedInput != deinterleavedInput)
        throw cRuntimeError("Deinterleaving did not recover the encoded bits");
    const auto [bccDecodedInput, decoded] = convCoder->decode(deinterleavedInput);
    if (!decoded || bccDecodedInput != scrambledInput)
        throw cRuntimeError("BCC decoding did not recover the scrambled DATA");
    BitVector descrambledInput = scrambler->descramble(bccDecodedInput);
    // The tail was replaced after scrambling and carries no payload.
    for (int i = tailStart; i < tailStart + tailLength; i++)
        descrambledInput.setBit(i, false);
    if (descrambledInput != input)
        throw cRuntimeError("Descrambling did not recover the original DATA");
    if (cOwnedObject::getLiveObjectCount() != ownedObjects)
        throw cRuntimeError("The bit-domain processing retained a simulator-owned object");
    EV_INFO << "Annex L bit vectors and decoded DATA match.\n";
}

} /* namespace inet */

