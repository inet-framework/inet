# AIS VHF framing

C2 adds the framing codec and scalar radio port. C1 can decode logical
payload bytes. The framing test supplies a literal NRZI sequence calculated
with the MSB-form HDLC polynomial and a reference bit sequence. It checks
the production decoder, the exact encoded levels, a framing-valid wrong
FCS and a receive bit-error indication. It checks both alternating
training phases permitted by M.1371-6 § A2-2.5, inverted NRZI polarity,
and rejection of nonalternating training. It also checks a frame too large
for one slot. The packet printer reports the decoded message number and MMSI
alongside the encoded frame length. The wrong-FCS and bit-error cases
display an invalid frame in the Info column. The packet inspector exposes
the decoded position report under the dissected VHF frame. The test reads
that report through the packet descriptor and verifies that the dissected
frame serializes to the original NRZI bits.

The parallel reception case puts two transmitters at equal distances from
the sink. The sink delivers both reports on distinct bands, drops the
overlapping same-band reports and delivers the second transmitter alone.

[Framing vectors](M13716AisVhfFraming.test) · [Parallel reception](M13716AisParallelReception.test)

The [independent vector generator](generate_reference_vectors.py) reuses the
Python GMSK reference `frame()` for the M.1371-6 Annex 2 radio representation.
It computes the reflected X.25 FCS, sends each byte least-significant bit
first, inserts a zero after five ones, surrounds the data with flags and
maps the bits to NRZI levels after the 24-bit alternating training bits.
For logical Message 1 payload `041d6f3454000007fb6c2034121400000000000000`,
RFC 1662 Appendix C's table gives FCS octets `8c e2` and receive residue
`0xf0b8`. The output has 225 levels, with the exact literal below also
compared in the debug test. The shared Message 5 vector has 424 logical
bits and 480 framed bits. [Generator command and results](payload-encoding.md#independent-research-vectors) · [RFC 1662 Appendix C](https://www.rfc-editor.org/rfc/rfc1662.html#appendix-C)

```text
110011001100110011001100111111101001010110000101111100010110001010011001010101010101010111101010001111110100011101010110101100010110110101001101010101010101010101010101010101010101010101010101010101010100010110010111100000001
```
