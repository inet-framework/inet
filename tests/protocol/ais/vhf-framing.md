# AIS VHF framing

C2 adds the framing codec and scalar radio port. C1 can decode logical
payload bytes. The framing test supplies a literal NRZI sequence calculated
with the MSB-form HDLC polynomial and a reference bit sequence. It checks
the production decoder, the exact encoded levels, a framing-valid wrong
FCS and a receive bit-error indication. It also checks a frame too large
for one slot.

The parallel reception case puts two transmitters at equal distances from
the sink. The sink delivers both reports on distinct bands, drops the
overlapping same-band reports and delivers the second transmitter alone.

[Framing vectors](M13716AisVhfFraming.test) · [Parallel reception](M13716AisParallelReception.test)
