// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.linklayer.ais;

import inet.common.SimpleModule;

simple AisMac extends SimpleModule
{
    parameters:
        string profile @enum("scripted","classA","classBSo","classBCs","shore");
        string reportingModule = default("^.reporting");
        string radioPortModule = default("^.radio");
        bool directUtc = default(true);
        double initialPhase @unit(s) = default(0s);
        int initialSlot = default(0);
        double utcEpoch @unit(s) = default(0s);
        int shoreSlot = default(0); // First fixed synchronization slot in the frame.
        xml shoreReservations = default(xml("<reservations/>")); // Additional channel, slot, count, increment and lifetime blocks.
        xml shoreCommands = default(xml("<commands/>")); // Command time, channel and logical AIS payload.
        @class(ais::AisMac);
        @display("i=block/layer");
        @signal[reportTransmitted](type=inet::Packet);
        @signal[frameRejected](type=long);
        @signal[carrierBusy](type=long);
        @statistic[reportsTransmitted](source=reportTransmitted; record=count);
        @statistic[framesRejected](source=frameRejected; record=count);
        @statistic[busyCandidatePeriods](source=carrierBusy; record=count);
    gates:
        input scriptedIn;
        input receiveIn[2];
        output radioOut;
        output reportOut;
}
