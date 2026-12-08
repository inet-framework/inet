# AIS payload encoding

C1 adds terrestrial AIS payload codecs. The starting checkout had no AIS
serializer or payload dispatch. The test starts with logical bytes packed
from the Annex 7 field layouts and supplies them to the production decoder
and packet filter. It checks the supported message identifiers, both Message 22
variants, both Message 24 parts and the Message 16 and 20 group lengths.
It reconstructs each serialized payload after invalidating the cached encoding.
Signed position, truncated payloads and unknown identifiers have explicit controls.

[Payload vectors](M13716AisPayloadEncoding.test)

## Independent research vectors

The test also constructs fresh typed chunks and compares every logical
octet with independently generated literals. It decodes the literal
bytes back to the expected subtype and checks the critical fields and
length. Re-encoding the decoded fields after invalidating the byte cache
checks the remainder of each layout.

| Message | Source and checked representation |
| --- | --- |
| 1 | M.1371-6 § A7-3.1, Table 46. pyais encodes −122.341° longitude and 37.802° latitude as −73404600 and 22681200. A separate Table 46 literal exercises the signed ROT, position, SOG, COG, heading and time sentinels. |
| 5 | § A7-3.3, Table 50. pyais encodes the voyage fields for MMSI 123456789, including ship name, call sign, ETA and 3.0 m draught. The 424-bit logical vector has two fill bits in NMEA. |
| 8 | § A7-3.6, Table 55. Independent packing tests the 56-bit minimum and a 376-bit application-data vector with DAC 367 and FI 42. |
| 16 | § A7-3.14, Table 65. One- and two-recipient cases check 96 and 144 bits along with assignments and slot offsets. |
| 18 | § A7-3.16, Table 68. pyais encodes −8.375° longitude, −12.345° latitude, SOG 7.2 kn, true heading 89°, capability flags and a nonzero ITDMA communication state. |
| 20 | § A7-3.18, Table 70. One- and four-reservation cases check 72 and 160 bits, including zero padding in the short form. |
| 22 | § A7-3.20, Table 73. Both addressed and regional cases use channels 2087 and 2088, with signed regional coordinates in 1/600° or two destination MMSIs. |
| 23 | § A7-3.21, Table 74. The geographic group vector checks station and ship selectors, reporting interval and quiet time. |
| 24 | § A7-3.22, Tables 76–77. Annex layout vectors check 160-bit Part A and 168-bit Part B, including the vessel name or the call sign, manufacturer and dimensions. pyais adds a spare octet when encoding Part A. The 160-bit test literal follows the modeled layout and pyais can decode its fields. |

Run the generator from the repository root with Python and
`pyais==3.3.1`, `numpy==2.5.3` and `scipy==1.18.1`.

```sh
python3 tests/protocol/ais/generate_reference_vectors.py
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' -f 'M13716Ais(PayloadEncoding|VhfFraming|Binary8Payload)\.test$'
```

Two generator runs produced identical output and matched all 15 logical
literals checked into the payload test. The three selected debug
protocol tests passed. These cases cover serialization of the specified
vectors. General field conversion, unmodeled layouts and RF reception
have separate acceptance boundaries. [Standards sources](../../../doc/project/evidence/protocol/ais/standards.md)
