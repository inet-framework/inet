# Implementation plan: Maritime maps and vessel mobility in INET

**Status:** Completed through `868f9f4c20` on the published `inet-ais` fork.

Reviewed against INET `22b73245bb` and OMNeT++ `2110aac58c`. Sections 3, 5 and 6.3 record the checks executed during plan review. Section 15 records implementation verification for the chart, synthetic mobility, and AIS playback.

## 1. Objectives and scope

Implement maritime visualization in Qtenv using existing INET geographic visualization and mobility infrastructure.

The implementation shall provide:

- Georeferenced maritime maps extracted from OpenSeaMap raster MBTiles charts.
- Vessel mobility based on synthetic trajectories and recorded AIS data.
- Recognizable maritime icons, geographic orientation, movement trails and velocity indicators.
- Geographically positioned stationary maritime infrastructure.
- Offline, reproducible simulation execution.

Reuse existing INET modules and Qtenv. The only production C++ change is the geographic module-icon rotation in §7.2. Qtenv must support the `it` display-string tag for that rotation. GDAL is a map-preparation dependency.

## 2. Existing INET components

Reuse the following components:

| Component | Purpose |
|---|---|
| `Wgs84EcefGeographicCoordinateSystem` | Shared geographic coordinate system |
| `GeoMapCanvasVisualizer` | Maritime background map and geographic projection |
| `GnssTrackMobility` | Vessel trajectory playback |
| `StationaryMobility` | Geographically positioned stationary nodes |
| `IntegratedCanvasVisualizer` | Integration of existing canvas visualizers |
| `MobilityCanvasVisualizer` | Movement trails and velocity indicators |
| `NodeBase` | Vessel and shore nodes with configurable mobility and a Qtenv module icon |

The [`SatelliteMobility` example](../../examples/mobility/omnetpp.ini) demonstrates the shared ECEF frame, map canvas projection and geographic mobility using standalone visualizers. The maritime network will use the corresponding submodules of `IntegratedCanvasVisualizer`. The [existing AIS vessel mobility showcase](../../showcases/ais/vesselmobility/AisVesselMobilityShowcase.ned) continues to demonstrate AIS radio scenarios separately.

## 3. Acquire OpenSeaMap maritime charts

Use pre-generated, complete raster MBTiles charts containing both the geographic background and nautical information.

### Data sources

