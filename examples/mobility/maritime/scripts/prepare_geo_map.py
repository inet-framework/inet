#!/usr/bin/env python3
#
# SPDX-License-Identifier: LGPL-3.0-or-later
#

"""Prepare an offline geographic canvas map from a local raster MBTiles chart."""

import argparse
import hashlib
import json
import math
import re
import shutil
import sys
import tempfile
from pathlib import Path


WEB_MERCATOR_LIMIT = math.degrees(math.atan(math.sinh(math.pi)))
MAX_RASTER_DIMENSION = (1 << 31) - 1
LICENSE_FIELDS = ("license", "licenseUrl", "attribution", "dataAttributionUrl")


def raster_height(bounds, width):
    west, south, east, north = bounds
    if not all(map(math.isfinite, bounds)):
        raise ValueError("the geographic bounds must be finite")
    if not (-180 <= west < east <= 180):
        raise ValueError("longitude bounds must satisfy -180 <= west < east <= 180")
    if not (-WEB_MERCATOR_LIMIT <= south < north <= WEB_MERCATOR_LIMIT):
        raise ValueError("latitude bounds must be inside the Web Mercator range and south < north")
    if not 1 <= width <= MAX_RASTER_DIMENSION:
        raise ValueError("output width must be a positive raster dimension")
    latitude = math.radians((south + north) / 2)
    height = width * ((north - south) / (east - west)) / math.cos(latitude)
    if not math.isfinite(height) or height > MAX_RASTER_DIMENSION:
        raise ValueError("the geographic bounds give an unsupported raster height")
    height = round(height)
    if height < 1:
        raise ValueError("the calculated raster height rounds to zero")
    return height


def license_metadata(path):
    with path.open(encoding="utf-8") as source:
        fields = json.load(source)
    if not isinstance(fields, dict):
        raise ValueError("the license file must contain a JSON object")
    for key in LICENSE_FIELDS:
        if not isinstance(fields.get(key), str) or not fields[key].strip():
            raise ValueError(f"the license file must specify a nonempty {key!r}")
    return {key: fields[key] for key in LICENSE_FIELDS}


def warp_chart(gdal, source, zoom, bounds, width, height):
    source_dataset = gdal.OpenEx(
        str(source),
        gdal.OF_RASTER | gdal.OF_VERBOSE_ERROR,
        allowed_drivers=["MBTiles"],
        open_options=[f"ZOOM_LEVEL={zoom}", "BAND_COUNT=4"],
    )
    if source_dataset is None:
        raise ValueError("GDAL could not open the input as raster MBTiles")
    if source_dataset.GetMetadataItem("ZOOM_LEVEL") != str(zoom):
        raise ValueError(f"GDAL did not open source zoom level {zoom}")
    source_crs = source_dataset.GetSpatialRef()
    if source_crs is None or source_crs.GetAuthorityCode(None) != "3857":
        raise ValueError("the source chart must use EPSG:3857")

    chart = gdal.Warp(
        "",
        source_dataset,
        format="MEM",
        dstSRS="EPSG:4326",
        outputBounds=bounds,
        width=width,
        height=height,
        resampleAlg="bilinear",
        dstAlpha=True,
        overviewLevel="NONE",
    )
    if chart is None or (chart.RasterXSize, chart.RasterYSize) != (width, height):
        raise ValueError("the warped raster does not have the requested dimensions")
    chart_crs = chart.GetSpatialRef()
    west, south, east, north = bounds
    expected_transform = (west, (east - west) / width, 0, north, 0, (south - north) / height)
    if chart_crs is None or chart_crs.GetAuthorityCode(None) != "4326" or not all(
        math.isclose(actual, expected, rel_tol=0, abs_tol=1e-12)
        for actual, expected in zip(chart.GetGeoTransform(), expected_transform)
    ):
        raise ValueError("the warped raster is not aligned to the requested north-up EPSG:4326 grid")
    return chart


