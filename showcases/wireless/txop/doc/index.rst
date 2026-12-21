IEEE 802.11 Transmit Opportunity
================================

Goals
-----

Transmit opportunity (TXOP) is a MAC feature in 802.11, which increases throughput
for high priority data by providing contention-free channel access for a period of time.
This showcase demonstrates frame exchanges during a TXOP.

The Block Ack exchanges select the historical Basic profile with ``mac.hcf.blockAckVariant = "basic"`` on both hosts. `IEEE Std 802.11e-2005 <https://standards.ieee.org/ieee/802.11e/3131/>`__ introduced the format in Clauses 7.2.1.7 and 7.2.1.8. `IEEE Std 802.11-2024 <https://standards.ieee.org/ieee/802.11/10548/>`__ reserves type 0 in Tables 9-36 and 9-37. Thus, IEEE Std 802.11-2024 does not support Basic. This profile preserves the existing TXOP study; its HT PHY modes and INET response rules do not establish complete historical conformance.

| Verified with INET version: ``4.8``
| Source files location: `inet/showcases/wireless/txop <https://github.com/inet-framework/inet/tree/master/showcases/wireless/txop>`__

About TXOP
----------

TXOP is available in QoS mode as part of EDCA (Enhanced Distributed Channel Access),
and it is a limited time period of contention-free channel access available to the
channel-owning station. During such a period, the station can send multiple frames
that belong to a particular access category.

The benefit of TXOP is that it increases throughput and reduces the delay of QoS data
frames by eliminating contention periods between transmissions. TXOP can be used
in combination with aggregation and block acknowledgement to further increase throughput.

More precisely, access categories have different channel access parameters,
such as AIFS (Arbitration Interframe Spacing), duration, contention window size,
and TXOP limit. In the default EDCA OFDM parameter set in the 802.11 standard, these values are set so that higher priority packets are
favored (the MAC waits less before sending them, the contention window is smaller,
and they can be sent in a TXOP). The default parameter set specifies a TXOP limit
of approximately 3 ms for the video category, and 1.5 ms for the voice category.
The background and best effort categories have a TXOP limit of 0, that is, they
do not use TXOP (they can send only one MSDU before having to contend for
channel access again).

A station can send frames to multiple recipients during a TXOP. In addition to
QoS data frames, other frames can be exchanged in the course of the TXOP, such
as ACK and BlockAckReq/BlockAck frames, and other control and management frames.

TXOP in INET
~~~~~~~~~~~~

In INET, the TXOP is enabled automatically when the station is in QoS mode, i.e.
uses HCF (``qosStation = true`` in the MAC). The TXOP limit for an access
category can be set by the :par:`txopLimit` parameter in the :ned:`TxopProcedure`
module of that access category. The module is located at ``hcf.edca.edcaf[*].txopProcedure``
in the module hierarchy; there are four ``edcaf`` (EDCA Function) modules for the
four access categories:

.. figure:: media/edca.png
   :width: 60%
   :align: center

..
   FIGURE RECIPE (redo via the "omnetpp-mcp-sim" skill)
   type:     Qtenv module canvas export
   config:   General   # ../omnetpp.ini, Qtenv with --mcp-server-address, network set up, not run
   shows:    TxopShowcase.host1.wlan[0].mac.hcf.edca with edcaf[0..3] (Background, Best effort,
             Video, Voice, all Idle) and collisionController
   anchor:   the submodules of Edca.ned. If the figure and Edca.ned list different
             submodules, capture again.
   capture:  open_inspector graphical on the edca module, then get_canvas_image
             module_path=TxopShowcase.host1.wlan[0].mac.hcf.edca area=module_rectangle margin=5;
             664x314, no crop
   stamp:    captured 2026-11-27, INET master 22df607673

The default value for the :par:`txopLimit` parameter is ``-1`` for all ACs,
meaning the 802.11 standard default values are used:

