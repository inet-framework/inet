# Maritime AIS examples

From this directory, run `inet -u Cmdenv -c MixedFleet` with the INET
environment loaded.

For moving vessels, see the [AIS vessel mobility showcase](../../showcases/ais/vesselmobility/doc/index.rst).

`MixedFleet` places Class A, Class B SO and Class B CS vessels near a shore station. Each vessel has two receive channels and a shared transmitter. The first minute is receive-only for vessels.

`ShoreControl` sends a Message 16 position-rate assignment followed by a regional Message 22. The command payloads in the configuration are logical AIS bytes. The base station adds the link framing when it transmits.

`BinaryBroadcast` sends single-slot Message 8 broadcasts from a Class A
vessel at 132 s, a Class B SO vessel at 137 s and a shore station at 146 s.
An application on the fourth vessel prints the source MMSI, frequency and
payload bytes. The Class B CS vessel has no application. Use seed set 1 and
run for the configured 155 simulated seconds.

```sh
inet --debug -u Cmdenv -c BinaryBroadcast --cmdenv-express-mode=false \
    --cmdenv-log-level=warn '--**.app.cmdenv-log-level=info'
```

Result code 0 means the local MAC submitted the message to the radio.
The receive lines show over-the-air delivery separately.

`BinaryBroadcastRatdma` submits 40 application bytes from a Class A vessel
using RATDMA. `BinaryBroadcastFatdma` submits 100 application bytes from
shore using an extra Message 20 reservation on AIS 1. Its reservation is
five slots long and recurs every 25 slots. The FATDMA configuration enables
`preferReservedBroadcastAccess` on the shore MAC. `BinaryBroadcastItdma`
uses the same option on a moving Class B SO vessel. It submits 40 bytes near
a scheduled position report after the vessel has completed network entry.
This seeded scenario runs for 4,632 simulated seconds.

```sh
for config in BinaryBroadcastRatdma BinaryBroadcastFatdma BinaryBroadcastItdma; do
    inet --debug -u Cmdenv -c "$config" --cmdenv-express-mode=false \
        --cmdenv-log-level=warn '--**.app.cmdenv-log-level=info'
done
```

With seed set 1, all three requests completed with result 0. The receiving
application printed the payload on 161975000 Hz. The RF times below are
simulation times. Each data byte was ASCII `A` (`41` in the receive log).

| Configuration | Reservation or carrier | Message 8 RF start | RF end | Received payload |
|---|---|---:|---:|---|
| `BinaryBroadcastRatdma` | RATDMA candidate | 132.160000 s | 132.205833 s | 40 bytes at shore |
| `BinaryBroadcastFatdma` | Message 20 at 110.106667 s, offset 8, span 5, increment 25 | 121.653333 s | 121.749167 s | 100 bytes at vessel |
| `BinaryBroadcastItdma` | Message 18 at 4627.066667 s, increment 28, span 2, keep 0 | 4627.813333 s | 4627.859167 s | 40 bytes at shore |

`BinaryBroadcastItdma` submits one simulation tick before its seeded carrier.
Its exact timing is tied to this scenario and its random seed. With the
reserved option disabled, the same request used RATDMA at 4627.280000 s.

`CongestedHarbor` places ships on opposite sides of the base station and offers two fleet sizes. Inspect radio reception and AIS report signals to compare the two runs. Propagation and interference follow the scalar radio model.

Qtenv projects the simulated positions into the harbor rectangle and uses the
shared maritime icons for vessels and the shore station. The congested harbor
uses a wider view because its vessels are farther from shore.

## Calibrated GMSK reception

`MixedFleet` uses the deterministic AIS sensitivity and minimum-SNIR
thresholds. `GmskReception` uses the same fleet with packet-level GMSK error
probabilities, including the duration and timing of co-channel interference.
Enable it on another scenario with `*.node.radio.receptionModel = "gmsk"`.

For a weak-link comparison, run the two configurations from this directory.
Both runs use seed set 1, 480 simulated seconds, the same extra path loss and
separate random streams for the MAC and receiver modules.

```sh
for config in MixedFleet GmskReception; do
    inet --debug -u Cmdenv -c "$config" --rng-grouping=module \
        '--*.radioMedium.pathLoss.systemLoss=75.5dB' \
        --cmdenv-express-mode=false --cmdenv-log-level=warn \
        '--*.shore.radio.receiver[*].receiver.cmdenv-log-level=debug'
done
```

In the calibrated run, a Class A position report arrived at shore on AIS 1
at 60.026671300688 s and approximately −114 dBm. Its predicted packet-error
probability was 16.6% and the report arrived successfully. In the threshold
run the same received power is below the −107 dBm eligibility setting. The
[reception evidence](../../tests/protocol/ais/phy-gmsk-reception.md#harbor-runs)
gives the per-channel counts and reference limits.

The [AIS PHY showcase](../../showcases/ais/phy/doc/index.rst) isolates weak
links, same-channel interference, and reception on separate channels.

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

## Research interfaces

The [imported-fleet workflow](imported-fleet.md) builds a two-vessel scenario
from timestamped positions and counts reports received at shore.

Run `inet --debug -u Cmdenv -c NmeaHarbor` from this directory to write
`shore.nmea`. The recorder writes VDM sentences for received reports and
VDO sentences for the selected shore station's own MAC submissions.
The [live UDP example](../aisnmea/README.md) streams those sentences locally.
The [co-simulation example](../aiscosimulation/README.md) exchanges vessel
state and selected reports with a local controller.
