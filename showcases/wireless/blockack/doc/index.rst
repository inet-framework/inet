IEEE 802.11 Block Acknowledgment
================================

Goals
-----

IEEE 802.11 block acknowledgment is a feature of the Media Access Control (MAC)
layer of the 802.11 protocol that is designed to increase throughput by reducing
protocol overhead. It works by allowing a single block acknowledgment frame to
acknowledge the reception of multiple packets, instead of individually
acknowledging each packet with a separate acknowledgement (ACK) frame. This
reduces the number of ACK frames and corresponding interframe spaces, resulting
in increased throughput.

In this showcase, we will demonstrate the block acknowledgment feature in INET's
802.11 model. By the end of this showcase, you will understand how to enable and configure block
acknowledgment in INET to improve the performance of
wireless networks that use the 802.11 protocol.

| Verified with INET version: ``4.8``
| Source files location: `inet/showcases/wireless/blockack <https://github.com/inet-framework/inet/tree/master/showcases/wireless/blockack>`__

About Block Acknowledgment
--------------------------

In 802.11, block acknowledgment frames (block acks or BAs) are used within block ack sessions.
To establish a block ack session, one of the participants, the originator, sends an
`ADDBA request` frame. The other participant, the recipient, replies with an `ADDBA
response` frame. This exchange establishes the block ack session. The frames contain
information about the capabilities of each participant, such as buffer size,
or whether aggregation is supported. Each ADDBA frame is acked. The block ack session
is for one direction only, i.e. a separate block ack session must be established for
the reverse direction. Block ack sessions are terminated by the originator sending
a `DELBA` frame.

The originator sends multiple data frames, then sends a `block ack request` frame.
The recipient replies with a `block ack` frame, acknowledging the reception of the previous block's
frames. The block ack request frame and block ack frame are
acked if *delayed block ack* is used, and not acked if *immediate block ack* is used.
The frames or fragments of frames from the previous block that were not acked are
retransmitted in the next block by the originator.

This showcase selects the historical Basic Block Ack profile with ``mac.hcf.blockAckVariant = "basic"``. Basic uses 64 bitmap entries, each with 16 bits for individual fragments. The recipient can acknowledge up to 64 MSDUs, each with up to 16 fragments.

`IEEE Std 802.11e-2005 <https://standards.ieee.org/ieee/802.11e/3131/>`__ introduced this format in Clauses 7.2.1.7 and 7.2.1.8. `IEEE Std 802.11-2024 <https://standards.ieee.org/ieee/802.11/10548/>`__ reserves type 0 in Tables 9-36 and 9-37. Thus, IEEE Std 802.11-2024 does not support Basic. INET retains Basic for historical compatibility with existing studies. The showcase's PHY modes and INET response rules do not establish complete conformance to IEEE Std 802.11e-2005.

Block Acknowledgment in INET
----------------------------

In INET, the block ack mechanism can be enabled by setting the :par:`isBlockAckSupported`
parameter of the MAC's :ned:`Hcf` submodule to ``true`` (it is disabled by default).

This showcase selects ``blockAckVariant = "basic"`` on both endpoints to retain the historical profile. HCF defaults to Compressed for other configurations. Compressed agreements require usable local and peer HT state. Without that state, DATA uses Normal Ack. HCF rejects unknown selector values during initialization, also when Block Ack support is disabled.

Several submodules of :ned:`Hcf` are involved in the block ack mechanism.
These modules have parameters controlling the block ack behavior. The following paragraphs
list some of the main parameters.

The details of the block ack agreement, which is negotiated at the beginning of
the block ack session, are specified by `block ack agreement policy` modules.
There are two module types, one for the originator and one for the recipient direction.
They have the same set of parameters. The parameters of :ned:`OriginatorBlockAckAgreementPolicy`
(at ``mac.hcf.originatorBlockAckAgreementPolicy``) and :ned:`RecipientBlockAckAgreementPolicy`
(at ``mac.hcf.recipientBlockAckAgreementPolicy``) are the following:

- :par:`aMsduSupported`: If ``true``, aMSDUs are block acked; otherwise they are normal acked (default).
- :par:`maximumAllowedBufferSize`: Sets the buffer size, i.e. how many MSDUs can be acked with a block ack, default is 64.

`Ack policy modules` control how packets are acked. There are two module types,
one for each direction (originator and recipient), but settings are configured in
the originator module. Parameters of :ned:`OriginatorQosAckPolicy` (at ``mac.hcf.originatorAckPolicy``) are the following:

