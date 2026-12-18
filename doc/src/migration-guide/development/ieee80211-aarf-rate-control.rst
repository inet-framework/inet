Migrating AARF Rate Control
~~~~~~~~~~~~~~~~~~~~~~~~~~~

``AarfRateControl`` now follows the packet-timer and recovery transitions in
INRIA RR-5208, Appendix A. Remove assignments to its former ``interval`` parameter
and configure the packet timer through the parameters declared in
:ned:`AarfRateControl`. Choose the packet threshold for the experiment's
intended probing policy.

Ordinary fallback uses each packet's MAC retry count. Recovery persists through
failed attempts until success, and a failed probe adapts both the success threshold
and packet timeout. Probes are driven by packet feedback. Revalidate existing
studies because these corrections change rate trajectories and simulation results.

Subclasses that used the former elapsed-time helpers or the receiver-wide failure
counter must adapt to the packet-feedback state machine.
