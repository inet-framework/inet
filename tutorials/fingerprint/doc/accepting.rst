Accepting Fingerprint Changes
=============================

After you validate a set of changes with the methods of this tutorial, update the stored fingerprints.
The new values are the baseline for later changes. The tests compare new changes against them.

The previous steps changed the store only temporarily: they recorded values with filters or other ingredients, and restored the store with ``git checkout tests/fingerprint/store.json``. Now we record the ``tplx`` values for good.
The store keeps the values for the ``tplx`` ingredients. These ingredients have the right sensitivity to a broad range of changes.
They are suitable for the detection of regressions.

Here, the change is the larger UDP header from the :doc:`packet` step, which changes the fingerprints of both configurations.

First, run the fingerprint tests with the ``tplx`` ingredients:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tplx -c '^(Ethernet|Wifi)$'
  [1/4] ▶ inet Testing fingerprint test (2 concurrent)
  [2/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s FAIL (unexpected) (Fingerprint mismatch) in 4.362 calculated XXXX-XXXX/tplx (correct XXXX-XXXX/tplx)
  [3/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s FAIL (unexpected) (Fingerprint mismatch) in 17.101 calculated XXXX-XXXX/tplx (correct XXXX-XXXX/tplx)
  [4/4] ◉ Tested fingerprint test (2 concurrent): 2 FAIL (unexpected) in 17.105
    tutorials/fingerprint -c Ethernet for 0.2s FAIL (unexpected) (Fingerprint mismatch) in 4.362 calculated XXXX-XXXX/tplx (correct XXXX-XXXX/tplx)
    tutorials/fingerprint -c Wifi for 5s FAIL (unexpected) (Fingerprint mismatch) in 17.101 calculated XXXX-XXXX/tplx (correct XXXX-XXXX/tplx)

The tests fail because the stored values are from before the change.
The model is validated, so the new values are correct. Record them in the store:

.. code-block:: fp

  $ opp_update_fingerprint_test_results --ingredients tplx -c '^(Ethernet|Wifi)$'
  [1/4] ▶ inet Updating update fingerprint (2 concurrent)
  [2/4]   ⏺ Updating fingerprint tutorials/fingerprint -c Ethernet for 0.2s UPDATE (unexpected) in 4.43 XXXX-XXXX/tplx (was XXXX-XXXX)
  [3/4]   ⏺ Updating fingerprint tutorials/fingerprint -c Wifi for 5s UPDATE (unexpected) in 17.477 XXXX-XXXX/tplx (was XXXX-XXXX)
  [4/4] ◉ Updated update fingerprint (2 concurrent): 2 UPDATE (unexpected) in 17.48
    tutorials/fingerprint -c Ethernet for 0.2s UPDATE (unexpected) in 4.43 XXXX-XXXX/tplx (was XXXX-XXXX)
    tutorials/fingerprint -c Wifi for 5s UPDATE (unexpected) in 17.477 XXXX-XXXX/tplx (was XXXX-XXXX)

The command changes the file ``tests/fingerprint/store.json``.
Use ``git diff tests/fingerprint/store.json`` to see the new values.

Run the tests again to check that the fingerprints are stable. Sometimes each run gives different values.
For example, this happens when the simulation trajectory depends on the memory layout.
Iteration on a ``std::map`` of object pointers can cause this.

When we run the tests again, they pass:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tplx -c '^(Ethernet|Wifi)$'
  [1/4] ▶ inet Testing fingerprint test (2 concurrent)
  [2/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s PASS in 4.505
  [3/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s PASS in 17.807
  [4/4] ◉ Tested fingerprint test (2 concurrent): 2 PASS in 17.811

If the fingerprints are not stable, something is wrong with the model.
