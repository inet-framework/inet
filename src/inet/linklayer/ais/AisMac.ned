// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.linklayer.ais;

import inet.common.SimpleModule;

simple AisMac extends SimpleModule
{
    parameters:
        string profile @enum("scripted","classA","classBSo","classBCs","shore");
        string reportingModule = default("^.reporting");
        string radioPortModule = default("^.radio");
        string transmissionCoordinatorModule = default("");
        bool directUtc = default(true);
        bool receiveBinaryBroadcasts = default(false); // Enable optional Message 8 delivery for Class B CS.
        bool preferReservedBroadcastAccess = default(false); // Use announced FATDMA or ITDMA capacity for Message 8 when eligible.
        double initialPhase @unit(s) = default(0s);
        int initialSlot = default(0);
        double utcEpoch @unit(s) = default(0s);
        int shoreSlot = default(0); // First fixed synchronization slot in the frame.
        xml shoreReservations = default(xml("<reservations/>")); // Additional channel, slot, count, increment and lifetime blocks.
        xml shoreCommands = default(xml("<commands/>")); // Command time, channel and logical AIS payload.
        @class(ais::AisMac);
        @display("i=block/layer");
        @signal[reportTransmitted](type=inet::Packet);
        @signal[aisBaseStationObserved](type=long);
        @signal[frameRejected](type=long);
        @signal[carrierBusy](type=long);
        @signal[candidateSetEvaluated](type=object);
        @signal[candidateCount](type=long);
        @signal[evaluatedFrequency](type=long);
        @signal[selectedFrequency](type=long);
        @signal[selectedReusePriority](type=long);
        @signal[selectedFrequencyOccupied](type=bool);
        @signal[evaluatedFrame](type=long);
        @signal[occupancyFrequencyA](type=long);
        @signal[occupancyFrequencyB](type=long);
        @signal[knownOccupiedSlotCount](type=long);
        @signal[congestionStateChanged](type=bool);
        @statistic[candidateCount](record=vector?);
        @statistic[evaluatedFrequency](record=vector?; unit=Hz);
        @statistic[selectedFrequency](record=vector?; unit=Hz);
        @statistic[selectedReusePriority](record=vector?);
        @statistic[selectedFrequencyOccupied](record=vector?);
        @statistic[evaluatedFrame](record=vector?);
        @statistic[occupancyFrequencyA](record=vector?; unit=Hz);
        @statistic[occupancyFrequencyB](record=vector?; unit=Hz);
        @statistic[knownOccupiedSlotCount](record=vector?);
        @statistic[congestionStateChanged](record=vector?);
        @statistic[reportsTransmitted](source=reportTransmitted; record=count);
        @statistic[framesRejected](source=frameRejected; record=count);
        @statistic[busyCandidatePeriods](source=carrierBusy; record=count);
    gates:
        input appIn;
        output appOut;
        input scriptedIn;
        input receiveIn[2];
        output radioOut;
        output reportOut;
}
