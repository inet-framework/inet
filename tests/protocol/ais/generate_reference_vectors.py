#!/usr/bin/env python3
"""Print independent pyais payload and reference-frame vectors for AIS tests."""

from importlib.metadata import version

from pyais import encode_dict

from generate_gmsk_reference import frame, payload_bits


MMSI = 123456789
MESSAGE_1 = dict(type=1, mmsi=MMSI, repeat=0, status=5, turn=0, speed=12.5,
                 accuracy=True, lon=-122.341, lat=37.802, course=131.5, heading=132,
                 second=58, maneuver=1, raim=True, radio=0x12345)

MESSAGE_5 = {
    "type": 5,
    "mmsi": MMSI,
    "shipname": "WEST CAPE",
    "callsign": "CALL",
    "destination": "HARBOR",
    "to_bow": 20,
    "to_stern": 30,
    "to_port": 5,
    "to_starboard": 5,
    "month": 12,
    "day": 31,
    "hour": 23,
    "minute": 59,
    "draught": 3.0,
    "imo": 0,
    "repeat": 0,
    "ais_version": 0,
    "ship_type": 0,
    "epfd": 0,
    "dte": False,
}

MESSAGE_18 = dict(type=18, mmsi=MMSI, repeat=1, reserved_1=0, speed=7.2, accuracy=True,
                  lon=-8.375, lat=-12.345, course=87.6, heading=89, second=32,
                  reserved_2=0, cs=False, display=True, dsc=True, band=True, msg22=False,
                  assigned=True, raim=True, radio=0x80000 | 0x23456)

AIS_TEXT = "@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_ !\"#$%&'()*+,-./0123456789:;<=>?"


def text_fields(text, width):
    return [(6, AIS_TEXT.index(character)) for character in text.ljust(width, '@')]


def annex7(message_id, body):
    fields = [(6, message_id), (2, 0), (30, MMSI), *body]
    return payload_bits((width, value & ((1 << width) - 1)) for width, value in fields)


def layout_vectors():
    region = [(18, -4640), (17, 26220), (18, -5030), (17, 25620)]
    channel_parameters = [(2, 0), (12, 2087), (12, 2088), (4, 2), (1, 1)]
    reservations = [
        (11, 2, 3, 125), (101, 3, 4, 25), (503, 4, 5, 0), (2103, 5, 6, 511),
    ]
    return {
        '1-unavailable': annex7(1, [(4, 15), (8, -128), (10, 1023), (1, 0),
                                  (28, 108600000), (27, 54600000), (12, 3600),
                                  (9, 511), (6, 60), (2, 0), (3, 0), (1, 0), (19, 0)]),
        '8-minimum': annex7(8, [(2, 0), (10, 367), (6, 42)]),
        '8-multislot': annex7(8, [(2, 0), (10, 367), (6, 42),
                                 *((8, (index * 17 + 7) % 256) for index in range(40))]),
        '16-single': annex7(16, [(2, 0), (30, 244001001), (12, 123), (10, 456), (4, 0)]),
        '16-double': annex7(16, [(2, 0), (30, 244001001), (12, 123), (10, 456),
                                (30, 244001002), (12, 789), (10, 1023)]),
        '20-short': annex7(20, [(2, 0), *zip((12, 4, 3, 11), reservations[0]), (2, 0)]),
        '20-full': annex7(20, [(2, 0), *(pair for item in reservations for pair in zip((12, 4, 3, 11), item))]),
        '22-regional': annex7(22, [*channel_parameters, *region, (1, 0), (28, 0)]),
        '22-addressed': annex7(22, [*channel_parameters, (30, 244001001), (5, 0),
                                   (30, 244001002), (5, 0), (1, 1), (28, 0)]),
        '23-group': annex7(23, [(2, 0), *region, (4, 5), (8, 70), (22, 0),
                               (2, 1), (4, 9), (4, 4), (6, 0)]),
        '24A': annex7(24, [(2, 0), *text_fields('NERIS', 20)]),
        '24B': annex7(24, [(2, 1), (8, 70), *text_fields('ABC1234', 7),
                           *text_fields('CALL', 7), (9, 20), (9, 30), (6, 5), (6, 5), (4, 1), (2, 0)]),
    }


def logical_bits(sentences):
    fields = [sentence.split("*")[0].split(",") for sentence in sentences]
    armor = "".join(field[5] for field in fields)
    fill = int(fields[-1][6])
    bits = "".join(f"{ord(character) - (48 if ord(character) < 88 else 56):06b}" for character in armor)
    return bits[:-fill] if fill else bits


def main():
    for package, pinned in [('pyais', '3.3.1'), ('numpy', '2.5.3'), ('scipy', '1.18.1')]:
        if version(package) != pinned:
            raise RuntimeError(f'reference generation requires {package} {pinned}')
    for message in (MESSAGE_1, MESSAGE_5, MESSAGE_18):
        sentences = encode_dict(message, radio_channel='B' if message['type'] == 5 else 'A')
        bits = logical_bits(sentences)
        assert len(bits) % 8 == 0
        payload = int(bits, 2).to_bytes(len(bits) // 8, 'big')
        fill = sentences[-1].split('*')[0].split(',')[-1]
        print(f"Message {message['type']} logical hex ({len(bits)} bits, fill {fill}): {payload.hex()}")
        if message['type'] == 5:
            print('Message 5 frame bits:', ''.join(str(int(bit)) for bit in frame(payload)))
    for name, payload in layout_vectors().items():
        print(f'Message {name} logical hex ({len(payload) * 8} bits): {payload.hex()}')
    reference = bytes.fromhex("041d6f3454000007fb6c2034121400000000000000")
    print("Message 1 frame bits:", "".join(str(int(bit)) for bit in frame(reference)))


if __name__ == "__main__":
    main()
