Renaming a Module Parameter
===========================

.. 1. change or action
   2. phenomenon / effect
   3. solution
   4. example

The renaming of NED parameters can also cause regression; the parameter might be used by derived modules;
a parameter setting in a derived module might not have the effect it had before; forgetting to update ini keys can also cause problems.

The following is a simplistic example for module parameter renaming causing a regression. The :ned:`Router` module sets the :par:`forwarding` parameter to ``true`` which it inherits from :ned:`NetworkLayerNodeBase`. The latter uses the parameter to enable forwarding in its various submodules, such as :ned:`Ipv4` and :ned:`Ipv6`:

.. code-block:: ned
   :emphasize-lines: 4

   module Router extends ApplicationLayerNodeBase
   {
    parameters:
        forwarding = true;

.. code-block:: ned
   :emphasize-lines: 4

   module NetworkLayerNodeBase extends LinkLayerNodeBase
   {
    parameters:
        bool forwarding = default(false);
        bool multicastForwarding = default(false);
        *.forwarding = forwarding;
        *.multicastForwarding = multicastForwarding;

In :ned:`Ipv4NetworkLayer`, we rename the ``forwarding`` parameter to ``unicastForwarding`` to make it similar to ``multicastForwading``:

.. literalinclude:: ../sources/forwarding-rename.patch
   :language: diff
   :start-at: --- a/src/inet/networklayer/ipv4/Ipv4NetworkLayer.ned

The :ned:`Ipv4NetworkLayer` module sets the ``forwarding`` parameters in its :ned:`Ipv4` submodule to the value of ``unicastForwarding``.
Now, the ``forwarding = true`` key in :ned:`Router` doesn't take effect in the router's submodules,
and the router doesn't forward packets. This change causes the fingerprint tests/``tplx`` fingerprint tests to fail:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tplx -c '^Ethernet$'
  [1/3] ▶ inet Testing fingerprint test (1 concurrent)
  [2/3]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s
      FAIL (unexpected) (Fingerprint mismatch) in 1.121
      calculated XXXX-XXXX/tplx (correct XXXX-XXXX/tplx)
  [3/3] ◉ Tested fingerprint test (1 concurrent):
      FAIL (unexpected) (Fingerprint mismatch) in 1.121
      calculated XXXX-XXXX/tplx (correct XXXX-XXXX/tplx)
    tutorials/fingerprint -c Ethernet for 0.2s
        FAIL (unexpected) (Fingerprint mismatch) in 1.121
        calculated XXXX-XXXX/tplx (correct XXXX-XXXX/tplx)

To correct the model, the renaming needs to be followed everywhere. When we change the deep parameter assignment of the ``forwarding`` parameter in :ned:`NetworkLayerNodeBase` to ``unicastForwarding``, the fingerprint test passes:

.. When we rewrite the parameter nesting? in networklayernodebase...

.. **TODO**

.. literalinclude:: ../sources/forwarding-rename-followed.patch
   :language: diff
   :start-at: --- a/src/inet/node/base/NetworkLayerNodeBase.ned

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tplx -c '^Ethernet$'
  [1/3] ▶ inet Testing fingerprint test (1 concurrent)
  [2/3]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s
      PASS in 4.45
  [3/3] ◉ Tested fingerprint test (1 concurrent): PASS in 4.45

This time we don't have to accept the fingerprint changes, because they didn't change.

.. note:: Before trying the following example, reset the model changes of the previous example.

Renaming module parameters can also lead to ERROR in the fingerprint tests. For example, we rename the ``queue`` submodule to ``txQueue`` in :ned:`EthernetInterface`:

.. literalinclude:: ../sources/ethernet-queue-rename.patch
   :language: diff
   :start-at: --- a/src/inet/linklayer/ethernet/basic/EthernetInterface.ned

When run the ``tplx`` fingerprint tests, they result in ERROR:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tplx -c '^Ethernet$'
  [1/3] ▶ inet Testing fingerprint test (1 concurrent)
  [2/3]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s
      ERROR (unexpected) (Calculated fingerprint not found)
      No submodule 'queue' to be connected, at
      src/inet/linklayer/ethernet/basic/EthernetInterface.ned:61
      -- in module (inet::NetworkInterface)
      RegressionTestingTutorialWired.router1.eth[0] (id=46), during network setup,
      <No error message> in 0.923
  [3/3] ◉ Tested fingerprint test (1 concurrent):
      ERROR (unexpected) (Calculated fingerprint not found)
      No submodule 'queue' to be connected, at
      src/inet/linklayer/ethernet/basic/EthernetInterface.ned:61
      -- in module (inet::NetworkInterface)
      RegressionTestingTutorialWired.router1.eth[0] (id=46), during network setup,
      <No error message> in 0.923
    tutorials/fingerprint -c Ethernet for 0.2s
        ERROR (unexpected) (Calculated fingerprint not found)
        No submodule 'queue' to be connected, at
        src/inet/linklayer/ethernet/basic/EthernetInterface.ned:61
        -- in module (inet::NetworkInterface)
        RegressionTestingTutorialWired.router1.eth[0] (id=46), during network
        setup, <No error message> in 0.923

The connections of :ned:`EthernetInterface` still refer to the ``queue`` submodule, so the network cannot be set up. The ERROR line contains the error message of the simulation:

.. code-block:: text

  Error: No submodule 'queue' to be connected, at src/inet/linklayer/ethernet/basic/EthernetInterface.ned:61
  -- in module (inet::NetworkInterface) RegressionTestingTutorialWired.router1.eth[0] (id=46),
  during network setup

.. **TODO** network name!

.. When the model is verified, we can change the ingredients back to ``tplx`` (or some other default), re-run the tests, and accept the new values. This process is described in more detail in the :doc:`accepting` step.

.. ...

.. ha átkapcsolod unicastForwarding = false in Router -> it keeps working

   -> because -> Ipv4RoutingTable has a default for forwarding -> but we set the unicastForwarding

   command lineból is elég
