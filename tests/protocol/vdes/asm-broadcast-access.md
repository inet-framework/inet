# ASM broadcast service and autonomous access

> **Kind:** report · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [M.2092-2 statements](../../../doc/project/evidence/standard/itu-r-m2092-2/catalog.md), [VDES implementation plan](../../../plan/pending/vdes.md)

C3 binds an ASM socket to the broadcast MAC, then uses local radio observations and the UTC slot grid to schedule RF. A queued request gets one terminal outcome. Successful transmission is reported at local RF completion. The receiving MAC rejects corrupt frames before delivering application data.

| Test | Production path and assertion |
| --- | --- |
| [M20922AsmBroadcastDelivery.test](M20922AsmBroadcastDelivery.test) | Send an encapsulated AIS Message 8 and an ordinary ASM Message 2, then invalid and oversized requests. Compare physical message type, application identifiers, received data and terminal results. |
| [M20922AsmRatdma.test](M20922AsmRatdma.test) | Give the production access procedure seven candidates in one interval and eight in the next. Check a decline followed by exact-equality acceptance, last-candidate refusal, and invalidation with and without a replacement. Verify the actual RF slot in each case. |
| [M20922AsmChannelSelection.test](M20922AsmChannelSelection.test) | Submit successive observations with both channels clear, then remove availability from the next preferred channel. Observe alternation and fallback after a full selection interval. |
| [M20922AsmQuietTime.test](M20922AsmQuietTime.test) | Inject detectable bursts around the load thresholds, including one with a corrupted CRC. Check the quiet deadline from actual RF end and exclude below-threshold and wrong-band bursts. With one channel enabled, submit 51 ordinary broadcasts and verify the rolling allowance with actual RF. |
| [M20922AsmNetworkEntry.test](M20922AsmNetworkEntry.test) | Inject a real frame during startup, queue broadcasts and expire one. Check reception below 60 seconds and wait for startup before the queued send. |
| [M20922AsmQueueLifecycle.test](M20922AsmQueueLifecycle.test) | Submit requests before startup completes. Expire one and stop the station with the others queued. Restart and bind again. Check a fresh receive-only period and priority/FIFO order of the new requests. Match one terminal result per submitted request. |

```mermaid
sequenceDiagram
  participant App as ASM socket
  participant Mac as ASM MAC
  participant Radio as VDES radio
  App->>Mac: Submit broadcast
  Note over Mac: Listen for 60 s and build local observations
  Mac->>Mac: Select channel and build 235-slot interval
  Mac->>Mac: Evaluate RATDMA probability at candidate time
  Mac->>Radio: Send admitted frame
  Radio-->>Mac: Actual RF end
  Mac-->>App: Terminal local result
  Note over Mac: Wait for quiet time before the next selection interval
```

In the scripted availability fixture the probe changes the availability predicate and draws. Normal access takes candidates from locally observed RF, and the fixture still uses the production scheduler, transmitter and receiver. C2 has only scripted PHY access and has no socket or access scheduler.

The fresh debug library built on OMNeT++ 6.5.0. All nine VDES protocol test files passed with `opp_run_protocol_tests --load . -p inet -m debug --no-build -w '^tests/protocol/vdes$'`. The quiet-time fixture uses the configured load repetitions, and the lifecycle fixture restarts the station with a queue pending. The local artifacts are `asm-access-app-build-65.log` and `asm-access-protocol-65-ratdma.log` under `~/workspace/.codex-artifacts/inet-vdes-implementation/`.
