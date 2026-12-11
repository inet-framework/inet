# TCP — English check procedures: segment acceptance

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc9293/catalog.md](../../../standard/rfc9293/catalog.md)

The common mockups, the scenario constants and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## Out-of-window segment

Checks: **RFC9293-SEGA-1** and **RFC9293-SEGA-2** (description, rules of the state machine), **RFC9293-RST-2** (must not).

### Requirement

RFC 9293 §3.10.7.4: a segment is acceptable when its sequence number falls in the receive window. §3.5.2 and §3.10.7.4: an unacceptable segment must be answered with an empty acknowledgment that carries the current send sequence number and the next sequence number expected, and the connection stays in the same state. §3.5.2: a reset must not be sent when it is not clear that the segment does not belong to the connection.

### Scenario constants

- The common transfer, with a relay on the path.
- The relay adds 100000 to the sequence number of the first data segment and computes the checksum again. The offset is far larger than any window either host advertises, so the segment falls outside the window whichever edge it is measured against.
- Host A sends 1000 octets, one segment, and closes at 2 s. So the moved segment is the only segment in flight: no later segment of host A draws a duplicate acknowledgment that repeats the same number, and host A sends nothing more before its retransmission timer expires.
- Both hosts offer SACK, and the SYN of host A and the SYN-ACK of host B each carry SACK-Permitted (RFC 2018 §4). So SACK is in use, and a host B that queued the moved segment would report it in a SACK block.

### Procedure

1. Build the mockup with a relay between host A and host B.
2. Let the connection open and the transfer start. The relay changes the first data segment.
3. Watch what host B sends back, and then watch whether the transfer finishes.

### Expected observations

1. The crafted segment reaches host B, carrying the moved sequence number.
2. Host B answers with an acknowledgment that carries no data and repeats where the stream stands, which is still the first octet host A sent. The answer comes before any other segment of host A reaches host B, and it carries no SACK block, because host B holds no data out of order. (The SYN and the SYN-ACK carried SACK-Permitted, so the absence of the block says something.)
3. Host B never answers with a reset.
4. The connection stays in the same state and finishes.

### Notes

- Observation 3 is the point of the rule. A receiver that answered with a reset would give anyone who can guess a connection the power to destroy it.
- The empty acknowledgment is not a courtesy: it is how an honest peer that lost its place learns where the stream stands.

## Duplicate segment

Checks: **RFC9293-SEGA-1** and **RFC9293-SEGA-2** (description, rules of the state machine), **RFC9293-RST-2** (must not).

### Requirement

RFC 9293 §3.10.7.4: a segment is acceptable when its sequence number falls in the receive window. A copy of a segment that the receiver has already taken in lies wholly before the next sequence number expected, so it is not acceptable. §3.5.2 and §3.10.7.4: an unacceptable segment must be answered with an empty acknowledgment that carries the current send sequence number and the next sequence number expected; the segment is then dropped, and the connection stays in the same state. §3.5.2: a reset must not be sent when it is not clear that the segment does not belong to the connection.

### Scenario constants

- A transfer of 1000 octets in one segment, with a relay on the path. With one segment, the next sequence number expected after it is known: the octet after the transfer.
- The relay delivers that segment two times: the segment itself, and a copy 2 ms after it. By then host B has taken in the segment, so the copy lies wholly before the next sequence number expected.

### Procedure

1. Build the mockup with a relay between host A and host B.
2. Let the connection open and the transfer run. The relay sends the copy.
3. Watch what host B does with the copy, and then watch whether the connection closes in the normal way.

### Expected observations

1. The data segment reaches host B, and its copy reaches host B 2 ms later.
2. Host B answers the copy with an acknowledgment that carries no data and that names the next sequence number expected: the octet after the last octet of the transfer.
3. Host B passes no data of the copy to its user, then or later: during the whole run, its user gets the 1000 octets of the stream once.
4. Host B never answers with a reset.
5. The connection stays in the same state: host B acknowledges the FIN of host A.

### Notes

- A network can deliver a segment two times, for example when a link repeats a frame. The receiver must not take the octets in a second time, and the empty acknowledgment tells the sender where the stream stands.
