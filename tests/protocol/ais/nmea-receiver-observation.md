# Receiver-local AIS NMEA observation

Plan C9 records the decoded reports delivered to a selected station and the station's own MAC submissions. In `AisNmeaObservation.test`, a scripted sender emits positions on AIS 1 and eleven two-slot voyage reports on AIS 2. A nearby receiver decodes the reports and a second receiver has sensitivity set high enough to miss them. The sender writes VDO sentences, the successful receiver writes VDM sentences and the loss receiver's file stays empty. The voyage reports exercise multipart sequence identifiers 0 through 9 and back to 0. A single-sentence position between multipart groups leaves the identifier unchanged.

```mermaid
sequenceDiagram
    participant S as AIS sender
    participant R as Successful receiver
    participant L as Loss receiver
    S->>S: Record MAC submission as VDO
    S->>R: AIS burst
    S--xL: AIS burst below sensitivity
    R->>R: Record decoded report as VDM
```

`M13716AisGmskRetune.test` records the successful AIS 2 reports through the existing retune exchange. It expects two channel B sentences and skips the later regional-band position. `AisDecodedBandFallback.test` injects a valid frame without physical-band metadata and checks that the receiver recorder writes no sentence.

The observation test additionally injects an independently framed Message 1 with nonzero bits that the typed serializer discards. The receiver's VDM retains the exact 168 input bits. The fallback and regional tests each assert one skipped report. A combined debug run passed these cases and `AisNmeaEncoding.test` using the current library. Run the focused cases with `opp_run_protocol_tests --load . -p inet -m debug -w '^tests/protocol/ais$' -f '(AisNmeaObservation|AisDecodedBandFallback|M13716AisGmskRetune|AisNmeaEncoding)\.test$'`. Independent output decoding and rendered diagrams remain to be recorded.
