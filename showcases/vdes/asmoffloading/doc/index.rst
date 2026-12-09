Offloading Application Data from AIS to ASM
===========================================

Twelve vessels each broadcast the same six-byte payload near the same
time. Run 0 puts the payload on the AIS channels in Message 8. Run 1
uses the dedicated ASM channels in Message 2. Vessel position
reporting, station locations, message submission times and seed stay
the same. One shore application listens for each format.

.. graphviz::

   digraph offloading {
       rankdir=LR;
       node [shape=box, style=rounded];
       ships [label="12 vessels\nSame application payload"];
       shore [label="Shore receiver"];
       ships -> shore [label="Run 0: AIS Message 8"];
       ships -> shore [label="Run 1: ASM Message 2"];
   }

Run the showcase
----------------

From ``showcases/vdes``, run both configurations with the INET
environment loaded. Use Qtenv to inspect either run interactively.

.. code-block:: sh

   inet --debug -u Cmdenv -c AsmOffloading -r 0
   inet --debug -u Cmdenv -c AsmOffloading -r 1

Results
-------

The twelve applications submit their payloads from 132.000 to 132.275 s.
The table counts distinct sender MMSIs in the shore application's
receive log over the 190 s run.

.. list-table::
   :header-rows: 1

   * - Service
     - Payloads received at shore
     - Application bytes received
   * - AIS Message 8
     - 10 of 12
     - 60
   * - ASM Message 2
     - 12 of 12
     - 72

These are results for seed set 1. In the ASM run the shared equipment
coordinator still checks local AIS commitments before admitting ASM RF.
To distinguish a completed send from shore delivery, compare a vessel's
request outcome with the shore's ``Received Message 8`` or
``Received ASM Message 2`` line for the same MMSI.
