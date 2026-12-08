# Decoded report band metadata

Plan C8 preserves the received physical band on the decoded report. A channel-management message can retune the station while the MAC observes the message. Before C8, reading the current channel after that observation could label the report with the new frequency. The report now carries the frequency and bandwidth from its received packet. A packet without a physical band keeps the existing configured-frequency fallback with an unset bandwidth.

`M13716AisGmskRetune.test` checks that the message 22 report retains AIS 2 and that the later position carries the regional frequency. It compares arrival boundaries with the actual bursts. `M13716AisParallelReception.test` checks the two conventional bands and their bandwidths.

```mermaid
sequenceDiagram
    participant R as Radio
    participant M as AIS MAC
    participant O as Reporting observer
    R->>M: Message 22 with physical AIS 2 band
    M->>M: Decode and apply retune
    M->>O: Decoded report retaining AIS 2 band
    R->>M: Position on regional band
    M->>O: Position retaining regional band
```

`AisDecodedBandFallback.test` injects an encoded position without a band indication into the production MAC. It checks the configured AIS 1 fallback, unset bandwidth and arrival boundaries. The recorder on that station produces an empty file and counts the unverified band. Run the three cases with `opp_run_protocol_tests --load . -p inet -m debug -w '^tests/protocol/ais$' -f '(AisDecodedBandFallback|M13716Ais(GmskRetune|ParallelReception))\.test$'` with a fresh debug library. The MAC fallback, recorder check and both RF tests passed in debug mode. Diagram rendering remains to be recorded.
