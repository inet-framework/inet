# Autonomous terrestrial access

A vessel outside an active terrestrial service area uses the default upper-leg map from M.2092-2 Figure 28. Its data chain listens at 161.8375 MHz with 100 kHz bandwidth. The two bulletin chains remain active. At a service-area transition, the MAC applies the newly selected map, interrupts outstanding exchanges bound to the old map, and leaves queued requests eligible for fresh access.

```mermaid
sequenceDiagram
    participant Source
    participant Destination
    Source->>Destination: Message 90 on upper RAC
    Destination->>Source: Message 4 on upper RAC
    Note over Source,Destination: The grant activates at its advertised frame
    Source->>Destination: Fragments on the assigned DC
    Destination->>Source: Message 13 and continuation grant on DSCH
```

In the broadcast path, the sender selects the lane and emits Messages 90 and 4 together on RAC. Other vessels acquire that assignment from the decoded composite and reassemble its one-frame broadcast. A receiver of an addressed request randomly chooses an available lane. Third parties use the effective frame of decoded grants and their observation hold when evaluating current-frame RAC reuse. This profile permits reuse of free DC positions in the current TDMA frame and schedules dedicated RAC opportunities across the applicable selection interval.

The default autonomous selection interval is 235 physical slots. The ship is allowed one short-data RF burst per absolute frame. An addressed short acknowledgment must use the upper leg and an eligible RAC opportunity within the request's snapshot of the response window.

| Fixture | What it checks |
|---|---|
| `M20922VdeTerAutonomousBroadcast.test` | Compound RAC signaling, one assigned frame, byte-exact delivery at two vessels, and rejection above the one-frame maximum. |
| `M20922VdeTerAutonomousAddressed.test` | Actual RAC exchange and assigned DC/DSCH over multiple frames. Physical loss of every transmitted matching grant exercises bounded solicitations and prevents data RF. |
| `M20922VdeTerAutonomousShortData.test` | Peer RAC short data and replies, per-frame RF limit, and rejection of an otherwise matching reply on the lower leg. |
| `M20922VdeTerAutonomousResourceReuse.test` | Third-party grant observations before and after activation. Actual traffic reuses free DC opportunities while observing a separate granted data lane in both maps. |
| `M20922VdeTerCoverageTransition.test` | A board expires during an assigned transfer and a fresh upper-leg transfer succeeds. The radio variant starts an old-band reception before the switch, starts a new-band transmission before its arrival, and checks old reception abort, new reception acquisition, and post-switch BBSC reception. |
