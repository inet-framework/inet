#!/usr/bin/env python3
"""Launch, record, replay, or compare the reference co-simulation."""

import argparse
import csv
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time

from cosim_protocol import FIXTURE_FILES, OPERATIONAL, PEER_VERSION, read_json, read_transcript, write_record

EXAMPLE = Path(__file__).resolve().parent
ROOT = EXAMPLE.parents[1]
EXPONENT = -6
TIMEOUT = 60
RUN_LABEL = "reference-run"


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def build_hashes():
    binary = ROOT / "src/INET_dbg"
    if binary.is_file():
        return {"inet_executable": digest(binary)}
    simulator = shutil.which("opp_run_dbg")
    if simulator is None:
        raise ValueError("opp_run_dbg is missing from PATH. Source the OMNeT++ environment.")
    return {"simulator": digest(Path(simulator)), "inet_library": digest(ROOT / "src/libINET_dbg.so")}


def session_header(config, seed):
    header = dict(type="session", transcript_version=1, wire_version=1, configuration=config, seed=seed,
                  peer_version=PEER_VERSION, peer_configuration={"tick_exponent": EXPONENT},
                  build_sha256=build_hashes(),
                  fixture_sha256={name: digest(EXAMPLE / name) for name in sorted(FIXTURE_FILES)})
    if shutil.which("git"):
        revision = subprocess.run(["git", "rev-parse", "HEAD"], cwd=ROOT, capture_output=True,
                                  text=True, timeout=5)
        if revision.returncode == 0:
            header["source_revision"] = revision.stdout.strip()
    return header


def start(command, path, environment):
    with path.with_suffix(".stdout").open("xb") as stdout, path.with_suffix(".stderr").open("xb") as stderr:
        return subprocess.Popen(command, cwd=EXAMPLE, env=environment, start_new_session=True,
                                stdout=stdout, stderr=stderr)


def peer_port(path, peer, deadline):
    with path.open("rb") as stream:
        while time.monotonic() < deadline:
            position = stream.tell()
            line = stream.readline()
            if line.endswith(b"\n"):
                match = re.fullmatch(rb"PEER_LISTENING port=([1-9][0-9]{0,4})\n", line)
                if match is None or int(match[1]) > 65535:
                    raise ValueError("invalid reference peer readiness marker")
                return int(match[1])
            if peer.poll() is not None:
                raise ValueError("reference peer exited before readiness")
            stream.seek(position)
            time.sleep(0.01)
    raise ValueError("reference peer readiness timed out")


def wait_for_children(peer, simulator, deadline):
    while time.monotonic() < deadline:
        peer_status, sim_status = peer.poll(), simulator.poll()
        if peer_status not in (0, None):
            raise ValueError(f"reference peer exited with status {peer_status}")
        if sim_status not in (0, None):
            raise ValueError(f"INET exited with status {sim_status}")
        if peer_status == sim_status == 0:
            return
        time.sleep(0.01)
    raise ValueError("co-simulation timed out")


def completion(path, marker):
    prefix = marker.encode("ascii") + b" "
    lines = [line for line in path.read_bytes().split(b"\n") if line.startswith(prefix)]
    if len(lines) == 1:
        match = re.fullmatch(prefix + rb"k=([1-9][0-9]*) tick=([1-9][0-9]*)", lines[0])
        if match:
            return int(match[1]), int(match[2])
    raise ValueError(f"missing or invalid {marker} in {path}")


def import_analysis():
    analysis = ROOT / "showcases/ais/analysis"
    if str(analysis) not in sys.path:
        sys.path.insert(0, str(analysis))
    from export_dataset import project_dataset
    from measurements import read_run
    return project_dataset, read_run


