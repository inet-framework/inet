#!/usr/bin/env python3
"""Additional diffraction loss from P.526-16 Annex 1 sections 3.1.1 and 3.2."""

import math

MEAN_RADIUS = (2 * 6378137 + 6378137 * (1 - 1 / 298.257223563)) / 3


def additional_loss(distance, left, right, polarization='V', frequency=162e6, radius_factor=4 / 3):
    wavelength = 299792458 / frequency
    effective_radius = MEAN_RADIUS * radius_factor
    # Equations (11)-(18b), in self-consistent units.
    def field_loss(radius):
        k = (2 * math.pi * radius / wavelength) ** (-1 / 3)
        k /= ((80 - 1) ** 2 + (60 * wavelength * 5) ** 2) ** 0.25
        if polarization == 'V':
            k *= math.sqrt(80 ** 2 + (60 * wavelength * 5) ** 2)
        beta = (1 + 1.6 * k**2 + 0.67 * k**4) / (1 + 4.5 * k**2 + 1.53 * k**4)
        x = beta * (math.pi / (wavelength * radius**2)) ** (1 / 3) * distance
        f = (11 + 10 * math.log10(x) - 17.6 * x if x >= 1.6 else
             -20 * math.log10(x) - 5.6488 * x**1.425)

        def height_gain(height):
            b = 2 * beta**2 * (math.pi**2 / (wavelength**2 * radius)) ** (1 / 3) * height
            gain = (17.6 * math.sqrt(b - 1.1) - 5 * math.log10(b - 1.1) - 8 if b > 2 else
                    20 * math.log10(b + 0.1 * b**3))
            return max(gain, 2 + 20 * math.log10(k))
        return -f - height_gain(left) - height_gain(right)

    # Equations (21)-(25).
    root_sum = math.sqrt(left) + math.sqrt(right)
    if distance >= math.sqrt(2 * effective_radius) * root_sum:
        return field_loss(effective_radius)
    ratio = distance**2 / (4 * effective_radius * (left + right))
    asymmetry = (left - right) / (left + right)
    b = 2 * math.sqrt((1 + ratio) / (3 * ratio)) * math.cos(
        math.pi / 3 + math.acos(1.5 * asymmetry * math.sqrt(3 * ratio / (1 + ratio)**3)) / 3)
    d1 = distance / 2 * (1 + b)
    d2 = distance - d1
    h = ((left - d1**2 / (2 * effective_radius)) * d2 +
         (right - d2**2 / (2 * effective_radius)) * d1) / distance
    required = 0.552 * math.sqrt(d1 * d2 * wavelength / distance)
    if h >= required:
        return 0
    return (1 - h / required) * max(0, field_loss((distance / root_sum)**2 / 2))


if __name__ == '__main__':
    for distance, left, right, polarization in (
        (1000, 20, 20, 'V'), (2800, 20, 20, 'V'), (2850, 20, 20, 'V'),
        (5000, 20, 20, 'V'), (18430, 5, 5, 'V'), (18440, 5, 5, 'V'),
        (30000, 5, 5, 'V'), (30000, 5, 5, 'H'), (40000, 10, 30, 'V'),
        (50000, 20, 50, 'V')
    ):
        print(distance, left, right, polarization, f'{additional_loss(distance, left, right, polarization):.6f}')