- :par:`blockAckReqThreshold`: The originator sends a block ack request after sending this many packets (default is 5).
- :par:`maxBlockAckPolicyFrameLength`: Only packets below this length are block acked (others are normal acked, default is 1000).

Currently, only immediate block ack is implemented. Also, block ack sessions cannot be enabled
in one direction and disabled in the other.

Experiments
-----------

The Model
~~~~~~~~~

The example simulation uses a network that contains two :ned:`AdhocHost` modules,
an :ned:`Ipv4NetworkConfigurator`, an :ned:`Ieee80211RadioMedium` and
an :ned:`IntegratedCanvasVisualizer` module. During simulation, ``host1`` will send
UDP packets to ``host2``.

.. figure:: media/network.png
   :width: 70%
   :align: center

We'll use three configurations to demonstrate various aspects of the block ack mechanism.
The configurations in :download:`omnetpp.ini <../omnetpp.ini>` contain the following setups:

- ``NoFragmentation``: Packets are sent without fragmentation or aggregation. Block ack requests are sent after five packets (default).
- ``Fragmentation``: Packets are fragmented into 16 pieces, and block ack requests are sent after 16 fragments.
- ``MixedTraffic``: Two traffic sources in ``host1`` generate packets below and above the :par:`maxBlockAckPolicyFrameLength` threshold. Packets with a size below the threshold are block acked; those above are not.

.. TODO when implemented - ``OneWayBlockAck``: Both ``host1`` and ``host2`` send packets to the other. A one-way block ack session is established, i.e. only packets going in one direction are block acked.

The parameters common to the three configurations are defined in the ``General`` configuration
in :download:`omnetpp.ini <../omnetpp.ini>`. The rest of this section explains the most important
settings.

``host1`` is configured to send a 700B UDP packet to ``host2`` every 0.1 ms (56 Mbps), which is more than the channel can carry:

.. literalinclude:: ../omnetpp.ini
   :start-at: host1.numApps
   :end-at: localPort
   :language: ini

802.11 QoS is enabled in both hosts, and a classifier is included. The classifier puts the traffic
of the UDP applications (ports 1000 and 2000) into the video access category (AC_VI):

.. literalinclude:: ../omnetpp.ini
   :start-at: qosStation
   :end-at: udpPortUpMap
   :language: ini

In the video access category, the transmit opportunity (TXOP) limit is 3.008 ms by default, so ``host1``
can send several frames in one TXOP. This way, a block of frames and the block ack request that follows it
can be sent in one TXOP. (In the default best effort access category, the TXOP limit is 0, and ``host1``
could send only one data frame per TXOP.)

Block ack support is enabled in both hosts:

.. literalinclude:: ../omnetpp.ini
   :start-at: isBlockAckSupported
   :end-at: blockAckVariant
   :language: ini

The maximum block ack frame length is left as default, 1000B.

Fragmentation and aggregation are disabled by raising the thresholds:

.. literalinclude:: ../omnetpp.ini
   :start-at: fragmentationThreshold
   :end-at: aggregationLengthThreshold
   :language: ini

Transmitter power is lowered to make the communication more noisy, in order to
get some lost packets:

.. literalinclude:: ../omnetpp.ini
   :start-at: transmitter.power
   :end-at: transmitter.power
   :language: ini

In the next sections, we'll look at the three configurations and their results.

No Fragmentation
~~~~~~~~~~~~~~~~

In this simulation, packets are sent unfragmented, and ``host1`` sends a block ack request
after sending five frames (the default). The configuration in :download:`omnetpp.ini <../omnetpp.ini>` (``NoFragmentation``)
has no specific settings:

.. literalinclude:: ../omnetpp.ini
   :start-at: Config NoFragmentation
   :end-before: Config Fragmentation
   :language: ini

Here is the starting frame sequence at the beginning of the simulation displayed in
Qtenv's packet traffic view:

.. figure:: media/startingframesequence.png
   :width: 90%
   :align: center

..
   FIGURE RECIPE
   config:   NoFragmentation   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv packet traffic view (log inspector, messages mode), log font Ubuntu Mono 11,
             no digit grouping, columns ID/Kind/Length + Source/Destination/Protocol/Type/Length
             with widths 54,120,135,144,152,152,135,102,62 px, fast run to the stop time,
             cropped to the header and the rows without the event number column;
             stop at 0.0143 s; rows from the start to the CTS before Data-6
   anchor:   AddbaReq and AddbaResponse, then one RTS/CTS before Data-1 to Data-5, BasicBlockAckReq
             and BasicBlockAck (one TXOP), then RTS and CTS. If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-11, INET master 748d112c63

