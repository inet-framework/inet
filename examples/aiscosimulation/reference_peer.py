#!/usr/bin/env python3
"""Reference loopback peer for the maritime fixed-step controller."""

import argparse
from contextlib import nullcontext
from pathlib import Path
import socket
import sys

from cosim_protocol import OPERATIONAL, WireSession, read_transcript, receive_request, write_record


def respond(session, configuration, changed):
    if session.kind == "HELLO":
        return b"READY\t1\n"
    if session.kind == "FINISH":
        return f"FINISHED\t{session.index}\t{session.tick}\n".encode("ascii")
    moves = [f"MOTION\t{session.index}\t{session.tick}\t{len(session.states)}"]
    for identity, state in session.states.items():
        vx, vy, heading = state.vx, state.vy, state.heading
        if configuration in ("MotionOnly", "MotionOnlyTwoVessels", "MotionOnlyPeriodic") and identity == "v1":
            vx, vy, heading = (0, 1, 270) if session.index == 1 else (0, 0, 180)
        if identity not in changed:
            reports = (report for report in session.reports if report.receiver == identity)
            apply_turn = (
                configuration == "ClosedLoop" and any(report.message_type == 4 for report in reports)
                or configuration == OPERATIONAL and any(
                    report.message_type in (1, 2, 3, 18) and report.mmsi == 244001003 for report in reports)
            )
            if apply_turn:
                vx, vy, heading = 0, 2, 180
                changed.add(identity)
        moves.append(f"MOVE\t{identity}\t{vx:.17g}\t{vy:.17g}\t{heading:.17g}")
    return ("\n".join(moves) + "\n").encode("ascii")


def serve(port, exponent, configuration, record_stage, replay, trace):
    recorded = iter(read_transcript(replay, exponent=exponent, completed=True)[1]) if replay else None
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as listener:
        listener.bind(("127.0.0.1", port))
        listener.listen(1)
        listener.settimeout(10)
        print(f"PEER_LISTENING port={listener.getsockname()[1]}", flush=True)
        connection, _ = listener.accept()
        with (connection,
              connection.makefile("rb") as stream,
              record_stage.open("a", encoding="utf-8") if record_stage else nullcontext() as staging,
              trace.open("x", encoding="utf-8") if trace else nullcontext() as evidence):
            connection.settimeout(10)
            session = WireSession(exponent)
            changed = set()
            while session.kind != "FINISH":
                request = receive_request(stream)
                session.begin_request(request)
                if recorded is not None:
                    original, response = next(recorded)
                    if request != original:
                        raise ValueError(f"replay request differs at barrier {session.index}")
                else:
                    response = respond(session, configuration, changed)
                session.validate_response(response)
                connection.sendall(response)
                record = {"type": "exchange", "request": request.decode("ascii"),
                          "response": response.decode("ascii")}
                for destination in (staging, evidence):
                    if destination is not None:
                        write_record(destination, record)
            if recorded is not None and next(recorded, None) is not None:
                raise ValueError("unconsumed replay exchange")
        print(f"PEER_COMPLETE k={session.index} tick={session.tick}", flush=True)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=0)
    parser.add_argument("--tick-exponent", type=int, required=True)
    parser.add_argument("--config", default="MotionOnly")
    parser.add_argument("--trace", type=Path)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--record-stage", type=Path)
    modes.add_argument("--replay", type=Path)
    args = parser.parse_args(argv)
    try:
        serve(args.port, args.tick_exponent, args.config, args.record_stage, args.replay, args.trace)
    except (OSError, ValueError, StopIteration) as error:
        print(f"reference peer: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
