IEEE 802.11 Frame Aggregation
=============================

Goals
-----

IEEE 802.11 frame aggregation is a feature that can improve the performance of
wireless networks by reducing the overhead associated with transmitting small
packets. When sending small packets over a wireless network using the 802.11
protocol, the overhead from protocol headers and other control information can
become significant, resulting in reduced performance. Frame aggregation helps to
mitigate this performance hit by allowing multiple data packets to be sent in a
single 802.11 transmission. This reduces the number of contention periods,
interframe spaces, and protocol headers, increasing the overall throughput of
the network.

In this showcase, we will demonstrate frame aggregation in INET's 802.11 model
and examine its effect on performance when sending a large number of small packets.

| Verified with INET version: ``4.8``
| Source files location: `inet/showcases/wireless/aggregation <https://github.com/inet-framework/inet/tree/master/showcases/wireless/aggregation>`__

About Aggregation
-----------------

Frame aggregation increases throughput by sending multiple data frames in a single transmission.
It reduces 802.11 protocol overhead, as multiple packets can be sent with a single PHY and
MAC header, instead of each packet having its own headers. The number of ACKs and interframe
spaces (and contention periods, if not in a TXOP) is also reduced.

There are two kinds of frame aggregation in 802.11:

- MAC Service Data Unit (MSDU) aggregation: the packets received by the MAC from the upper layer are MSDUs. Each packet gets an MSDU subframe header. Two or more subframes are bundled together and put in an 802.11 MAC frame (header + trailer). The resulting frame is an aggregate-MSDU (a-MSDU). The a-MSDUs are transmitted with a single PHY header by the radio.
- MAC Protocol Data Unit (MPDU) aggregation: MPDUs are frames passed from the MAC to the PHY layer. Each MPDU has a MAC header and trailer. Multiple MPDUs are bundled together to create an aggregate MPDU (a-MPDU), which is transmitted with a PHY header by the radio.

.. figure:: media/dataunits3.png
   :width: 80%
   :align: center

When using aggregation, the reduced number of contention periods, interframe spaces and ACKs might have a greater effect
on performance than the shorter headers. In this regard, there might not be much difference between
MSDU and MPDU aggregation.

MSDU aggregation has less overhead than MPDU aggregation. Each packet in an a-MSDU
has an MSDU subframe header, but the aggregate frame has just one MAC header.
In contrast, in a-MPDUs, each data packet has a MAC header.
(The MAC header + trailer is 30B, the MSDU subframe header is 14B.)

Thus, a-MPDUs have more overhead, but each data packet has its own
`Frame check sequence` (FCS) contained in the MAC trailer (in contrast
with a-MSDUs, which have just one FCS for the whole aggregate frame).
This way, the individual data packets sent in the a-MPDU can be
acknowledged with a block acknowledgment frame, making
MPDU aggregation more useful in a high error rate environment
(the performance gain from using a-MSDUs might be negated by
the higher error rate in such an environment).
An A-MSDU has one FCS and can be acknowledged with a Normal Ack as one MPDU.

Here is an a-MSDU of three subframes displayed in qtenv's packet view:

.. figure:: media/subframe.png
   :width: 100%
   :align: center

This showcase uses MSDU aggregation. Aggregation is controlled by the
aggregation policy in :ned:`Ieee80211Mac`. The aggregation
policy is a submodule of the MAC's :ned:`Hcf` submodule. The aggregation policy
submodule is located at ``mac.hcf.originatorMacDataService.msduAggregationPolicy``
in the module hierarchy. By default,
the :ned:`Hcf` module contains a :ned:`BasicMsduAggregationPolicy` submodule.

Aggregation can be controlled by the following parameters of :ned:`BasicMsduAggregationPolicy`:

- :par:`subframeNumThreshold`: Specifies the minimum number of frames needed to create an a-MSDU. By default, the number of frames is not checked. Thus, the MAC creates an a-MSDU from any number of packets present in the queue when the MAC decides to transmit.
- :par:`aggregationLengthThreshold`: Specifies the minimum length for an aggregated payload needed to create an a-MSDU. By default, the length is not checked.
- :par:`maxAMsduSize`: Specifies the maximum size for an a-MSDU. By default, it's 4065 bytes.

When the MAC creates an a-MSDU, the resulting a-MSDU complies with all three of these
parameters (if it didn't comply with any of them, then no a-MSDU would be created,
and the frames would be sent without aggregation).

To summarize, by default, the MAC aggregates frames when using HCF
(``qosStation=true`` in the MAC), if both the sender and the receiver
support 802.11n (HT). It aggregates any number of packets
present in the queue at the time it decides to transmit, making sure
the aggregated frame's length doesn't exceed 4065 bytes. By default,
the MAC doesn't aggregate when using DCF.

The Model
---------

In the example simulation for this showcase, a host sends small UDP
packets to another host via 802.11. We will run the simulation with and without
aggregation (and also with and without the use of TXOP), and examine the number
of received packets, the application-level throughput, and the end-to-end delay.

The Network
~~~~~~~~~~~

The simulation uses the following network, defined in
:download:`AggregationShowcase.ned <../AggregationShowcase.ned>`:

