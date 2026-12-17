#!/usr/bin/env python3
#
# Expected values of the ElevationMapGround unit tests, computed independently of INET.
#
# The script does not call or copy INET code. It states the geometry of each test with
# textbook formulas: the flat map of SimpleGeographicCoordinateSystem (111320 m per
# degree), the WGS84 ellipsoid with an East-North-Up tangent plane for
# Wgs84AnchoredGeographicCoordinateSystem, and the haversine distance on a sphere of the
# mean Earth radius for distances along the ground.
#
# Run: python3 elevation-map-ground-expected.py
#

import math

A = 6378137.0                      # WGS84 semi-major axis
F = 1 / 298.257223563              # WGS84 flattening
B = A * (1 - F)
E2 = F * (2 - F)
MEAN_RADIUS = (2 * A + B) / 3
METERS_PER_DEGREE = 111320.0       # of the flat map


def haversine(lat1, lon1, lat2, lon2):
    p1, p2 = math.radians(lat1), math.radians(lat2)
    h = math.sin((p2 - p1) / 2) ** 2 + math.cos(p1) * math.cos(p2) * math.sin(math.radians(lon2 - lon1) / 2) ** 2
    return 2 * MEAN_RADIUS * math.asin(math.sqrt(h))


def geodetic_to_ecef(lat, lon, alt):
    p, l = math.radians(lat), math.radians(lon)
    n = A / math.sqrt(1 - E2 * math.sin(p) ** 2)
    return ((n + alt) * math.cos(p) * math.cos(l), (n + alt) * math.cos(p) * math.sin(l), (n * (1 - E2) + alt) * math.sin(p))


def ecef_to_geodetic(x, y, z):
    lon = math.atan2(y, x)
    r = math.hypot(x, y)
    lat = math.atan2(z, r * (1 - E2))
    for _ in range(20):                # fixed-point iteration, converges to 1e-12 rad
        n = A / math.sqrt(1 - E2 * math.sin(lat) ** 2)
        alt = r / math.cos(lat) - n
        lat = math.atan2(z, r * (1 - E2 * n / (n + alt)))
    return math.degrees(lat), math.degrees(lon), alt


def enu_to_geodetic(anchor_lat, anchor_lon, east, north, up):
    p, l = math.radians(anchor_lat), math.radians(anchor_lon)
    e = (-math.sin(l), math.cos(l), 0)
    n = (-math.sin(p) * math.cos(l), -math.sin(p) * math.sin(l), math.cos(p))
    u = (math.cos(p) * math.cos(l), math.cos(p) * math.sin(l), math.sin(p))
    o = geodetic_to_ecef(anchor_lat, anchor_lon, 0)
    return ecef_to_geodetic(*(o[i] + east * e[i] + north * n[i] + up * u[i] for i in range(3)))


print("== TerrainProfile_ElevationMapGround_1 and _2: flat map at latitude 0, plane 100 + 10000 * lon")
lon1, lon2 = 0.002, 0.017
print("start x = %.3f m, end x = %.3f m" % (lon1 * METERS_PER_DEGREE, lon2 * METERS_PER_DEGREE))
cell = 0.002 * MEAN_RADIUS * math.pi / 180
print("cell size = %.3f m" % cell)
total = haversine(0, lon1, 0, lon2)
print("path length along the ground = %.3f m, in the scene = %.3f m" % (total, (lon2 - lon1) * METERS_PER_DEGREE))
# The samples are the start, one converted point of the scene line for each kilometer (the
# scene path is between 1 km and 2 km, so that is its middle), the crossings of the lines of
# the grid that the path is in, and the end. In _1 the lines are every 0.002 degrees of
# longitude. In _2 the western grid has them every 0.002 degrees up to its border at 0.01, and
# the eastern grid every 0.004 degrees from 0.01, so its line beyond the border is 0.014.
lons = sorted(set([lon1, (lon1 + lon2) / 2, lon2] + [round(0.002 * k, 6) for k in range(2, 9)]))
print("_1:")
for i, lon in enumerate(lons):
    print("sample %d: distance = %.3f m, elevation = %.3f m (lon = %g)" % (i, haversine(0, lon1, 0, lon), 100 + 10000 * lon, lon))
