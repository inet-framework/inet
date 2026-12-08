# AIS observation files

The optional AisMeasurementObserver runs beside the observed stations.
The sources parameter matches eligible transmitting station names.
The receivers parameter accepts a match expression such as
`shore OR ship[100]`. The header captures these settings and the station
records enumerate the actual modules selected. Select an observation window
inside the run's actual start and end and reserve time for the last burst
to arrive and be decoded.

Each line is a CSV record beginning with its type. String fields are
quoted. Empty fields represent unavailable values.

| Record | Subsequent fields |
| --- | --- |
| RUN | Schema version (1), run ID, simulation-time scale exponent, first tick, source pattern, receiver expression, arrival flag, tracker sample interval in ticks, tracking source pattern |
| STATION | Module ID, module path, MMSI, configured profile, source flag, receiver flag |
| ADMISSION | Source module ID, MMSI, message ID, frequency in Hz, tick |
| TX | Transmission ID, source module ID, transmitter radio ID, frequency in Hz, start and modeled end ticks |
| RX | Transmission ID, receiver module ID, receiver radio ID, arrival start and end ticks, PHY success flag, desired signal power in W |
| DELIVERY | Receiver module ID, MMSI, message ID, indicated frequency in Hz, arrival start, arrival end, delivery tick, optional encoded latitude, longitude, speed, and course |
| ARRIVAL | Transmission ID, receiver module ID, frequency in Hz, cached arrival start and end ticks |
| TRACK | Receiver and source module IDs, sample tick, status, reception age in ticks, observed latitude and longitude, predicted latitude and longitude |
| COMPLETE | Last tick |

Tick scale is an integer exponent of 10 seconds. Identities are scoped to
one run. Position deliveries retain AIS units of 1/600000 degree,
0.1 knot, and 0.1 degree. Tracker coordinates are in degrees. Tracker
status 0 means no valid retained position, 1 means fresh, 2 means stale,
and 3 means expired. Expired positions can carry a reception age.

The reader requires a completion marker. Exact position association uses
admission station, physical frequency and RF start, then reception
transmission ID and the decoded arrival interval. The delivery's band
indication stays available for diagnosis after receiver retuning.

The tracker samples follow ordinary same-tick report events. The observer
uses the lowest scheduling priority and queries the tracker's existing
retained data. Analysis takes ground truth separately from a configured
trajectory and measures errors where the corresponding estimate is
available.

Both showcase analysis commands accept `--freshness-threshold` in seconds,
with a default of 30 seconds. Observer freshness is the fraction of selected
tracker samples with a usable position and a reception age at or below the
threshold. Tracker awareness uses the tracker's own fresh status and the
same selected source population. The traffic-density report identifies that
population so a sample of one vessel is visible as such.

True-information freshness is the fraction of eligible source–receiver time
at or below the threshold. Undefined age contributes to eligible time and
never to fresh time. Mean and peak AoI use defined time; the peak includes
the limiting age immediately before an update or the end of the window.

## Export normalized CSV tables

Run from the repository root.

```sh
python3 showcases/ais/analysis/export_dataset.py \
    --input path/to/observations.csv --output-dir path/to/new-dataset \
    --configuration Harbor --seed 0
```

The export writes one versioned manifest and seven CSV tables named
`stations`, `admissions`, `transmissions`, `receptions`, `deliveries`,
`arrivals`, and `tracking`. Each table records the run ID and the
zero-based source record index within that category. Optional recording
categories still receive a header when empty. Timestamp columns preserve
integer tick values, and encoded AIS unavailable values retain their
original integers. Empty CSV cells mean the source field was empty.
The manifest records the tick scale, selector settings, SHA-256 of the
original source bytes, and per-table counts. Keep the original file if
the interleaving of record categories matters.

Use `--position-associations` to add `position_associations.csv`. The
exact join requires a unique admission for every recorded RF start and
a matching reception for every position delivery. A delivery can be
present in the raw export even when the experiment excluded its source.
In that case strict export fails and raw export still preserves the
delivery.
