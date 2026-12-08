# Message 8 payload and VHF framing

Annex 7 Table 55 defines the 56-bit prefix and the variable-length octets.
The [payload test](M13716AisBinary8Payload.test) starts with independent bytes
for MMSI 250000001 and two application octets. It decodes a copy containing
nonzero spare bits, compares the fields and encodes a fresh chunk with zero
spares. It checks lengths below the prefix and above the 1008-bit payload
limit. The original serializer has no Message 8 dispatch.

The [short frame test](M13716AisBinary8ShortFrame.test) builds the 112-bit
empty-data burst from the logical bytes and the reflected FCS `0xe224`.
The original VHF decoder rejects it at the 128-bit lower limit. The current
decoder rejects bit corruption and truncation. It also rejects a correctly
serialized Message 5 whose stuffing makes its frame exceed 512 bits,
even though that frame fits within the extended Message 8 length.