First, ``host1`` sends a UDP packet, then an ADDBA request frame. ``host2`` replies
with an ADDBA response frame (both frames are acked). This frame exchange establishes
the block ack session, and ``host2`` doesn't normal ack the frames from this point forward
but waits for a block ack request. As the block acked data frames get no immediate ack, ``host1``
starts the TXOP with an RTS/CTS exchange. The CTS is an immediate response: it tells ``host1`` that the
receiver got the RTS and that the channel is reserved. Then ``host1`` sends ``Data-1`` to ``Data-5``,
separated only by short interframe spaces (SIFS), and a block ack request, and ``host2`` replies with a block ack.
After the block ack, ``host1`` contends for the channel again, and starts the next TXOP, for the next
block (``Data-6`` to ``Data-10``), with another RTS/CTS exchange.

.. note:: In this two-host network, only ``host1`` starts transmissions, so there are no collisions to avoid (the frames are lost because of the low transmission power), and the RTS/CTS exchanges only add overhead. In networks with several contending stations, they are beneficial: if a transmission collides, usually only the short RTS frame is lost instead of the data frame, and the missing CTS tells the sender right away that the transmission failed.

Here are the ADDBA request and ADDBA response frames displayed in the packet traffic view:

.. figure:: media/addba.png
   :width: 100%
   :align: center

It indicates that aggregate MSDUs (aMSDUs) are supported, and the buffer size in both hosts is 64.
The traffic identifier (``tid``) is 5, which belongs to the video access category.

After sending five UDP packets, ``host1`` sends a block ack request, and ``host2`` replies
with a block ack. The block ack frame tells which of the five previous frames were received correctly. Here is the block ack
request frame displayed in Qtenv's packet inspector:

.. figure:: media/blockackreq.png
   :width: 80%
   :align: center

The block ack request contains the starting sequence number, which indicates the
first packet to be acked. Here is the block ack response frame:

.. figure:: media/blockackresp.png
   :width: 70%
   :align: center

The block ack response frame also contains the starting sequence number and the bitmap, which specifies
which packets were received correctly. Here is the bitmap:

.. figure:: media/bitmap.png
   :width: 70%
   :align: center

..
   FIGURE RECIPE
   config:   NoFragmentation   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv object inspector, sorted by name, on the last BasicBlockAck WirelessSignal of
             list_logged_packets, expanded to encapsulatedPacket > content > full content >
             Ieee80211BasicBlockAck > blockAckBitmap, cropped from the full content row;
             stop at 0.00296 s
   anchor:   start sequence 1; entries [0] to [3] all ones, [4] 1000...; nothing lost. If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-11, INET master 748d112c63

The first five entries are used, starting from sequence number 1 (``Data-1``). All five packets were
received correctly: the first four entries are all ones, and the fifth one starts with a one.

.. note:: When there is no fragmentation, only the first bit of the 16-bit entry is used to ack the frame. Here, the first four entries are all ones because the MAC has already passed those packets to the higher layers and has no information about the number of fragments, but it still indicates that the packets were successfully received. (This is an implementation detail.)

The block ack also indicates when some of the frames in a block were not received correctly.
The MAC retransmits those in the next block. Here is a retransmission in the packet traffic view:

.. figure:: media/retransmission.png
   :width: 100%
   :align: center

..
   FIGURE RECIPE
   config:   NoFragmentation   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv packet traffic view (log inspector, messages mode), log font Ubuntu Mono 11,
             no digit grouping, columns ID/Kind/Length + Source/Destination/Protocol/Type/Length
             with widths 54,120,135,144,152,152,135,102,62 px, fast run to the stop time,
             cropped to the header and the rows without the event number column;
             stop at 0.0143 s; rows from the RTS before Data-17 to the second BasicBlockAck after it
   anchor:   Data-17 to Data-21 in one TXOP; Data-21 lost and sent again before Data-22 to Data-25. If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-11, INET master 748d112c63

First, ``host1`` sends five packets, ``Data-17`` to ``Data-21``, in one TXOP. One of the frames, ``Data-21``,
was not received correctly, as indicated in the block ack's bitmap (starting
sequence number is 17, corresponding to ``Data-17``):

.. figure:: media/retxblockack2.png
   :width: 70%
   :align: center

..
   FIGURE RECIPE
   config:   NoFragmentation   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv object inspector, sorted by name, on the last BasicBlockAck WirelessSignal of
             list_logged_packets, expanded to encapsulatedPacket > content > full content >
             Ieee80211BasicBlockAck > blockAckBitmap, cropped from the full content row;
             stop at 0.0121 s
   anchor:   start sequence 17; entries [0] to [2] all ones, [3] 1000..., [4] 0000.... If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-11, INET master 748d112c63

