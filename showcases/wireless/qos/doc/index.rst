IEEE 802.11 Quality of Service
==============================

Goals
-----

IEEE 802.11 Quality of Service (QoS) is a feature designed to improve the
performance of delay-sensitive applications, such as voice, streaming
multimedia, and online gaming, by allowing packets to belong to different
traffic classes with different transmit priorities. Packets with higher
priorities are statistically more likely to be transmitted before lower-priority
ones, resulting in lower delay and jitter for delay-sensitive applications.

This showcase demonstrates the use of QoS in INET's 802.11 MAC model.

| Verified with INET version: ``4.6``
| Source files location: `inet/showcases/wireless/qos <https://github.com/inet-framework/inet/tree/master/showcases/wireless/qos>`__

About 802.11 QoS
----------------

When QoS is enabled in 802.11, the MAC uses a technique called `enhanced distributed channel access` (EDCA)
to provide different treatment to various packet classes. EDCA is part of the hybrid coordination function (HCF).
In EDCA, packets are classified into four access categories, each category having a different
priority. The categories from lowest to highest priority are the following:

- Background
- Best effort
- Video
- Voice

Each access category has its own packet queue. Higher priority packets have a
higher chance of being sent than lower priority ones because the MAC waits
less before sending the higher priority packets, i.e. the contention backoff duration is lower.
Also, the higher priority packets have a shorter contention window,
and longer transmit opportunity (TXOP) duration.

802.11 QoS in INET
------------------

In INET, the 802.11 QoS features can be enabled by setting the :par:`qosStation`
parameter to ``true`` in :ned:`Ieee80211Mac`. When this parameter is set to ``true``,
the MAC uses the :ned:`Hcf` submodule instead of :ned:`Dcf`.

Also, a classifier module is required to sort packets into access categories.
The classifier is an optional submodule of :ned:`Ieee80211Interface`.
The example simulation uses the :ned:`QosClassifier` module type,
which classifies packets according to their source and destination ports.
The port-to-access category mapping is defined by the classifier's parameters.
By default, the mapping is the following (port numbers apply to both UDP and TCP):

- port 21: background
- port 80: best effort
- port 4000: video
- port 5000: voice

If either a packet's source or destination port matches one of the above ports,
the packet is classified into the corresponding category.
(To be pedantic, :ned:`QosClassifier` actually assigns a 0..7 user priority (UP) value
to packets, which the MAC will further map to one of the four access category (AC),
using a straightforward hardcoded mapping. UP is a purely technical detail that
can be completely ignored for the purposes of our study.)

.. note:: QoS needs to be enabled in all devices that partake in the communication, because
          otherwise some of them wouldn't be able to make sense of some of the features that the
          :ned:`Hcf` might use, such as block acknowledgment requests, aggregate frames, etc.

The Model
---------

The showcase contains an example simulation featuring a wireless network,
with two hosts communicating through an access point. One of the hosts
sends data to the other via UDP, using four UDP streams, each
corresponding to an access category. We'll run the simulation with
QoS disabled, then with QoS enabled.
Traffic is configured with realistic bitrates, i.e. high background and best effort,
lower video, and even lower voice traffic.

After running the simulations, we analyze the results. We take a look at the following metrics:

- End-to-end delay
- Instantaneous packet delay variation: the difference between the end-to-end delay of consecutive packets; effectively jitter
- Application level throughput

These metrics for each access category can be analyzed and compared, examining how QoS affects them.

It is expected that there will be no difference between the access categories in the non-QoS case
because the MAC doesn't differentiate between the categories. In the QoS case, there should be less delay and higher
throughput for the higher priority packets.

The Configuration
~~~~~~~~~~~~~~~~~

The example simulation uses the following network:

.. figure:: media/network4.png
   :width: 80%
   :align: center

It contains two :ned:`WirelessHost`'s named ``client`` and ``server``,
and an :ned:`AccessPoint`.

There are two configurations in omnetpp.ini: ``NonQos`` and ``Qos``.

