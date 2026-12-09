Maritime VDES
=============

These showcases use the INET maritime VHF Data Exchange System (VDES)
model. Enable the ``VdesShowcases`` feature and run the configurations
from ``showcases/vdes``. The studies reuse the harbor topologies from
``examples/vdes``.

.. toctree::
   :maxdepth: 1

   asmoffloading/doc/index
   terrestrial/doc/index
   satellite/doc/index
   sharing/doc/index

.. _vdes-showcase-figures:

Reproduce the figures
---------------------

From ``showcases/vdes``, record the seed set 1 debug traces and regenerate
the plots with Python and Matplotlib. The plots use application receipts
and request outcomes from the traces. The shared acknowledgment timeline
uses radio transmission events.

.. code-block:: sh

   mkdir -p traces
   for config in AsmOffloading SatelliteTransfer SharedChannels SharedChannelsWithAllocation; do
       for run in 0 1; do
           inet --debug -u Cmdenv -c "$config" -r "$run" > "traces/$config-$run.log" 2>&1
       done
   done
   inet --debug -u Cmdenv -c TerrestrialCoverage -r 0 > traces/TerrestrialCoverage-0.log 2>&1
   python plot-performance.py traces
   python plot-sharing.py traces sharing/doc/shared-acknowledgment.png

Each plotted condition is one run. To open the views captured in
OMNeT++ 6.5.0, use ``-u Qtenv`` with the configuration and run number
in the caption. Icon positions are schematic. The radio paths use the
positions and trajectories configured in the simulation.
