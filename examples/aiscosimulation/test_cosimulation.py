"""Tests for the reference launcher, transcript, and exact comparison."""

import csv
import json
import math
import os
from pathlib import Path
import socket
import subprocess
import sys
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import Mock, patch

from cosim_protocol import OPERATIONAL, WireSession, floating, read_transcript, write_record
from run_cosimulation import EXAMPLE, ROOT, compare, import_analysis, launch


class WireTests(unittest.TestCase):
    hello = b"HELLO\t1\t-6\t1000000\t1\t43.375\t-8.375\t1\nSTATE\tv1\t0\t0\t0\t2\t0\t90\n"
    finish = b"FINISH\t1\t1000000\t1\t0\nSTATE\tv1\t0\t2\t0\t2\t0\t90\n"

    def test_numeric_fields(self):
        self.assertEqual(floating("1e0"), 1)
        for token in (" 1", "1_0", "nan", "1e309", "1e-999"):
            with self.subTest(token=token), self.assertRaises(ValueError):
                floating(token)

    def test_wrong_hello_exponent_and_final_acknowledgment(self):
        with self.assertRaisesRegex(ValueError, "exponent"):
            WireSession(-9).begin_request(self.hello)
        session = WireSession(-6)
        session.begin_request(self.hello)
        session.validate_response(b"READY\t1\n")
        session.begin_request(self.finish)
        with self.assertRaisesRegex(ValueError, "FINISHED"):
            session.validate_response(b"FINISHED\t1\t999999\n")

    def test_record_requires_the_launcher_completion(self):
        digest = "f" * 64
        header = dict(type="session", transcript_version=1, wire_version=1, configuration=OPERATIONAL,
                      seed=0, peer_version="1", peer_configuration={},
                      build_sha256={"inet_executable": digest},
                      fixture_sha256={"AisClosedLoop.ned": digest, "omnetpp.ini": digest})
        with TemporaryDirectory() as temp:
            path = Path(temp) / "session.jsonl"
            with path.open("w") as stream:
                write_record(stream, header)
                for request, response in ((self.hello, b"READY\t1\n"),
                                          (self.finish, b"FINISHED\t1\t1000000\n")):
                    write_record(stream, {"type": "exchange", "request": request.decode(),
                                          "response": response.decode()})
            staged = path.read_text()
            self.assertEqual(read_transcript(path, exponent=-6, completed=False)[2], (1, 1000000))
            with self.assertRaisesRegex(ValueError, "incomplete"):
                read_transcript(path, exponent=-6, completed=True)
            path.write_text(staged + '{"type":"session_complete","final_k":1,"final_tick":1000000}\n')
            self.assertEqual(read_transcript(path, exponent=-6, completed=True)[2], (1, 1000000))
            path.write_text(path.read_text().rstrip("\n"))
            with self.assertRaisesRegex(ValueError, "truncated"):
                read_transcript(path, exponent=-6, completed=True)


