// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.common.pathloss;

import inet.common.Module;
import inet.physicallayer.wireless.common.contract.packetlevel.IPathLoss;

// Coherent direct and reflected paths above a flat Cartesian surface at z=0.
// The two rays use the direct-path spreading factor. Co-located and very
// short links have bounded gain. This model does not describe near-field coupling.
// Use an unrestricted radio medium since a distance-only range is unspecified.
module LossyTwoRayInterference extends Module like IPathLoss
{
    parameters:
        double relativePermittivity = default(80);
        double conductivity = default(5); // S/m
        string polarization @enum("horizontal","vertical") = default("vertical");
        @class(LossyTwoRayInterference);
        @display("i=block/control");
}
