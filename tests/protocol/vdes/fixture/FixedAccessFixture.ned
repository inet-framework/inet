import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.node.vdes.VdesVessel;
import inet.physicallayer.wireless.vdes.VdesRadioMedium;

simple FixedAccessProbe
{
    parameters:
        string scenario;
        int variant = default(0);
        @class(::inet::vdes::test::FixedAccessProbe);
}

network VdesFixedAccessFixture
{
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            sceneLatitude = 52deg;
            sceneLongitude = 4.5deg;
        }
        radioMedium: VdesRadioMedium;
        first: VdesVessel {
            mmsi = 244001001;
        }
        peer: VdesVessel {
            mmsi = 244001002;
        }
        probe: FixedAccessProbe;
}
