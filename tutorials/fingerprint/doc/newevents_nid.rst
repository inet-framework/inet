Adding New Events - Part 2
==========================

.. Using an Alternative Fingerprint Calculator

When a change introduces new events to the simulation and breaks fingerprints, one option is to use an alternative fingerprint calculator instead of the default one.
INET's fingerprint calculator (:cpp:`inet::FingerprintCalculator`) extends the default calculator and adds new ingredients that can be used alongside the default ones.
This calculator can be used to take into account only the communication between the network nodes when calculating fingerprints.
Thus, protocol implementation details and events inside network nodes don't affect the fingerprints,
only the data of the packets sent between network nodes.

The fingerprint calculator has four new ingredients available:

- ``N``: Network node path in the module hierarchy
- ``I``: Network interface path in the module hierarchy; the superset of ``N``
- ``D``: Packet data
- ``~``: Filter events to network communication

.. note:: Both ``d`` and ``D`` are packet data ingredients; ``d`` includes the C++ packet data representation and meta-infos such as annotations, tags, and flags; ``D`` includes only the packet data in network byte order, as seen on the network.

To use the new ingredients, add the following line to the ``General`` configuration:

.. literalinclude:: ../omnetpp.ini
   :start-at: fingerprintcalculator-class
   :end-at: fingerprintcalculator-class
   :language: ini

Now, the new and the default ingredients can be mixed.

The ``~`` ingredient toggles filtering of events to those that are messages between two different network nodes, effectively limiting the set of events taking part in fingerprint calculation to network communication. Note that this behavior affects the default ingredients as well.

.. note:: If the ingredients contain only D (and not t), the fingerprints are defined/affected only by the order of the packets (and the data they contain), the timings are irrelevant.

To filter out the effects of newly added events, run fingerprints with ingredients that only take into account network communication (e.g. ~tID).

.. workflow: when deciding which fingerprint to use, a general rule of thumb is that, you should use the most sensitive fingerprint that you think will not change because of the updated model. i.e. it is not sensitive to the model change but sensitive to everything else. Should this go into the general section?

.. Note:: When deciding which fingerprint ingredients to use, a general rule of thumb is that you should use the most sensitive fingerprint that you think will not change because of the updated model, i.e. it is not sensitive to the model change but sensitive to everything else. In this step, we chose ``~tID``: this only takes into account messages between different network nodes; it uses the time, the interface full path, and the data in network byte order to calculate the fingerprints.

Here is the workflow:

- Before making the change in the model, run the fingerprint with ``~tID`` ingredients only
- Make the changes in the model
- Run the simulations again with the same ingredients

If fingerprint tests pass, there was no change in the communication between network nodes,
and the model can be assumed to be correct with respect to the data of the exchanged packets staying the same.

As a simplistic example, we will make the same change to the :ned:`Udp` module as in the previous step.
We will use only network communication ingredients to calculate fingerprints and verify the model.

We record the fingerprints with the ``~tID`` ingredients in the store:

.. code-block:: fp

  $ opp_update_fingerprint_test_results --ingredients '~tID' --no-stored-only -c '^(Ethernet|Wifi)$'
  [1/4] ▶ inet Updating update fingerprint (2 concurrent)
  [2/4]   ⏺ Updating fingerprint tutorials/fingerprint -c Ethernet for 0.2s INSERT (unexpected) in 5.232 XXXX-XXXX/~tID
  [3/4]   ⏺ Updating fingerprint tutorials/fingerprint -c Wifi for 5s INSERT (unexpected) in 17.74 XXXX-XXXX/~tID
  [4/4] ◉ Updated update fingerprint (2 concurrent): 2 INSERT (unexpected) in 17.744
    tutorials/fingerprint -c Ethernet for 0.2s INSERT (unexpected) in 5.232 XXXX-XXXX/~tID
    tutorials/fingerprint -c Wifi for 5s INSERT (unexpected) in 17.74 XXXX-XXXX/~tID

There was no change in the model, so the new values are correct.
The store had no ``~tID`` values for these configurations. The ``--no-stored-only`` option makes the update command add them. Without it, the update command changes only the values that the store already has.

We make the change:

.. literalinclude:: ../sources/udp-self-message.patch
   :language: diff
   :start-at: --- a/src/inet/transportlayer/udp/Udp.cc
   :end-before: diff --git a/src/inet/transportlayer/udp/Udp.h

We build INET, and run the fingerprint tests with the ``~tID`` ingredients:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients '~tID' -c '^(Ethernet|Wifi)$'
  [1/4] ▶ inet Testing fingerprint test (2 concurrent)
  [2/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s PASS in 5.06
  [3/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s PASS in 17.681
  [4/4] ◉ Tested fingerprint test (2 concurrent): 2 PASS in 17.684

After making the change, the fingerprints match, thus the model can be assumed correct.

.. pittfalls

It might turn out that the selected fingerprint ingredients are too sensitive. For example, the ``~tID`` ingredients take into account the interfaces between which the packets pass. If due to the model change, a packet uses another interface of a host with multiple interfaces, but the data and the source and destination hosts stay the same, the model might be valid, but the fingerprint tests don't pass. Using ``~tND`` instead would not be sensitive to the interfaces, and the tests would pass.

When the model is verified, restore the store with ``git checkout tests/fingerprint/store.json``, and run the update command with the ``tplx`` ingredients to record the new values in the store. This process is described in more detail in the :doc:`accepting` step.