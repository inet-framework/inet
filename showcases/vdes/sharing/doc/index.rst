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

Run the showcase
----------------

From ``showcases/vdes``, run both channel pairs in each configuration.
The filenames below also let the plot script find the traces.

.. code-block:: sh

   for config in SharedChannels SharedChannelsWithAllocation; do
       for run in 0 1; do
           inet --debug -u Cmdenv -c "$config" -r "$run" > "$config-$run.log" 2>&1
       done
   done
   python plot-sharing.py . sharing/doc/shared-acknowledgment.png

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
counts because Link ID 28 has a larger information block. The figure
compares pair C with and without the overlapping terrestrial grant.
The payload reaches ship 1 at the same time in both cases. The later
result with the grant comes from the delayed acknowledgment.

.. figure:: shared-acknowledgment.png
   :alt: Two pair-C timelines showing the terrestrial grant and later satellite acknowledgment.

   Selected RF starts from the debug traces, with the first shared
   acknowledgment opportunity marked in both runs.
