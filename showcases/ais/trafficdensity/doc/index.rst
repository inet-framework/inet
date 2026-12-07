AIS Traffic Density
===================

The compact workloads vary the number and mix of underway vessels.
LowLoad and HighLoad place a Class B SO station among Class A vessels.
MixedFleet includes both Class B access profiles.
RegionalScalability distributes the vessels among four clusters and records
RF transmission counts without the detailed observer.

Run a configuration with Cmdenv and pass its observation CSV to
analyze-traffic-density.py. The analysis uses a one-second outcome drain
and reports receiver-specific delivery and arrival occupancy by frequency.
Unthresholded occupancy includes arrivals below the receiving radio's
detection threshold. Use the Class B SO MAC's previous-frame observations
when examining local congestion.

Sources: :source:`showcases/ais/trafficdensity`