lons = sorted(set([lon1, (lon1 + lon2) / 2, lon2] + [round(0.002 * k, 6) for k in range(2, 6)] + [0.014]))
print("_2:")
for i, lon in enumerate(lons):
    print("sample %d: distance = %.3f m, elevation = %.3f m (lon = %g)" % (i, haversine(0, lon1, 0, lon), 100 + 10000 * lon, lon))
print("startHeight = %.3f m, endHeight = %.3f m" % (150 - (100 + 10000 * lon1), 280 - (100 + 10000 * lon2)))
slope = 10000 / METERS_PER_DEGREE
norm = math.hypot(slope, 1)
print("normal = (%.5f, %.5f, %.5f)" % (-slope / norm, 0, 1 / norm))
print("mean radius = %.0f m" % MEAN_RADIUS)

print()
print("== ElevationMapGround_Projection_1: flat map at latitude 0, plane 100 + 10000 * lon + 5000 * lat")
lon, lat = 0.005, 0.001
x, y = lon * METERS_PER_DEGREE, -lat * METERS_PER_DEGREE
print("position = (%.3f, %.3f), elevation = %.3f m" % (x, y, 100 + 10000 * lon + 5000 * lat))
dzdx = 10000 / METERS_PER_DEGREE       # the elevation grows to the east (+x)
dzdy = -5000 / METERS_PER_DEGREE       # and to the north (-y)
norm = math.sqrt(dzdx ** 2 + dzdy ** 2 + 1)
print("normal = (%.5f, %.5f, %.5f)" % (-dzdx / norm, -dzdy / norm, 1 / norm))

print()
print("== TerrainProfile_ElevationMapGround_4: tangent plane at 47 N 19 E, plane 1000 + 100000 * (lat - 47)")
x1, x2, z = -25000.0, 25000.0, 1100.0
points = [enu_to_geodetic(47, 19, x1 + (x2 - x1) * i / 50, 0, z) for i in range(51)]


def exact_point_at_longitude(target):
    # the point of the scene line at the given longitude, by bisection
    lo, hi = x1, x2
    for _ in range(100):
        mid = (lo + hi) / 2
        if enu_to_geodetic(47, 19, mid, 0, z)[1] < target:
            lo = mid
        else:
            hi = mid
    return enu_to_geodetic(47, 19, lo, 0, z)


# The samples are the converted points (one for each kilometer of the scene line) and the
# crossings of the grid lines. The path only touches the latitude 47 and passes the longitude
# 19 at a converted point, so the crossings are those of the longitudes 18.7 ... 19.3 except 19.
# Between two converted points the path is a straight line in latitude and longitude.
samples = []
distance = 0
worst = 0
for i, (lat, lon, alt) in enumerate(points):
    samples.append((distance, lat, "converted point %d" % i))
    if i + 1 < len(points):
        nlat, nlon, _ = points[i + 1]
        step = haversine(lat, lon, nlat, nlon)
        for k in range(1, 8):
            line = 18.6 + 0.1 * k
            if lon < line < nlon and abs(line - 19) > 1e-6:
                f = (line - lon) / (nlon - lon)
                crossing_lat = lat + (nlat - lat) * f
                exact_lat = exact_point_at_longitude(line)[0]
                worst = max(worst, abs(exact_lat - crossing_lat))
                samples.append((distance + step * f, crossing_lat, "longitude %.1f, where the exact line has the elevation %.3f m" % (line, 1000 + 100000 * (exact_lat - 47))))
        distance += step
print("%d samples" % len(samples))
for i, (d, lat, what) in enumerate(samples):
    if i < 5 or what.startswith("longitude") or what.endswith(" 25") or i >= len(samples) - 2:
        print("sample %d: distance = %.3f m, elevation = %.3f m (%s)" % (i, d, 1000 + 100000 * (lat - 47), what))
print("largest deviation of a crossing from the exact line: %.4f m to the north or south" % (math.radians(worst) * MEAN_RADIUS))
first, last = points[0], points[-1]
print("startHeight = %.3f m, endHeight = %.3f m" % (first[2] - (1000 + 100000 * (first[0] - 47)), last[2] - (1000 + 100000 * (last[0] - 47))))
mid_lat = (first[0] + last[0]) / 2
print("a straight line in latitude/longitude would have the elevation %.3f m in the middle" % (1000 + 100000 * (mid_lat - 47)))
print("deviation between two waypoints 1 km apart: d^2 tan(lat) / (8 R) = %.4f m" % (1000 ** 2 * math.tan(math.radians(47)) / (8 * MEAN_RADIUS)))

