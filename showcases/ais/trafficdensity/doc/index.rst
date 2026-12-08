AIS Traffic Density
===================

The compact workloads vary the number and mix of underway vessels.
LowLoad and HighLoad place a Class B SO station among Class A vessels.
HighLoad run 0 uses 500 Class A vessels and run 1 uses 750.
MixedFleet includes both Class B access profiles.
RegionalScalability distributes the vessels among four clusters and records
RF transmission counts without the detailed observer.

Run the commands below from ``showcases/ais/trafficdensity``. Pass each
Cmdenv run's observation CSV to ``analyze-traffic-density.py``. The
analysis uses a one-second outcome drain and reports receiver-specific
delivery and arrival occupancy by frequency.
Unthresholded occupancy includes arrivals below the receiving radio's
detection threshold. Use the Class B SO MAC's previous-frame observations
when examining local congestion.

Load and shore tracking
-----------------------

``CompareLowLoad`` and ``CompareHighLoad`` place 101 and 501 vessels in the
compact layout. Both sample every vessel at the shore tracker. They use
the same five seed sets and stop at 240 simulated seconds. The analysis
uses the interval from 60 s through 239 s, with the final second reserved
for receptions to finish. Each 501-vessel run can take several minutes
in a release build.

.. code-block:: sh

   inet -u Cmdenv -c CompareLowLoad -r 0
   inet -u Cmdenv -c CompareHighLoad -r 0
   python3 analyze-traffic-density.py results/CompareLowLoad-0.csv
   python3 analyze-traffic-density.py results/CompareHighLoad-0.csv

Compare the shore's position-report delivery, recorded awareness and
true-information freshness. The default freshness threshold is 30 s. The
age coverage shows how much eligible vessel-time had a defined age of
information. Run numbers 1 through 4 give the other matched seed sets.

Across the five seed sets, mean shore delivery fell from 54.8% to 8.9%.
Mean age for vessel-time with a defined age rose from 11.7 s to 33.4 s.
True-information freshness fell from 79.5% to 17.5% of eligible vessel-time.

.. figure:: media/load-and-freshness.png
   :alt: Paired seed results for shore delivery, age, freshness, and tracker awareness

   Shore results for the 101- and 501-vessel compact configurations. Each
   colored line pairs runs with the same seed set.

Fleet separation and shore reception
------------------------------------

``CompareSeparatedHighLoad`` moves the 401 added vessels by 30 km in the
positive scene Y direction. The shore position and the original 100
Class A trajectories match ``CompareHighLoad``. Both cases use the same
transmit powers, reception thresholds and fleet size.

.. code-block:: sh

   inet -u Cmdenv -c CompareSeparatedHighLoad -r 0
   python3 analyze-traffic-density.py results/CompareHighLoad-0.csv --first-class-a-vessels 100 --overlap
   python3 analyze-traffic-density.py results/CompareSeparatedHighLoad-0.csv --first-class-a-vessels 100 --overlap

Read the shore rows for the common 100 vessels. The overlap count uses
cached RF arrival intervals on the same physical frequency. The count
includes overlaps with weak bursts, so it describes timing. Comparing
delivery among overlapping reports shows how separation affects reception
in this scenario.

Across the five matched seed sets, separation raised mean delivery from
9.3% to 50.4% for the common vessels. Among their overlapping reports,
mean delivery rose from 1.3% to 46.3%.

.. figure:: media/fleet-topologies.png
   :alt: Initial vessel and shore positions for the three configurations

   The separated case uses a longer scene Y axis to show both groups.
   The shore station and the common 100 vessels retain their positions.

.. figure:: media/geometry-delivery.png
   :alt: Paired shore delivery results for all reports and overlapping reports

   Delivery for the common 100 Class A vessels across five matched seeds.

.. figure:: media/shore-packet-flow.png
   :alt: Radio transmissions branch into failed PHY receptions and decoded position reports

   Seed-0 report counts through the shore receiver in the two 501-vessel
   configurations. All reports in these two runs had a cached shore
   arrival and a completed PHY record.

View the configurations in Qtenv
--------------------------------

Select the canvas view for the same simulation by overriding the network
type. The separated case compresses the scene Y axis to fit both groups
on screen. Use Ctrl+L in the canvas to hide module names.

.. code-block:: sh

   inet -u Qtenv -c CompareLowLoad -r 0 \
     --network=inet.showcases.ais.trafficdensity.AisTrafficDensityView
   inet -u Qtenv -c CompareHighLoad -r 0 \
     --network=inet.showcases.ais.trafficdensity.AisTrafficDensityView \
     '--*.sceneVisualizer.viewScale="0.62 0.47"'
   inet -u Qtenv -c CompareSeparatedHighLoad -r 0 \
     --network=inet.showcases.ais.trafficdensity.AisTrafficDensityView \
     '--*.sceneVisualizer.viewScale="0.62 0.0157"'

.. figure:: media/qtenv-low-load.png
   :alt: Qtenv canvas of the compact 101-vessel configuration

   The 101-vessel grid and shore station in Qtenv at initialization.

.. figure:: media/qtenv-compact-high-load.png
   :alt: Qtenv canvas of the compact 501-vessel configuration

   The 501-vessel compact configuration in Qtenv at initialization.

.. figure:: media/qtenv-separated-high-load.png
   :alt: Qtenv canvas of the 501-vessel configuration with two groups

   The separated 501-vessel configuration in Qtenv at initialization.
   The fleet groups are visible on the compressed Y axis.

Use ``python3 plot-comparisons.py doc/media`` to regenerate the performance
plots and diagrams from ``comparison-results.csv`` and the documented
initial geometry. The CSV records reductions of the load and separation
experiments for seed sets 0 through 4 and the same 60–239 s measurement
window as the commands above. The plotter requires Matplotlib 3.7 or later.

Longer research runs
--------------------

LowLoadResearch and HighLoadResearch sample the whole configured fleet at
the shore tracker and provide five seed sets per population. Pass
``--warmup 600 --drain 1`` to analyze
the 1,800-second measurement window. The CSV retains pre-window deliveries
for age calculations. These longer runs are intended for independent
replications after checking the warm-up interval and runtime budget.

Sources: :source:`showcases/ais/trafficdensity`
