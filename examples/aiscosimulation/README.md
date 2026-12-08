# Maritime co-simulation

The optional `AisCoSimulation` feature runs a fixed-step controller over a
local TCP connection. The reference launcher starts the controller and INET,
checks the final exchange, and retains the process output in the chosen
directory.

On Linux, enable the feature with `opp_featuretool enable -f AisCoSimulation`
and rebuild INET in debug mode. Source the OMNeT++ and INET environments and
run the following commands from this example directory. Choose new output
paths for each run.

```sh
python3 run_cosimulation.py --config MotionOnly --seed 0 --output-dir motion-output
python3 run_cosimulation.py --config ClosedLoopOperational --seed 0 --output-dir record-output --record session.jsonl
python3 run_cosimulation.py --config ClosedLoopOperational --seed 0 --output-dir replay-output --replay session.jsonl
python3 run_cosimulation.py --compare record-output replay-output
```

Coordinates use the scene's anchored tangent plane. A controlled vessel keeps
its configured velocity until the first barrier. At each subsequent barrier,
the controller receives the endpoint state and the preceding interval's
receiver-local reports, then supplies one velocity and grid heading per
vessel. Grid heading is clockwise from the scene's north axis. Body heading and
velocity can differ.

The reference wire uses ASCII lines with tab-separated fields and LF endings.
`HELLO` carries version, time scale, step length, step count, anchor and
initial state count. `STATE` carries vessel identity, MMSI, position, velocity
and grid heading. `READY` acknowledges the initial state. `STEP` and
`FINISH` carry the boundary index, raw tick and counts of following states and
reports. A `REPORT` carries receiver identity, delivery and arrival ticks,
physical frequency and logical AIS bits. A `MOTION` response contains one
`MOVE` per controlled identity. `FINISHED` acknowledges the final tick.
The [implementation plan](../../plan/pending/ais-external-research-interfaces.md#c14--add-bounded-fixed-step-maritime-controller-exchange)
defines field limits and numeric grammar.

Recording and replay use the `ClosedLoopOperational` fixture. Replay checks the
launched build and fixture hashes. Keep the same installed OMNeT++ libraries,
NED dependency tree, feature configuration and launch environment. Compare the
two accepted output directories after both runs succeed.

Each launch retains stdout, stderr and the complete wire exchanges in the
output directory. Operational record and replay also retain the original
observation file and its normalized CSV export. The recorder publishes the
session transcript after both processes reach the final tick, the observer
confirms completion, and the export succeeds. Comparison checks each
export against its own observations before comparing the two runs. It
permits different run IDs and original source locations.

```mermaid
sequenceDiagram
    participant I as INET
    participant P as Controller
    I->>P: HELLO and initial STATE records
    P-->>I: READY
    I->>P: STEP, STATE records, receiver-local REPORT records
    P-->>I: MOTION with one MOVE per vessel
    Note over I: Validate the whole batch before installing segments
    I->>P: FINISH with final states and reports
    P-->>I: FINISHED
```

An external peer can listen on an IPv4 loopback port and supply that port
with `--*.coordinator.peerPort=<port>` when running INET. Read each full
declared batch before replying. See [reference_peer.py](reference_peer.py)
for an example of a policy driven by reports from each vessel's own receiver.

Run the Python tests with `python3 -m unittest discover -s . -p test_cosimulation.py`.
Set `INET_AIS_COSIM_INTEGRATION=1` to include tests that launch the feature-enabled
INET debug build and the external peer.
