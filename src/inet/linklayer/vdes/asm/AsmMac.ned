// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.linklayer.vdes.asm;

import inet.common.SimpleModule;

simple AsmMac extends SimpleModule
{
    parameters:
        int sourceId;
        int utcEpochSeconds = default(0);
        string radioPortModule;
        string transmissionCoordinatorModule = default("");
        string reportingModule = default("");
        double maximumArrivalMargin @unit(s) = default(1ms);
        bool asm1Enabled = default(true);
        bool asm2Enabled = default(true);
        bool shore = default(false);
        xml fixedSchedule = default(xml("<schedule/>"));
        int periodicIntervalSlots = default(0);
        double transmitPower @unit(W) = default(12.5W);
        @class(vdes::asm_::AsmMac);
    gates:
        input appIn;
        output appOut;
        input receiveIn[2];
        output transmitOut;
}
