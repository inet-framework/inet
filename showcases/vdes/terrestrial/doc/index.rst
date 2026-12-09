From Shore-Controlled VDE to Autonomous Access
==============================================

A shore station advertises a terrestrial bulletin with a one-minute
lifetime. One vessel begins a large upload while that bulletin is valid.
After expiry a second vessel starts a separate ship-to-ship transfer on
the autonomous upper-leg map. All stations stay at their starting
positions so that the bulletin expiry controls the change in access.

.. graphviz::

   digraph terrestrial {
       rankdir=LR;
       node [shape=box, style=rounded];
       board [label="Shore bulletin\nControlled resources"];
       expiry [label="60 s\nBulletin expires"];
       peer [label="72 s\nNew peer request"];
       board -> expiry [label="Upload in progress"];
       expiry -> peer [label="Autonomous upper leg"];
   }

Run the showcase
----------------

From ``showcases/vdes``, run the seed set 1 scenario.

.. code-block:: sh

   inet --debug -u Cmdenv -c TerrestrialCoverage -r 0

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
