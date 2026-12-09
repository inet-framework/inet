From Shore-Controlled VDE to Autonomous Access
==============================================

A shore station advertises a terrestrial bulletin with a one-minute
lifetime. One vessel begins a large upload while that bulletin is valid.
After expiry a second vessel starts a separate ship-to-ship transfer on
the autonomous upper-leg map. All stations stay at their starting
positions so that the bulletin expiry controls the change in access.

.. graphviz::
   :caption: Coastal topology and the two application paths.
   :alt: Ship 0 uploads to shore, then ship 1 sends to ship 0. Ship 2 has no application transfer.

   digraph terrestrial {
       rankdir=LR;
       node [shape=box, style=rounded];
       shore [label="shore"];
       ship0 [label="ship[0]"];
       ship1 [label="ship[1]"];
       ship2 [label="ship[2]\nNo application transfer"];
       shore -> ship0 [label="Bulletin and grant"];
       ship0 -> shore [label="Controlled upload"];
       ship1 -> ship0 [label="Autonomous peer transfer"];
   }

Run the showcase
----------------

From ``showcases/vdes``, run the seed set 1 scenario.

.. code-block:: sh

   inet --debug -u Cmdenv -c TerrestrialCoverage -r 0

.. figure:: qtenv.webp
   :alt: Qtenv shows a coastal station and three vessels.

   The ``TerrestrialCoverage`` run 0 setup in Qtenv.

Results
-------

.. list-table::
   :header-rows: 1

   * - Simulation time (s)
     - Observation
   * - 35.000
     - Ship 0 submits a 60,000-byte segment to shore.
   * - 60.000
     - The shore bulletin expires. Ship 0 reports its request interrupted.
   * - 72.000
     - Ship 1 submits a fresh 1,400-byte segment to ship 0.
   * - 77.893
     - Ship 0 delivers the complete peer segment.
   * - 79.173
     - Ship 1 reports successful completion.

Compare the shore grant and data RF before expiry with the peer
announcement, grant and data RF after expiry. This scenario uses an
application-selected peer destination for the second exchange. The
interrupted shore request terminates at the first bulletin's expiry.

.. figure:: request-latency.png
   :alt: The shore request is interrupted after 25 seconds. The peer receives the segment after 5.893 seconds and the sender confirms after 7.173 seconds.

   Elapsed time from each application submission to its sender outcome.
   The peer segment is delivered before confirmation. The interrupted
   upload produces no complete segment at shore.
   See :ref:`vdes-showcase-figures` for the plot commands.
