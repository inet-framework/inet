Vessel Mobility and AIS Position Reports
========================================

These scenarios show how vessel motion affects the position reports received by
a shore station. Both use the same AIS radio medium and a fixed shore station.
The vessels' mobility modules provide position, velocity, and orientation to
AIS reporting. A WGS84 coordinate system anchored at 52° N, 4.5° E converts
scene positions in meters to latitude and longitude for the reports.

Run the scenarios
-----------------

Load the INET environment, then launch either scenario from
``showcases/ais/vesselmobility``.

.. code-block:: sh

   inet -u Qtenv -c OpposingTraffic
   inet -u Qtenv -c HarborManeuver

Qtenv shows maritime vessel icons, trails, velocity arrows, and orientation
indicators.
Hover over a vessel to compare its current position and motion with its most
recent position report decoded by the shore station. The tooltip shows the
report's age in simulation seconds, or indicates that no report has arrived.
Vessels listen for the first 60 seconds before they start reporting.
Replace ``Qtenv`` with ``Cmdenv`` to run both scenarios headlessly. The
``reportsReceived:count`` scalar at ``shore.reporting`` counts decoded
reports delivered to the shore station.

Opposing traffic
----------------

A Class A vessel travels east at 7 m/s while a Class B SO vessel travels west
at 5 m/s. Both use ``LinearMobility``. Their parallel lanes are 380 m apart,
and they pass about 142 seconds into the run.

Watch the vessels' longitudes change in opposite directions. The Class A
position reports show a speed over ground of 13.6 knots and a course of about
90°. The Class B position reports show 9.7 knots and about 270°. With seed 1,
the shore station receives 24 reports over 240 seconds.

Harbor maneuver
---------------

One Class A vessel uses ``BonnMotionMobility`` to follow the synthetic
``harbor.movements`` trace at 6 m/s between waypoints. The file gives one
``time x y`` triplet per waypoint, in seconds and meters. Positive X points
east and positive Y points south in this scene.

.. list-table::
   :header-rows: 1

   * - Time
     - Vessel movement
     - Reported speed over ground
   * - 0–100 s
     - Travels east
     - 11.7 knots once reporting begins
   * - 100–200 s
     - Turns north
     - 11.7 knots
   * - 200–260 s
     - Holds position at the repeated waypoint
     - 0 knots
   * - 260–360 s
     - Resumes eastbound travel
     - 11.7 knots

During the stop, the reported latitude and longitude hold steady and the
course over ground is unavailable. The heading retains the vessel's last
orientation until motion resumes. With seed 1, the shore station receives 45
reports over 360 seconds, including six position reports during the stop.

A Coruña chart variants
-----------------------

``ChartedOpposingTraffic`` and ``ChartedHarborManeuver`` use geographic
waypoints off A Coruña. They keep the respective lane speeds and maneuver dwell
while showing the offline chart, a UTC clock, and vessel icons that turn with
the projected direction of travel. Watch the cargo ship's trail turn north and
stop at the repeated waypoint in ``ChartedHarborManeuver``.

Run the chart variants from the same directory:

.. code-block:: sh

   inet -u Qtenv -i ../../../examples/mobility/maritime/images -c ChartedOpposingTraffic
   inet -u Qtenv -i ../../../examples/mobility/maritime/images -c ChartedHarborManeuver

Zoom out to see the chart and UTC clock together. The clock starts at 08:00 UTC
on June 14, 2026. The chart and waypoints are local assets. The map source and
attribution are recorded in ``examples/mobility/maritime/README.md`` in the INET
checkout.
