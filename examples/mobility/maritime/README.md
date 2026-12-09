# Maritime mobility

This example shows vessel positions, trails, projected velocity arrows and stationary coastal infrastructure on an offline chart of A Coruña. It uses a shared WGS84 ECEF coordinate system and great-circle interpolation between waypoints. The chart provides geographic context for the simulation.

## Synthetic traffic

Load the OMNeT++ and INET environments and run these commands from this directory. The supplied map and tracks require no downloads at simulation time.

```sh
inet --debug -u Qtenv -i images -c SyntheticTraffic
inet --debug -u Cmdenv -c SyntheticTraffic
```

The `-i images` argument adds the local chart directory to the image search path. The INET environment supplies the shared node icons. In Qtenv, zoom out to view the chart, then zoom into the vessels northwest of A Coruña to watch their icons rotate and their trails grow. The cargo ship heads northwest and the tanker southeast. Both move at about 10.6 knots until 540 s, then dwell until 720 s. The moving legs were sampled along their great-circle arcs and fall on open-water pixels in the chart. The coast station and buoy remain fixed.

The scalar file records the last and mean ECEF position of each vessel in meters as `positionX`, `positionY`, and `positionZ`. The mean is over the position samples, including the final dwell. Add `'--**.position*.result-recording-modes=default,+vector'` to the Cmdenv command to inspect the tracks sample by sample.

## AIS playback

For communication research, `prepare_ais_tracks.py --mode research` accepts
the canonical MMSI, timestamp, latitude and longitude columns and a required
common UTC window. It retains the fixes bracketing the window, rejects tracks
that violate coverage, position, gap or speed checks, and writes GNSS waypoint
CSV files with a versioned manifest. The manifest records the input and track
SHA-256 digests, signed microsecond start offsets and rejected-row and
rejected-track counts. The map argument is unnecessary in this mode. Optional
ordered WGS84 bounds constrain the retained fixes. The AIS fleet example
explains scenario generation and measurement windows. [Imported fleet](../../ais/imported-fleet.md)

For a timestamped capture from one receiver, install pyais 3.3.1 and run
`python3 scripts/nmea_to_ais_csv.py --input capture.csv --output positions.csv`.
The input header is `timestamp,sentence` with UTC timestamps and one NMEA
sentence per row. The output has `mmsi,timestamp,latitude,longitude` columns
and is suitable for research-mode track preparation. The importer accepts
single-sentence VDM position reports 1, 2, 3 and 18. It skips multipart
sentences and own-ship VDO reports and prints counts of accepted and rejected
rows. A malformed CSV or decreasing timestamp aborts publication.

Generate a configuration from the supplied two-vessel fixture. The converter uses the Python standard library.

```sh
python3 scripts/prepare_ais_tracks.py \
    --input tracks/fixtures/staggered.csv --map maps/coruna.json \
    --from 2026-06-14T08:00:00Z --to 2026-06-14T08:15:00Z \
    --output-dir generated
inet --debug -u Qtenv -i images -f generated/ais.ini -c AisTraffic
inet --debug -u Cmdenv -f generated/ais.ini -c AisTraffic
```

The Qtenv clock begins at 08:00:00 UTC. The first vessel starts at simulation time 0 s, reaches its destination at 600 s and remains there. The second remains at its first waypoint until 300 s, corresponding to 08:05:00 UTC, then moves until 900 s.

To replay a historical recording, supply a UTF-8 CSV with `mmsi,timestamp,latitude,longitude` and optional `name,type` columns. MMSIs are nine digits, timestamps are UTC ISO 8601 strings ending in `Z`, and coordinates are decimal degrees. Recognized icon categories are `cargo`, `tanker`, `passenger`, `fishing`, `recreational`, and `asv`. The time bounds are inclusive. The converter rejects conflicting positions at one timestamp, waypoints outside the chart, and tracks exceeding the speed or sample-gap limits. The defaults are 25 m/s and 600 s. See `--help` for the overrides. Use a new or empty output directory directly below this example so the generated INI can include the base configuration.

Vessel orientation follows the direction of movement and stays at its last angle during a dwell. A recorded heading is independent of that visual orientation. Interpolation follows a great circle and can cross land or briefly leave the map between waypoints. On an off-map segment, Qtenv clips the trail and hides the velocity arrow while its origin is outside the chart. The ordinary vessel icon can still appear at its projected position. The example uses zero altitude relative to the WGS84 ellipsoid.

## Chart provenance and regeneration

The chart uses the [Gulf of Biscay raster archive dated 2026-06-14](https://ftp.gwdg.de/pub/misc/openstreetmap/openseamap/charts/history/mbtiles/OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles). It crops zoom 12 to A Coruña and reprojects the raster from Web Mercator to EPSG:4326. The crop contains the A Coruña coastline, nautical marks near Durmideiras and navigation marks at the entrance to the Ría de Ferrol. [OpenSeaMap chart licensing](https://openseamap.org/index.php?L=1&id=faq) · [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0/) · [OpenStreetMap attribution and ODbL](https://www.openstreetmap.org/copyright)

The chart is credited to OpenSeaMap and distributed under CC BY-SA 2.0. Map data © OpenStreetMap contributors. The maritime symbols are original INET assets. The AIS fixture uses synthetic records. Historical AIS CSVs retain their providers' terms.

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

The script writes `images/maps/coruna.png`, `maps/coruna.ini` and `maps/coruna.json`. Both scenarios load the PNG and INI. AIS preprocessing reads the bounds from the JSON.

## Testing

Run the preprocessing tests from this directory:

```sh
python3 -m unittest discover -s scripts -p 'test_prepare_*.py'
```

Run the mobility checks from the INET root:

```sh
opp_run_module_tests --load . -p inet -m debug -f 'Maritime(Mobility|IconRotation)_1\.test'
```

The playback test checks positions at fixed simulation times, including the staggered AIS start and end-of-track dwell. The rotation test uses the Cmdenv fake GUI to check all eight compass directions, angle retention during a dwell and a vertical leg, and the behavior with the rotation option or map projection disabled.