The physical layer and traffic settings are specified in the ``NonQos`` configuration.
The hosts are configured to use a PHY data rate of 54 Mbps.
The client host is configured to send UDP packets to the server host.
Each UDP application sends packets to a different UDP port, corresponding to the access categories.
Here is the port configuration in :download:`omnetpp.ini <../omnetpp.ini>`:

.. literalinclude:: ../omnetpp.ini
   :start-at: client.numApps = 4
   :end-at: client.app[3].packetName
   :language: ini

The server hosts have four :ned:`UdpSink` applications, which receive the packets
on the different ports:

.. literalinclude:: ../omnetpp.ini
   :start-at: server.numApps
   :end-at: app[3]
   :language: ini

The traffic configuration is the following:

.. literalinclude:: ../omnetpp.ini
   :start-at: background -
   :end-at: client.app[3].sendInterval =
   :language: ini

The ``Qos`` configuration extends the ``NonQos`` configuration. It enables QoS,
and sets the classifier type:

.. literalinclude:: ../omnetpp.ini
   :start-at: Config Qos
   :end-at: QosClassifier
   :language: ini

Results
-------

We'll look at three measures one by one: end-to-end delay, jitter, and throughput.

End-to-End Delay
~~~~~~~~~~~~~~~~

Here is the plot of the end-to-end delay of received packets in the non-QoS case:

.. figure:: media/delay_nonqos.png
   :width: 90%
   :align: center

The end-to-end delay vector data points for the four access
categories run together because the MAC treats all packets the same (there is one
packet queue).

The curve is straight and steep at the beginning, due to the queue being filled up.
When it is already filled up, the delay starts to fluctuate. The UDP applications
generate more traffic than the channel can carry, thus the queue stays filled up,
and packets are dropped. Note that dropped packets are not indicated on the charts,
as we're plotting UDP packets received by ``server``.

.. figure:: media/delay_qos.png
   :width: 90%
   :align: center

In the QoS case, as expected, the higher priority access categories (video, voice) have lower
delay, because they are often sent before the lower priority ones (they are more likely to be
sent first.)

The best effort category is prioritized over the background priority; the best effort has lower delay.
At around 1.3 seconds, the best effort queue runs out of the earliest packets, and the delay starts to
fluctuate. The same thing happens to the background queue at around 1.9 seconds.
It takes more time for the background priority curve to start to fluctuate because the background frames
are sent more sporadically, so that it takes more time for the early packets in the queue to be sent.

The average end-to-end delay for the different access categories are summarized in the following table (approximately):

.. table:: Average end-to-end delay

   +-------------+------------+-----------+
   |             | non-Qos    | QoS       |
   +=============+============+===========+
   | background  | 153 ms     | 716 ms    |
   +-------------+------------+-----------+
   | best effort | 153 ms     | 361 ms    |
   +-------------+------------+-----------+
   | video       | 153 ms     | 1.4 ms    |
   +-------------+------------+-----------+
   | voice       | 152 ms     | 0.8 ms    |
   +-------------+------------+-----------+

In the QoS case, the video and voice priority delay is markedly improved compared to the non-QoS case.
On the other hand, the background and best effort delay increased substantially.

Jitter
~~~~~~

Let's take a look at jitter:

.. figure:: media/jitter_nonqos.png
   :width: 90%

In the non-QoS case, all four traffic categories share the same queue and delay curve,
so their jitter data points are centered around zero with the same pattern. Sparser
categories such as voice show wider consecutive delay differences because fewer packets
are received and successive packets arrive farther apart in time along the fluctuating
delay curve.

.. figure:: media/jitter_qos.png
   :width: 90%

In the QoS case, the jitter is lower for the video
and voice categories (lowest for voice), and higher for background and best effort.
Also, the background and best effort data points are more scattered than the higher
priority ones. After 6 seconds, when traffic generation stops and the remaining queued
background and best effort packets drain without high-priority contention, their delay
drops sharply, producing negative delay-variation points until the last packets arrive
around 6.2 seconds.