print()
print("== TerrainProfile_ElevationMapGround_5: flat map at latitude 0, a coarse grid next to a fine one")
# The western grid covers the longitudes 0 to 0.012 with cells of 0.004 degrees, at 100 m.
# The eastern grid covers 0.012 to 0.02 with cells of 0.001 degrees, at 100 m except the
# column at the longitude 0.013, which is a ridge of 300 m.
lon1, lon2 = 0.002, 0.019
print("start x = %.3f m, end x = %.3f m" % (lon1 * METERS_PER_DEGREE, lon2 * METERS_PER_DEGREE))
scene = (lon2 - lon1) * METERS_PER_DEGREE
print("path length in the scene = %.3f m, so %d segments; the converted point is at the longitude %g" % (scene, math.ceil(scene / 1000), (lon1 + lon2) / 2))
def elevation(lon):
    return 300 if abs(lon - 0.013) < 1e-9 else 100
# the lines of the western grid up to its border, then those of the eastern grid
lons = sorted(set([lon1, (lon1 + lon2) / 2, lon2, 0.004, 0.008, 0.012] + [round(0.012 + 0.001 * k, 6) for k in range(1, 7)]))
print("%d samples" % len(lons))
for i, lon in enumerate(lons):
    print("sample %d: distance = %.3f m, elevation = %.3f m (lon = %g)" % (i, haversine(0, lon1, 0, lon), elevation(lon), lon))
# with the lines of the western grid also beyond its border (the defect), the samples in the
# eastern grid would be at 0.012 and 0.016 only, both at 100 m: the ridge would be missing
old = sorted(set([lon1, (lon1 + lon2) / 2, lon2, 0.004, 0.008, 0.012, 0.016]))
print("with the lines of the western grid only: %d samples, highest elevation %.0f m" % (len(old), max(elevation(l) for l in old)))

print()
print("== GroundCoverage_ElevationMapGround_1: the two grids of TerrainProfile_ElevationMapGround_5")
# A region is the rectangle of the samples of one grid, from its north-west corner clockwise,
# with points on each edge at most 1 km apart in the scene. On the flat map at latitude 0,
# x = 111320 m * lon and y = -111320 m * lat.
def region(north, south, west, east):
    corners = [(north, west), (north, east), (south, east), (south, west)]
    points = []
    for i in range(4):
        (lat1, lon1), (lat2, lon2) = corners[i], corners[(i + 1) % 4]
        length = math.hypot(lon2 - lon1, lat2 - lat1) * METERS_PER_DEGREE
        steps = max(1, math.ceil(length / 1000))
        for k in range(steps):
            f = k / steps
            lat, lon = lat1 + (lat2 - lat1) * f, lon1 + (lon2 - lon1) * f
            points.append((lon * METERS_PER_DEGREE, -lat * METERS_PER_DEGREE))
    return points
for name, r in (("west", region(0.004, -0.004, 0, 0.012)), ("east", region(0.002, -0.002, 0.012, 0.020))):
    print("%s: %d points: %s" % (name, len(r), ", ".join("(%.3f, %.3f, 0.000)" % p for p in r)))
# projections: the western grid is at 100 m; the eastern grid has the ridge of 300 m on the
# column at the longitude 0.013. The normal comes from the neighbors one cell to the east and
# one cell to the north: on the ridge, the terrain falls 200 m over one cell of 0.001 degrees
# to the east, and it is level to the north.
for lon in (0.006, 0.0125, 0.013, 0.0165):
    print("lon %g: x = %.3f m" % (lon, lon * METERS_PER_DEGREE))
print("elevation at lon 0.0125: %.3f m (half way between 100 m and 300 m)" % ((100 + 300) / 2))
slope = -200 / (0.001 * METERS_PER_DEGREE)
norm = math.sqrt(1 + slope ** 2)
print("normal on the ridge = (%.5f, %.5f, %.5f)" % (-slope / norm, 0, 1 / norm))
