Carrier Sensing and Simultaneous Transmissions
===============================================

Two senders sit 300 m apart at the same depth. A listener halfway between them
is 150 m from each sender. A signal takes 200 ms to reach the other sender
and 100 ms to reach the listener.

.. graphviz::
   :alt: Two senders are separated by 300 metres, with node 2 150 metres from each sender.

   graph ContentionTopology {
       node [shape=box, style=rounded];
       a [label="Sender 0"];
       b [label="Sender 1"];
       listener [label="Listener (node 2)"];
       { rank=same; a; b; }
       a -- b [label="300 m / 200 ms"];
       a -- listener [label="150 m / 100 ms"];
       b -- listener [label="150 m / 100 ms"];
   }

.. code-block:: sh

   inet -u Qtenv -c Contention
   inet -u Qtenv -c SimultaneousStart

In ``Contention``, ``node[0]`` queues its first packet at 0 s and transmits at
2.2 s. ``node[1]`` queues its packet at 0.5 s. Its initial observation ends
at 2.7 s, after the first signal reaches it at 2.4 s. The MAC records busy
windows ending at 2.5 through 3.5 s. The next window ends idle at 3.6 s
and the sender enters contention. It starts transmitting at 4.7 s in this run.

In ``SimultaneousStart``, both senders finish their initial observation
at 2.2 s and transmit before either can sense the other's signal. Both signals
reach the listener at 2.3 s. The receiver attempts the first arrival and
measures a minimum SNIR of about 0.998 as a linear ratio, below its configured
3 dB threshold. The two periodic senders remain synchronized in this run.

.. list-table::
   :header-rows: 1

   * - Configuration
     - First departure from node 0
     - First departure from node 1
     - Deliveries at node 2
   * - ``Contention``
     - 2.2 s
     - 4.7 s
     - 8
   * - ``SimultaneousStart``
     - 2.2 s
     - 2.2 s
     - 0

.. figure:: figures/contention.svg
   :alt: Sender 1 senses a busy period in the staggered run, then transmits later than in the simultaneous run. The listener receives eight versus zero packets.

   A raised trace indicates a busy observation window. Diamonds mark sender
   1's first departure. The traces stop when that packet leaves the MAC.

.. figure:: figures/qtenv-contention.webp
   :alt: Qtenv at 2.3 seconds shows signals from opposite sides reaching the middle listener at the same time.

   Qtenv side view of ``SimultaneousStart`` at 2.3 s. Both signals reach
   ``node[2]`` in the middle. Both listener-bound entries in the message log
   have a 2.2 s send time.

In the recorded results, open ``energyBusy:vector`` for
``JanusNetwork.node[1].mac``. Each sample represents the average-power decision
for a 100 ms observation window and is timestamped at the end of the window.
Compare the samples against the two senders' first departure times. Use
``--cmdenv-log-level=debug`` for the minimum-SNIR decision.
