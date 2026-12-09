Satellite Discovery, Paging and Data Transfer
=============================================

Three vessels listen for the satellite bulletin on pair A. In run 0 the
prescribed satellite track has line of sight to the ships. In run 1 the
track lies on the opposite side of Earth. The same applications submit
an uplink to the satellite and a separate downlink to ship 1 in both runs.

.. graphviz::

   digraph satellite {
       rankdir=LR;
       node [shape=box, style=rounded];
       ship [label="Ship"];
       satellite [label="Satellite"];
       satellite -> ship [label="Bulletin, page or grant"];
       ship -> satellite [label="Resource request or page response"];
   }

Run the showcase
----------------

From ``showcases/vdes``, run both tracks.

.. code-block:: sh

   inet --debug -u Cmdenv -c SatelliteTransfer -r 0
   inet --debug -u Cmdenv -c SatelliteTransfer -r 1

Results
-------

In the visible run, the satellite sends its first six bulletin fragments
starting at 59.998 s. The ship requests resources at 76.800 s, the
satellite grants them at 81.598 s, and the first Link ID 21 fragment
starts at 94.400 s. The satellite delivers the complete 1,500-byte
segment at 94.954 s. For the downlink, paging starts at 122.398 s, the
ship responds at 136.800 s, and four Link ID 25 bursts deliver 2,200
bytes by 207.192 s. The last acknowledgment confirms the transfer at
215.461 s.

In the blocked run the ship has no usable bulletin when its application
submits the uplink at 64 s, so it reports no access. The satellite sends
two pages, at 122.398 and 160.798 s. With no ship response, the downlink
finishes with a timeout at 201.469 s. The receive path uses ECEF
visibility and one-way propagation. The transmission log and
application delivery log provide separate observations.
