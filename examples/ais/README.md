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

## A Coruña chart

`ChartedMixedFleet` places the three vessel profiles offshore from A Coruña
and the receiving station on land. It uses the bundled maritime chart, WGS84
coordinates and a UTC clock starting at 08:00 on June 14, 2026. Run from this
directory:

```sh
inet -u Qtenv -i ../mobility/maritime/images -c ChartedMixedFleet
inet -u Cmdenv -c ChartedMixedFleet
```

Zoom out in Qtenv to see the chart, vessels, and UTC clock together. The chart
loads offline. See the [maritime mobility example](../mobility/maritime/README.md)
for chart provenance, attribution and regeneration.

The [verification results](../../doc/project/evidence/model/ais/results.md#harbor-comparison) give the seed, measurement window and hidden-terminal control.
