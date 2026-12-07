AIS Reception and Overlapping Bursts
====================================

These scenarios show how signal power, the timing of an overlapping burst, and
channel selection affect AIS reception. A shore monitor listens on both AIS
channels while up to two base stations transmit ordinary AIS reports. Compare
the default threshold receiver with the calibrated packet-level GMSK receiver
using the same traffic and propagation settings.

.. graphviz::

   digraph ais_phy {
       rankdir=LR;
       node [shape=box, style=rounded];
       source [label="Source\nMMSI 001234500"];
       interferer [label="Interferer\nMMSI 001234501"];
       monitor [label="Shore monitor\nAIS 1 and AIS 2 receivers"];
       source -> monitor [label="Wanted report"];
       interferer -> monitor [label="Same or separate channel"];
   }

Run the showcase
----------------

Load the INET environment and open Qtenv from ``showcases/ais/phy``.
Run 0 selects threshold reception and run 1 selects GMSK.

.. code-block:: sh

   inet -u Qtenv -c LateOverlap -r 0
   inet -u Qtenv -c LateOverlap -r 1

Use **Run** (F5) to watch AIS bursts propagate. The monitor's canvas annotation
shows its reception mode and displays the decoded-report count after a report
arrives. For fast headless comparisons, run both modes of each configuration.

.. code-block:: sh

   for config in WeakLink TrainingOverlap LateOverlap SeparateChannels; do
       inet -u Cmdenv -c "$config" -r 0..1
   done

The plot script reads the transmitted-report counts from the sending MACs and
the decoded-report count from ``monitor.reporting``. Run it in the Python
environment that provides OMNeT++ result analysis and Matplotlib.

.. code-block:: sh

   python plot.py results results/reception.png

Weak link
---------

``WeakLink`` has one transmitter. Added free-space system loss places its
received power near −114 dBm. This is below the threshold receiver's −107 dBm
eligibility setting. The GMSK receiver attempts the same bursts and predicts
about 16% packet error for the first base-station report. In the 300-second
run, the monitor decodes 35 of 43 reports in GMSK mode. The threshold
receiver's decoded count is zero.

Same-channel overlap
--------------------

``TrainingOverlap`` and ``LateOverlap`` contain the same pair of transmitters.
The wanted burst and the interferer reach the monitor at about −101 dBm
and −103 dBm respectively, both on AIS 1 at 161.975 MHz. The interferer's shore
clock shifts its transmission between the two runs. For the wanted burst,
the eight-bit ramp lasts about 0.83 ms. The 24 training bits take a further
2.50 ms.

.. list-table::
   :header-rows: 1

   * - Configuration
     - Interferer starts after wanted RF arrival
     - RF overlap
     - Wanted GMSK packet-error probability
     - Wanted report in GMSK
   * - ``TrainingOverlap``
     - 0.418 ms, during ramp-up
     - 23.85 ms
     - 45.6%
     - Lost
   * - ``LateOverlap``
     - 20.001 ms, after training
     - 4.27 ms
     - 11.7%
     - Decoded

The minimum SNIR during overlap is about 1.83 dB in both runs. The threshold
receiver rejects both wanted bursts. In GMSK mode the earlier interferer
affects all training bits and most of the data. The later one affects only
the last part of the data. The two selected outcomes use the same seed set
and the same receiver random stream position.

Separate channels
-----------------

In ``SeparateChannels``, the wanted source sends on AIS 2 at 162.025 MHz
while the second station sends on AIS 1. The bursts overlap for about
19.28 ms near 10 seconds. Each receiver is tuned to one band, so both modes
decode both reports in the observation window from 9.99 to 10.06 seconds.
The warm-up period excludes the source's earlier transmissions from the
reported counts.

Results for seed set 1
----------------------

.. list-table::
   :header-rows: 1

   * - Configuration
     - Reports sent
     - Decoded with threshold
     - Decoded with GMSK
   * - ``WeakLink``
     - 43
     - 0
     - 35
   * - ``TrainingOverlap``
     - 2
     - 0
     - 0
   * - ``LateOverlap``
     - 2
     - 0
     - 1
   * - ``SeparateChannels``
     - 2
     - 2
     - 2

The counts are outcomes from one seed set. To see the calculated probability
for each attempted GMSK reception, enable debug logging for the monitor's
receivers. A decision line lists the transmission ID, frequency, wanted power,
training start, packet-error probability, and outcome.

.. code-block:: sh

   inet --debug -u Cmdenv -c LateOverlap -r 1 \
       --cmdenv-express-mode=false --cmdenv-log-level=warn \
       '--*.monitor.radio.receiver[*].receiver.cmdenv-log-level=debug'

The scalar medium in these scenarios models the two nominal AIS channels as
independent. The GMSK mode models reception at packet level using the power
and timing of the burst and interference.
