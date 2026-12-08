# Physical reception band metadata

Plan C7 adds the reception's frequency and bandwidth to the packet delivered by the AIS receiver. The medium already records the physical reception band. The added indication preserves that information when the receiver creates the packet.

`M13716AisGmskRetune.test` observes the packet at reception completion and compares its indication with the actual scalar reception. It covers the AIS 2 command and the later regional-band position. Bursts cancelled during retuning remain cancelled. `M13716AisParallelReception.test` checks both conventional channels while preserving the original collision assertions.

```mermaid
sequenceDiagram
    participant M as Radio medium
    participant R as AIS receiver
    participant MAC as AIS MAC
    M->>R: Scalar reception with frequency and bandwidth
    R->>R: Create received packet and copy band indication
    R->>MAC: Deliver packet with physical band
```

Run the selected tests with a freshly built debug library using `opp_run_protocol_tests --load . -p inet -m debug -w '^tests/protocol/ais$' -f 'M13716Ais(GmskRetune|ParallelReception|GmskReception)\.test$'`. The checks establish reception metadata. They do not establish channel-management compliance. Execution and diagram rendering remain to be recorded.
