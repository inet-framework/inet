import os
from pathlib import Path
import re
import shutil
import socket
import subprocess
import tempfile
import unittest


ROOT = Path(__file__).resolve().parent


@unittest.skipUnless(shutil.which("inet"), "requires INET environment")
class NmeaLiveTest(unittest.TestCase):
    def run_case(self, config):
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as listener:
            listener.bind(("127.0.0.1", 0))
            listener.settimeout(0.1)
            destination = listener.getsockname()[1]
            with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
                probe.bind(("127.0.0.1", 0))
                local = probe.getsockname()[1]
            with tempfile.TemporaryDirectory() as directory:
                output = Path(directory) / "nmea.txt"
                command = ["inet", "--debug", "-u", "Cmdenv", "-c", config, "-r", "0",
                     f"--*.app.localPort={local}", f"--*.app.destinationPort={destination}",
                     f'--*.recorder.outputFile="{output}"', f"--result-dir={directory}"]
                if config == "LoopbackMultipart":
                    command.append(f'--*.measurement.outputFile="{directory}/observations.csv"')
                trace = Path(directory) / "trace"
                if config == "LoopbackStop":
                    if not shutil.which("strace"):
                        self.skipTest("stop test requires strace")
                    command = ["strace", "-f", "-s", "256", "-e", "trace=bind,close,write,writev",
                               "-o", str(trace), *command, "--cmdenv-express-mode=false",
                               "--cmdenv-autoflush=true"]
                result = subprocess.run(
                    command,
                    cwd=ROOT, capture_output=True, text=True,
                    timeout=150 if config == "LoopbackMultipart" else 30)
                self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
                packets = []
                while True:
                    try:
                        packets.append(listener.recv(4096))
                    except socket.timeout:
                        break
                contents = output.read_bytes()
                self.assertTrue(all(packet.endswith(b"\r\n") for packet in packets))
                if config == "LoopbackNmea":
                    self.assertGreaterEqual(len(packets), 2)
                    self.assertEqual(b"".join(packets), contents)
                elif config == "LoopbackLoss":
                    self.assertEqual(packets, [])
                    self.assertEqual(contents, b"")
                elif config == "LoopbackStop":
                    self.assertEqual(len(packets), 1)
                    self.assertTrue(contents.startswith(packets[0]))
                    self.assertGreater(len(contents), len(packets[0]))
                    lines = trace.read_text().splitlines()
                    bind = next((re.search(r"^(\d+)\s+bind\((\d+), .*sin_port=htons\(" +
                                           str(local) + r"\)", line) for line in lines
                                 if re.search(r"sin_port=htons\(" + str(local) + r"\)", line)), None)
                    self.assertIsNotNone(bind)
                    marker = next(i for i, line in enumerate(lines) if "Calling finish()" in line)
                    close = next(i for i, line in enumerate(lines)
                                 if re.search(rf"^{bind.group(1)}\s+close\({bind.group(2)}\)\s+= 0", line))
                    self.assertLess(close, marker)
                else:
                    import csv
                    from pyais import decode

                    with (Path(directory) / "observations.csv").open(newline="") as file:
                        rows = list(csv.reader(file))
                    self.assertTrue(any(row[0] == "ADMISSION" and row[3] == "8" for row in rows))
                    self.assertEqual(b"".join(packets), contents)
                    groups = []
                    for index, packet in enumerate(packets):
                        fields = packet.strip().split(b",")
                        count = int(fields[1])
                        if count > 1 and fields[2] == b"1" and index + count <= len(packets):
                            try:
                                report = decode(*(part.strip() for part in packets[index:index + count]),
                                                error_if_checksum_invalid=True)
                            except Exception:
                                continue
                            if report.msg_type == 8:
                                groups.append(report)
                    self.assertTrue(groups, "no decoded multipart Message 8")
                    self.assertEqual(groups[0].data, b"A" * 100)

    def test_invalid_configuration(self):
        port_error = "UDP ports must be between 1 and 65535"
        scheduler_error = "requires RealTimeScheduler and nanosecond or finer resolution"
        cases = {
            "--*.app.localPort=-1": port_error,
            "--*.app.localPort=0": port_error,
            "--*.app.localPort=65545": port_error,
            "--*.app.destinationPort=-1": port_error,
            "--*.app.destinationPort=0": port_error,
            "--*.app.destinationPort=65545": port_error,
            "--simtime-resolution=us": scheduler_error,
            '--scheduler-class="cSequentialScheduler"': scheduler_error,
            "--*.app.stopTime=0.7s": "stopTime must precede sim-time-limit",
        }
        for option, diagnostic in cases.items():
            with self.subTest(option=option), tempfile.TemporaryDirectory() as directory:
                trace = Path(directory) / "trace"
                if not shutil.which("strace"):
                    self.skipTest("configuration test requires strace")
                result = subprocess.run(
                    ["strace", "-f", "-e", "trace=bind", "-o", str(trace), "inet",
                     "--debug", "-u", "Cmdenv", "-c", "LoopbackNmea", "-r", "0",
                     f'--*.recorder.outputFile="{directory}/nmea.txt"',
                     f"--result-dir={directory}", option],
                    cwd=ROOT, capture_output=True, text=True, timeout=30)
                self.assertNotEqual(result.returncode, 0)
                self.assertIn(diagnostic, result.stderr + result.stdout)
                self.assertNotRegex(trace.read_text(), r'bind\(.*sa_family=AF_INET,.*"127\.0\.0\.1"')

    def test_live(self):
        self.run_case("LoopbackNmea")

    def test_loss(self):
        self.run_case("LoopbackLoss")

    def test_stop(self):
        self.run_case("LoopbackStop")

    @unittest.skipUnless(os.environ.get("AIS_NMEA_MULTIPART") == "1", "explicit 130-second acceptance case")
    def test_multipart(self):
        self.run_case("LoopbackMultipart")


if __name__ == "__main__":
    unittest.main()