The next block, in the next TXOP, starts with ``host1`` retransmitting this frame, and then transmitting
four new ones.

Fragmentation
~~~~~~~~~~~~~

In this simulation, 1080B packets are fragmented into 16 pieces, each 100B. Block ack requests
are sent after 16 frames. It is defined in the ``Fragmentation`` configuration in :download:`omnetpp.ini <../omnetpp.ini>`:

.. literalinclude:: ../omnetpp.ini
   :start-at: Config Fragmentation
   :end-before: Config MixedTraffic
   :language: ini

Here is how the simulation starts displayed in the packet traffic view:

.. figure:: media/frag_packetview_.png
   :width: 100%
   :align: center

..
   FIGURE RECIPE
   config:   Fragmentation   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv packet traffic view (log inspector, messages mode), log font Ubuntu Mono 11,
             no digit grouping, columns ID/Kind/Length + Source/Destination/Protocol/Type/Length
             with widths 54,120,135,144,152,152,135,102,62 px, fast run to the stop time,
             cropped to the header and the rows without the event number column;
             stop at 0.0106 s; rows from the start to the WlanAck of the AddbaResponse
   anchor:   all 16 fragments of Data-0 normally acked, then AddbaReq and AddbaResponse. If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-11, INET master 748d112c63

First, ``host1`` sends all fragments of ``Data-0``, which are normally acked, and then the block ack
session is negotiated. The fragments of the next packet, ``Data-1``, are block acked. They are sent
in one burst, after a single RTS/CTS exchange:

.. figure:: media/frag_blockack_messageview_.png
   :width: 100%
   :align: center

..
   FIGURE RECIPE
   config:   Fragmentation   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv packet traffic view (log inspector, messages mode), log font Ubuntu Mono 11,
             no digit grouping, columns ID/Kind/Length + Source/Destination/Protocol/Type/Length
             with widths 54,120,135,144,152,152,135,102,62 px, fast run to the stop time,
             cropped to the header and the rows without the event number column;
             stop at 0.0106 s; rows from the RTS before Data-1-frag0 to the first BasicBlockAck
   anchor:   RTS, CTS, Data-1-frag0 to frag15, BasicBlockAckReq, BasicBlockAck. If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-11, INET master 748d112c63

After the block ack, ``host1`` contends for the channel again, and sends the fragments of the next
packets, ``Data-2``, ``Data-3`` and ``Data-4``, each in a TXOP of its own, after an RTS/CTS exchange.

Later, a block starts with retransmitting a lost fragment of ``Data-4``, and then fragments of ``Data-5``
are sent. ``host1`` doesn't receive the first block ack correctly, so it sends the block ack request again:

.. figure:: media/frag_retx_messageview.png
   :width: 100%
   :align: center

..
   FIGURE RECIPE
   config:   Fragmentation   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv packet traffic view (log inspector, messages mode), log font Ubuntu Mono 11,
             no digit grouping, columns ID/Kind/Length + Source/Destination/Protocol/Type/Length
             with widths 54,120,135,144,152,152,135,102,62 px, fast run to the stop time,
             cropped to the header and the rows without the event number column;
             stop at 0.0106 s; rows from the RTS before the resent Data-4-frag7 to the second BasicBlockAck
   anchor:   Data-4-frag7 resent, then Data-5-frag0 to frag14; BasicBlockAckReq sent twice. If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-11, INET master 748d112c63

Here is the block ack bitmap for this block:

.. figure:: media/frag_retx_ba.png
   :width: 90%
   :align: center

..
   FIGURE RECIPE
   config:   Fragmentation   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv object inspector, sorted by name, on the last BasicBlockAck WirelessSignal of
             list_logged_packets, expanded to encapsulatedPacket > content > full content >
             Ieee80211BasicBlockAck > blockAckBitmap, cropped from the full content row;
             stop at 0.0106 s
   anchor:   start sequence 4; entries 1111111111111111, 1111111111111110 (Data-5 frag15 not sent). If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-11, INET master 748d112c63

The first entry of the bitmap is all ones, indicating that ``Data-4`` was completely received
(all fragments), even though only one fragment of it was sent in this block. The second
entry has a zero at the end. It corresponds to the last fragment of ``Data-5``, which hasn't been sent yet.

Mixed Traffic
~~~~~~~~~~~~~

In this configuration, there are two UDP apps in ``host1``, sending 1700B and 700B packets.
The :par:`maxBlockAckPolicyFrameLength` parameter is set to 1000B (default), so the large
packets are individually acked, while the smaller ones are block acked. The simulation is
defined in the ``MixedTraffic`` configuration in :download:`omnetpp.ini <../omnetpp.ini>`:

