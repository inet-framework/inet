// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.acoustic;

import inet.common.Module;
import inet.physicallayer.wireless.common.contract.packetlevel.IPathLoss;

// Models spreading and Thorp absorption relative to a reference distance.
// The frequency should be above a few hundred Hz, the domain of the empirical
// absorption approximation. The model assumes a direct path.
module AcousticPathLoss extends Module like IPathLoss
{
    parameters:
        double referenceDistance @unit(m) = default(1m);
        double spreadingFactor = default(1.5);
        @class(AcousticPathLoss);
        @display("i=block/control");
}
