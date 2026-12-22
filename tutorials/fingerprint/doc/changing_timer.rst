Changing a Timer
================

..   TODO: find a module where we can change the interval of a timer
  e.g. RadioMedium removeNonInterfering...
  to change interval: change maxTransmissionDuration in mediumLimitCache

  TODO: if you filter out this message, recompute fingerprints before changing, do the change and the tests PASS, then accept, etc.

  filter out how ? by message name or by radio medium module

Some changes in a model's timers might break fingerprints, but otherwise wouldn't invalidate the model, such as timers which don't affect the model's behavior.
However, the change in the timers might break the default ingredient fingerprint tests.
In such case, the events or modules that contain the timer need to be filtered:

.. **TODO** we know that it doesnt affect the model

- Before making the change, filter the events or modules which involve the affected timer, and calculate the fingerprints
- Accept the new fingerprint values
- Make the change
- Rerun the fingerprint tests with the same filtering

The tests should pass.

As a simplistic example, we'll change how the ``removeNonInterferingTransmissionsTimer`` is scheduled in ``RadioMedium.cc``.
The timer deletes transmissions that no longer cause any interference (e.g. they have already left the vicinity of network nodes).

We filter the events of the timer, and record the fingerprint in the store. The ``-a`` option passes the filter to the simulation; it must be the last option:

.. code-block:: fp

  $ opp_update_fingerprint_test_results --ingredients tplx -c '^Wifi$' -a --fingerprint-events='"not name=~removeNonInterferingTransmissions"'
  [1/3] ▶ inet Updating update fingerprint (1 concurrent)
  [2/3]   ⏺ Updating fingerprint tutorials/fingerprint -c Wifi for 5s UPDATE (unexpected) in 19.492 XXXX-XXXX/tplx (was XXXX-XXXX)
  [3/3] ◉ Updated update fingerprint (1 concurrent): UPDATE (unexpected) in 19.492 XXXX-XXXX/tplx (was XXXX-XXXX)
    tutorials/fingerprint -c Wifi for 5s UPDATE (unexpected) in 19.492 XXXX-XXXX/tplx (was XXXX-XXXX)

The model did not change, so the new value is correct. The filter changed the set of events that the fingerprint uses.
The store now has the filtered value instead of the original ``tplx`` value.

Now, we change the timer:

.. literalinclude:: ../sources/timer.patch
   :language: diff
   :start-at: --- a/src/inet/physicallayer/wireless/common/medium/RadioMedium.cc

We build INET, and run the fingerprint test with the same filter:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tplx -c '^Wifi$' -a --fingerprint-events='"not name=~removeNonInterferingTransmissions"'
  [1/3] ▶ inet Testing fingerprint test (1 concurrent)
  [2/3]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s PASS in 19.284
  [3/3] ◉ Tested fingerprint test (1 concurrent): PASS in 19.284

The model is verified. Restore the original values of the store with ``git checkout tests/fingerprint/store.json``.
Then record the fingerprints of the changed model without the filter. This process is described in more detail in the :doc:`accepting` step.
