# Limited Transmit counts only the data beyond the window: tests for "tcp: fix: only the data beyond the window counts as Limited Transmit"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the second of the three commits of BD-74 in F8 (the second gate A of F8, reading (b) at each step (3), in both loss detection modes), subject "tcp: fix: only the data beyond the window counts as Limited Transmit". The fault is BD-74 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc5681LimitedTransmitBeyondWindow.test](rfc/Rfc5681LimitedTransmitBeyondWindow.test), program `Rfc5681LimitedTransmitBeyondWindow`

## Protocol requirement and current gap

RFC 5681 section 3.2 step 1 lets a duplicate ACK send new data "provided that ... the total FlightSize would remain less than or equal to cwnd plus 2*SMSS" (Limited Transmit, RFC 3042), and step 2: "When the third duplicate ACK is received, a TCP MUST set ssthresh to no more than the value given in equation (4). When [RFC3042] is in use, additional data sent in limited transmit MUST NOT be included in this calculation." RFC 6675 section 5 step (4.2) refers to that rule ("any segments sent as part of the Limited Transmit mechanism not be counted in FlightSize"), and its step (3) sends Limited Transmit "governed by pipe and cwnd". The "additional data" is the data beyond the window; data that cwnd itself allows is no Limited Transmit. Linux sets ssthresh from cwnd and has no such count.

Step (3) of `Rfc6675Recovery` counted all the new data that it sent in `limitedTransmitBytes`, which `TcpConnection::getFlightSize()` leaves out, also the data that the window itself allowed. The threshold of the next recovery then fell below half of the data in flight.

## Code correction and protocol result

`Rfc6675Recovery::limitedTransmitByPipe()` takes the room of the window before it sends (cwnd less `getBytesInFlight()`, the count of the bytes in flight of the sending by the window, `bytesInFlightRule`), and adds to `limitedTransmitBytes` only the new bytes beyond that room. This holds at each step (3), with DupThresh and with RACK (the gate: RFC 5681 section 3.2 defines FlightSize for the fast retransmit in either mode). At a duplicate ACK whose window allows nothing, the count is the same as before. There is no parameter.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK and PRR, the defaults; `bytesInFlightRule = "linux"`; mss 1000, no timestamps, an initial window of ten segments) sends 30000 bytes at 0.2 s over a link with a round trip of 20 ms. The relay removes the second segment once. At the second duplicate ACK (0.22044176 s) 12000 bytes are outstanding, 2000 of them SACKed, so the window of 11000 bytes allows one segment, which step (3) sends. At the third duplicate ACK (0.220528 s) RACK starts the recovery with 13000 bytes outstanding.

The ordered steps: the SYN of host A; the first finite threshold, which must be 6500 bytes (the assertion of the fault); the ACK of the last byte.

- Before the commit (debug build of the commit before, "tcp: refactor: Limited Transmit by the pipe becomes Rfc6675Recovery::limitedTransmitByPipe()"): the test fails, "assertion failed for step 2": the log shows `PRR fast recovery: entering, priorCwnd=11000 ssthresh=6000`.
- After the commit: the test passes; `ssthresh=6500`.

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc5681LimitedTransmitBeyondWindow", mode = "debug")` runs the same).

## Coverage limits

- With the count of the RFCs (`bytesInFlightRule = "rfc"`), the window allows data at a duplicate ACK only when the sender did not fill cwnd before it, for example when the receive window held it; that case has no test of its own. The ACK that moves SND.UNA with new SACK information (the next commit) sends by the window too.