.. figure:: media/network.png
   :width: 60%
   :align: center

It contains two :ned:`AdhocHost`'s, ``host1`` and ``host2``.
It also contains an :ned:`Ipv4NetworkConfigurator` and an
:ned:`Ieee80211RadioMedium` module.

Configurations
~~~~~~~~~~~~~~

``host1`` is configured to send small, 100-byte UDP packets to ``host2``.
Here are the traffic settings in the ``General`` configuration in
:download:`omnetpp.ini <../omnetpp.ini>`:

.. literalinclude:: ../omnetpp.ini
   :start-at: numApps
   :end-at: localPort
   :language: ini

Here are the 802.11 settings in the ``General`` configuration in
:download:`omnetpp.ini <../omnetpp.ini>`:

.. literalinclude:: ../omnetpp.ini
   :start-at: opMode
   :end-at: ibssBssid
   :language: ini

We set the mode to 802.11n in the 2.4 GHz band and the data rate to 65 Mbps.
Note that the ``qosStation=true`` key makes the MAC use HCF, but a classifier
is also needed in order for the MAC to create QoS frames (required for aggregation).

The MAC sends an a-MSDU only to a peer that has advertised its HT
capabilities. In ad hoc mode, the hosts learn this from each other's beacons.
:ned:`Ieee80211MgmtAdhoc` sends beacons only if the :par:`ibssBssid` parameter
is set, so both hosts are configured with the same BSSID. With this setting,
the MAC also limits the size of an a-MSDU to 3839 bytes.

There are three scenarios, defined in the following configurations,
in a progression to improve throughput:

- ``NoAggregation``: Aggregation is turned off, the MAC sends UDP packets in the best effort access category (no TXOP). This configuration functions as a baseline to compare the effects of aggregation to. We expect that when no aggregation is used, throughput will be low because of the small packets and the large protocol overhead.
- ``Aggregation``: Aggregation is on, and the MAC sends UDP packets in the best effort access category. Throughput is expected to increase substantially.
- ``VoicePriorityAggregation``: Aggregation is on, and the MAC sends UDP packets in the voice access category in a TXOP. The use of TXOP reduces contention periods; throughput is expected to increase even further.

In all cases with aggregation, we use MSDU aggregation.

To negate the effect of queue length on the delay of packets, we set the amount of
traffic in each configuration to about 75% of the maximum possible throughput of that
configuration. This way we can concentrate on the effect aggregation has on the delay.
(We measured the maximum possible throughput by running the simulations with very high traffic:
it is about 2.4 Mbps in ``NoAggregation``, 14.6 Mbps in ``Aggregation``, and 24.4 Mbps in
``VoicePriorityAggregation``.) The traffic is lower than the maximum because both hosts send a
beacon every 102.4 ms, at the slowest mandatory bitrate. Packets wait in the queue during a beacon
transmission, and if the traffic is close to the maximum possible throughput, the queue empties slowly.

The traffic starts at 0.2 s. By then, both hosts have received a beacon from the other host,
so they can send a-MSDUs from the first packet.

Here is the ``NoAggregation`` configuration in :download:`omnetpp.ini <../omnetpp.ini>`:

.. literalinclude:: ../omnetpp.ini
   :start-at: NoAggregation
   :end-at: sendInterval
   :language: ini

The configuration turns off aggregation.

Here is the ``Aggregation`` configuration in :download:`omnetpp.ini <../omnetpp.ini>`:

.. literalinclude:: ../omnetpp.ini
   :start-at: Config Aggregation
   :end-at: sendInterval
   :language: ini

Aggregation is turned on by default. This configuration sets the aggregated frame size to 1500B,
so that the small packets are aggregated into a 1500B frame.

Here is the ``VoicePriorityAggregation`` in :download:`omnetpp.ini <../omnetpp.ini>`:

.. literalinclude:: ../omnetpp.ini
   :start-at: VoicePriorityAggregation
   :end-at: sendInterval
   :language: ini

To ensure that the UDP packets belong to the voice priority access category,
the UDP app's source port is set to 5000 (the default port for voice priority
in :ned:`QosClassifier`).

Results
-------

Number of received packets and throughput
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

We run the simulations for 10 seconds.
We measure the number of packets received by ``host2``, and the application-level throughput.
Here are the results from the simulations:

.. figure:: media/receivedpackets_t.png
   :width: 80%
   :align: center

.. figure:: media/avgthroughput_t.png
   :width: 90%
   :align: center

As expected, the throughput is low in the ``NoAggregation`` case, about 1.8 Mbps.
Each 100-byte UDP packet has an IP header, an LLC header, a MAC header, a MAC trailer,
and a PHY header. The MAC contends for the channel before sending each packet.
There is a SIFS period and an ACK after each packet transmission.
These amount to a lot of overhead.

In the ``Aggregation`` case, throughput increases about six times (compared to
the ``NoAggregation`` case), to about 11 Mbps.
In this case, multiple (up to nine) 100-byte UDP packets are aggregated into a single 802.11
frame. Each UDP packet has an IP header, an LLC header, and an MSDU subframe header,
but the whole aggregate frame has just one MAC header and MAC trailer, and PHY header,
so overhead is smaller. Also, there is no contention between the subframes
(the MAC still has to contend for channel access before transmitting the aggregate frame).
There is also a SIFS period and an ACK after each packet transmission (though there
are fewer of these compared to the previous case, as up to nine packets are acknowledged with an ACK).

