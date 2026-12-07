# Maritime mobility

This example shows vessel positions, trails, projected velocity arrows and stationary coastal infrastructure on an offline chart of A Coruña. It uses a shared WGS84 ECEF coordinate system and great-circle interpolation between waypoints. The chart provides geographic context for the simulation.

## Synthetic traffic

Load the OMNeT++ and INET environments and run these commands from this directory. The supplied map and tracks require no downloads at simulation time.

```sh
inet --debug -u Qtenv -i images -c SyntheticTraffic
inet --debug -u Cmdenv -c SyntheticTraffic
```

The `-i images` argument adds the local chart directory to the image search path. The INET environment supplies the shared node icons. In Qtenv, zoom out to view the chart, then zoom into the vessels northwest of A Coruña to watch their icons rotate and their trails grow. The cargo ship heads northwest and the tanker southeast. Both move at about 10.6 knots until 540 s, then dwell until 720 s. The moving legs were sampled along their great-circle arcs and fall on open-water pixels in the chart. The coast station and buoy remain fixed.

## Chart provenance and regeneration

The chart uses the [Gulf of Biscay raster archive dated 2026-06-14](https://ftp.gwdg.de/pub/misc/openstreetmap/openseamap/charts/history/mbtiles/OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles). It crops zoom 12 to A Coruña and reprojects the raster from Web Mercator to EPSG:4326. The crop contains the A Coruña coastline, nautical marks near Durmideiras and navigation marks at the entrance to the Ría de Ferrol. [OpenSeaMap chart licensing](https://openseamap.org/index.php?L=1&id=faq) · [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0/) · [OpenStreetMap attribution and ODbL](https://www.openstreetmap.org/copyright)

The chart is credited to OpenSeaMap and distributed under CC BY-SA 2.0. Map data © OpenStreetMap contributors. The maritime symbols are original INET assets.

To regenerate the map, download the dated archive manually to the example directory and use Python with GDAL bindings. The reference export used GDAL 3.12.2. The checked-in metadata records the exact bounds, output dimensions, checksum and license.

```sh
(
set -e
sha256sum --check <<'SHA256'
93f1163629e1c9f0cf1317ac5dda5306e9e038ee16fece605f7aa50f5b32415b  OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles
SHA256
python3 scripts/prepare_geo_map.py \
    --input OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles \
    --bbox -8.55 43.28 -8.25 43.55 --zoom 12 --width 1800 \
    --source-url https://ftp.gwdg.de/pub/misc/openstreetmap/openseamap/charts/history/mbtiles/OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles \
    --license-file maps/coruna.json --output coruna
)
```

The script writes `images/maps/coruna.png`, `maps/coruna.ini` and `maps/coruna.json`. The simulation loads the PNG and map INI.

## Testing

Run the preprocessing tests from this directory:

```sh
python3 -m unittest discover -s scripts -p 'test_prepare_*.py'
```

Run the mobility checks from the INET root:

```sh
opp_run_module_tests --load . -p inet -m debug -f 'Maritime(Mobility|IconRotation)_1\.test'
```

The playback test checks vessel and stationary positions at fixed simulation times. The rotation test uses the Cmdenv fake GUI to check all eight compass directions, angle retention during a dwell and a vertical leg, and the behavior with the rotation option or map projection disabled.
