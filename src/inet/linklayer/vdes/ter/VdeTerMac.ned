// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.linklayer.vdes.ter;

import inet.common.SimpleModule;

simple VdeTerMac extends SimpleModule
{
    parameters:
        @class(vdes::ter::VdeTerMac);
    gates:
        input scriptedIn;
        input radioIn[];
        output radioOut;
        output decodedOut;
}
