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
link framing. For an addressed command, shore uses the channel on which it
last heard the target. For two targets, shore uses that channel if the known
channels agree or only one target has been heard. The configured channel
applies to broadcasts, unheard targets and targets last heard on different
channels.

Applications on direct-UTC Class A, Class B SO and shore stations can send
Message 8 broadcasts through an ``AisSocket``. RATDMA supports
bursts of up to three slots. Setting the MAC's
``preferReservedBroadcastAccess`` parameter to true enables a mobile to
use a suitable scheduled position report to announce an ITDMA burst, or
a shore station to use a previously advertised FATDMA reservation.
Shore FATDMA supports up to five slots. The option defaults to false.
The examples/ais binary broadcast configurations demonstrate these paths.

Each receive channel has its own scalar listening band. The simulation
represents RF timing and interference at packet level. It abstracts the
GMSK waveform, antenna desensitization and adjacent-channel leakage.

Set enableTracker to true on a station to retain the last AIS observations
decoded there. The tracker ages valid positions independently of newer
reports carrying unavailable positions. Set predictionMode to
constantVelocity to extrapolate from the retained report's speed and course
within the configured horizon. The TrackedOpposingTraffic showcase displays
the shore station's observed and predicted positions.

To give a station separate antenna geometry, configure its radio port's
mobilityModule to reference the antenna mobility provider from the antenna
module. All three radio chains use that provider. The station continues to
encode motion and position from its navigation mobility.

The maritime showcases use optional observation CSV files for received
power, physical arrival occupancy, report delivery, and information freshness.
Their propagation alternatives include lossy coherent reflection over a
flat Cartesian surface and smooth spherical-Earth diffraction over WGS84
ECEF geometry.

External research workflows
---------------------------

Use the track preparation tool in ``examples/mobility/maritime/scripts``
and the imported-fleet generator in ``examples/ais`` to replay timestamped
vessel positions. The capture importer accepts validated single-sentence
position reports from a timestamped NMEA file. Preserve the generated track
bundle through the simulation and use its scenario manifest to select the
analysis window.

Run ``inet --debug -u Cmdenv -c NmeaHarbor`` in ``examples/ais`` to record
``shore.nmea``. The recorder emits VDM for reports decoded by the selected
station and VDO for its own MAC submissions. It omits unverified bands
and bands other than AIS 1 and AIS 2. On Linux, the optional
``AisNmeaLive`` feature adds a loopback UDP example in ``examples/aisnmea``.

The exporter in ``showcases/ais/analysis`` preserves the receiver-local
observation records as separate CSV tables. See ``tests/protocol/ais`` for
reference payload vectors, the external receiver comparison and the
offline calibration replay. The optional Linux ``AisCoSimulation``
feature connects a local controller to the examples in
``examples/aiscosimulation`` using fixed simulation-time barriers.