+--------------+----------------+
| **AC**       | **TXOP limit** |
+--------------+----------------+
| background   | 0              |
+--------------+----------------+
| best effort  | 0              |
+--------------+----------------+
| video        | 3.008 ms       |
+--------------+----------------+
| voice        | 1.504 ms       |
+--------------+----------------+

The Model
---------

Our goal is to demonstrate complex frame exchange sequences during the TXOP,
such as the transmission of QoS data frames, aggregate frames, RTS and CTS frames,
acks, and block acks.

In the example simulation, one host is configured to send voice priority UDP packets
to the other. The host sends 400B, 1000B, and 1100B packets. The RTS, aggregation,
and block ack thresholds are configured appropriately so that we get the following frame exchanges
for demonstration:

- The 400B packets are block acked
- Two of the 400B packets can be aggregated; the aggregate frames are block acked
- The 1100B packets are sent after an RTS/CTS exchange, the 1000B ones are not, both are normal acked

Thus, the list of all alternative frame sequences that can repeat during the TXOP is the following:

- 400B
- (400B + 400B) aggregated
- 1000B + ACK
- RTS + CTS + 1100B + ACK
- BlockAckReq + BlockAck
- ADDBA Request + ACK
- ADDBA Response + ACK

.. note::

   In INET, frame exchange sequences are described by `frame sequence` (``*Fs``) classes.
   These classes describe the order of frames allowed in a frame exchange.
   For example, frame combinations possible in a TXOP are described by the
   :cpp:`TxOpFs` class. Other classes include :cpp:`RtsCtsFs`, :cpp:`DataFs`,
   :cpp:`AckFs`, etc.

The simulation uses the following network:

.. figure:: media/network.png
   :width: 60%
   :align: center

It contains two :ned:`AdhocHost` modules, an :ned:`Ipv4NetworkConfigurator`,
an :ned:`Ieee80211RadioMedium` and an :ned:`IntegratedCanvasVisualizer` module.

Both hosts use 2.4 GHz mixed 802.11n. The MAC sends an A-MSDU only to a peer
that has advertised its HT capabilities; in ad hoc mode, the hosts learn them
from each other's beacons. :ned:`Ieee80211MgmtAdhoc` sends beacons only if the
:par:`ibssBssid` parameter is set, so both hosts are configured with the same
BSSID. The UDP applications start at 0.2 s, after both hosts have received a
beacon from the other.

The simulation is defined in the ``General`` configuration in :download:`omnetpp.ini <../omnetpp.ini>`.
There are two UDP applications in ``host1``, sending small (400B) and large
(randomly 1000B or 1100B) packets to ``host2``:

.. literalinclude:: ../omnetpp.ini
   :start-at: host1.numApps
   :end-at: localPort = 2000
   :language: ini

QoS is enabled in both hosts, and a classifier is included. The port numbers in the
classifier are configured to put all UDP packets in the voice access category:

.. literalinclude:: ../omnetpp.ini
   :start-at: qosStation
   :end-at: udpPortUpMap
   :language: ini

IP and 802.11 fragmentation is turned off:

.. literalinclude:: ../omnetpp.ini
   :start-at: mtu
   :end-at: fragmentationThreshold
   :language: ini

Block acks are enabled:

.. literalinclude:: ../omnetpp.ini
   :start-at: isBlockAckSupported
   :end-at: blockAckVariant
   :language: ini

We set the TXOP protection mechanism to multiple. With the default single protection, INET puts
only the block acked small frames together in a TXOP, and a large frame gets a TXOP of its own.
In multiple protection mode, each frame reserves the channel for the rest of the TXOP, and INET
puts small and large frames in the same TXOP.

By default, INET starts a TXOP that begins with a block acked data frame with an RTS/CTS exchange,
as the standard requires. To focus on the frame exchanges inside a TXOP, not on protection, we
turn this off with the :par:`requireRtsCtsForBasicBlockAckOpening` parameter:

