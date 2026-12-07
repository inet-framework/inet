# Class A reporting

C4 derives Class A report times and static data transmission. The anchored
case observes alternating channels and the three-minute interval in position
reports. Its extended ITDMA field points past the normal short increment
range. The static case receives a complete 424-bit Message 5 and verifies
the configured vessel name. Both drive the vessel and production radio
configuration.

The static case also runs across the first daily manufacturer report. The
shore decodes two Class A Message 24 Part B reports with the vessel MMSI and
configured 42-bit manufacturer identifier. The first is transmitted within
12 minutes of startup. The second follows the first by 24 hours plus the
slot-access delay. Exactly two Message 24 reports rule out a Part A report
or an early repeat in this run.

```mermaid
sequenceDiagram
    participant V as Class A vessel
    participant S as Shore receiver
    Note over V: Start and enter the link
    V->>S: First Message 24B within 12 minutes
    Note over V: Wait 24 hours, then select an eligible slot
    V->>S: Repeat Message 24B with the same manufacturer ID
```

[Anchored position reports](M13716AisClassAReporting.test) · [Static reports](M13716AisClassAStaticReport.test)
