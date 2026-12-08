# Single-slot Message 8 access for Class B SO

The fixture runs the same five AIS 1 scenarios for a stationary, direct-UTC
Class A vessel and a Class B SO vessel. Their applications bind and submit
one octet at 132 s, after the first position report and the entry period.
The nominal RATDMA window is slots 4951–5100. The four-second RF completion
deadline limits the effective last slot to 5099. Neither vessel sends an
autonomous report in the window. Both continue nominal 180-second reporting.

A scripted radio transmits Message 3 ITDMA announcements on AIS 1. The
fixture checks every decoded announcement's source slot, identity, channel,
target and span. For the first four cases, slots 4951–4953 are free, and
slots 4955–5099 are unavailable, leaving 4954 as the fourth candidate or
causing access refusal. A colocated radio sends the distant logical peer's
reported position so the fixture can isolate the geographic classification
from propagation loss.

| Stimulus | Class A | Class B SO |
|---|---|---|
| 4954 free | Four free candidates. RF at 4954. | Four free candidates. RF at 4954. |
| 4954 intentionally reusable | Adds 4954 with priority 2. RF at 4954. | Three free candidates. `AIS_NO_ACCESS`. |
| 4954 unavailable | Three free candidates. `AIS_NO_ACCESS`. | Three free candidates. `AIS_NO_ACCESS`. |
| 4954 allocated to a peer beyond 120 NM | Counts 4954 as free. RF at 4954. | Counts 4954 as free. RF at 4954. |
| 4954 lost after the first rejection | Retains 4953 and 4955, adds 4956 with priority 2, and transmits at 4956. | Retains only 4953 and 4955 and transmits at 4955. |

The loss case starts with four free slots at 4951 and 4953–4955, and
one reusable slot at 4956. Both profiles reject 4951. A peer with
unavailable position reserves 4954 in slot 4952, and the vessel decodes
that report before attempting slot 4953. The fixture checks the resulting
candidate membership, verifies that the end of the retained window stays
at 5099, and compares each local outcome with the received RF frame.

All ten configurations passed in debug mode with seed set 5 over 285
simulated seconds per configuration. The first position report was at
60.1067 s for both profiles. The second was between 240.2667 and 240.3200 s.
The separate C09 intermediate revision described by the plan has no
corresponding historical commit. The published W01 commit added the
application RATDMA path for both mobile profiles together.

```sh
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' -f 'M13716AisBinary8ClassBSoAccess\.test$'
```

[Protocol test](M13716AisBinary8ClassBSoAccess.test)
