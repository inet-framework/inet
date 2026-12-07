Underwater acoustic communication and JANUS
===========================================

The :ned:`AcousticRadioMedium` provides straight-line propagation at configurable
sound speed, spreading loss, centre-frequency absorption and dimensional noise
and interference. :ned:`JanusNode` adds a traffic application, FIFO queue,
half-duplex radio and replaceable mobility. The radio defaults to the supported
original JANUS band, centred at 11520 Hz and 4160 Hz wide.

A baseline message contains 64 logical bits with a CRC. Its abstract transmission
occupies 1.1 seconds, which accounts for the preamble and encoded portion. The
radio models sensitivity, reception arbitration and minimum SNIR. It omits modem
waveforms, frequency hopping, coding, wake-up tones, cargo, multipath and Doppler.
Equivalent powers use the configured path-loss reference distance. Absolute
transducer power, underwater sound pressure and calibrated modem range are
outside the model.

The MAC averages received power over 100 ms and compares it with a fixed
background value, 1 pW by default. Set the estimate to match the integrated
background power in the scenario. Ordinary access listens initially for 2.2
seconds and applies guard time and contention as needed. A valid reservation
marks local occupancy.
A valid repeat announcement predicts one occurrence. The model omits sender-side
scheduled service. Emergency metadata lets the head packet bypass channel access
while the radio is free. An emergency packet already behind another packet
continues to wait in the FIFO.

The `examples/janus` configurations demonstrate delivery across a 150 m depth
difference, contention between two sensors, and propagation from a mobile node.
Inspect the radio events for propagation and the MAC's ``channelPower``,
``energyBusy`` and ``accessBusy`` statistics for access decisions.

The JANUS showcases in ``showcases/janus`` walk through these measurements and
compare different sound speeds and sender start times.
