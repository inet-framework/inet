# Bonded channel reception

The fixture sends a fixed payload between dimensional radios using the mapped 5 GHz block. Both radios use the production transmitter, receiver, mode catalog and radio medium. The source selects the same mode catalog on both radios before sending.

The ten seed-zero runs check two HT40 primary orientations, VHT20, VHT40, VHT80, a secondary-only 20 MHz signal, an 80 MHz signal presented to a 20 MHz listener, 40 and 80 MHz non-HT duplicate signals, and HT40 using the 5 GHz HT-only mode set. The two incompatible-placement controls require no delivery. All other runs require delivery. Every run checks the analog center and bandwidth against its requested primary-aligned channel.

Both duplicate runs request 100 mW total. The fixture integrates the transmitted power spectrum over each occupied 20 MHz segment. It requires 50 mW per copy at 40 MHz and 25 mW per copy at 80 MHz, and checks that the segment powers sum to 100 mW in each run.

The separate module fixture `Ieee80211DuplicateReception_1.test` checks the same 80 MHz duplicate at four independent 20 MHz listeners. Its clean run requires all copies to arrive. Its second run overlaps an interferer with the channel 44 copy and requires the other three copies to arrive.

The parent lacks the bonded catalog, tuning and local duplicate reception. The fixture therefore needs an adapted configuration to run there. The checks do not cover association, MAC protection, negotiated selection or the complete 5 GHz HT-only interface. Those are exercised in the planned joined fixtures.