.. literalinclude:: ../omnetpp.ini
   :start-at: protectionMechanism
   :end-at: requireRtsCtsForBasicBlockAckOpening
   :language: ini

The aggregation, RTS, and block ack thresholds are also set appropriately to produce the desired frame sequences:

.. literalinclude:: ../omnetpp.ini
   :start-at: maxAMsduSize
   :end-at: maxBlockAckPolicyFrameLength
   :language: ini

Results
-------

The following image shows frame exchanges during a TXOP, displayed on a linear-scale
sequence chart:

.. figure:: media/elog2.png
   :align: center
   :width: 100%

..
   FIGURE RECIPE (redo via the "omnetpp-ide-mcp" skill)
   type:     Sequence Chart screenshot
   config:   General   # ../omnetpp.ini, run with --record-eventlog=true --sim-time-limit=0.26s
   seed:     default (run 0)
   shows:    one voice TXOP of about 1.19 ms: BasicBlockAckReq, BasicBlockAck, RTS, CTS, large-161,
             WlanAck, small-269, RTS, CTS, large-162, WlanAck, small-270+small-273, small-275, then
             contention and the start of the next TXOP (RTS)
   source:   results/General-#0.elog
   axes:     host1 · host2   (MANUAL order), display mode NETWORK_COMMUNICATION
   anchor:   BasicBlockAckReq starts at 0.253642 s, small-275 at 0.254730 s, the next RTS at
             0.255199 s. If these move, the run changed: pick a TXOP again (a multi-exchange TXOP
             with small frames and an RTS/CTS-protected large frame) and rewrite this recipe.
   capture:  SIMULATION_TIME timeline, zoom_to_simulation_time_range 0.25359 .. 0.25525,
             IDE window 2150x900, mouse off the chart; crop 24 px of module tree on the
             left and the top ruler (crop box 24,238 to the bottom right); 1761x292
   stamp:    captured 2026-12-16, INET master 306a359e31

The gap between the frames is a SIFS;
the TXOP frame exchange is preceded and followed by a much longer contention period.
This frame exchange sequence was recorded with a 65 Mbps PHY rate. When using higher rates,
more frames could fit in a TXOP, as the TXOP duration is independent of the PHY rate.

This frame sequence is just an example. Various combinations of frames can be sent during
a TXOP. Observe the simulation for other combinations.

Sources: :download:`omnetpp.ini <../omnetpp.ini>`, :download:`TxopShowcase.ned <../TxopShowcase.ned>`


Try It Yourself
---------------

If you already have INET and OMNeT++ installed, start the IDE by typing
``omnetpp``, import the INET project into the IDE, then navigate to the
``inet/showcases/wireless/txop`` folder in the `Project Explorer`. There, you can view
and edit the showcase files, run simulations, and analyze results.

Otherwise, there is an easy way to install INET and OMNeT++ using `opp_env
<https://omnetpp.org/opp_env>`__, and run the simulation interactively.
Ensure that ``opp_env`` is installed on your system, then execute:

.. code-block:: bash

    $ opp_env run inet-4.8 --init -w inet-workspace --install --build-modes=release --chdir \
       -c 'cd inet-4.8.*/showcases/wireless/txop && inet'

This command creates an ``inet-workspace`` directory, installs the appropriate
versions of INET and OMNeT++ within it, and launches the ``inet`` command in the
showcase directory for interactive simulation.

Alternatively, for a more hands-on experience, you can first set up the
workspace and then open an interactive shell:

.. code-block:: bash

    $ opp_env install --init -w inet-workspace --build-modes=release inet-4.8
    $ cd inet-workspace
    $ opp_env shell

Inside the shell, start the IDE by typing ``omnetpp``, import the INET project,
then start exploring.

Discussion
----------

Use `this <https://github.com/inet-framework/inet-showcases/issues/45>`__ page in the GitHub issue tracker for commenting on this showcase.
