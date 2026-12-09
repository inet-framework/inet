Sharing Terrestrial and Satellite VDE Resources
===============================================

A shore station advertises a terrestrial map while a satellite pages
ship 1 and sends it an 1,800-byte segment. The two runs of
``SharedChannels`` use the same traffic and track. Run 0 carries
satellite data and its acknowledgment on pair A. Run 1 uses pair C
for those bursts and retains pair-A paging and grants.

``SharedChannelsWithAllocation`` replaces ship 0's terrestrial short
request with a 300-byte controlled upload. The shore's grant makes
terrestrial lane 5 active from 129.6 to 136.8 s. The pair-C
acknowledgment opportunity at 136.133 s overlaps that grant on the
shared uplink band. Ship 1 has decoded the grant and skips the first
shared acknowledgment opportunity. It acknowledges after the next
satellite grant. The 1,800-byte segment is delivered once, at 127.992 s.

.. graphviz::
   :caption: Paths involved in the overlapping grant and acknowledgment. Ship 2 also listens for bulletins.
   :alt: Shore grants ship 0 a terrestrial upload while satellite sends to ship 1. Ship 1's satellite acknowledgment shares uplink spectrum with the terrestrial grant.

   digraph sharing {
       rankdir=LR;
       graph [nodesep=0.48, ranksep=0.72];
       node [shape=box, style=rounded];
       { rank=same; shore; satellite; }
       { rank=same; ship0; ship1; }
       shore [label="shore"];
       satellite [label="satellite"];
       ship0 [label="ship[0]"];
       ship1 [label="ship[1]"];
       shore -> ship0 [label="TER grant"];
       shore -> ship0 [dir=back, label="TER upload", color="#9d3e1a"];
       satellite -> ship1 [label="SAT downlink"];
       satellite -> ship1 [dir=back, label="SAT acknowledgment", color="#9d3e1a"];
   }

Run the showcase
----------------

From ``showcases/vdes``, run both channel pairs in each configuration.
See :ref:`vdes-showcase-figures` to capture the traces for the plots.

.. code-block:: sh

   for config in SharedChannels SharedChannelsWithAllocation; do
       for run in 0 1; do
           inet --debug -u Cmdenv -c "$config" -r "$run"
       done
   done

.. figure:: qtenv.webp
   :alt: Qtenv shows the shore station, satellite, and three vessels in the overlapping-grant run.

   The ``SharedChannelsWithAllocation`` run 1 setup in Qtenv.

Results
-------

.. list-table::
   :header-rows: 1

   * - Satellite data path
     - Data fragments
     - First acknowledgment RF (s)
     - Sender confirms (s)
   * - Pair A, Link ID 25
     - 4
     - 136.133
     - 196.261
   * - Pair C, Link ID 28
     - 1
     - 136.133
     - 136.261
   * - Pair C, Link ID 28 with overlapping terrestrial grant
     - 1
     - 155.333
     - 155.461

With the same 1,800-byte segment, the two modes need different fragment
counts because Link ID 28 has a larger information block. The payload
reaches ship 1 at the same time in both pair-C runs. The later result
with the grant comes from the delayed acknowledgment.

.. figure:: downlink-latency.png
   :alt: Pair A confirms in 96.261 seconds. Pair C confirms in 36.261 seconds without a terrestrial grant and in 55.461 seconds with the grant.

   Time from downlink submission to complete delivery at ship 1 and
   confirmation at the satellite. The overlapping grant adds 19.2 s to
   confirmation with pair C.

.. figure:: shared-acknowledgment.png
   :alt: Two pair-C timelines showing the terrestrial grant and later satellite acknowledgment.

   Selected RF starts from the debug traces, with the first shared
   acknowledgment opportunity marked in both runs.