class ComparisonTests(unittest.TestCase):
    def setUp(self):
        scratch = TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        root = Path(scratch.name)
        import_analysis()
        from export_dataset import export_dataset
        self.runs = [root / "record", root / "replay"]
        for run in self.runs:
            run.mkdir()
            source = run / "observations.csv"
            source.write_text(f'RUN,1,"{run.name}",-6,0,"*",shore,0,0,""\n'
                              "DELIVERY,10,244001001,1,161975000,1,2,2,9,10,39,1800\n"
                              "COMPLETE,10\n")
            export_dataset(source, run / "dataset", configuration=OPERATIONAL, seed=0)

    def test_normalizes_only_permitted_metadata(self):
        compare(*self.runs)
        manifest_path = self.runs[1] / "dataset/manifest.json"
        manifest = json.loads(manifest_path.read_text())
        manifest["seed"] = 1
        manifest_path.write_text(json.dumps(manifest))
        with self.assertRaisesRegex(ValueError, "differ"):
            compare(*self.runs)

    def test_rejects_identical_wrong_manifests(self):
        for run in self.runs:
            path = run / "dataset/manifest.json"
            manifest = json.loads(path.read_text())
            manifest["last_tick"] = 11
            path.write_text(json.dumps(manifest))
        with self.assertRaisesRegex(ValueError, "manifest disagrees"):
            compare(*self.runs)

    def test_requires_export_files_and_provenance(self):
        manifest_path = self.runs[1] / "dataset/manifest.json"
        original = json.loads(manifest_path.read_text())
        for field in ("seed", "source_sha256"):
            with self.subTest(field=field):
                manifest = original.copy()
                del manifest[field]
                manifest_path.write_text(json.dumps(manifest))
                with self.assertRaises(ValueError):
                    compare(*self.runs)
        manifest_path.write_text(json.dumps(original))
        observations = self.runs[1] / "observations.csv"
        observations.write_text(observations.read_text().replace(",39,1800", ",38,1800"))
        with self.assertRaisesRegex(ValueError, "manifest disagrees"):
            compare(*self.runs)
        observations.write_text(observations.read_text().replace(",38,1800", ",39,1800"))
        (self.runs[1] / "dataset/deliveries.csv").unlink()
        with self.assertRaisesRegex(ValueError, "unexpected export file set"):
            compare(*self.runs)

    def test_rejects_identical_wrong_rows(self):
        paths = [run / "dataset/deliveries.csv" for run in self.runs]
        original = [path.read_text() for path in paths]
        for change in (lambda csv: csv.splitlines()[0] + "\n",
                       lambda csv: csv.replace(",39,1800", ",38,1800"),
                       lambda csv: csv.replace("record,", "alien,").replace("replay,", "alien,")):
            for path, data in zip(paths, original):
                path.write_text(change(data))
            with self.assertRaisesRegex(ValueError, "disagrees"):
                compare(*self.runs)


class PublicationTests(unittest.TestCase):
    def test_refuses_to_publish_unaccepted_recording(self):
        digest = "f" * 64
        header = dict(type="session", transcript_version=1, wire_version=1, configuration=OPERATIONAL,
                      seed=0, peer_version="1", peer_configuration={},
                      build_sha256={"inet_executable": digest},
                      fixture_sha256={"AisClosedLoop.ned": digest, "omnetpp.ini": digest})
        for failure in ("missing marker", "wrong marker", "process exit", "bad footer",
                        "missing final exchange", "unfinished write", "export"):
            with self.subTest(failure=failure), TemporaryDirectory() as temp:
                root = Path(temp)
                run = root / "run"
                transcript = root / "session.jsonl"

                def start(command, path, environment):
                    process = Mock()
                    process.poll.return_value = 0
                    if path.name == "peer":
                        path.with_suffix(".stdout").write_text("PEER_LISTENING port=12000\n"
                                                               "PEER_COMPLETE k=1 tick=1000000\n")
                        stage = Path(command[command.index("--record-stage") + 1])
                        with stage.open("a") as stream:
                            write_record(stream, {"type": "exchange", "request": WireTests.hello.decode(),
                                                  "response": "READY\t1\n"})
                            if failure == "unfinished write":
                                stream.write('{"type":"exchange"')
                            elif failure != "missing final exchange":
                                write_record(stream, {"type": "exchange", "request": WireTests.finish.decode(),
                                                      "response": "FINISHED\t1\t1000000\n"})
                    else:
                        if failure == "process exit":
                            process.poll.return_value = 1
                        marker = {"missing marker": "", "wrong marker": "MARITIME_COSIM_COMPLETE k=1 tick=9\n"}
                        path.with_suffix(".stdout").write_text(
                            marker.get(failure, "MARITIME_COSIM_COMPLETE k=1 tick=1000000\n"))
                        footer = 9 if failure == "bad footer" else 1000000
                        (run / "observations.csv").write_text('RUN,1,"probe",-6,0,"*",shore,0,0,""\n'
                                                             f"COMPLETE,{footer}\n")
                    return process

                with (patch("run_cosimulation.session_header", return_value=header),
                      patch("run_cosimulation.start", side_effect=start),
                      patch("run_cosimulation.export_observations") as export,
                      self.assertRaises(ValueError)):
                    if failure == "export":
                        export.side_effect = ValueError("export failed")
                    launch(OPERATIONAL, 0, run, record=transcript)
                if failure == "export":
                    export.assert_called_once()
                else:
                    export.assert_not_called()
                self.assertFalse(transcript.exists())
                self.assertEqual(list(root.glob(".ais-session-*")), [])