Here are the jitter charts on the same scale (slightly zoomed in):

.. figure:: media/jitter.png
   :width: 100%

The following table summarizes the average jitter (mean absolute instantaneous packet
delay variation) for the different access categories (approximately):

.. table:: Average jitter

   +-------------+------------+-----------+
   |             | non-Qos    | QoS       |
   +=============+============+===========+
   | background  | 0.79 ms    | 9.1 ms    |
   +-------------+------------+-----------+
   | best effort | 0.68 ms    | 1.9 ms    |
   +-------------+------------+-----------+
   | video       | 1.7 ms     | 0.60 ms   |
   +-------------+------------+-----------+
   | voice       | 6.6 ms     | 0.44 ms   |
   +-------------+------------+-----------+

As with the delay, the jitter is improved in the QoS case for video and voice, and worse
for background and best effort.

Let us spend a minute on explaining an artifact in the QoS jitter plot, namely
some data points forming a horizontal line. Here is a relevant part of the plot, zoomed in:

 .. figure:: media/jitter_qos_zoomed.png
    :width: 100%

Some jitter data points of video form a horizontal line at about -0.82 ms. The video
access category has a transmit opportunity (TXOP) limit of 3.008 ms, so when more than one
video packet is waiting in the queue, the client, and then the access point, send them
back to back in one TXOP.
Such a packet arrives about 0.18 ms after the previous one: the time of one data frame,
two short interframe spaces (SIFS) and an acknowledgement (ACK). The two packets were
generated about 1 ms apart, so their end-to-end delays differ by about
0.18 ms - 1 ms = -0.82 ms.

There is no horizontal line for best effort and background. Their TXOP limit is 0, so
each of their frames gets channel access separately, after a random backoff, and the time
between two consecutive arrivals varies.

There is no horizontal line for voice, because voice packets are generated infrequently
(every 10 ms) and have the highest priority, so each voice packet is transmitted before
the next one is generated.

Throughput
~~~~~~~~~~

Let's see the throughput:

.. figure:: media/throughput_nonqos_.png
   :width: 80%
   :align: center

.. figure:: media/throughput_qos_.png
   :width: 80%
   :align: center

In the non-QoS case, the throughput for the four applications is more or less proportional
to their generated traffic (more for background and best effort, less for video
and even less for voice). However, none of the access categories can send data at the rate
the application is generating it because all four categories have the same chance for gaining access to the channel,
and the channel is saturated.

In the QoS case, throughput for the video and voice categories can reach their nominal bitrate.
The throughput for the background and best effort categories is lower while the high priority
ones have data to send, and increases sharply when the high priority traffic stops (there are still
some packets left in the background and best effort queues).

The bitrate of video and voice is lower than the others, but the others generate enough traffic
to saturate the channel on their own. Thus the video and voice categories need QoS to
sustain nominal throughput.

Sources: :download:`omnetpp.ini <../omnetpp.ini>`, :download:`QosShowcase.ned <../QosShowcase.ned>`


Try It Yourself
---------------

If you already have INET and OMNeT++ installed, start the IDE by typing
``omnetpp``, import the INET project into the IDE, then navigate to the
``inet/showcases/wireless/qos`` folder in the `Project Explorer`. There, you can view
and edit the showcase files, run simulations, and analyze results.

Otherwise, there is an easy way to install INET and OMNeT++ using `opp_env
<https://omnetpp.org/opp_env>`__, and run the simulation interactively.
Ensure that ``opp_env`` is installed on your system, then execute:

.. code-block:: bash

    $ opp_env run inet-4.6 --init -w inet-workspace --install --build-modes=release --chdir \
       -c 'cd inet-4.6.*/showcases/wireless/qos && inet'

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

Use `this <https://github.com/inet-framework/inet-showcases/issues/42>`__ page in the GitHub issue tracker for commenting on this showcase.
