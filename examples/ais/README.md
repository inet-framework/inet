# Maritime AIS examples

From this directory, run `inet -u Cmdenv -c MixedFleet` with the INET
environment loaded.

For moving vessels, see the [AIS vessel mobility showcase](../../showcases/ais/vesselmobility/doc/index.rst).

`MixedFleet` places Class A, Class B SO and Class B CS vessels near a shore station. Each vessel has two receive channels and a shared transmitter. The first minute is receive-only for vessels.

`ShoreControl` sends a Message 16 position-rate assignment followed by a regional Message 22. The command payloads in the configuration are logical AIS bytes. The base station adds the link framing when it transmits.

`CongestedHarbor` places ships on opposite sides of the base station and offers two fleet sizes. Inspect radio reception and AIS report signals to compare the two runs. Propagation and interference follow the scalar radio model.

Qtenv projects the simulated positions into the harbor rectangle and uses the
shared maritime icons for vessels and the shore station. The congested harbor
uses a wider view because its vessels are farther from shore.

The [verification results](../../doc/project/evidence/model/ais/results.md#harbor-comparison) give the seed, measurement window and hidden-terminal control.
