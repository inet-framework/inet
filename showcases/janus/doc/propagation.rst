Measuring Acoustic Propagation Delay
====================================

A fixed underwater sensor is 150 m below a listening buoy. Compare the first
packet at two sound speeds while keeping the geometry and transmission settings
the same.

.. graphviz::
   :alt: A sensor transmits at 2.2 s, and the buoy begins receiving after sound travels 150 m.

   digraph AcousticLink {
       rankdir=LR;
       node [shape=box, style=rounded];
       sensor [label="Underwater sensor\nStarts transmitting at 2.2 s"];
       buoy [label="Listening buoy\nReception lasts 1.1 s"];
       sensor -> buoy [label="150 m\nDelay = distance / sound speed"];
   }

.. code-block:: sh

   inet -u Qtenv -c PointToPoint
   inet -u Qtenv -c LowerSoundSpeed

The sensor first observes an idle channel for 2.2 s, then transmits for 1.1 s.
The buoy begins receiving after the signal travels 150 m. It can deliver the
packet once the entire transmission has arrived.

.. list-table::
   :header-rows: 1

   * - Configuration
     - Sound speed
     - First transmission starts
     - First reception starts
     - First reception completes
   * - ``PointToPoint``
     - 1500 m/s
     - 2.2 s
     - 2.3 s
     - 3.4 s
   * - ``LowerSoundSpeed``
     - 1450 m/s
     - 2.2 s
     - 2.303448276 s
     - 3.403448276 s

Dividing 150 m by the configured speed gives 100 ms and approximately
103.448 ms. Changing sound speed shifts reception by about 3.448 ms in this
setup. The first transmit time and packet duration stay the same, and the buoy
application receives six packets in each run.

.. figure:: figures/propagation.svg
   :alt: The first-packet propagation delay is 100 milliseconds at 1500 metres per second and 103.448 milliseconds at 1450 metres per second.

   The markers show the measured first-arrival delay for each sound speed.

.. figure:: figures/qtenv-propagation.webp
   :alt: Qtenv at 2.3 seconds shows a JANUS transmission from the lower sensor to the buoy above it.

   Qtenv side view of ``PointToPoint`` at 2.3 s. The first signal has reached
   the buoy at ``node[1]``. The message log shows its 2.2 s send time.
