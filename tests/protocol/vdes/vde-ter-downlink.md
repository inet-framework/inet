# Assigned terrestrial downlink

The shore application requests an addressed unsigned segment through `VdeSocket::sendSegment`. Shore starts the association with Messages 90 and 4 in one ASC burst. The announcement names the endpoints and the grant supplies the Link ID, data and acknowledgment logical channels, and activation frame. A ship requires both messages to open the association. The ship transmits Message 13 on the assigned DSCH.

```mermaid
sequenceDiagram
    participant Shore
    participant Ship
    Shore->>Ship: Messages 90 and 4 on ASC
    Shore->>Ship: Fragments on the assigned DC in frame F
    Shore->>Ship: Message 4 on the last ASC of frame F
    Ship->>Shore: Message 13 on DSCH in frame F
    Shore->>Ship: Retry and further fragments on the renewed DC in F+1
```

In the controlled simplex map, ASC slot 84 precedes DSCH slots 85–89. For an expected continuation, shore transmits the new assignment before it knows the acknowledgment's bitmap. It computes the next fragment positions after the acknowledgment opportunity. If shore expected the segment to end and receives a NACK, the next legal ASC announces a later granted retry frame. The same timing applies when the final acknowledgment is lost. A ship retains its completed reassembly history through this recovery interval so it can acknowledge the repeated fragments with one application delivery.

`M20922VdeTerShoreToShip.test` checks five variants. Loss in an intermediate row exercises the advance ASC renewal and selective DSCH acknowledgment. Final-row fragment loss, final acknowledgment loss, and two lost final acknowledgments exercise delayed retry, duplicate suppression, deadline failure, and fresh access. The fifth variant removes the announcement from the received initial composite and checks that the assignment cannot open a receive association on its own. The second vessel does not deliver addressed traffic in any variant.
