import os
from pathlib import Path
import re
import shutil
import socket
import subprocess
import tempfile
import unittest


ROOT = Path(__file__).resolve().parent


def available_port():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        sock.bind(("127.0.0.1", 0))
        return sock.getsockname()[1]


@unittest.skipUnless(shutil.which("strace") and shutil.which("inet"), "requires strace and INET environment")
class UdpTeardownTest(unittest.TestCase):
    def run_case(self, mode):
        blocker = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        blocker.bind(("127.0.0.1", 0))
        first = available_port()
        second = blocker.getsockname()[1] if mode == "error" else available_port()
        while first == second:
            first = available_port()
        with tempfile.TemporaryDirectory() as directory:
            directory = Path(directory)
            stop = "0.05s" if mode == "close" else "-1s"
            ini = directory / "test.ini"
            ini.write_text(f'''[General]
network = inet.examples.emulation.extclient.ExtClientExample
scheduler-class = "inet::RealTimeScheduler"
simtime-resolution = ns
sim-time-limit = 0.1s
cmdenv-express-mode = false
cmdenv-autoflush = true
*.peer.hasUdp = true
*.peer.udp.typename = "ExtLowerUdp"
*.peer.numApps = 2
*.peer.app[*].typename = "UdpBasicApp"
*.peer.app[*].localAddress = "127.0.0.1"
*.peer.app[0].localPort = {first}
*.peer.app[1].localPort = {second}
*.peer.app[*].destAddresses = ""
*.peer.app[*].destPort = 9
*.peer.app[*].messageLength = 1B
*.peer.app[*].sendInterval = 1s
*.peer.app[0].startTime = 0s
*.peer.app[1].startTime = {"0.02s" if mode == "error" else "0s"}
*.peer.app[*].stopTime = {stop}
''')
            trace = directory / "trace"
            try:
                result = subprocess.run(
                    ["strace", "-f", "-s", "256", "-e", "trace=socket,bind,close,write,writev",
                     "-o", str(trace), "inet", "--debug", "-u", "Cmdenv", "-f", str(ini)],
                    cwd=ROOT, capture_output=True, text=True, timeout=30)
                lines = trace.read_text().splitlines()
                bound = {}
                for index, line in enumerate(lines):
                    match = re.search(r"^(\d+)\s+bind\((\d+), .*sin_port=htons\((\d+)\)", line)
                    if match and int(match.group(3)) in (first, second):
                        bound[int(match.group(3))] = (match.group(1), match.group(2), index)
                self.assertEqual(set(bound), {first, second}, result.stdout + result.stderr)
                marker = next((i for i, line in enumerate(lines) if "Calling finish()" in line), None)
                for pid, fd, index in bound.values():
                    close = next((i for i in range(index + 1, len(lines))
                                  if re.search(rf"^{pid}\s+close\({fd}\)\s+= 0", lines[i])), None)
                    self.assertIsNotNone(close, (pid, fd))
                    if mode == "close":
                        self.assertIsNotNone(marker)
                        self.assertLess(close, marker)
                    elif mode == "normal":
                        self.assertIsNotNone(marker)
                        self.assertGreater(close, marker)
                if mode == "error":
                    self.assertNotEqual(result.returncode, 0)
                    self.assertIn("Cannot bind socket", result.stdout + result.stderr)
                else:
                    self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            finally:
                blocker.close()

    def test_normal_teardown(self):
        self.run_case("normal")

    def test_explicit_close(self):
        self.run_case("close")

    def test_failed_bind(self):
        self.run_case("error")


if __name__ == "__main__":
    unittest.main()
