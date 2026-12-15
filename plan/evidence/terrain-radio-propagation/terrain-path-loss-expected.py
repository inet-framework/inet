#!/usr/bin/env python3
#
# Expected reception powers of the TerrainPathLoss_* module tests, computed independently
# of INET from the geometry that each test states: the Friis free-space formula, the
# Fresnel parameter (equation 26 of Recommendation ITU-R P.526-16) and the knife-edge loss
# J(v) (equation 31).
#
# Run: python3 terrain-path-loss-expected.py
#

import math

C = 299792458.0
MEAN_RADIUS = (2 * 6378137.0 + 6378137.0 * (1 - 1 / 298.257223563)) / 3
GROUND_METERS_PER_DEGREE = MEAN_RADIUS * math.pi / 180     # distances along the ground
SCENE_METERS_PER_DEGREE = 111320.0                         # the flat map of the scene


def J(v):
    return 6.9 + 20 * math.log10(math.sqrt((v - 0.1) ** 2 + 1) + v - 0.1) if v > -0.78 else 0.0


def nu(h, d1, d2, wavelength):
    return h * math.sqrt(2 * (d1 + d2) / (wavelength * d1 * d2))


def free_space(power, frequency, distance):
    wavelength = C / frequency
    return power * wavelength ** 2 / (16 * math.pi ** 2 * distance ** 2)


def show(label, power, loss_db):
    watts = power * 10 ** (-loss_db / 10)
    print("  %-34s loss = %8.4f dB, power = %.6g W = %.6g pW = %.6g fW" % (label, loss_db, watts, watts * 1e12, watts * 1e15))


print("== The path of the tests with a ridge: hosts at the longitudes 0.01 and 0.1 on the equator")
d_scene = 0.09 * SCENE_METERS_PER_DEGREE
d1 = 0.04 * GROUND_METERS_PER_DEGREE
d2 = 0.05 * GROUND_METERS_PER_DEGREE
print("  scene distance = %.1f m; the ridge at the longitude 0.05 is %.3f m and %.3f m from the hosts along the ground" % (d_scene, d1, d2))

print("== TerrainPathLoss_SingleKnifeEdge_1: ridge of 300 m, antennas at the altitude 280 m, flat Earth")
for f in (2.4e9, 5e9):
    wavelength = C / f
    v = nu(300 - 280, d1, d2, wavelength)
    print("  f = %.1f GHz: lambda = %.6f m, v = %.4f, J = %.4f dB" % (f / 1e9, wavelength, v, J(v)))
    show("free space", free_space(0.1, f, d_scene), 0)
    show("single knife edge", free_space(0.1, f, d_scene), J(v))
    print("  power density over 2 MHz: %.6g W/Hz" % (free_space(0.1, f, d_scene) * 10 ** (-J(v) / 10) / 2e6))

print("== TerrainPathLoss_SingleKnifeEdge_2: flat ground, antennas 1.5 m above it, 1000 m apart")
wavelength = C / 2.4e9
v = nu(-1.5, 500, 500, wavelength)
print("  radius of the first Fresnel zone in the middle = %.3f m, v = %.4f, J = %.4f dB" % (math.sqrt(wavelength * 500 * 500 / 1000), v, J(v)))
show("free space", free_space(0.1, 2.4e9, 1000), 0)
show("single knife edge", free_space(0.1, 2.4e9, 1000), J(v))


def bullington(luc, d):
    return luc + (1 - math.exp(-luc / 6)) * (10 + 0.02 * d / 1000)


print("== The path of the tests with two ridges: 300 m at the longitude 0.03 and 320 m at 0.07, antennas at 280 m")
D = 0.09 * GROUND_METERS_PER_DEGREE
a1, a2 = 0.02 * GROUND_METERS_PER_DEGREE, 0.06 * GROUND_METERS_PER_DEGREE     # distances of the ridges from host1
h1, h2 = 300 - 280, 320 - 280                                               # heights above the level line of sight
print("  path = %.3f m, ridge 1 at %.3f m (%d m above the line), ridge 2 at %.3f m (%d m above the line)" % (D, a1, h1, a2, h2))
wavelength = C / 2.4e9
fs = free_space(0.1, 2.4e9, d_scene)

print("== TerrainPathLoss_Bullington_1")
v = nu(20, d1, d2, wavelength)
print("  run 0, one ridge: v = %.4f, Luc = %.4f dB, correction = %.4f dB" % (v, J(v), bullington(J(v), d1 + d2) - J(v)))
show("Bullington, one ridge", fs, bullington(J(v), d1 + d2))
s_tx = max(h1 / a1, h2 / a2)
s_rx = max(h1 / (D - a1), h2 / (D - a2))
d_bp = s_rx * D / (s_tx + s_rx)
h_bp = s_tx * d_bp
v = nu(h_bp, d_bp, D - d_bp, wavelength)
print("  run 1, two ridges: slopes %.7f and %.7f, Bullington point at %.3f m, %.4f m above the line" % (s_tx, s_rx, d_bp, h_bp))
print("  v = %.4f, Luc = %.4f dB, correction = %.4f dB" % (v, J(v), bullington(J(v), D) - J(v)))
show("Bullington, two ridges", fs, bullington(J(v), D))

print("== TerrainPathLoss_EpsteinPeterson_1")
v = nu(20, d1, d2, wavelength)
print("  run 0, one ridge: v = %.4f, J = %.4f dB" % (v, J(v)))
show("Epstein-Peterson, one ridge", fs, J(v))
# ridge 1 between host1 (at 0 m, 0 m above the line) and ridge 2; ridge 2 between ridge 1 and host2
e1 = h1 - h2 * a1 / a2
e2 = h2 - h1 * (D - a2) / (D - a1)
v1 = nu(e1, a1, a2 - a1, wavelength)
v2 = nu(e2, a2 - a1, D - a2, wavelength)
print("  run 1, two ridges: ridge 1 is %.4f m above the line from host1 to ridge 2, v = %.4f, J = %.4f dB" % (e1, v1, J(v1)))
print("                     ridge 2 is %.4f m above the line from ridge 1 to host2, v = %.4f, J = %.4f dB" % (e2, v2, J(v2)))
show("Epstein-Peterson, two ridges", fs, J(v1) + J(v2))

print("== TerrainPathLoss_Deygout_1")
v = nu(20, d1, d2, wavelength)
print("  run 0, one ridge: v = %.4f, J = %.4f dB" % (v, J(v)))
show("Deygout, one ridge", fs, J(v))
# relative to the two antennas
va = nu(h1, a1, D - a1, wavelength)
vb = nu(h2, a2, D - a2, wavelength)
print("  run 1, two ridges: relative to the antennas, ridge 1 has v = %.4f and ridge 2 has v = %.4f" % (va, vb))
print("  main edge: ridge 2, J = %.4f dB; secondary edge: ridge 1 between host1 and ridge 2, v = %.4f, J = %.4f dB" % (J(vb), v1, J(v1)))
show("Deygout, two ridges", fs, J(vb) + J(v1))
