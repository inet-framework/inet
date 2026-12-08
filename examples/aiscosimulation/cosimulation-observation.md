# Receiver-local co-simulation observations

The `ClosedLoop` fixture has a shore station and two controlled vessels. The
first vessel can receive the shore report. The second uses a high sensitivity
threshold and does not decode it. At the next boundary, the reference peer
changes the first vessel's motion.

```mermaid
sequenceDiagram
    participant S as Shore
    participant V as Vessel 1
    participant C as Coordinator
    participant P as Controller
    S->>V: AIS report
    V->>C: reportReceived
    C->>P: STEP with vessel state and report
    P->>C: MOTION
    C->>V: Install new segment and notify
```

`ClosedLoopKnownPayload` sends the configured Message 16 through the shore
MAC. The peer's REPORT includes the exact logical bits and receive timing.
`ClosedLoopBoundary` aligns the step with the first Message 4 delivery. The
delivery belongs to the following interval. When the aligned boundary is also
the final boundary, it occurs after the coordinator ends the run.

`ClosedLoopOperational` adds a moving source. A received source position
causes the first vessel to turn south. The completed measurement file matches
its first later position admission to a shore delivery, whose speed, course
and position are checked against the new segment. The shore delivery is not a
controller observation because shore is not a controlled receiver.

`ClosedLoopBandPolicy` sends a regional channel command and a later position
on the regional band. The peer receives the physical frequency. A separate
frequency-only fallback report appears in the measurement file and is omitted
from the peer stream.

The motion-only periodic fixture sends a valid first batch followed by a
second batch with a wrong tick, duplicate vessel ID, or overspeed command.
Each run reports the coordinator's rejection and retains one mobility
notification per vessel at the first barrier and zero at the rejected
barrier. The coordinator validates every command before installing any
segment. A closed-loop fixture also points one vessel's reporting module
at a second anchored coordinate system with the same parameters. The
coordinator rejects the mismatch, and a listening socket confirms that no
connection was made. The same fixture completes when the coordinator and
both reporting modules use the alternate coordinate system.

Run the integration cases with the feature-enabled debug library and the
standard INET environment.

```sh
INET_AIS_COSIM_INTEGRATION=1 python3 -m unittest discover -s examples/aiscosimulation -p test_cosimulation.py
```

The tests cover the specified local geometry, deterministic seed and
fixed-step controller. They do not model detailed ship dynamics.
