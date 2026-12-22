Renaming a Submodule
====================

Renaming submodules can cause the fingerprints to change, because the default ingredients (``tplx``) contain the full module path, thus the submodule name as well. Renaming submodules can cause regression in some cases, e.g. when functionality depends on submodule names (e.g. submodules referring to each other).

To go around the problem of fingerprints failing due to renaming, the fingerprints need to be calculated without the full path:

- Before making the change, run the simulations without the full path ingredient
- Note the new fingerprints; they are correct because the model didn't change
- Perform renaming
- Run the simulations again with the new fingerprints; the new fingerprints are not sensitive to changes in submodule names

.. note:: The ``tlx`` ingredients are the ``tplx`` ingredients without the ``p``. The store has no ``tlx`` values for the tutorial. The ``--no-stored-only`` option of the update command adds them.

Here is the workflow demonstrated using a simplistic example:

We record the fingerprints with the ``tlx`` ingredients in the store:

.. code-block:: fp

  $ opp_update_fingerprint_test_results --ingredients tlx --no-stored-only -c '^(Ethernet|Wifi)$'
  [1/4] ▶ inet Updating update fingerprint (2 concurrent)
  [2/4]   ⏺ Updating fingerprint tutorials/fingerprint -c Ethernet for 0.2s INSERT (unexpected) in 4.267 XXXX-XXXX/tlx
  [3/4]   ⏺ Updating fingerprint tutorials/fingerprint -c Wifi for 5s INSERT (unexpected) in 16.803 XXXX-XXXX/tlx
  [4/4] ◉ Updated update fingerprint (2 concurrent): 2 INSERT (unexpected) in 16.806
    tutorials/fingerprint -c Ethernet for 0.2s INSERT (unexpected) in 4.267 XXXX-XXXX/tlx
    tutorials/fingerprint -c Wifi for 5s INSERT (unexpected) in 16.803 XXXX-XXXX/tlx

There was no change in the model, so the new values are correct.

.. **TODO** show that if we run the tests again they pass -> just for now, not needed later

When we run the fingerprint tests with the ``tlx`` ingredients, they pass:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tlx -c '^(Ethernet|Wifi)$'
  [1/4] ▶ inet Testing fingerprint test (2 concurrent)
  [2/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s PASS in 4.388
  [3/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s PASS in 16.911
  [4/4] ◉ Tested fingerprint test (2 concurrent): 2 PASS in 16.914

As a simplisic example, we rename the ``eth`` module vector to ``ethernetInterface`` in :ned:`LinkLayerNodeBase`. This change affects all host-types such as :ned:`StandardHost` and :ned:`AdhocHost` since they are derived modules:

.. literalinclude:: ../sources/eth-rename.patch
   :language: diff
   :start-at: --- a/src/inet/node/base/LinkLayerNodeBase.ned

We build INET, and run the fingerprint tests again:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tlx -c '^(Ethernet|Wifi)$'
  [1/4] ▶ inet Testing fingerprint test (2 concurrent)
  [2/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s PASS in 4.399
  [3/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s PASS in 16.86
  [4/4] ◉ Tested fingerprint test (2 concurrent): 2 PASS in 16.864

As expected, the fingerprints didn't change, so we can assume the model is correct.

.. TODO: change to tplx, rerun, and accept (show all steps)

Now, we can restore the store with ``git checkout tests/fingerprint/store.json``, and run the update command with the ``tplx`` ingredients to record the new values in the store (described in more detail in the :doc:`accepting` step).

.. **TODO** or show it here as well

However/In other cases, renaming submodules can lead to ERROR in the fingerprint tests, e.g. when modules cross-reference each other and look for other modules by name. Also, renaming can lead to FAILED fingerprint tests, because there might be no check in the model on cross-referencing module names.

.. **TODO** before doing the example, reset the previous change

.. .. note:: Before trying the following example, reset the previous change in the model.

.. note:: Before trying the following example, reset the model changes of the previous example.

.. **TODO**: show an example for FAIL and ERROR

Here is an example change which results in ERROR in the tests:

In :ned:`Ipv4NetworkLayer`, we rename the ``routingTable`` submodule to ``ipv4RoutingTable``:

.. literalinclude:: ../sources/routing-table-rename.patch
   :language: diff
   :start-at: --- a/src/inet/networklayer/ipv4/Ipv4NetworkLayer.ned

We run the fingerprint test of the ``Wifi`` configuration:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tplx -c '^Wifi$'
  [1/3] ▶ inet Testing fingerprint test (1 concurrent)
  [2/3]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s
      ERROR (unexpected) (Calculated fingerprint not found)
      Module not found on path
      'RegressionTestingTutorialWireless.host1.ipv4.routingTable'
      defined by par
      'RegressionTestingTutorialWireless.host1.ipv4.configurator.routingTableModule'
      -- in module (inet::Ipv4NodeConfigurator)
      RegressionTestingTutorialWireless.host1.ipv4.configurator (id=93),
      during network initialization, <No error message> in 0.975
  [3/3] ◉ Tested fingerprint test (1 concurrent):
      ERROR (unexpected) (Calculated fingerprint not found)
      Module not found on path
      'RegressionTestingTutorialWireless.host1.ipv4.routingTable'
      defined by par
      'RegressionTestingTutorialWireless.host1.ipv4.configurator.routingTableModule'
      -- in module (inet::Ipv4NodeConfigurator)
      RegressionTestingTutorialWireless.host1.ipv4.configurator (id=93),
      during network initialization, <No error message> in 0.975
    tutorials/fingerprint -c Wifi for 5s
        ERROR (unexpected) (Calculated fingerprint not found)
        Module not found on path
        'RegressionTestingTutorialWireless.host1.ipv4.routingTable'
        defined by par
        'RegressionTestingTutorialWireless.host1.ipv4.configurator.routingTableModule'
        -- in module (inet::Ipv4NodeConfigurator)
        RegressionTestingTutorialWireless.host1.ipv4.configurator (id=93),
        during network initialization, <No error message> in 0.975

The simulation finished with an error, because the :ned:`Ipv4NetworkConfigurator` module was looking for the routing table module by the original name, and couldn't find it.

The simulation gives the following error message:

.. code-block:: text

  Error: Module not found on path 'RegressionTestingTutorialWireless.host1.ipv4.routingTable'
  defined by par 'RegressionTestingTutorialWireless.host1.ipv4.configurator.routingTableModule'
  -- in module (inet::Ipv4NodeConfigurator) RegressionTestingTutorialWireless.host1.ipv4.configurator
  (id=93), during network initialization

.. **TODO** example for FAILED -> later

.. When the model is validated, we can change the ingredients back to ``tplx`` (or some other default), re-run the tests, and accept the new values. This process is described in more detail in the :doc:`accepting` step.