def require_opaque_chart(gdal, chart):
    alpha = chart.GetRasterBand(chart.RasterCount)
    if alpha.GetColorInterpretation() != gdal.GCI_AlphaBand:
        raise ValueError("the warped raster has no alpha band")
    width, height = chart.RasterXSize, chart.RasterYSize
    rows_per_read = max(1, (1024 * 1024) // width)
    opaque = 0
    for row in range(0, height, rows_per_read):
        rows = min(rows_per_read, height - row)
        pixels = alpha.ReadRaster(0, row, width, rows, buf_type=gdal.GDT_Byte)
        opaque += pixels.count(b"\xff")
    total = width * height
    if opaque != total:
        raise ValueError(f"map coverage incomplete: {total - opaque} of {total} pixels have alpha below 255")
    return opaque


def publish_files(outputs):
    backups = {}
    for path, staged in outputs.items():
        if path.exists() or path.is_symlink():
            backup = staged.with_name(staged.name + ".previous")
            shutil.copy2(path, backup, follow_symlinks=False)
            backups[path] = backup

    published = []
    try:
        for path, staged in outputs.items():
            staged.replace(path)
            published.append(path)
    except OSError:
        for path in reversed(published):
            if path in backups:
                backups[path].replace(path)
            else:
                path.unlink()
        raise


def write_map(gdal, chart, basename, metadata):
    west, south, east, north = metadata["bounds"]
    prefix = "*.visualizer.geoMapVisualizer."
    parameters = {
        "mapImage": f'"maps/{basename}"',
        "minLatitude": f"{south!r}deg",
        "maxLatitude": f"{north!r}deg",
        "minLongitude": f"{west!r}deg",
        "maxLongitude": f"{east!r}deg",
        "mapWidth": metadata["width"],
        "mapHeight": metadata["height"],
    }
    image_path = Path("images/maps", f"{basename}.png")
    ini_path = Path("maps", f"{basename}.ini")
    json_path = Path("maps", f"{basename}.json")

    image_path.parent.mkdir(parents=True, exist_ok=True)
    ini_path.parent.mkdir(parents=True, exist_ok=True)

    # Stage on each destination filesystem and finish all three exports before publication.
    with (
        tempfile.TemporaryDirectory(dir=image_path.parent) as image_directory,
        tempfile.TemporaryDirectory(dir=ini_path.parent) as map_directory,
    ):
        staged_image = Path(image_directory, image_path.name)
        staged_ini = Path(map_directory, ini_path.name)
        staged_json = Path(map_directory, json_path.name)
        with gdal.config_option("GDAL_PAM_ENABLED", "NO"):
            png = gdal.Translate(str(staged_image), chart, format="PNG")
            if png is None:
                raise ValueError("GDAL could not export the PNG")
            png.Close()
        staged_ini.write_text(
            "".join(f"{prefix}{key} = {value}\n" for key, value in parameters.items()),
            encoding="utf-8",
        )
        staged_json.write_text(
            json.dumps(metadata, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
        )
        publish_files({image_path: staged_image, ini_path: staged_ini, json_path: staged_json})


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, required=True, help="local raster MBTiles file")
    parser.add_argument("--bbox", nargs=4, type=float, required=True, metavar=("WEST", "SOUTH", "EAST", "NORTH"))
    parser.add_argument("--zoom", type=int, required=True, help="source zoom level")
    parser.add_argument("--width", type=int, required=True, help="output width in pixels")
    parser.add_argument("--source-url", required=True, help="download URL for the provenance record")
    parser.add_argument("--license-file", type=Path, required=True, help="JSON with chart credit and license")
    parser.add_argument("--output", required=True, help="output asset basename")
    args = parser.parse_args(argv)

    try:
        height = raster_height(args.bbox, args.width)
        if args.zoom < 0:
            raise ValueError("zoom must be nonnegative")
        if not re.fullmatch(r"[a-z0-9_-]+", args.output):
            raise ValueError("output must be a basename with lowercase ASCII letters, digits, hyphens or underscores")
        if not args.input.is_file():
            raise ValueError(f"input is not a local file: {args.input}")
        if not args.source_url.strip():
            raise ValueError("source URL must not be empty")
        credit = license_metadata(args.license_file)

        try:
            from osgeo import gdal
        except ImportError as error:
            raise ValueError("install the GDAL Python bindings for the local GDAL library") from error
        gdal.UseExceptions()

        chart = warp_chart(gdal, args.input, args.zoom, args.bbox, args.width, height)
        opaque = require_opaque_chart(gdal, chart)
        with args.input.open("rb") as source:
            checksum = hashlib.file_digest(source, "sha256").hexdigest()
        metadata = {
            "source": args.input.name,
            "sourceUrl": args.source_url,
            "sourceSha256": checksum,
            "zoom": args.zoom,
            "bounds": args.bbox,
            "crs": "EPSG:4326",
            "width": args.width,
            "height": height,
            "resampling": "bilinear",
            "gdalVersion": gdal.VersionInfo("RELEASE_NAME"),
            **credit,
        }
        write_map(gdal, chart, args.output, metadata)
    except (OSError, RuntimeError, ValueError) as error:
        print(f"{parser.prog}: {error}", file=sys.stderr)
        return 1
    print(f"Prepared {args.output}: {args.width} x {height}, {opaque} opaque pixels")
    return 0


if __name__ == "__main__":
    sys.exit(main())
