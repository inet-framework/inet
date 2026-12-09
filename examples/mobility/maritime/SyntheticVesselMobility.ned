//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.examples.mobility.maritime;

import inet.mobility.single.GnssTrackMobility;

simple SyntheticVesselMobility extends GnssTrackMobility
{
    parameters:
        @statistic[positionX](source=xCoord(mobilityPos(mobilityStateChanged)); record=last,mean,vector?; unit=m);
        @statistic[positionY](source=yCoord(mobilityPos(mobilityStateChanged)); record=last,mean,vector?; unit=m);
        @statistic[positionZ](source=zCoord(mobilityPos(mobilityStateChanged)); record=last,mean,vector?; unit=m);
}
