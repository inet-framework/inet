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

With HCF enabled (``qosStation=true`` in the MAC), the aggregation policy
can combine queued packets for a peer that has advertised HT capability.
The aggregated frame must fit the configured size limit.

Run ``AdhocAggregation`` to see the same aggregation policy on a direct link
between two 20 MHz 802.11n hosts. Both hosts use the same
``mgmt.ibssBssid``. Their periodic beacons carry the HT Capabilities element
that enables A-MSDU transmission to the peer. The UDP sink runs on the receiving
wireless host.

The Model
---------

The sender transmits small UDP packets over one 802.11 hop. We compare
the number of packets received, application throughput, and end-to-end
delay with aggregation and voice priority enabled in different configurations.

The Network
~~~~~~~~~~~

The simulation uses the following network, defined in
:download:`AggregationShowcase.ned <../AggregationShowcase.ned>`:

The :ned:`WirelessHost` ``host1`` associates with the :ned:`AccessPoint` ``ap``.
The access point bridges the wireless traffic onto a Gigabit Ethernet link
to the :ned:`StandardHost` ``host2``. The
:ned:`Ipv4NetworkConfigurator` configures addressing on the network.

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
   :end-at: qosStation
   :language: ini

All three configurations use mixed 2.4 GHz 802.11n with the data rate
set to 65 Mbps. The station scans the access point's channel and learns
its HT capabilities during association. UDP traffic starts after the
initial association. The station uses :ned:`QosClassifier` to select an
access category for the packets it hands to HCF.

There are three scenarios, defined in the following configurations,
in a progression to improve throughput:

- ``NoAggregation``: Aggregation is turned off, the MAC sends UDP packets in the best effort access category (no TXOP). This configuration functions as a baseline to compare the effects of aggregation to. We expect that when no aggregation is used, throughput will be low because of the small packets and the large protocol overhead.
- ``Aggregation``: Aggregation is on, and the MAC sends UDP packets in the best effort access category. Throughput is expected to increase substantially.
- ``VoicePriorityAggregation``: Aggregation is on, and the MAC sends UDP packets in the voice access category in a TXOP. The use of TXOP reduces contention periods; throughput is expected to increase even further.

In all cases with aggregation, we use MSDU aggregation.

Each configuration uses a different offered load. The throughput and
delay comparisons reflect the offered load as well as the MAC settings.
The offered load in ``NoAggregation`` is about 2.29 Mbps, which keeps
the sender queue from building up during the run.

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

In ``NoAggregation``, the station sends each UDP packet in its own
802.11 data frame. In ``Aggregation``, queued packets can share one MAC and
PHY header, one channel access, and one ACK. In
``VoicePriorityAggregation``, the station uses the voice access category
and can send multiple frames within one TXOP.

End-to-end delay
~~~~~~~~~~~~~~~~

In this section, we examine how aggregation affects the end-to-end delay of packets.
The MAC queue can add delay when packets arrive faster than the wireless
link serves them. The delay measured at the sink also includes forwarding
through the access point and transmission over Ethernet.

Here is the end-to-end delay of received packets in ``host2``'s UDP app:

.. figure:: media/delay8_t.png
   :width: 100%
   :align: center

Packets from an A-MSDU arrive at the sink close together after deaggregation
at the access point. The packets queued earliest for the same A-MSDU have
waited longer at the station. The voice access category changes how long
the MAC waits for channel access and how much it can send in a TXOP.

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

    $ opp_env run inet-4.6 --init -w inet-workspace --install --build-modes=release --chdir \
       -c 'cd inet-4.6.*/showcases/wireless/aggregation && inet'

This command creates an ``inet-workspace`` directory, installs the appropriate
versions of INET and OMNeT++ within it, and launches the ``inet`` command in the
showcase directory for interactive simulation.

Alternatively, for a more hands-on experience, you can first set up the
workspace and then open an interactive shell:

.. code-block:: bash

    $ opp_env install --init -w inet-workspace --build-modes=release inet-4.6
    $ cd inet-workspace
    $ opp_env shell

Inside the shell, start the IDE by typing ``omnetpp``, import the INET project,
then start exploring.

Discussion
----------

Use `this <https://github.com/inet-framework/inet-showcases/issues/44>`__ page in the GitHub issue tracker for commenting on this showcase.
