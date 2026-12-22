Easy to Handle Changes
======================

..   1. change or action
     2. phenomenon / effect
     3. solution
     4. example

Some changes in the model don't change fingerprints at all, and are unlikely to cause regressions.
These changes include renaming C++ classes, functions and variables, and extracting methods or classes, refactoring algorithms.

For example, we extracted a part of the ``handleUpperCommand()`` function in the :ned:`Udp` module to a new function:

.. literalinclude:: ../sources/udp-extract-function.patch
   :language: diff
   :start-at: --- a/src/inet/transportlayer/udp/Udp.cc
   :end-before: diff --git a/src/inet/transportlayer/udp/Udp.h

The refactoring doesn't change the fingerprint because the code is functionally the same. It doesn't create any new events or data packets, and it doesn't change timing or anything that the fingerprint calculation takes into account:

.. code-block:: fp

   $ opp_run_fingerprint_tests --ingredients tplx -c '^(Ethernet|Wifi)$'
  [1/4] ▶ inet Testing fingerprint test (2 concurrent)
  [2/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s PASS in 4.507
  [3/4]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s PASS in 17.081
  [4/4] ◉ Tested fingerprint test (2 concurrent): 2 PASS in 17.084