@unittest.skipUnless(os.environ.get("INET_AIS_COSIM_INTEGRATION") == "1",
                     "requires the feature-enabled INET debug build")
class ProcessTests(unittest.TestCase):
    def command(self, *args, expected=0):
        result = subprocess.run([sys.executable, str(EXAMPLE / "run_cosimulation.py"), *map(str, args)],
                                cwd=EXAMPLE, capture_output=True, text=True, timeout=90)
        self.assertEqual(result.returncode, expected, result.stdout + result.stderr)
        return result

    def test_invalid_configuration_before_connect(self):
        cases = (
            ("port", ("--*.coordinator.peerPort=0",), "Invalid controller configuration"),
            ("scheduler", ('--scheduler-class="inet::RealTimeScheduler"',), "requires cSequentialScheduler"),
            ("alias", ('--*.coordinator.mobilityModules="a=^.mobility[0] b=^.mobility[0]"',),
             "Invalid or duplicate controller mobility module"),
            ("latitude", ("--*.geographicCoordinateSystem.sceneLatitude=90deg",),
             "Unsupported coordinate system geometry"),
            ("duration", ("--*.coordinator.stepTicks=2000000",),
             "Initial segment duration does not match step"),
            ("horizon", ("--*.coordinator.steps=9223372036854775807",),
             "Invalid controller configuration"),
            ("timer", ("--*.coordinator.stepTicks=9000000000000000000",
                       "--*.coordinator.steps=1",
                       "--*.mobility[*].initialDurationTicks=9000000000000000000",
                       "--*.mobility[*].updateInterval=6000000000000s",
                       "--*.mobility[*].initialVelocityX=0mps"),
             "Periodic mobility update overflows"),
        )
        with TemporaryDirectory() as temp:
            for name, options, expected in cases:
                with self.subTest(case=name):
                    result = subprocess.run(
                        [str(ROOT / "bin/inet"), "--debug", "-u", "Cmdenv",
                         "-f", str(EXAMPLE / "omnetpp.ini"), "-c", "MotionOnly", "-r", "0",
                         f"--result-dir={Path(temp) / name}", *options],
                        cwd=EXAMPLE, capture_output=True, text=True, timeout=15)
                    self.assertNotEqual(result.returncode, 0)
                    self.assertIn(expected, result.stdout + result.stderr)

    def test_motion_only(self):
        with TemporaryDirectory() as temp:
            run = Path(temp) / "motion"
            self.command("--config", "MotionOnly", "--seed", 0, "--output-dir", run)
            exchanges = [json.loads(line) for line in (run / "exchanges.jsonl").read_text().splitlines()]
            session = WireSession(-6)
            for exchange in exchanges:
                session.begin_request(exchange["request"].encode())
                session.validate_response(exchange["response"].encode())
                if session.index == 2:
                    state = session.states["v1"]
                    self.assertEqual((state.x, state.y, state.heading), (2, 1, 270))
            self.assertEqual((session.kind, session.tick), ("FINISH", 3000000))
            wrapped = Path(temp) / "wrapped"
            launch("MotionOnly", 0, wrapped, simulation_args=("--*.mobility[*].initialYaw=-90.00000000000001deg",))
            self.assertEqual(next(self.requests(wrapped)).states["v1"].heading, 0)
            large_yaw = Path(temp) / "large_yaw"
            launch("MotionOnly", 0, large_yaw, simulation_args=("--*.mobility[*].initialYaw=1e20deg",))
            self.assertEqual(next(self.requests(large_yaw)).states["v1"].heading, 10)

    def test_reporting_coordinate_system_mismatch_before_connect(self):
        with TemporaryDirectory() as temp, socket.socket(socket.AF_INET, socket.SOCK_STREAM) as listener:
            fixture = Path(temp)
            (fixture / "MismatchedReportingSystem.ned").write_text("""
import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.examples.aiscosimulation.AisClosedLoop;

network MismatchedReportingSystem extends AisClosedLoop
{
    submodules:
        alternateCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            parameters:
                sceneLatitude = 43.36deg;
                sceneLongitude = -8.39deg;
        }
}
""")
            fixture_args = ("-n", str(fixture), "--network=MismatchedReportingSystem")
            reporting_override = '--*.ship[1].geographicCoordinateSystemModule="^.^.alternateCoordinateSystem"'
            listener.bind(("127.0.0.1", 0))
            listener.listen()
            listener.setblocking(False)
            result = subprocess.run(
                [str(ROOT / "bin/inet"), "--debug", "-u", "Cmdenv",
                 *fixture_args, "-f", str(EXAMPLE / "omnetpp.ini"),
                 "-c", "ClosedLoop", "-r", "0", f"--result-dir={fixture}",
                 f"--*.coordinator.peerPort={listener.getsockname()[1]}",
                 "--*.coordinator.deadline=0.25s",
                 reporting_override,
                 f'--*.measurement.outputFile="{fixture / "observations.csv"}"'],
                cwd=EXAMPLE, capture_output=True, text=True, timeout=15)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn("Reporting coordinate system differs from coordinator", result.stdout + result.stderr)
            with self.assertRaises(BlockingIOError):
                listener.accept()

            launch("ClosedLoop", 0, fixture / "matched", simulation_args=(
                *fixture_args, reporting_override,
                '--*.ship[0].geographicCoordinateSystemModule="^.^.alternateCoordinateSystem"',
                '--*.coordinator.coordinateSystemModule="^.alternateCoordinateSystem"'))

    @staticmethod
    def requests(directory):
        session = WireSession(-6)
        with (directory / "exchanges.jsonl").open() as stream:
            for line in stream:
                exchange = json.loads(line)
                session.begin_request(exchange["request"].encode())
                session.validate_response(exchange["response"].encode())
                yield session

    def test_motion_and_periodic_variants(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            for name in ("MotionOnlyOffAnchor", "MotionOnlyTwoVessels", "MotionOnlyPeriodic"):
                with self.subTest(name=name):
                    run = root / name
                    launch(name, 0, run)
                    session = next(item for item in self.requests(run) if item.index == 2)
                    v1 = session.states["v1"]
                    if name == "MotionOnlyOffAnchor":
                        self.assertEqual((v1.x, v1.y, v1.heading), (4000, 0, 90))
                    else:
                        self.assertEqual((v1.x, v1.y, v1.heading), (2, 1, 270))
                        self.assertEqual(session.states["v2"].x, 4)
                    if name == "MotionOnlyPeriodic":
                        vector_file = run / "mobility.csv"
                        subprocess.run(["opp_scavetool", "export", "-F", "CSV-R",
                                        "-f", 'name =~ "mobilityUpdates:vector"', "-o", str(vector_file),
                                        *map(str, run.glob("*.vec"))], timeout=20, check=True,
                                       capture_output=True)
                        with vector_file.open(newline="") as stream:
                            vectors = [row for row in csv.DictReader(stream) if row["type"] == "vector"]
                        self.assertEqual(len(vectors), 2)
                        for row in vectors:
                            times = list(map(float, row["vectime"].split()))
                            self.assertEqual([tick for tick in times if tick > 0], [1, 2])

    def test_receiver_local_reports_and_final_boundary(self):
        _, read_run = import_analysis()
        with TemporaryDirectory() as temp:
            root = Path(temp)
            ordinary = root / "ordinary"
            launch("ClosedLoop", 0, ordinary)
            first = next(session for session in self.requests(ordinary) if session.index == 1)
            report = next(item for item in first.reports if item.message_type == 4)
            self.assertEqual(report.receiver, "v1")
            later = next(session for session in self.requests(ordinary) if session.index == 2)
            self.assertEqual((later.states["v1"].y, later.states["v2"].y), (2, 100))
            for steps in (1, 2):
                run = root / f"boundary-{steps}"
                d = report.delivery
                launch("ClosedLoopBoundary", 0, run, simulation_args=(
                    f"--*.coordinator.stepTicks={d}", f"--*.coordinator.steps={steps}",
                    f"--*.ship[*].mobility.initialDurationTicks={d}", f"--sim-time-limit={d * steps}us"))
                seen = [session.index for session in self.requests(run) if report in session.reports]
                self.assertEqual(seen, [2] if steps == 2 else [])
                observed = read_run(run / "observations.csv")
                self.assertEqual(observed.end, d * steps)
                self.assertEqual(any(delivery.time == d and delivery.message == 4
                                     for delivery in observed.records["DELIVERY"]), steps == 2)

    def test_known_payload(self):
        _, read_run = import_analysis()
        with TemporaryDirectory() as temp:
            run = Path(temp) / "known"
            launch("ClosedLoopKnownPayload", 0, run)
            sought = "".join(f"{value:08b}" for value in bytes.fromhex("40004b59103a2ca3a41e0000"))
            events = [event for session in self.requests(run) for event in session.reports
                      if event.message_type == 16]
            self.assertEqual([(event.receiver, event.bits) for event in events], [("v1", sought)])
            event = events[0]
            observed = read_run(run / "observations.csv")
            receiver = next(row.station for row in observed.records["STATION"] if row.path.endswith(".ship[0]"))
            self.assertTrue(any(row.message == 16 and row.mmsi == event.mmsi
                                for row in observed.records["ADMISSION"]))
            self.assertTrue(any(row.station == receiver and row.message == 16 and row.mmsi == event.mmsi
                                and (row.frequency, row.start, row.end, row.time) ==
                                (event.band, event.start, event.end, event.delivery)
                                for row in observed.records["DELIVERY"]))

    def test_physical_regional_band_and_fallback(self):
        _, read_run = import_analysis()
        with TemporaryDirectory() as temp:
            fixture = Path(temp)
            for name in ("ReportBandStimulus.cc", "AisClosedLoopBandPolicy.ned.in", "BandPolicy.ini.in"):
                source = EXAMPLE / "fixtures" / name
                (fixture / name.removesuffix(".in")).write_bytes(source.read_bytes())
            for command in (
                ["opp_makemake", "--make-so", "-o", "ais_cosim_test", f"-I{ROOT / 'src'}",
                 f"-L{ROOT / 'src'}", "-lINET_dbg"],
                ["make", "MODE=debug"],
            ):
                result = subprocess.run(command, cwd=fixture, capture_output=True, text=True, timeout=60)
                self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            run = fixture / "run"
            try:
                launch("ClosedLoopBandPolicy", 0, run, config_file=fixture / "BandPolicy.ini",
                       simulation_args=("-n", str(fixture), "-l", str(fixture / "ais_cosim_test")))
            except ValueError as error:
                self.fail(f"{error}\n{(run / 'simulator.stderr').read_text()}")
            reports = [report for session in self.requests(run) for report in session.reports]
            self.assertTrue(any(report.receiver == "v1" and report.band == 156625000 and report.message_type == 1
                                for report in reports))
            self.assertFalse(any(report.mmsi == 244009999 for report in reports))
            observed = read_run(run / "observations.csv")
            self.assertTrue(any(row.mmsi == 244009999 and row.frequency == 161975000 and row.time == 350000
                                for row in observed.records["DELIVERY"]))

    def test_malformed_wire_and_early_exit(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            for kind in ("READY", "MOTION", "MOVE"):
                with self.subTest(kind=kind):
                    peer = root / f"peer_{kind}.py"
                    prefix = (kind + "\t").encode()
                    peer.write_text(f"""import sys
sys.path.insert(0, {str(EXAMPLE)!r})
import reference_peer as peer
original = peer.respond
def malformed(session, config, changed):
    return b"\\n".join(line + b"\\t" if line.startswith({prefix!r}) else line
                      for line in original(session, config, changed).split(b"\\n"))
peer.respond = malformed
peer.WireSession.validate_response = lambda *args: None
raise SystemExit(peer.main())
""")
                    run = root / kind
                    with self.assertRaises(ValueError):
                        launch("MotionOnly", 0, run, peer_script=peer)
                    diagnostic = (run / "simulator.stdout").read_text() + (run / "simulator.stderr").read_text()
                    self.assertIn(f"Invalid controller {kind}", diagnostic)
            with self.assertRaises(ValueError):
                launch("MotionOnly", 0, root / "early", simulation_args=("--sim-time-limit=1.5s",))

    def test_invalid_moves_are_rejected(self):
        cases = (
            ("underscore", "1_0", "0", "90", "Invalid protocol number"),
            ("whitespace", " 1", "0", "90", "Invalid protocol number"),
            ("overflow", "1e309", "0", "90", "Protocol number out of range"),
            ("underflow", "1e-999", "0", "90", "Protocol number underflows"),
            ("overspeed", "100", "0", "90", "Invalid external segment velocity"),
            ("heading", "1", "0", "360", "Invalid controller heading"),
        )
        with TemporaryDirectory() as temp:
            root = Path(temp)
            for name, vx, vy, heading, diagnostic in cases:
                with self.subTest(case=name):
                    peer = root / f"peer_{name}.py"
                    peer.write_text(f"""import sys
sys.path.insert(0, {str(EXAMPLE)!r})
import reference_peer as peer
original = peer.respond
def malformed(session, config, changed):
    if session.kind == "STEP":
        return f"MOTION\\t{{session.index}}\\t{{session.tick}}\\t1\\nMOVE\\tv1\\t{vx}\\t{vy}\\t{heading}\\n".encode()
    return original(session, config, changed)
peer.respond = malformed
peer.WireSession.validate_response = lambda *args: None
raise SystemExit(peer.main())
""")
                    run = root / name
                    with self.assertRaises(ValueError):
                        launch("MotionOnly", 0, run, peer_script=peer)
                    self.assertIn(diagnostic, (run / "simulator.stderr").read_text())

    def test_controller_stream_boundaries(self):
        cases = {
            "fragmented": ((), None),
            "eof": ((), "Controller connection closed"),
            "oversized": ((), "Controller line too long"),
            "timeout": (("--*.coordinator.deadline=0.25s",), "Maritime controller deadline exceeded"),
            "outside_disk": (("--*.mobility[0].initialX=4000m", "--*.mobility[0].initialY=2999.75m",
                              "--*.mobility[0].initialVelocityX=0mps"), "Controller move exceeds local geometry"),
        }
        with TemporaryDirectory() as temp:
            root = Path(temp)
            for name, (options, diagnostic) in cases.items():
                with self.subTest(case=name):
                    peer = root / f"peer_{name}.py"
                    peer.write_text(f"""import socket
import sys
import time
sys.path.insert(0, {str(EXAMPLE)!r})
import reference_peer as peer

class FixtureSocket(socket.socket):
    def sendall(self, data):
        if not data.startswith(b"MOTION"):
            return super().sendall(data)
        case = {name!r}
        if case == "fragmented":
            # Split within the header and send the rest of the batch in one write.
            super().sendall(data[:3])
            time.sleep(0.02)
            return super().sendall(data[3:].replace(b"\\t1\\t270", b"\\t1e0\\t270"))
        if case == "eof":
            super().sendall(data[:3])
            return self.shutdown(socket.SHUT_WR)
        if case == "oversized":
            return super().sendall(b"MOTION" + b"x" * 4096 + b"\\n")
        if case == "timeout":
            time.sleep(1)
            return
        return super().sendall(data)

socket.socket = FixtureSocket
raise SystemExit(peer.main())
""")
                    run = root / name
                    if diagnostic is None:
                        launch("MotionOnlyTwoVessels", 0, run, peer_script=peer, simulation_args=options)
                        state = next(session for session in self.requests(run) if session.index == 2).states["v1"]
                        self.assertEqual((state.x, state.y, state.heading), (2, 1, 270))
                    else:
                        with self.assertRaises(ValueError):
                            launch("MotionOnly", 0, run, peer_script=peer, simulation_args=options)
                        self.assertIn(diagnostic, (run / "simulator.stderr").read_text())

    def test_rejected_batch_emits_no_mobility_notifications(self):
        cases = {
            "overspeed": "Invalid external segment velocity",
            "wrong_tick": "Invalid controller MOTION",
            "duplicate_id": "Invalid controller MOVE",
        }
        with TemporaryDirectory() as temp:
            root = Path(temp)
            for name, diagnostic in cases.items():
                with self.subTest(case=name):
                    peer = root / f"peer_{name}.py"
                    peer.write_text(f"""import sys
sys.path.insert(0, {str(EXAMPLE)!r})
import reference_peer as peer
original = peer.respond

def malformed(session, config, changed):
    response = original(session, config, changed)
    if session.kind == "STEP" and session.index == 2:
        rows = response.splitlines(keepends=True)
        case = {name!r}
        if case == "overspeed":
            rows[-1] = b"MOVE\\tv2\\t10000\\t0\\t90\\n"
        elif case == "wrong_tick":
            header = rows[0].split(b"\\t")
            header[2] = str(session.tick + 1).encode()
            rows[0] = b"\\t".join(header)
        else:
            rows[-1] = rows[-1].replace(b"MOVE\\tv2\\t", b"MOVE\\tv1\\t", 1)
        response = b"".join(rows)
    return response

peer.respond = malformed
# Make the simulator validate the malformed reply.
peer.WireSession.validate_response = lambda *args: None
raise SystemExit(peer.main())
""")
                    run = root / name
                    with self.assertRaisesRegex(ValueError, "exited"):
                        launch("MotionOnlyPeriodic", 0, run, peer_script=peer)
                    self.assertIn(diagnostic, (run / "simulator.stderr").read_text())
                    output = run / "mobility.csv"
                    subprocess.run(["opp_scavetool", "export", "-F", "CSV-R", "-f",
                                    'name =~ "mobilityUpdates:vector"', "-o", str(output),
                                    *map(str, run.glob("*.vec"))], check=True, capture_output=True, timeout=20)
                    with output.open(newline="") as stream:
                        vectors = [row for row in csv.DictReader(stream) if row["type"] == "vector"]
                    self.assertEqual(len(vectors), 2)
                    for row in vectors:
                        times = list(map(float, row["vectime"].split()))
                        self.assertEqual([tick for tick in times if tick > 0], [1])

    def test_operational_record_replay(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            transcript = root / "reference.jsonl"
            common = ("--config", OPERATIONAL, "--seed", 0, "--output-dir")
            self.command(*common, root / "record", "--record", transcript)
            self.command(*common, root / "replay", "--replay", transcript)
            self.command("--compare", root / "record", root / "replay")
            self.assertEqual((root / "record/exchanges.jsonl").read_bytes(),
                             (root / "replay/exchanges.jsonl").read_bytes())
            self.command("--config", OPERATIONAL, "--seed", 1, "--output-dir", root / "bad",
                         "--replay", transcript, expected=1)
            self.assertFalse((root / "bad").exists())
            self.check_operational_turn(root / "record")
            self.check_replay_rejections(root, transcript)

    def check_replay_rejections(self, root, transcript):
        alt = root / "altered.jsonl"
        records = [json.loads(line) for line in transcript.read_text().splitlines()]
        with alt.open("w") as stream:
            for record in records[:-1]:
                write_record(stream, record)
        with self.assertRaisesRegex(ValueError, "incomplete transcript"):
            launch(OPERATIONAL, 0, root / "incomplete", replay=alt)
        self.assertFalse((root / "incomplete").exists())
        records[1]["request"] = records[1]["request"].replace(
            "STATE\tv1\t244001001\t0\t0\t", "STATE\tv1\t244001001\t1\t0\t")
        with alt.open("w") as stream:
            for record in records:
                write_record(stream, record)
        changed = root / "changed-request"
        with self.assertRaises(ValueError):
            launch(OPERATIONAL, 0, changed, replay=alt)
        self.assertIn("request differs", (changed / "peer.stderr").read_text())
        build_mismatch = root / "changed-build.jsonl"
        original_records = [json.loads(line) for line in transcript.read_text().splitlines()]
        hashes = original_records[0]["build_sha256"]
        hashes[next(iter(hashes))] = "0" * 64
        with build_mismatch.open("w") as stream:
            for record in original_records:
                write_record(stream, record)
        with self.assertRaisesRegex(ValueError, "build_sha256 mismatch"):
            launch(OPERATIONAL, 0, root / "mismatched-build", replay=build_mismatch)
        self.assertFalse((root / "mismatched-build").exists())
        fixtures = root / "modified-fixtures"
        fixtures.mkdir()
        for name in ("omnetpp.ini", "AisClosedLoop.ned"):
            (fixtures / name).write_bytes((EXAMPLE / name).read_bytes())
        for name in ("omnetpp.ini", "AisClosedLoop.ned"):
            path = fixtures / name
            original = path.read_bytes()
            if name == "omnetpp.ini":
                modified = original.replace(b'*.measurement.receivers = "shore OR ship[0] OR ship[1]"',
                                            b'*.measurement.receivers = "shore OR ship[0]"')
            else:
                modified = original + b"\n"
            self.assertNotEqual(modified, original)
            path.write_bytes(modified)
            with patch("run_cosimulation.EXAMPLE", fixtures), self.assertRaisesRegex(ValueError, "fixture_sha256"):
                launch(OPERATIONAL, 0, root / "modified", replay=transcript)
            self.assertFalse((root / "modified").exists())
            path.write_bytes(original)
        for kwargs in ({"record": root / "wrong-mode.jsonl"}, {"replay": transcript}):
            with self.assertRaisesRegex(ValueError, f"require {OPERATIONAL}"):
                launch("MotionOnly", 0, root / "wrong-mode", **kwargs)
        self.assertFalse((root / "wrong-mode").exists())

    def check_operational_turn(self, directory):
        _, read_run = import_analysis()
        from measurements import POSITION_MESSAGES, associate

        reports = []
        turn = None
        for session in self.requests(directory):
            reports.extend(session.reports)
            triggers = [report for report in session.reports if report.message_type in POSITION_MESSAGES
                        and report.mmsi == 244001003]
            if triggers and turn is None:
                self.assertEqual({report.receiver for report in triggers}, {"v1"})
                turn = (session.tick, session.states["v1"])
            self.assertEqual(session.states["v2"].vx, 1)
            self.assertEqual(session.states["v2"].vy, 0)
        self.assertIsNotNone(turn)
        tick, state = turn
        observed = read_run(directory / "observations.csv")
        self.assertTrue(all(admission.time >= 60_000_000 for admission in observed.records["ADMISSION"]
                            if admission.mmsi in (244001001, 244001002, 244001003)))
        shore = next(station.station for station in observed.records["STATION"] if station.path.endswith(".shore"))
        admissions, deliveries = associate(observed)
        candidates = ((key, admission) for key, (_, admission) in admissions.items()
                      if admission.mmsi == 244001001 and admission.message in POSITION_MESSAGES and admission.time >= tick)
        key, admission = min(candidates, key=lambda pair: pair[1].time)
        delivery = deliveries[(*key, shore)]
        self.assertEqual(delivery.speed, 39)
        self.assertLessEqual(abs(delivery.course - 1800), 10)
        self.assertTrue(all(report.receiver in {"v1", "v2"} for report in reports))
        self.assertFalse(any((report.mmsi, report.message_type, report.band, report.start, report.end, report.delivery) ==
                             (delivery.mmsi, delivery.message, delivery.frequency, delivery.start, delivery.end, delivery.time)
                             for report in reports))
        dt = (admission.time - tick) * 1e-6
        predicted = state.x, state.y + 2 * dt
        continued = state.x + state.vx * dt, state.y + state.vy * dt
        latitude = math.radians(43.36)
        flattening = 1 / 298.257223563
        e2 = flattening * (2 - flattening)
        factor = 1 - e2 * math.sin(latitude) ** 2
        radius_n = 6378137.0 / math.sqrt(factor)
        radius_m = radius_n * (1 - e2) / factor
        measured = (radius_n * math.cos(latitude) * math.radians(delivery.longitude / 600000 + 8.39),
                    -radius_m * math.radians(delivery.latitude / 600000 - 43.36))
        self.assertLessEqual(math.dist(measured, predicted), 0.3)
        self.assertGreater(math.dist(predicted, continued), 0.6)
        self.assertGreater(math.dist(predicted, (state.x, state.y)), 0.6)
