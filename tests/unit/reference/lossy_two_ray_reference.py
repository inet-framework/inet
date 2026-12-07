#!/usr/bin/env python3
"""Reproduce the flat-surface reference losses in dB."""

import cmath
import math


def loss(distance, polarization, conductivity, frequency=162e6):
    wavelength = 299792458 / frequency
    direct = math.hypot(distance, 20 - 5)
    reflected = math.hypot(distance, 20 + 5)
    sine = (20 + 5) / reflected
    eta = complex(80, -conductivity / (2 * math.pi * frequency * 8.8541878128e-12))
    # ITU-R Handbook on Earth-Space Propagation (1996), section 8.2.1.1.
    root = cmath.sqrt(eta - (distance / reflected) ** 2)
    numerator_term = sine if polarization == 'H' else eta * sine
    reflection = (numerator_term - root) / (numerator_term + root)
    interference = abs(1 + reflection * cmath.exp(-2j * math.pi * (reflected - direct) / wavelength)) ** 2
    return 20 * math.log10(4 * math.pi * direct / wavelength) - 10 * math.log10(interference)


if __name__ == '__main__':
    for distance in (100, 1000, 10000):
        for polarization in ('H', 'V'):
            for conductivity in (0, 5):
                print(distance, polarization, conductivity, f'{loss(distance, polarization, conductivity):.6f}')
    distance = 1e6
    spreading_loss = 20 * math.log10(4 * math.pi * math.hypot(distance, 15) / (299792458 / 162e6))
    print('Normalized interference factor at 1000 km:', 10 ** ((spreading_loss - loss(distance, 'H', 5)) / 10))
