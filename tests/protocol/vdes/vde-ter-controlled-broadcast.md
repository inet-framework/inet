# Controlled terrestrial broadcast

`VdeSocket::sendSegment(0, payload)` requests a broadcast in one assigned frame. Four bytes of unsigned segment header and 14 fragment payloads of at most 215 bytes bound the application payload to 3,006 bytes. The transmitter checks the count after known equipment exclusions. It can complete the request once every fragment has actually gone on the air. Receivers require the full segment and generate no DSCH acknowledgment.

```mermaid
sequenceDiagram
    participant Ship as Transmitting ship
    participant Shore
    participant Peer as Receiving ship
    Ship->>Shore: Message 90 on RAC, original destination zero
    Ship-->>Peer: Same decoded announcement
    Shore-->>Ship: Message 4 on ASC, addressed to transmitting ship
    Shore-->>Peer: Same decoded allocation
    Ship-->>Shore: Fragments on the assigned DC
    Ship-->>Peer: Same broadcast fragments
```

```mermaid
sequenceDiagram
    participant Shore
    participant Ship1
    participant Ship2
    Shore-->>Ship1: Messages 90 and 4 together on ASC, destination zero
    Shore-->>Ship2: Same announcement and allocation
    Shore-->>Ship1: Fragments on the assigned DC
    Shore-->>Ship2: Same broadcast fragments
```

`M20922VdeTerShoreBroadcast.test` delivers a full 14-fragment segment and an empty payload to two receivers. It checks the oversize result and absence of an extra allocation or ACK. `M20922VdeTerShipBroadcastControlled.test` checks a complete transfer, a receiver that misses the initial announcement, interference during fragment reception, and a 14-fragment request denied before data RF because the assigned frame has too few eligible positions. The shore receives the original vessel broadcast without emitting another copy.
