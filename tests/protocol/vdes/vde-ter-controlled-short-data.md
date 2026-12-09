# Controlled short data directions

Shore sends short data on ASC and vessels send it on RAC. Each recipient sends Message 13 on its own role's signaling channel for addressed Message 92. A shore Message 93 with destination zero reaches vessels without eliciting an ACK.

```mermaid
sequenceDiagram
    participant Shore
    participant Ship1
    participant Ship2
    Shore->>Ship1: Message 92 on ASC
    Ship1->>Shore: Message 13 on RAC
    Ship1->>Ship2: Message 92 on RAC
    Ship2->>Ship1: Message 13 on RAC
    Shore-->>Ship1: Message 93 on ASC, destination zero
    Shore-->>Ship2: Same broadcast, with no ACK
```

The sender freezes its expected reply resource and SI at transmission. A ship freezes its own SI when it receives the addressed message, and uses that selection window for a RAC reply. `M20922VdeTerControlledShortDirections.test` checks both addressed directions, the non-destination vessels and shore broadcast completion. It also uses an active shore Message 0 override and co-site AIS occupancy to put actual ship reply RF outside shore's shorter window. Shore exhausts its retries and subsequently completes a request whose reply fits both windows.