- [OpenSeaMap offline chart download page](https://openseamap.org/index.php?L=1&id=kartendownload)
- [OpenSeaMap MBTiles download repository](https://ftp.gwdg.de/pub/misc/openstreetmap/openseamap/charts/mbtiles/)
- [GDAL MBTiles driver documentation](https://gdal.org/en/stable/drivers/raster/mbtiles.html)

Both `OSM-OpenCPN2-GulfOfBiscay.mbtiles` and `OSM-OpenCPN2-NorthernAtlantic.mbtiles` opened at zoom 12 and reported bounds covering A Coruña. Reprojecting the original crop `-8.6 43.2 -8.1 43.6` to 1800 × 1982 produced 56,745 fully transparent pixels in each result. The revised Gulf of Biscay crop `-8.55 43.28 -8.25 43.55` produced 4,014,000 fully opaque pixels at 1800 × 2230 with GDAL 3.12.2. The rendered PNG shows the A Coruña coastline, the nautical symbols at Durmideiras and the navigation marks at the entrance to the Ría de Ferrol. Use this crop for the commands below.

Use the [dated Gulf of Biscay archive](https://ftp.gwdg.de/pub/misc/openstreetmap/openseamap/charts/history/mbtiles/OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles) as the reproducible input. Its SQLite metadata identifies it as the `GulfOfBiscay` PNG base chart dated `20260614-0837`. The current download and dated archive reported matching ETags and lengths. A local GDAL 3.12.2 run from the dated archive reproduced the previously inspected PNG byte for byte. Section 10 records the archive checksum and publisher licensing evidence.

## 4. Implement geographic map preparation

Create `scripts/prepare_geo_map.py` using the GDAL Python bindings.

### 4.1. Command-line interface

Run from the example root after downloading the dated archive there. Use Python with GDAL bindings matching the installed GDAL library. The reference reproduction used GDAL 3.12.2. Verify the archive checksum and create the license input from the publisher evidence in §10:

```bash
(
set -e
sha256sum --check <<'SHA256'
93f1163629e1c9f0cf1317ac5dda5306e9e038ee16fece605f7aa50f5b32415b  OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles
SHA256

cat > chart-license.json <<'JSON'
{
  "license": "CC-BY-SA-2.0",
  "licenseUrl": "https://creativecommons.org/licenses/by-sa/2.0/",
  "attribution": "OpenSeaMap, Gulf of Biscay (2026-06-14), cropped to A Coruña and reprojected. Map data © OpenStreetMap contributors.",
  "dataAttributionUrl": "https://www.openstreetmap.org/copyright"
}
JSON

python3 scripts/prepare_geo_map.py \
    --input OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles \
    --bbox -8.55 43.28 -8.25 43.55 \
    --zoom 12 \
    --width 1800 \
    --source-url https://ftp.gwdg.de/pub/misc/openstreetmap/openseamap/charts/history/mbtiles/OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles \
    --license-file chart-license.json \
    --output coruna
)
```

| Parameter | Description |
|---|---|
| `--input` | Local raster MBTiles file |
| `--bbox` | West, south, east and north geographic boundaries |
| `--zoom` | Explicit source chart zoom level |
| `--width` | Output image width in pixels |
| `--source-url` | URL recorded in provenance metadata |
| `--license-file` | JSON with the four credit and license fields shown above |
| `--output` | Asset basename using lowercase ASCII letters, digits, hyphens or underscores, with no directory or extension. Run from the scenario root, which receives the output paths in §4.5. |

### 4.2. Processing requirements

The script shall:

1. Require a raster MBTiles input, a nonnegative integer zoom, a positive integer width, and finite bounds satisfying west < east and south < north. Require longitudes within [−180°, 180°] and latitudes within Web Mercator's supported range, approximately ±85.05112878°.
2. Open the raster MBTiles database at the explicit zoom level. Require that GDAL opened the requested zoom and that the source CRS is EPSG:3857.
3. Calculate the output image height using the locally corrected geographic aspect ratio in §4.3. Reject a result that rounds to zero before calling GDAL. Pass both dimensions explicitly to the warp.
4. Extract and reproject the requested region from EPSG:3857 to EPSG:4326.
5. Produce a north-up raster with longitude and latitude varying linearly along the horizontal and vertical axes.
6. Require every output pixel's warped alpha to be 255. Report the count of pixels below 255 and fail before exporting assets. This verifies coverage of the sampled output grid at the requested dimensions.
7. Export the resulting PNG and copy the credit and license fields into its metadata.
8. Generate the corresponding INET configuration and geographic metadata.

This initial bound format supports a single longitude interval. Use a west bound strictly less than the east bound.

### 4.3. Geographic aspect ratio

For regional maps, calculate the image height as:

\[
H=\operatorname{round}\left(
W\frac{\phi_{\max}-\phi_{\min}}
{(\lambda_{\max}-\lambda_{\min})\cos(\phi_c)}
\right)
\]

where:

\[
\phi_c=\frac{\phi_{\max}+\phi_{\min}}{2}
\]

Evaluate the cosine using radians.

This provides approximately equal horizontal and vertical scales in physical distance around the central latitude, while preserving compatibility with the linear longitude/latitude projection.

For the proposed A Coruña region:

| Property | Value |
|---|---:|
| Minimum longitude | −8.55° |
| Maximum longitude | −8.25° |
| Minimum latitude | 43.28° |
| Maximum latitude | 43.55° |
| Image width | 1800 px |
| Image height | 2230 px |
| Output CRS | EPSG:4326 |

Set the generated canvas width and height numerically equal to the respective pixel dimensions. One canvas unit then corresponds to one output pixel at the map figure's native size.

### 4.4. GDAL reference implementation

The script shall implement the equivalent of:

```bash
gdalwarp \
    -oo ZOOM_LEVEL=12 \
    -oo BAND_COUNT=4 \
    -ovr NONE \
    -t_srs EPSG:4326 \
    -te -8.55 43.28 -8.25 43.55 \
    -ts 1800 2230 \
    -r bilinear \
    -dstalpha \
    -of GTiff \
    OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles \
    coruna.tif

gdal_translate --config GDAL_PAM_ENABLED NO -of PNG coruna.tif coruna.png
```

Use `gdal.OpenEx()`, `gdal.Warp()` and `gdal.Translate()` with an in-memory warp. Disable GDAL's auxiliary metadata output for PNG export. A local GDAL 3.12.2 export with this setting reproduced the reference PNG bytes without a sidecar. Validate the CRS, bounds and pixel grid on the in-memory raster. The packaged PNG supplies pixels and dimensions, the INI supplies the canvas window and the JSON supplies the reference coordinates and provenance.

The source zoom level determines available cartographic detail; increasing the output resolution does not introduce additional detail.

### 4.5. Generated files

| File | Contents |
|---|---|
| `images/maps/coruna.png` | Reprojected maritime map |
| `maps/coruna.ini` | Geographic visualization parameters |
| `maps/coruna.json` | Geographic, source and licensing metadata |

The JSON metadata shall contain the source filename, download URL, SHA-256 checksum, geographic boundaries, zoom level, dimensions, CRS, resampling method, GDAL version, attribution and applicable license.

Do not add margins or borders that modify the geographic alignment.

The map generator can serve other ECEF scenarios that use the same `visualizer.geoMapVisualizer` path. Its arguments describe raster preparation and asset names.

## 5. Create the maritime example

Create `examples/mobility/maritime/` containing a network with:

- A shared WGS84 ECEF coordinate system.
- An integrated canvas visualizer.
- A configurable number of vessels.
- Stationary maritime infrastructure, such as buoys and coastal stations.

Name the shared modules `coordinateSystem` and `visualizer` to match the INI paths. Use `NodeBase` for `vessel[numVessels]`, `coastStation` and `buoy`. Give the network an integer `numVessels` parameter, use `GnssTrackMobility` for vessels and `StationaryMobility` for shore nodes and buoys. The example's NED package falls under the existing `MobilityExamples` feature and its canvas dependencies.

A temporary network with this composition and the current debug INET library reached 720 s in `SyntheticTraffic` and 900 s in `AisTraffic`, using the example cargo track for both synthetic vessels and manually prepared AIS output CSVs. Both configurations also completed with Cmdenv's fake GUI enabled, exercising canvas initialization and refresh callbacks. The probe omitted the proposed rotation option and checked execution only. The generated inputs, rendered Qtenv canvas and behavior assertions remain part of §11.

### 5.1. Geographic visualization

Put the image path and map include in the `[General]` section of `omnetpp.ini`:

```ini
network = inet.examples.mobility.maritime.MaritimeNetwork
simtime-resolution = ps
image-path = images
include maps/coruna.ini
```

The generated file shall contain only map-specific parameters:

```ini
*.visualizer.geoMapVisualizer.mapImage = "maps/coruna"
*.visualizer.geoMapVisualizer.minLatitude = 43.28deg
*.visualizer.geoMapVisualizer.maxLatitude = 43.55deg
*.visualizer.geoMapVisualizer.minLongitude = -8.55deg
*.visualizer.geoMapVisualizer.maxLongitude = -8.25deg
*.visualizer.geoMapVisualizer.mapWidth = 1800
*.visualizer.geoMapVisualizer.mapHeight = 2230
```

Maintain visualization preferences separately in `omnetpp.ini`:

```ini
*.visualizer.geoMapVisualizer.typename = "GeoMapCanvasVisualizer"
*.visualizer.geoMapVisualizer.displayGraticule = true
*.visualizer.geoMapVisualizer.graticuleLatSpacing = 0.1deg
*.visualizer.geoMapVisualizer.graticuleLonSpacing = 0.1deg
*.visualizer.geoMapVisualizer.clipFigures = true
```

The INI-relative image path resolves the local map when OMNeT++ reads the INI directly. The INET launcher supplies the repository's `images/` directory through a command-line override. Run Qtenv with `inet --debug -u Qtenv -i images` from the example root to add the local chart directory alongside the shared icon directory.

### 5.2. Vessel mobility

Configure moving vessels using `GnssTrackMobility` under `[General]`:

```ini
*.vessel[*].mobility.typename = "GnssTrackMobility"
*.vessel[*].mobility.coordinateSystemModule = "^.^.coordinateSystem"
*.vessel[*].mobility.faceForward = true
*.vessel[*].mobility.loopMode = "none"
*.vessel[*].mobility.updateInterval = 1s
*.vessel[*].mobility.updateDisplayString = true
*.vessel[*].mobility.updateDisplayStringIconRotation = true
```

Set the synthetic tracks under `[Config SyntheticTraffic]`:

```ini
sim-time-limit = 720s
*.numVessels = 2
*.vessel[0].display-string = "i=maritime/cargo"
*.vessel[1].display-string = "i=maritime/tanker"
*.vessel[0].mobility.trackData = readFile("tracks/synthetic/cargo01.csv")
*.vessel[1].mobility.trackData = readFile("tracks/synthetic/tanker01.csv")
```

Example trajectory:

```csv
latitude,longitude,altitude,time
43.4500,-8.5000,0,0
43.4550,-8.5100,0,180
43.4600,-8.5200,0,360
43.4650,-8.5300,0,540
43.4650,-8.5300,0,720
```

Coordinates are expressed in decimal degrees, altitude in metres and time in seconds.

[`GnssTrackMobility`](../../src/inet/mobility/single/GnssTrackMobility.ned) provides timestamp-based playback and great-circle interpolation. Its inherited `faceForward` aligns the body's +X axis with nonzero velocity.

### 5.3. Stationary maritime infrastructure

Configure stationary nodes using geographic coordinates:

```ini
*.coastStation.mobility.typename = "StationaryMobility"
*.coastStation.mobility.coordinateSystemModule = "^.^.coordinateSystem"

*.coastStation.mobility.initFromDisplayString = false
*.coastStation.mobility.updateFromDisplayString = false
*.coastStation.mobility.updateDisplayString = true

*.coastStation.mobility.initialLatitude = 43.38deg
*.coastStation.mobility.initialLongitude = -8.40deg
*.coastStation.mobility.initialAltitude = 0m
```

Use the same settings for the buoy, with its own verified coordinates and icon. Use `maritime/coaststation` and `maritime/buoy` for the two stationary module icons.

## 6. Implement AIS trajectory preprocessing

Create `prepare_ais_tracks.py` to convert historical AIS recordings into `GnssTrackMobility` trajectories.

### 6.1. Input format

Support one canonical CSV format:

```csv
mmsi,timestamp,latitude,longitude,name,type
```

Require the first four named columns in a UTF-8 CSV with a header. Use nine ASCII digits for MMSIs and preserve leading zeros. Accept timestamps of the form `YYYY-MM-DDTHH:MM:SS[.ffffff]Z` with one to six digits when a fraction is present. Require a valid UTC calendar date and seconds from 00 to 59. Require finite decimal-degree latitude in [−90, 90] and longitude in [−180, 180]. The optional `name` and `type` columns may be omitted or empty. Recognize `cargo`, `tanker`, `passenger`, `fishing`, `recreational` and `asv` as icon categories. Use the MMSI as the fallback label and the cargo silhouette as the fallback icon.

Provider-specific format conversion is outside the initial implementation scope.

### 6.2. Processing requirements

Run from the example root:

```bash
python3 scripts/prepare_ais_tracks.py \
    --input tracks/fixtures/staggered.csv --map maps/coruna.json \
    --from 2026-06-14T08:00:00Z --to 2026-06-14T08:15:00Z \
    --max-speed-mps 25 --max-gap-seconds 600 --output-dir generated
```

`--from` and `--to` use the input timestamp format and include both endpoints. Apply each supplied bound and require `--from <= --to` when both are supplied. `--map` supplies EPSG:4326 and four finite numeric bounds in west, south, east, north order. Apply the same ordering and coordinate ranges as §4.2 before processing tracks. Require finite positive speed and gap limits, with defaults of 25 m/s and 600 s. Use great-circle surface distance on the same sphere as [INET's great-circle implementation](../../src/inet/common/geometry/common/Wgs84.cc), divided by elapsed UTC seconds. Reject the trajectory when any retained leg exceeds either limit.

Validate rows, apply the time filter, then group by MMSI and sort by timestamp. Use input row order to break ties and emit vessels in MMSI order.

| Condition | Action |
|---|---|
| Invalid MMSI, coordinates or timestamp | Reject record and report its line number |
| Equal timestamp and position for one MMSI | Keep one waypoint. |
| Conflicting positions at the same timestamp | Reject trajectory |
| Excessive speed between waypoints | Reject trajectory |
| Excessive sampling gap | Reject trajectory |
| Fewer than two valid waypoints | Reject trajectory |
| Repeated position at different timestamps | Preserve |
| Any retained waypoint lies outside the closed map bounds | Reject trajectory |

The map-bounds check applies to waypoints. A great-circle leg can exit and reenter the map between them. Qtenv clips the movement trail to the map and hides the velocity arrow when its origin leaves that area. The ordinary vessel icon can still appear outside the chart at its projected position. This is the intended behavior for a leg that crosses the map edge.

Resolve names and types independently using the earliest nonempty value among retained records, ordered by timestamp and input row. Report accepted MMSIs and rejected records and trajectories with reasons. Exit with a nonzero status if no trajectory is accepted, without writing new output. Require a new or empty output directory to avoid mixing data from separate conversions.

### 6.3. Trajectory synchronization

Use `--from` as the common simulation epoch \(T_0\) if supplied. Otherwise use the earliest accepted waypoint across all vessels. Set the simulation end to `--to` if supplied or to the latest accepted waypoint. Set the simulation time limit to the difference between the end and epoch.

Limit the elapsed time from epoch to simulation end to 9,223,372 whole seconds, the largest whole-second duration supported by OMNeT++ at the example's picosecond resolution. Check the duration before creating output files. Report the elapsed duration and maximum on failure. This applies to the overall playback window, including gaps between vessels and padding requested with `--from` or `--to`.

For each vessel \(i\), calculate its playback starting time:

$$
t_{\text{start},i}=T_{\text{first},i}-T_0
$$

Normalize its waypoint timestamps:

$$
t_{i,j}=T_{i,j}-T_{\text{first},i}
$$

Generate `generated/ais.ini` with the following structure for the fixture:

```ini
include ../omnetpp.ini

[Config AisTraffic]
sim-time-limit = 900s
*.numVessels = 2
*.visualizer.geoMapVisualizer.epoch = "2026-06-14T08:00:00Z"

*.vessel[0].mobility.trackData = readFile("tracks/224000001.csv")
*.vessel[0].mobility.trackStartTime = 0s

*.vessel[1].mobility.trackData = readFile("tracks/224000002.csv")
*.vessel[1].mobility.trackStartTime = 300s
```

The converter writes the latitude, longitude, zero altitude and relative seconds columns from §5.2. Serialize elapsed times as decimal seconds from integer microsecond differences to preserve the input precision. [`GnssTrackMobility`](../../src/inet/mobility/single/GnssTrackMobility.cc) normalizes its CSV timestamps against the first waypoint, so each vessel's offset from the shared epoch is supplied separately as `trackStartTime`.

Generate `display-name` and `display-string` assignments for each vessel with the resolved name and `i=maritime/<category>`. Normalize control characters in labels to spaces, trim surrounding whitespace and apply the MMSI fallback to an empty result. Emit a quoted OMNeT++ configuration string, escaping quotes and backslashes and encoding dollar signs as `\x24` so OMNeT++ scenario expansion treats the label as text. Store tracks under `<output-dir>/tracks/`. Keep the output directory directly below the example root so `ais.ini` includes `../omnetpp.ini`. Each `readFile()` path is relative to that generated INI.

A standalone Cmdenv probe on OMNeT++ `2110aac58c` loaded the nested INI files, resolved `readFile()` relative to the generated INI, and confirmed that the display name preserved Unicode, quotes, a backslash and a literal `${configname}`. The probe used a minimal network and checked configuration loading only.

### 6.4. Known limitations

Document that:

- Vessels remain at their first waypoint before playback starts and at their last waypoint after playback finishes.
- Vessel orientation follows movement direction, not independently recorded AIS heading.
- Great-circle interpolation does not account for coastlines or navigability.
- Playback reproduces recorded trajectories, not necessarily actual vessel presence at every instant.
- Zero altitude represents the WGS84 reference ellipsoid rather than the actual sea surface.

Do not implement dynamic node lifecycle management, maritime routing or independent heading playback.

## 7. Implement maritime visualization assets

### 7.1. Vessel and infrastructure icons

Create a consistent collection of top-down maritime icons inspired by AIS monitoring applications.

| Icon | Representation | Color |
|---|---|---|
| Cargo ship | Elongated hull | Green |
| Tanker | Wide elongated hull | Red |
| Passenger ship | Elongated hull | Blue |
| Fishing vessel | Small tapered hull | Orange |
| Recreational vessel | Triangular hull | Purple |
| Autonomous surface vessel | Diamond-shaped hull | Turquoise |
| Buoy | Circle or diamond | Yellow |
| Lighthouse | Lighthouse silhouette | Grey |
| Coastal station | Antenna tower | Dark grey |

Use transparent backgrounds, consistent visual weight and contrasting outlines. Directional vessel icons shall have their bow pointing towards +X (right).

The colors are proposed visualization conventions, not mandatory AIS standards.

Use ordinary Qtenv module icons with constant-size symbolic representations. Do not implement physical-scale vessel hulls or a dedicated vessel visualizer.

### 7.2. Geographic orientation

The vessel uses its ordinary Qtenv module icon. [`MobilityBase::updateDisplayStringFromMobilityState()`](../../src/inet/mobility/base/MobilityBase.cc) currently writes an angle to `a`. Qtenv's `SubmoduleItem` reads icon rotation from `it[0]`. `NetworkNodeCanvasVisualizer` has a separate `canvasImage` path. Leave `canvasImage` unset for all maritime nodes.

Add `updateDisplayStringIconRotation` to `MobilityBase.ned` with a default of `false`. Process it within `updateDisplayStringFromMobilityState()` when an equirectangular map projection is active. The projection uses ECEF positions and directions. The option projects the current body orientation of a moving node. Vessel mobility separately enables `faceForward` to make that orientation follow movement.

Rotate the body unit +X vector by the current mobility quaternion. Pass that vector and position to `CanvasProjection::computeCanvasDirection()` in `DIRECTION_PROJECTED` mode, matching the maritime velocity arrows. When the reported speed is finite and positive and the projected vector has finite length above `1e-9` canvas units per metre, write `atan2(y, x)` in degrees to `it[0]` and preserve the remaining `it` arguments. Otherwise retain the prior icon rotation. A vessel with the default icon transform starts facing right. Keep the existing display-string position and `a` updates.

Use the Qtenv course and dwell checks in §11 to verify the actual module icon.

### 7.3. Mobility visualizers

Reuse `MobilityCanvasVisualizer`:

```ini
*.visualizer.mobilityVisualizer.moduleFilter = "**.vessel[*].mobility"

*.visualizer.mobilityVisualizer.displayMovementTrails = true
*.visualizer.mobilityVisualizer.trailLength = 100

*.visualizer.mobilityVisualizer.displayVelocities = true
*.visualizer.mobilityVisualizer.velocityProjection = "projected"
*.visualizer.mobilityVisualizer.velocityArrowScale = 60

*.visualizer.mobilityVisualizer.displayOrientations = false
```

At the A Coruña scale, a velocity-arrow scale of 60 yields roughly 18–34 canvas units for the synthetic vessel speeds. In Qtenv, check that the arrowheads are visible beyond each icon and that the trail can be followed at the documented zoom.

These options are defined by [`MobilityVisualizerBase`](../../src/inet/visualizer/base/MobilityVisualizerBase.ned).

Disable orientation cones by default to avoid unnecessary visual clutter.

## 8. Demonstration configurations

Provide two simulation configurations using the same regional map.

| Configuration | Purpose |
|---|---|
| `SyntheticTraffic` | Demonstrate vessel movement, geographic positioning, icon orientation, stationary infrastructure and movement trails |
| `AisTraffic` | Demonstrate synchronized playback from generated tracks, using the checked-in staggered fixture or a historical AIS CSV |

Set the moving legs of the synthetic cargo and tanker tracks to 8–15 knots and include a stationary dwell. Inspect the complete great-circle legs against the selected chart and record the speed range and route check in the README.

Use these invented tracks in `tracks/fixtures/staggered.csv`. The first vessel reaches its last waypoint at 600 s and the second starts at 300 s. Historical CSVs use the same conversion and launch commands.

```csv
mmsi,timestamp,latitude,longitude,name,type
224000001,2026-06-14T08:00:00Z,43.4600,-8.4600,Fixture Cargo,cargo
224000001,2026-06-14T08:10:00Z,43.4600,-8.5000,Fixture Cargo,cargo
224000002,2026-06-14T08:05:00Z,43.4400,-8.4400,Fixture Tanker,tanker
224000002,2026-06-14T08:15:00Z,43.4400,-8.4800,Fixture Tanker,tanker
```

Do not include communication protocols, radio propagation models or traffic applications in the initial example.

## 9. Directory structure

```text
examples/mobility/maritime/
├── MaritimeNetwork.ned
├── omnetpp.ini
├── README.md
├── scripts/
│   ├── prepare_geo_map.py
│   ├── prepare_ais_tracks.py
│   ├── test_prepare_ais_tracks.py
│   └── test_prepare_geo_map.py
├── images/
│   └── maps/
│       └── coruna.png
├── maps/
│   ├── coruna.ini
│   └── coruna.json
├── tracks/
│   ├── synthetic/
│   │   ├── cargo01.csv
│   │   └── tanker01.csv
│   └── fixtures/
│       └── staggered.csv
└── generated/                       # created locally by prepare_ais_tracks.py
    ├── ais.ini
    └── tracks/
        ├── 224000001.csv
        └── 224000002.csv

images/maritime/
├── cargo.png
├── tanker.png
├── passenger.png
├── fishing.png
├── recreational.png
├── asv.png
├── buoy.png
├── lighthouse.png
└── coaststation.png
```

Do not include large source MBTiles databases in the INET repository. Include only the cropped demonstration map, subject to its redistribution license.

## 10. Licensing and reproducibility

OpenSeaMap lists MBTiles among its downloadable offline raster charts and publishes its chart tiles under CC BY-SA 2.0. The dated archive has no separate license or attribution entry in its SQLite metadata. Use OpenSeaMap's published chart license as the basis for bundling the cropped and reprojected PNG. Preserve any source notices that accompany the download. [OpenSeaMap offline charts](https://wiki.openseamap.org/wiki/OpenSeaMap-dev:Offline-charts) · [OpenSeaMap license FAQ](https://openseamap.org/index.php?L=1&id=faq) · [CC BY-SA 2.0 legal code](https://creativecommons.org/licenses/by-sa/2.0/legalcode)

Credit OpenSeaMap for the chart and OpenStreetMap contributors for the underlying data. Identify the Gulf of Biscay release, link to the original archive and chart license, and describe the A Coruña crop and reprojection in the example README and map metadata. Keep the map under CC BY-SA 2.0 as a separately licensed asset alongside INET's software. [OpenStreetMap copyright and attribution](https://www.openstreetmap.org/copyright) · [OpenStreetMap Foundation attribution guidelines](https://osmfoundation.org/wiki/Licence/Attribution_Guidelines)

In `MaritimeNetwork.ned`, declare a static `@figure[mapCredit]` label at the upper left of the map, above the raster, with the text `Chart © OpenSeaMap (CC BY-SA 2.0) · Map data © OpenStreetMap contributors (ODbL, openstreetmap.org/copyright)`. The NED canvas loads the label in Qtenv. Treat `maps/coruna.json` as the provenance record and update the static label and README from that record when replacing the bundled chart.

The metadata file shall identify the exact source chart and preprocessing parameters:

```json
{
  "source": "OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles",
  "sourceUrl": "https://ftp.gwdg.de/pub/misc/openstreetmap/openseamap/charts/history/mbtiles/OSM-OpenCPN2-GulfOfBiscay-20260614-0837.mbtiles",
  "sourceSha256": "93f1163629e1c9f0cf1317ac5dda5306e9e038ee16fece605f7aa50f5b32415b",
  "zoom": 12,
  "bounds": [-8.55, 43.28, -8.25, 43.55],
  "crs": "EPSG:4326",
  "width": 1800,
  "height": 2230,
  "resampling": "bilinear",
  "gdalVersion": "3.12.2",
  "license": "CC-BY-SA-2.0",
  "licenseUrl": "https://creativecommons.org/licenses/by-sa/2.0/",
  "attribution": "OpenSeaMap, Gulf of Biscay (2026-06-14), cropped to A Coruña and reprojected. Map data © OpenStreetMap contributors.",
  "dataAttributionUrl": "https://www.openstreetmap.org/copyright"
}
```

The demonstration AIS fixture uses invented vessel records. A user-supplied historical CSV retains its provider's terms.

GDAL shall only be required during preprocessing, not when running the simulation.

## 11. Validation and acceptance criteria

The following checks are planned. Record commands, versions, inputs and observations in the example README.

| Check | Expected evidence |
|---|---|
| Map preparation | The revised chart crop has 4,014,000 opaque pixels and produces the three files in §4.5. The original crop produces a nonzero exit with a coverage count. A valid but very shallow crop whose height rounds to zero fails before warping. The PNG dimensions and INI map dimensions match the JSON. The INI bounds agree with the JSON, which records source zoom. Verify north-up EPSG:4326 on the warped raster before PNG export. |
| Map registration | In a Qtenv inspection config, use a test raster aligned to the A Coruña grid with marked pixel centers at zero-based column/row indices (150, 200), (1500, 400) and (900, 1800). Place stationary nodes at the WGS84 coordinates obtained independently from the raster geotransform at those centers. Compare the projected `p` coordinates with (column + 0.5, row + 0.5), requiring Euclidean error below 1 output pixel at each point. Inspect the bundled chart and credit separately at the documented Qtenv zoom. |
| Synthetic traffic in Cmdenv | Run `inet --debug -u Cmdenv -c SyntheticTraffic` from the example root. For the cargo track, sample at 0, 90, 180 and 600 s. Compare to the first waypoint, independently calculated great-circle midpoint, second waypoint and dwell endpoint, respectively, within 1 m. Compare stationary positions to their configured ECEF coordinates at the same times. Inspect route and speed separately as specified in §8. |
| AIS conversion | Check that the generated INI and CSVs produce starts at 0 s and 300 s with the fixture. Exercise fractional timestamps, inclusive time bounds, invalid records, duplicate coalescing, conflicting positions, out-of-bounds waypoints, legs just above the speed and gap limits, and an all-rejected input. Test a vessel name containing quotes, a backslash, Unicode and literal `${configname}` and check that the generated configuration preserves the label at load time. Use two individually valid short tracks to accept a window of exactly 9,223,372 s and reject one that exceeds it by 1 s, with no files on rejection. |
| AIS traffic in Cmdenv | Run `inet --debug -u Cmdenv -f generated/ais.ini -c AisTraffic` from the example root. Check vessel 1 at its first waypoint at 299 and 300 s and against the interpolated position at 301 s. At 750 s, verify that vessel 0 remains at the waypoint it reached at 600 s. |
| Qtenv map and synthetic mobility | Run `SyntheticTraffic` with `-u Qtenv -i images` offline. Confirm the chart and configured module icons load from the declared image paths and the chart credit is readable in the canvas. Use the Qtenv image selector to inspect all nine assets. Verify that the buoy and station line up with their coordinates, and that moving vessels have a trail and a visible velocity arrow. For the map-edge check, temporarily replace one synthetic track with a 600 s leg at latitude 43.54998° between longitudes −8.49° and −8.31°. At 120 s the vessel is north of the map and the crossing segment is still in the trail history. Confirm the trail ends at the edge, the arrow is hidden and the ordinary icon remains visible. |
| Qtenv AIS playback | Run the generated `AisTraffic` configuration with `-u Qtenv -i images` offline. At simulation times 0 s and 300 s verify that the clock reads `2026-06-14 08:00:00 UTC` and `2026-06-14 08:05:00 UTC`. Verify the displayed name and icon for both fixture vessels. |
| Qtenv icon rotation | Use the fixture below. At a moving sample on each outbound leg, require the bow to point in the same direction as the projected velocity arrow within 2°. Check initial right-facing orientation, then confirm that the last angle is retained at zero speed and during vertical motion with a negligible projected direction. Check an unrotated stationary infrastructure icon in the maritime example. Compare the `it` tag and rendered icons in unmodified `SatelliteMobility` and `LinearMobility` runs before and after C1. |

Use Qtenv for rendering observations and run the example in Cmdenv to verify offline startup and completion. Run the fixed-time Cmdenv assertions in `tests/module/MaritimeMobility_1.test`. Extend the shipped `MaritimeNetwork` in the test NED only to add a sampler that queries `IMobility::getCurrentPosition()` at the listed times. Load the example NED through the example NED root. In the test's scratch directory, copy the example INI and its referenced map INI and tracks with their relative paths preserved. Derive a test config from `SyntheticTraffic` or the generated `AisTraffic` and select the test network there. In the AIS case run the shipped converter on the fixture in the scratch directory before launching the simulation. The same test can verify the loaded vessel label for the literal-name case.

Load the matching OMNeT++ and INET environments before running the examples and module tests. From the INET root, run `opp_run_module_tests --load . -p inet -m debug -f 'Maritime(Mobility|IconRotation)_1\.test'`. Run the preprocessing tests from the example root with `python3 -m unittest discover -s scripts -p 'test_prepare_*.py'`.

### C1 Qtenv fixture

Derive a temporary config from `SatelliteMobility` with `sim-time-limit = 3500s`. Use the A Coruña bounds and dimensions from §5.1 on its top-level `map`, with an empty map image. Give `plane[0]` a right-facing test icon and a non-looping CSV track. Set its `faceForward = true` and `updateInterval = 1s`. Set `planeVisualizer.moduleFilter` to `**.plane[0].mobility`, enable its velocity arrows, and set `velocityProjection = "projected"` and `velocityArrowScale = 30`.

Generate the track from the common start at latitude 43.46°, longitude −8.46° and zero altitude. In order, use initial great-circle bearings of 0°, 45°, 90°, 135°, 180°, 225°, 270° and 315° clockwise from north. For each bearing, travel 2 km outbound in 200 s and return to the start in the next 200 s. Sample the outbound leg at 100 s plus 400 s per preceding bearing. Append the start point at 3,400 s for a dwell, then append the same latitude and longitude at 1,000 m altitude at 3,500 s. Compare the icon at 3,150 s on the last return leg, at 3,300 s during the dwell, and at 3,450 s during vertical motion. Run the same fixture on the parent and C1, enabling `updateDisplayStringIconRotation` only where C1 defines it. On the parent the ordinary icon remains right-facing. On C1 it follows the projected movement headings and keeps the last horizontal angle through both final samples.

## 12. Planned commit series

| Commit and proposed subject | Dependencies | Change against the proposed parent | Verification |
|---|---|---|---|
| C1 `Mobility: Add opt-in module icon rotation on geographic maps` | None | In `src/inet/mobility/base/MobilityBase.ned` and `MobilityBase.cc`, add the opt-in display option. Current code writes the angle to `a` and Qtenv reads `it`. Add `tests/module/MaritimeIconRotation_1.test` to check the display-string transform with the Cmdenv fake GUI. | Build matching debug libraries and run the §11 fixture with `inet --debug -u Qtenv` on the parent and C1. Compare both the existing geographic and non-geographic controls. |
| C2 `Examples: Add a maritime chart and synthetic vessel mobility example` | C1 | Add `MaritimeNetwork.ned`, `omnetpp.ini`, the README, the map preparation script, map files, synthetic tracks and nine icons at the paths in §9. Add `tests/module/MaritimeMobility_1.test` for fixed-time samples of moving and stationary mobility. The parent supplies icon rotation. | Run the §11 map preparation, registration, and synthetic checks in Cmdenv and Qtenv. Record source provenance and redistribution terms before including the raster. |
| C3 `Examples: Add synchronized AIS track playback for the maritime example` | C2 | Add `scripts/prepare_ais_tracks.py`, `scripts/test_prepare_ais_tracks.py` and the staggered CSV fixture. Extend `MaritimeMobility_1.test` for staggered start, final position and literal labels, and extend the README for generation and launch commands. The parent supplies the shared network and visualizers. | Run the §11 AIS converter and playback checks in both environments. |

These commits cover visualization, mobility and data conversion. The AIS CSV supplies positions and timestamps, so the protocol test and reviewer-document requirements do not apply.

Ship a compatible release note with each user-facing change under [RR-WHATSNEW](../../doc/project/rule/release.md#rr-whatsnew). C1 owns `doc/whatsnew/compatible/mobility-geographic-icon-rotation.txt`, C2 owns `doc/whatsnew/compatible/examples-maritime-synthetic-traffic.txt`, and C3 owns `doc/whatsnew/compatible/examples-maritime-ais-playback.txt`. Check their format with `doc/project/enforcement/whatsnew.py check`. The new rotation option defaults off. C2 and C3 add configurations under a new example path.

## 13. Overall architecture

```mermaid
flowchart TD
    A[OpenSeaMap offline MBTiles chart] --> B[prepare_geo_map.py]
    B --> C[Reprojected PNG]
    B --> D[Map INI configuration]
    B --> E[Map metadata]

    F[Historical AIS data] --> G[prepare_ais_tracks.py]
    E --> G
    G --> H[CSV trajectories]
    G --> I[Mobility INI configuration]

    J[Synthetic trajectories] --> K[GnssTrackMobility]
    H --> K
    I --> K
    I --> L

    C --> L[GeoMapCanvasVisualizer]
    D --> L

    M[WGS84 ECEF coordinate system] --> K
    M --> N[StationaryMobility]

    K --> O[MobilityCanvasVisualizer]
    K --> R[Module display strings]
    N --> R

    L --> P[Qtenv canvas]
    O --> P
    R --> P
    Q[Maritime icons] --> P
```

## 14. Explicitly excluded functionality

To avoid overengineering, exclude automatic chart downloads, tile caches, runtime MBTiles readers, vector map rendering, dynamic vessel lifecycle management, dedicated maritime visualizers, bathymetry, maritime routing, collision avoidance and communication protocol modeling.

The maritime map is a visualization asset, not a physical simulation environment.

**Expected deliverables** include two Python preprocessing scripts, one example network, a checked-in synthetic configuration, a generated AIS playback configuration, a small AIS-format fixture, nine maritime icons, one regional map and documentation.

## 15. Implementation verification

- Debug and release builds passed. `SyntheticTraffic` completed at 720 s and generated `AisTraffic` at 900 s in both library modes. The fixed-time and display-name assertions passed in the debug module test.
- The eight-heading rotation test passed with the updated debug library and failed as expected on its first northbound assertion with the parent mobility object. Both geographic opt-out and non-geographic controls passed with the updated library. This test measures the `it` display-string argument with Cmdenv's fake GUI.
- Qtenv displayed the local, attributed chart and rotated synthetic vessels. The AIS clock was observed at `2026-06-14 08:00:00 UTC` and, at 300 s, `2026-06-14 08:05:00 UTC`. The catalog loaded all nine maritime PNGs.
- A canvas probe checked all three registration points within one pixel and confirmed the projected icon position, hidden arrow and clipped trail on the north-edge leg. Samples along both synthetic routes stayed in water pixels, with moving-leg speeds of 10.58–10.59 knots.
- The map CLI reproduced the packaged PNG byte for byte with GDAL 3.12.2, without a sidecar. Incomplete coverage and a zero-height crop failed as expected. Nine preprocessing tests passed, including map publication rollback and AIS conversion.

The eight-heading comparison and the map-edge check used canvas and display-string assertions. Interactive Qtenv inspection covered the shipped synthetic and AIS examples.