In the ``VoicePriorityAggregation``, throughput increases by about two thirds
(compared to the ``Aggregation`` case), to about 18 Mbps. The MAC doesn't have
to contend for channel access during the TXOP, which decreases overhead even more.

The following image shows frame exchanges for the three configurations on a sequence chart,
on the same time scale:

.. figure:: media/elog5_1.png
   :width: 100%
   :align: center

..
   FIGURE RECIPE (redo via the "omnetpp-ide-mcp" skill)
   type:     seqchart, three panels stacked, with labels drawn over them
   config:   NoAggregation, Aggregation, VoicePriorityAggregation
             (../omnetpp.ini, record-eventlog=true,
             eventlog-recording-intervals=2s..2.02s, sim-time-limit=2.02s)
   seed:     default
   shows:    one 850 us window per configuration: data frame / A-MSDU, SIFS,
             ACK, AIFS + random backoff; NoAggregation is idle between its
             exchanges (each packet is sent when it arrives); the voice panel
             includes the end of a TXOP (a backoff between two A-MSDUs)
   axes:     host1 · host2, NETWORK_COMMUNICATION, SIMULATION_TIME timeline
   windows:  NoAggregation 2.008080 s, Aggregation 2.004223 s,
             VoicePriorityAggregation 2.005214 s (each + 850 us); no beacon
             in or shortly before a window (a NoAggregation window right
             after a beacon shows the queue draining, not idle time)
   anchor:   data frames 66 us, A-MSDUs of 9 packets 218 us, ACKs 34 us,
             SIFS gaps 10.8 us, NoAggregation data frames 450 us apart,
             backoff gaps 70 us + k * 20 us (20 us slots).
             If these move, re-pick the windows.
   capture:  1785 px wide chart screenshots (2.1 px/us); the message names
             and the grid are removed, the arrows are redrawn at the
             eventlog times, and the labels, titles and a relative time
             ruler are added
   stamp:    captured 2026-12, INET master (b8ae6be39f + this showcase)

End-to-end delay
~~~~~~~~~~~~~~~~

In this section, we examine how aggregation affects the end-to-end delay of packets.
The length of packet queues in the MAC can significantly affect delay, as packets can
wait in the queue for some time before being sent. If the traffic is greater than the
maximum possible throughput, queues are going to fill up, and the delay increases.
If traffic is less than the maximum possible throughput, queues won't fill up
(no increased delay), but the performance would be less than
the maximum possible. If traffic is the same as the maximum possible throughput,
the performance is optimal, and the delay is minimized. We configured the traffic below this
point, because the beacons make the queue fill up for a short time (see the Configurations section).

Here is the end-to-end delay of received packets in ``host2``'s UDP app:

.. figure:: media/delay8_t.png
   :width: 100%
   :align: center

Without aggregation, delay is the lowest, about 0.07 ms for most packets, because the packets
don't wait in the queue to be part of an aggregate frame. (A packet that arrives during a
beacon transmission waits up to about 1.6 ms; there is no beacon in the time range of the chart.)
With the best effort priority aggregation, the delay is higher: the median delay is about
0.62 ms, compared to 0.07 ms without aggregation. The multiple data points above each other signify the reception
of an aggregate frame, as the packets making up the aggregate frame are sent to the
UDP app at the same time. The earliest packet in the aggregate frame has been in the
transmission queue for the longest, so it has the most delay. In the voice priority
aggregation case, the delay is lower, because the MAC waits less before acquiring the
channel when sending the packets.

Note that the voice priority aggregate frames are
spaced closer to each other horizontally than the best effort ones,
because multiple aggregate frames are sent during a TXOP,
and there is no contention between them. The vertical spacing of the data points
in aggregate frames corresponds to the send interval of the UDP app.

Thus, aggregation actually increases delay while increasing throughput.

Sources: :download:`omnetpp.ini <../omnetpp.ini>`, :download:`AggregationShowcase.ned <../AggregationShowcase.ned>`


Try It Yourself
---------------

If you already have INET and OMNeT++ installed, start the IDE by typing
``omnetpp``, import the INET project into the IDE, then navigate to the
``inet/showcases/wireless/aggregation`` folder in the `Project Explorer`. There, you can view
and edit the showcase files, run simulations, and analyze results.

Otherwise, there is an easy way to install INET and OMNeT++ using `opp_env
<https://omnetpp.org/opp_env>`__, and run the simulation interactively.
Ensure that ``opp_env`` is installed on your system, then execute:

.. code-block:: bash

    $ opp_env run inet-4.8 --init -w inet-workspace --install --build-modes=release --chdir \
       -c 'cd inet-4.8.*/showcases/wireless/aggregation && inet'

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

Use `this <https://github.com/inet-framework/inet-showcases/issues/44>`__ page in the GitHub issue tracker for commenting on this showcase.
