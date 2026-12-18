#!/usr/bin/env python3
#
# Independent check of the diffraction losses of examples/wireless/terrain. It reads the
# ESRI ASCII grid of the example, samples the terrain every 2 m along each of the three
# paths between the hosts (the model samples at the grid lines), raises it by the Earth
# bulge for an effective Earth radius factor of 4/3, and computes the single knife-edge
# loss (equations 26 and 31 of Recommendation ITU-R P.526-16) and the Bullington loss
# (section 4.5.1, equations 49 to 57) at 169 MHz. It does not compute the Epstein-Peterson
# and Deygout losses. The host positions are those of the omnetpp.ini of the example.
#
# Run: python3 example-path-loss-check.py <inet>/examples/wireless/terrain/budahills.asc
#
import math, sys
path = sys.argv[1]
with open(path) as f:
    hdr = {}
    for _ in range(6):
        k, v = f.readline().split(); hdr[k.lower()] = float(v)
    rows = [[float(x) for x in line.split()] for line in f if line.strip()]
ncols, nrows, cs = int(hdr['ncols']), int(hdr['nrows']), hdr['cellsize']
lon0 = hdr['xllcenter'] if 'xllcenter' in hdr else hdr['xllcorner'] + cs / 2
lat0 = hdr['yllcenter'] if 'yllcenter' in hdr else hdr['yllcorner'] + cs / 2
def elev(lat, lon):
    x = (lon - lon0) / cs; y = (lat - lat0) / cs       # y counted from the south
    i = min(int(math.floor(x)), ncols - 2); j = min(int(math.floor(y)), nrows - 2)
    fx, fy = x - i, y - j
    r = lambda jj: rows[nrows - 1 - jj]
    return (r(j)[i] * (1 - fx) + r(j)[i + 1] * fx) * (1 - fy) + (r(j + 1)[i] * (1 - fx) + r(j + 1)[i + 1] * fx) * fy
R = (2 * 6378137.0 + 6378137.0 * (1 - 1 / 298.257223563)) / 3
def hav(a, b):
    p1, l1, p2, l2 = map(math.radians, (a[0], a[1], b[0], b[1]))
    h = math.sin((p2 - p1) / 2) ** 2 + math.cos(p1) * math.cos(p2) * math.sin((l2 - l1) / 2) ** 2
    return 2 * R * math.asin(math.sqrt(h))
def J(v): return 6.9 + 20 * math.log10(math.sqrt((v - 0.1) ** 2 + 1) + v - 0.1) if v > -0.78 else 0.0
f = 169e6; lam = 299792458.0 / f; k = 4.0 / 3
hosts = {'west': (47.5125, 18.925, 246), 'hilltop': (47.5183333, 18.9591667, 537), 'east': (47.5175, 18.9925, 166)}
for name, h in hosts.items(): print('%s terrain %.2f m, antenna %.2f m above it' % (name, elev(h[0], h[1]), h[2] - elev(h[0], h[1])))
for a, b in (('west', 'east'), ('west', 'hilltop'), ('hilltop', 'east')):
    A, B = hosts[a], hosts[b]; d = hav(A, B); n = int(d / 2)
    pts = []
    for s in range(1, n):
        t = s / n; lat = A[0] + (B[0] - A[0]) * t; lon = A[1] + (B[1] - A[1]) * t
        di = d * t
        pts.append((di, elev(lat, lon) + di * (d - di) / (2 * k * R)))
    # single knife edge: the point with the largest nu
    vmax, at = max(((hgt - (A[2] + (B[2] - A[2]) * di / d)) * math.sqrt(2 * d / (lam * di * (d - di))), (di, hgt)) for di, hgt in pts)
    # Bullington, P.526-16 4.5.1
    stim = max((hgt - A[2]) / di for di, hgt in pts); str_ = (B[2] - A[2]) / d
    if stim < str_:
        luc = J(vmax)
    else:
        srim = max((hgt - B[2]) / (d - di) for di, hgt in pts)
        db = (B[2] - A[2] + srim * d) / (stim + srim)
        vb = (A[2] + stim * db - (A[2] * (d - db) + B[2] * db) / d) * math.sqrt(2 * d / (lam * db * (d - db)))
        luc = J(vb)
    lb = luc + (1 - math.exp(-luc / 6)) * (10 + 0.02 * d / 1000)
    print('%s-%s: ground distance %.1f m, dominant point at %.0f m, %.1f m; nu %.4f; single knife edge %.3f dB; Bullington %.3f dB' % (a, b, d, at[0], at[1], vmax, J(vmax), lb))
