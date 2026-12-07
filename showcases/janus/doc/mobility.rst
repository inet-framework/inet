Tracking Acoustic Delay Along a Moving Sensor's Route
=====================================================

A fixed buoy listens to a sensor following a three-dimensional BonnMotion
trace. The buoy is at ``(200, 150, 0) m``. The sensor holds its first
position through 4 s, moves between 4 s and 7 s, then holds its second
position. The first two packets sample the link before and after the move.

.. graphviz::
   :alt: The fixed buoy is 150 metres from the first sensor position and 300 metres from the second. The sensor moves between 4 and 7 seconds.

   digraph SensorRoute {
       node [shape=box, style=rounded];
       buoy [label="Buoy at the surface"];
       first [label="First position\n150 m deep"];
       second [label="Second position\n240 m deep"];
       { rank=same; first; second; }
       buoy -> first [dir=none, label="150 m"];
       buoy -> second [dir=none, label="300 m"];
       first -> second [label="Moves between 4 and 7 s"];
   }

.. code-block:: sh

   inet -u Qtenv -c MobileNodes

.. list-table::
   :header-rows: 1

   * - Packet
     - Sensor position
     - Distance to buoy
     - Departure
     - Arrival
     - Propagation delay
   * - First
     - ``(200, 150, -150) m``
     - 150 m
     - 2.2 s
     - 2.3 s
     - 100 ms
   * - Second
     - ``(380, 150, -240) m``
     - 300 m
     - 7.2 s
     - 7.4 s
     - 200 ms

Both packets arrive successfully, and the buoy receives six packets during
the run. Find the sender's position in each transmission record. The
second position is 180 m horizontally and 240 m vertically from the buoy,
giving a straight-line distance of 300 m. At 1500 m/s, doubling the distance
doubles propagation delay while the transmit cadence remains 5 s.

.. figure:: figures/mobility.svg
   :alt: Six departures at five-second intervals. The first packet travels 150 metres in 100 milliseconds. The remaining five travel 300 metres in 200 milliseconds.

   Each pair of markers uses one packet departure and its matching arrival.
   The sensor travels between the first and second packets.

.. figure:: figures/qtenv-mobility.webp
   :alt: Qtenv at 7.2 seconds shows the moving sensor's purple trail down and to the right of its starting position.

   Qtenv side view of ``MobileNodes`` at 7.2 s. The purple trail ends at
   the sensor's second position as it sends its second packet.
