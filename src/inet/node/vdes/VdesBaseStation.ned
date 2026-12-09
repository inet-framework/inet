// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.node.vdes;

module VdesBaseStation extends VdesVessel
{
    parameters:
        aisProfile = "shore";
        mobility.typename = "StationaryMobility";
        @display("i=device/antennatower");
}
