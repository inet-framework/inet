Maritime AIS
============

The Automatic Identification System (AIS) model exchanges terrestrial vessel
reports and shore commands over VHF. The model uses ITU-R M.1371-6 payloads
and link framing with a scalar radio medium.

Use :ned:`AisVessel` for a ship station. Its profile selects Class A
(classA), Class B self-organizing TDMA (classBSo) or Class B carrier
sense (classBCs). Each vessel needs a unique MMSI and a mobility module.
Use :ned:`AisBaseStation` for shore time reports and slot reservations.
Attach the stations to an :ned:`AisRadioMedium` and supply a geographic
coordinate system for their positions.

The examples/ais configurations demonstrate the station profiles and shore
commands. A shore command's XML entry gives a simulation time, channel and
an Annex 7 payload in hexadecimal. The radio sends that payload using AIS
link framing.

Each receive channel has its own scalar listening band. The simulation
represents RF timing and interference at packet level. It abstracts the
GMSK waveform, antenna desensitization and adjacent-channel leakage.
