Underwater Acoustic Communication with JANUS
==============================================

These showcases use the same acoustic medium and half-duplex JANUS nodes to
study propagation, channel access, and mobility. Each run uses the original
JANUS band and eight-byte baseline packets. Run the configurations from
``showcases/janus`` with the INET environment loaded.

.. toctree::
   :maxdepth: 1

   doc/propagation
   doc/contention
   doc/mobility

Reading the results
-------------------

The reported observations use run 0, seed set 0, and a 30 s simulation.
Qtenv projects the simulation onto the horizontal-distance and depth plane.
To reproduce the captures, use **Run Until** with a stop time of 2.31 s for
``PointToPoint`` or ``SimultaneousStart``, or 7.21 s for ``MobileNodes``.
The displayed time is the last event processed.
For precise timing, replace Qtenv with Cmdenv and enable detailed output.
For example, the following commands show radio events and application
delivery counts for the point-to-point configuration.

.. code-block:: sh

   inet -u Cmdenv -c PointToPoint -r 0 --cmdenv-express-mode=false --cmdenv-log-level=info > PointToPoint.log
   rg 'Transmission started:|Reception started:|Reception ended:' PointToPoint.log
   opp_scavetool query -l -T s -f 'name =~ "baselineReceived:count"' results/PointToPoint-*.sca

Match the transmission ``id`` to the reception's ``transmissionId`` and select
the intended listener radio. Subtract the transmission's ``startTime`` from
the reception's ``startTime`` to measure propagation delay. The
``baselineReceived:count`` scalar counts valid packets delivered to the
application over the entire run.

Reproducing the plots
---------------------

From ``showcases/janus``, use an OMNeT++ Python environment with
``omnetpp.scave``, NumPy and Matplotlib installed.

.. code-block:: sh

   data=$(mktemp -d)
   for config in PointToPoint LowerSoundSpeed Contention SimultaneousStart MobileNodes; do
       inet -u Cmdenv -c "$config" -r 0 --result-dir="$data" \
           --cmdenv-express-mode=false --cmdenv-log-level=info > "$data/$config.log" || exit 1
   done
   python plot_results.py --results "$data"

The script writes the three SVGs to ``doc/figures``. It joins departures
and arrivals by transmission ID for delay and distance, and reads the MAC
busy vectors and listener delivery counts from the simulation results. Each
configuration contributes one seed-0 run. The plots illustrate these scenarios
and have no across-run uncertainty estimate.

The acoustic medium uses straight-line paths and configurable sound speed.
The radio abstracts modem waveforms. The example powers and distances
illustrate model behavior and require calibration before use in a range study.
