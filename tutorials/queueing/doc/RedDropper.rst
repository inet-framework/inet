RED Dropper
===========

This step demonstrates the :ned:`RedDropper` module, which implements the Random Early Detection
algorithm.

Packets are created by an active packet source (:ned:`ActivePacketSource`), which
pushes packets to the dropper module. The dropper module drops packets with a probability depending
on the number of packets contained in the queue (:ned:`PacketQueue`) connected to its output.
The packets are collected by an active packet sink (:ned:`ActivePacketSink`).

.. figure:: media/RedDropper.png
   :align: center

..
   FIGURE RECIPE (redo via the "omnetpp-mcp-sim" skill)
   type:     Qtenv module canvas export
   config:   RedDropper   # ../omnetpp.ini, Qtenv with --mcp-server-address
   seed:     default (run 0)
   shows:    RedDropperTutorialStep at the end of the 100 s run: created 95 pk, dropped 7/95 pk,
             queue contains 3 pk, pushed 88, pulled 85, received 85 pk
   anchor:   the count labels. If a run to the time limit gives other counts than the figure,
             capture again.
   capture:  express run to the 100 s limit, then get_canvas_image of the network at zoom 1
             with a 10 px margin

.. literalinclude:: ../QueueingTutorial.ned
   :start-at: network RedDropperTutorialStep
   :end-before: //----
   :language: ned

.. literalinclude:: ../omnetpp.ini
   :start-at: Config RedDropper
   :end-at: collectionInterval
   :language: ini
