#!/usr/bin/env python3
#
# The exact diffraction loss of a single knife edge, as the reference for the approximation
# J(v) of Recommendation ITU-R P.526-16 (equation 31) that INET computes.
#
# The exact loss is equation 30 of the recommendation:
#
#   J(v) = -20 log10( sqrt( (1 - C(v) - S(v))^2 + (C(v) - S(v))^2 ) / 2 )
#
# with the Fresnel integrals C(v) = integral of cos(pi s^2 / 2) and S(v) = integral of
# sin(pi s^2 / 2), for s from 0 to v (equation 7). The script integrates them numerically
# with Simpson's rule, so it needs no library and shares no code with INET.
#
# Run: python3 knife-edge-exact-loss.py
#

import math


def fresnel(v, n=20000):
    h = v / n
    c = s = 0.0
    for i in range(n + 1):
        w = 1 if i in (0, n) else (4 if i % 2 else 2)
        x = i * h
        c += w * math.cos(math.pi * x * x / 2)
        s += w * math.sin(math.pi * x * x / 2)
    return c * h / 3, s * h / 3


def exact(v):
    c, s = fresnel(v)
    return -20 * math.log10(math.sqrt((1 - c - s) ** 2 + (c - s) ** 2) / 2)


def approximation(v):
    return 6.9 + 20 * math.log10(math.sqrt((v - 0.1) ** 2 + 1) + v - 0.1) if v > -0.78 else 0.0


print("    v     C(v)     S(v)   exact (dB)   equation 31 (dB)   difference (dB)")
for v in (-2.0, -1.0, -0.78, -0.7, 0.0, 1.0, 2.4, 5.0):
    c, s = fresnel(v)
    print("%5.2f  %7.4f  %7.4f  %11.4f  %17.4f  %16.4f" % (v, c, s, exact(v), approximation(v), approximation(v) - exact(v)))
print("closed form at v = 0: 20 log10(2) = %.4f dB" % (20 * math.log10(2)))
