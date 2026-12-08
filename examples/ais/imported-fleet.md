# Imported AIS fleet

The research track converter selects observations bracketing a common UTC
window. It writes one GNSS waypoint file per MMSI and a manifest containing
the signed offset of the first observation and SHA-256 digests of the source
and waypoint files. Keep those files unchanged after scenario generation.

The scenario generator verifies the manifest and waypoint files before writing
an INI and a measurement-window manifest. A profile CSV may select classA,
classBSo, or classBCs per vessel. The default profile applies to identities
omitted from that CSV. The supplied synthetic dataset covers a 180-second
window and uses Class A and Class B SO.

Run from the INET root after setting up the environment.

```sh
fleet="$(mktemp -d)"
python3 examples/mobility/maritime/scripts/prepare_ais_tracks.py \
  --mode research --input examples/ais/imported-fleet-positions.csv \
  --from 2026-12-08T12:00:17.25Z --to 2026-12-08T12:03:17.25Z --output-dir "$fleet"
python3 examples/ais/generate-imported-scenario.py \
  --track-manifest "$fleet/tracks-manifest.json" --profiles examples/ais/imported-fleet-profiles.csv \
  --default-profile classA --shore-mmsi 1234500 --shore 0 0 0 --anchor 0 0 0 \
  --warmup-seconds 90 --drain-seconds 1 \
  --drain-justification '134 ms maximum burst, under 5 us propagation, zero report delay'
(cd "$fleet" && inet --debug -u Cmdenv -f imported.ini -r 0 --seed-set=0 \
  '--*.recordObservations=true' '--*.measurement.sources="ship[*]"' \
  '--*.measurement.receivers="shore"' '--*.measurement.outputFile="observations.csv"')
PYTHONPATH="$PWD/showcases/ais/analysis" python3 - "$fleet" <<'PY'
import json
from pathlib import Path
import sys
from measurements import position_delivery_ratio, read_run

bundle = Path(sys.argv[1])
window = json.loads((bundle / "scenario-manifest.json").read_text())
run = read_run(bundle / "observations.csv")
assert run.scale == -6 and run.end == window["duration_us"]
shore = next(s.station for s in run.records["STATION"] if s.receiver and s.mmsi == 1234500)
sources = {s.station for s in run.records["STATION"] if s.source}
delivered, eligible = position_delivery_ratio(
    run, shore, window["warmup_us"], window["eligible_end_us"], window["drain_us"], sources)
assert 0 < delivered <= eligible
print(f"{delivered}/{eligible} eligible position reports delivered to shore")
PY
```

In this example, radio starts in [90 s, 179 s) are eligible. The final
second allows outcomes to finish. The researcher establishes the drain bound
for the final topology and radio configuration. The scenario generator records
the justification and checks the window arithmetic.

Historical AIS positions are observations, so their playback cannot establish
the original generation times or prove that a simulated fleet is in steady state.