def export_observations(directory, header):
    command = [sys.executable, str(ROOT / "showcases/ais/analysis/export_dataset.py"),
               "--input", str(directory / "observations.csv"), "--output-dir", str(directory / "dataset"),
               "--configuration", header["configuration"], "--seed", str(header["seed"])]
    if "source_revision" in header:
        command.extend(["--revision", header["source_revision"]])
    subprocess.run(command, check=True, timeout=TIMEOUT)
    manifest, _ = comparison_data(directory)
    if (manifest["configuration"] != header["configuration"] or manifest["seed"] != header["seed"] or
            manifest.get("revision") != header.get("source_revision")):
        raise ValueError("export provenance differs from the accepted run")


def launch(config, seed, directory, *, record=None, replay=None, peer_script=None, simulation_args=(), config_file=None):
    if (record or replay) and config != OPERATIONAL:
        raise ValueError(f"record and replay require {OPERATIONAL}")
    if (record or replay) and (config_file is not None or simulation_args or peer_script is not None):
        raise ValueError("record and replay require the unmodified reference fixture")
    expected = session_header(config, seed) if record or replay else None
    if replay:
        header, _, expected_final = read_transcript(replay, exponent=EXPONENT, completed=True)
        for key in ("configuration", "seed", "build_sha256", "fixture_sha256"):
            if header[key] != expected[key]:
                raise ValueError(f"replay {key} mismatch")
        if ("source_revision" in header and "source_revision" in expected and
                header["source_revision"] != expected["source_revision"]):
            raise ValueError("replay source_revision mismatch")
        # Both exports carry the provenance of the recorded session.
        expected = header
    if record and (record.exists() or record.is_symlink()):
        raise ValueError(f"recording already exists: {record}")
    directory = directory.resolve()
    directory.mkdir()
    simulator = peer = None
    stage = None
    environment = os.environ.copy()
    environment["INET_ROOT"] = str(ROOT)
    environment.pop("TOOL", None)
    log_dir = directory
    try:
        deadline = time.monotonic() + TIMEOUT
        peer_args = [sys.executable, str(peer_script or EXAMPLE / "reference_peer.py"),
                     "--config", config, "--tick-exponent", str(EXPONENT),
                     "--trace", str(directory / "exchanges.jsonl")]
        if record:
            with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8", prefix=".ais-session-",
                                             dir=record.parent, delete=False) as stream:
                stage = Path(stream.name)
                write_record(stream, expected)
            peer_args.extend(["--record-stage", str(stage)])
        if replay:
            peer_args.extend(["--replay", str(replay.resolve())])
        peer = start(peer_args, log_dir / "peer", environment)
        port = peer_port(log_dir / "peer.stdout", peer, min(deadline, time.monotonic() + 10))
        simulator_args = [str(ROOT / "bin/inet"), "--debug", "-u", "Cmdenv",
                          "-f", str(config_file or EXAMPLE / "omnetpp.ini"), "-c", config, "-r", "0",
                          f"--*.coordinator.peerPort={port}", f"--seed-set={seed}",
                          f"--result-dir={directory}"]
        if config.startswith("ClosedLoop"):
            observation_path = json.dumps(str(directory / "observations.csv"), ensure_ascii=False)
            simulator_args.append(f"--*.measurement.outputFile={observation_path}")
        simulator = start([*simulator_args, *simulation_args], log_dir / "simulator", environment)
        wait_for_children(peer, simulator, deadline)
        final = completion(log_dir / "peer.stdout", "PEER_COMPLETE")
        if completion(log_dir / "simulator.stdout", "MARITIME_COSIM_COMPLETE") != final:
            raise ValueError("coordinator and peer completion differ")
        if replay and final != expected_final:
            raise ValueError("replay did not reach the recorded final boundary")
        if stage:
            stage_header, _, stage_final = read_transcript(stage, exponent=EXPONENT, completed=False)
            if stage_header != expected or stage_final != final:
                raise ValueError("staged transcript did not reach the accepted final boundary")
        if expected or config.startswith("ClosedLoop"):
            _, read_run = import_analysis()
            observation = read_run(directory / "observations.csv")
            if observation.end != final[1] or observation.scale != EXPONENT:
                raise ValueError("observer footer or time scale differs from the accepted run")
        if expected:
            export_observations(directory, expected)
        if stage:
            with stage.open("a", encoding="utf-8") as stream:
                write_record(stream, {"type": "session_complete", "final_k": final[0], "final_tick": final[1]})
            os.link(stage, record)
        return final
    finally:
        for process in (simulator, peer):
            if process is not None and process.poll() is None:
                try:
                    os.killpg(process.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
                process.wait(timeout=5)
        if stage is not None:
            stage.unlink(missing_ok=True)


def normalized_digest(path):
    # INET quotes its RUN ID and terminates the first record with LF.
    with path.open("rb") as stream:
        line = stream.readline()
        match = re.fullmatch(rb'RUN,1,("(?:[^"\n]|"")*"|[^,\n]+)(,.*\n)', line)
        if match is None:
            raise ValueError("invalid observation RUN record")
        normalized = hashlib.sha256(b'RUN,1,"reference-run"' + match[2])
        while chunk := stream.read(65536):
            normalized.update(chunk)
    return normalized.hexdigest()


def comparison_data(directory):
    project_dataset, _ = import_analysis()
    source = directory / "observations.csv"
    dataset = directory / "dataset"
    manifest = read_json((dataset / "manifest.json").read_text(encoding="utf-8"))
    if (not isinstance(manifest, dict) or manifest.get("configuration") != OPERATIONAL or
            type(manifest.get("seed")) is not int or manifest["seed"] < 0 or
            not isinstance(manifest.get("source_path"), str) or
            ("revision" in manifest and not isinstance(manifest["revision"], str))):
        raise ValueError(f"{directory}: invalid export provenance")
    expected, tables = project_dataset(source, configuration=manifest["configuration"],
                                       seed=manifest["seed"], revision=manifest.get("revision"))
    expected["source_path"] = manifest["source_path"]
    # JSON serialization also distinguishes Booleans from integers (True == 1 in Python).
    if json.dumps(expected, sort_keys=True) != json.dumps(manifest, sort_keys=True):
        raise ValueError(f"{directory}: manifest disagrees with raw observations")
    if {path.name for path in dataset.iterdir()} != {"manifest.json", *tables}:
        raise ValueError(f"{directory}: unexpected export file set")
    normalized = {}
    for filename, (header, expected_rows) in tables.items():
        with (dataset / filename).open(encoding="utf-8", newline="") as stream:
            actual = [tuple(row) for row in csv.reader(stream, strict=True)]
        if actual != [header, *expected_rows]:
            raise ValueError(f"{directory}: {filename} disagrees with raw observations")
        normalized[filename] = (header, [(RUN_LABEL, *row[1:]) for row in expected_rows])
    manifest.pop("source_path")
    manifest["run_id"] = RUN_LABEL
    manifest["source_sha256"] = normalized_digest(source)
    return manifest, normalized


def compare(record, replay):
    if comparison_data(record) != comparison_data(replay):
        raise ValueError("co-simulation scientific exports differ")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--config")
    parser.add_argument("--seed", type=int)
    parser.add_argument("--output-dir", type=Path)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--record", type=Path)
    mode.add_argument("--replay", type=Path)
    mode.add_argument("--compare", type=Path, nargs=2, metavar=("RECORD_DIR", "REPLAY_DIR"))
    args = parser.parse_args(argv)
    try:
        if args.compare:
            if any(value is not None for value in (args.config, args.seed, args.output_dir)):
                parser.error("--compare does not accept launch arguments")
            compare(*args.compare)
        else:
            if args.config is None or args.seed is None or args.seed < 0 or args.output_dir is None:
                parser.error("launch requires --config, nonnegative --seed and --output-dir")
            launch(args.config, args.seed, args.output_dir, record=args.record, replay=args.replay)
    except (OSError, ValueError, csv.Error, subprocess.SubprocessError) as error:
        parser.exit(1, f"{parser.prog}: {error}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