.. literalinclude:: ../omnetpp.ini
   :start-at: Config MixedTraffic
   :end-at: localPort
   :language: ini

Only the smaller packets are block acked, and the block ack request is sent after five of them; the
larger packets are normally acked immediately. Here is a block from later in the simulation:

.. figure:: media/mixed_messageview.png
   :width: 100%
   :align: center

..
   FIGURE RECIPE
   config:   MixedTraffic   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv packet traffic view (log inspector, messages mode), log font Ubuntu Mono 11,
             no digit grouping, columns ID/Kind/Length + Source/Destination/Protocol/Type/Length
             with widths 86,120,135,144,152,152,135,102,62 px (event numbers have 5 digits here),
             fast run to the stop time, cropped to the header and the rows without the event number column;
             stop at 0.3993 s; rows from the RTS at 0.39640 s to the BasicBlockAck
   anchor:   RTS, CTS, Data-3277, Large-3277, WlanAck, RTS, CTS, Data-3280, Data-3283, Data-3286,
             Data-3298, BasicBlockAckReq, BasicBlockAck. If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-14, INET master 7705125585 with this change

``Data-3277`` starts a TXOP with an RTS/CTS exchange and gets no ack. ``Large-3277`` is sent without
RTS/CTS and is acked right away. Then ``host1`` starts another TXOP with an RTS/CTS exchange and sends the
other four small packets back to back, separated only by SIFS, and a block ack request. The apps send
more packets than the channel can carry, so most of them are dropped from the full queue; this is why the
numbers in the packet names jump. ``host2`` replies
with a block ack. The 802.11 MAC sequence numbers are given only to the packets that leave the queue, so
they are contiguous between all the packets sent by the MAC, and the block ack bitmap has an entry for the
(already acked) large packet as well:

.. figure:: media/mixed_blockack.png
   :width: 80%
   :align: center

..
   FIGURE RECIPE
   config:   MixedTraffic   # ../omnetpp.ini, Qtenv with --mcp-server-address
   capture:  Qtenv object inspector, sorted by name, on the last BasicBlockAck WirelessSignal of
             list_logged_packets, expanded to encapsulatedPacket > content > full content >
             Ieee80211BasicBlockAck > blockAckBitmap, cropped from the full content row;
             stop at 0.3993 s
   anchor:   start sequence 524; entry [0] all ones, [1] and [3] to [5] 1000..., [2] and [6] zeros;
             Data-3280 lost.
             If the run shows other
             frames, pick the example again and rewrite the text and this recipe.
   stamp:    captured 2026-12-14, INET master 7705125585 with this change

The starting sequence number is 524, corresponding to ``Data-3277``. Entry 1 belongs to ``Large-3277``, which
was received correctly and acked normally. ``Data-3280`` (entry 2) was lost, so it is retransmitted at the start
of the next block. The other small packets were received correctly. (Entry 6 belongs to the next packet, which
hasn't been sent yet.)

.. note:: When the originator doesn't receive a block ack, it sends the block ack request again, at most two times by default (see the :par:`basicBlockAckReqRetryLimit` parameter of :ned:`Hcf`). If there is still no block ack, it retransmits the not-yet-acked data frames.

.. Block ack in only one direction
   ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

   by default, if you want to use block ack between two nodes, the block ack needs to be enabled in both nodes. so they are gonna use block acks both ways...how to do asymmetrically

   So far, we enabled block acks in both hosts. Host2 didnt send any data, but if it did, there would be a block ack agreement in the host2->host1 direction as well.

Sources: :download:`omnetpp.ini <../omnetpp.ini>`, :download:`BlockAckShowcase.ned <../BlockAckShowcase.ned>`


Try It Yourself
---------------

If you already have INET and OMNeT++ installed, start the IDE by typing
``omnetpp``, import the INET project into the IDE, then navigate to the
``inet/showcases/wireless/blockack`` folder in the `Project Explorer`. There, you can view
and edit the showcase files, run simulations, and analyze results.

Otherwise, there is an easy way to install INET and OMNeT++ using `opp_env
<https://omnetpp.org/opp_env>`__, and run the simulation interactively.
Ensure that ``opp_env`` is installed on your system, then execute:

.. code-block:: bash

    $ opp_env run inet-4.8 --init -w inet-workspace --install --build-modes=release --chdir \
       -c 'cd inet-4.8.*/showcases/wireless/blockack && inet'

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

Use `this <https://github.com/inet-framework/inet-showcases/issues/43>`__ page in the GitHub issue tracker for commenting on this showcase.
