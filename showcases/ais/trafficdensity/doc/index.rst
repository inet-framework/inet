AIS Traffic Density
===================

The compact workloads vary the number and mix of underway vessels.
LowLoad and HighLoad place a Class B SO station among Class A vessels.
HighLoad run 0 uses 500 Class A vessels and run 1 uses 750.
MixedFleet includes both Class B access profiles.
RegionalScalability distributes the vessels among four clusters and records
RF transmission counts without the detailed observer.

Run a configuration with Cmdenv and pass its observation CSV to
analyze-traffic-density.py. The analysis uses a one-second outcome drain
and reports receiver-specific delivery and arrival occupancy by frequency.
Unthresholded occupancy includes arrivals below the receiving radio's
detection threshold. Use the Class B SO MAC's previous-frame observations
when examining local congestion.

LowLoadResearch and HighLoadResearch sample the whole configured fleet at
the shore tracker and provide five seed sets per population. Pass
``--warmup 600 --drain 1`` to analyze
the 1,800-second measurement window. The CSV retains pre-window deliveries
for age calculations. These longer runs are intended for independent
replications after checking the warm-up interval and runtime budget.

Sources: :source:`showcases/ais/trafficdensity`
