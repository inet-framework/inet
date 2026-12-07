AIS Vessel Tracking and Maritime Coverage
=========================================

ReliableTracking, TrackingOutage, and ManeuveringVessel sample the shore
tracker once per second after ordinary report delivery events. Use
analyze-tracking.py with the resulting observation CSV and the corresponding
linear.csv or maneuver.csv navigation track. The trajectory supplies ground
truth independently of the tracker. Use the traffic-density analyzer for
delivery, airtime, arrival occupancy and information age.

The coverage configurations compare flat local coordinates at 1, 5, 20
and 40 km and WGS84 ECEF coordinates at the same mean-radius distances.
AntennaHeightCoverage compares shore antennas at 10, 30 and 50 m on a 20 km
link. The navigation reference stays at sea level. GmskCoverage exercises
the calibrated reception model on a 5 km lossy flat-sea link.

FleetCoverageFreeSpace and FleetCoverageMaritime use the shipped
fleet-tracks.ini, the same seed, power, station profiles and receiver
settings. The navigation and antenna providers share timestamped horizontal
waypoints and use their respective altitudes. Generate-fleet-tracks.py
reproduces the input and can also export ground-truth navigation CSV files.
The maritime case uses horizontal polarization to keep the initial short
intra-cluster links in the supported P.526 admittance domain.

The CSV stores raw simulation ticks, physical frequency in Hz, and desired
signal power in W. Delivery coordinates and motion retain the AIS integer
encodings. Tracker coordinates are degrees. Missing values are empty fields.
A completed run has a trailing COMPLETE record.

Sources: :source:`showcases/ais/vesseltracking`
