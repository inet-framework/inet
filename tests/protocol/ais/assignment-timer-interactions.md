# AIS assignment timer interactions

The [expiry fixture](M13716AisAssignmentExpiry.test) sends Message 16 near
86 s to MMSI 244001001. Increment 0 and offset 120 prescribe 120 reports
per ten minutes. The Class A vessel travels at 5 m/s. The assertion
uses the first assigned transmission as the origin of the randomized
four-to-eight-minute lifetime. The upper observation bound allows six
additional seconds for the next five-second position opportunity and
clear-channel slot selection. Three seed sets exercise the return to
the approximately 10 s autonomous cadence.

```mermaid
sequenceDiagram
    participant S as Shore
    participant V as Underway Class A vessel
    S->>V: Message 16 with offset 120 and increment 0
    V-->>S: First assigned Message 2 starts the lifetime
    Note over V: Assigned reports continue until randomized expiry
    V-->>S: First visible autonomous report after expiry
```

The [repeated quiet fixture](M13716AisRepeatedQuietCommand.test) sends two
Message 23 commands near 86 and 116 s. Both select the Class B CS station
by geography and station type 5 and prescribe reporting interval code 7.
The quiet fields are 2 and 4 minutes. The test anchors both deadlines
to actual decoded receipt and requires resumed reporting before the
deadline that would result from extending the original quiet period.

```mermaid
sequenceDiagram
    participant S as Shore
    participant V as Underway Class B CS vessel
    S->>V: Message 23 with two-minute quiet request
    S->>V: Message 23 with four-minute quiet request during silence
    Note over V: The original two-minute quiet period runs to completion
    V-->>S: Position report before the extended deadline
```

The fixtures use ITU-R M.1371-6 §§ A2-4.3.2, A7-3.14, A7-3.21, and
A6-4.3.3.3.2. The [relative-rate case](M13716AisClassBCsAssignmentQuiet.test)
covers a new quiet request after the earlier assignment.
