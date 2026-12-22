Adding New Events - Part 1
==========================

..  1. change or action
  2. phenomenon / effect
  3. solution
  4. example

Some changes in the model can add new events to the simulation. These events inevitably change the default fingerprints, but they don't necessarily invalidate the model. One option is to filter out the modules in which the new events take place, so they are not included in the fingerprint calculation. Taking into account the rest of the modules might show that the simulation trajectory, in fact, stayed the same.

To filter out modules, pass the ``--fingerprint-modules`` command-line option to the simulation with the ``-a`` option, e.g.:

.. code-block:: bash

   $ opp_run_fingerprint_tests --ingredients tplx -c '^Wifi$' -a --fingerprint-modules='"not fullPath=~**.wlan[*].mac.**"'

As a simplistic example, we will make changes to the Udp module's code; the changes add new events but don't alter the module's behavior. However, the fingerprints will change; we will filter out the Udp module from the fingerprint calculation to verify the model. Here is the workflow:

We run the simulations without taking the Udp module into account (the order of the quotes is important), and record the fingerprints in the store:

.. code-block:: fp

  $ opp_update_fingerprint_test_results --ingredients tplx -c '^(Ethernet|Wifi)$' -a --fingerprint-modules='"not fullPath=~**.udp"'
  [1/4] ▶ inet Updating update fingerprint (2 concurrent)
  [2/4]   ⏺ Updating fingerprint tutorials/fingerprint -c Ethernet for 0.2s UPDATE (unexpected) in 34.193 XXXX-XXXX/tplx (was XXXX-XXXX)
  [3/4]   ⏺ Updating fingerprint tutorials/fingerprint -c Wifi for 5s UPDATE (unexpected) in 2:27.365 XXXX-XXXX/tplx (was XXXX-XXXX)
  [4/4] ◉ Updated update fingerprint (2 concurrent): 2 UPDATE (unexpected) in 2:27.368
    tutorials/fingerprint -c Ethernet for 0.2s UPDATE (unexpected) in 34.193 XXXX-XXXX/tplx (was XXXX-XXXX)
    tutorials/fingerprint -c Wifi for 5s UPDATE (unexpected) in 2:27.365 XXXX-XXXX/tplx (was XXXX-XXXX)

There was no change in the model, so the new values are correct.
The store now has the filtered values instead of the original ``tplx`` values.

Then we add a line to one of the functions in :cpp:`Udp.cc` which schedules a self-message;
we also add a ``handleSelfMessage()`` function which just deletes the message when it's received:

.. literalinclude:: ../sources/udp-self-message.patch
   :language: diff
   :start-at: --- a/src/inet/transportlayer/udp/Udp.cc
   :end-before: diff --git a/src/inet/transportlayer/udp/Udp.h

We build INET, and run the fingerprint tests again without the Udp module:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tplx -c '^(Ethernet|Wifi)$' -a --fingerprint-modules='"not fullPath=~**.udp"'
  [1/4] ▶ inet Testing fingerprint test (2 concurrent)
  [2/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s PASS in 35.292
  [3/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s PASS in 2:33.241
  [4/4] ◉ Tested fingerprint test (2 concurrent): 2 PASS in 2:33.244

The fingerprints match; the model is verified.

Restore the original values of the store with ``git checkout tests/fingerprint/store.json``. Then run the update command to record new values, if the model change needs them. This process is described in more detail in the :doc:`accepting` step.

Another option for dealing with the effect of new events is to filter out only the new event
from the fingerprint calculation. This approach is beneficial because alternate fingerprints
with different ingredients are not needed. If only the new event is filtered out, the fingerprints should stay the same.

As a simplistic example, we'll make the same change to the Udp module as before.
We run the fingerprint tests with the stored ``tplx`` values.
We filter out the new self-message by its id:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tplx -c '^(Ethernet|Wifi)$' -a --fingerprint-events='"not kind=~42"'
  [1/4] ▶ inet Testing fingerprint test (2 concurrent)
  [2/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s PASS in 5.031
  [3/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s PASS in 19.751
  [4/4] ◉ Tested fingerprint test (2 concurrent): 2 PASS in 19.755

The fingerprints match, and the model is verified.

.. .. note:: As a rule of thumb, it is best to filter out the most specific part of the model possible.

.. .. note:: As a rule of thumb, it is best to filter out specifically the part of the model affected by the change

.. .. note:: As a rule of thumb, it is best to filter out only the specific part of the model affected by the change. The more specific the filtering, the better. The example above illustrates this well; we filtered out only the new event, and thus there was no need for alternate fingerprints. TODO explain this better

.. note:: As a rule of thumb, it is best to filter out specifically those aspects of the simulation which were affected by the change. The more specific the filtering, the better; if you filter specifically, the fingerprints will retain their sensitivity to a broad range of changes, but won't be sensitive to that specific change.

.. so why is this?

  **because if you filter specifically, then the fingerprints will retain their broad sensitivity, but won't be sensitive
  to the specific change**

  what I wanna say is

  - when filtering out something, the best is to filter out very specifically the part of the model that the change affects
  - the more specifically one can filter that, the better
  - because then, only that aspect is filtered, and everything else is not
  - like in the case of the example above...we only filtered out the event that we added. Don't need new fingerprints.