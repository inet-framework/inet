# JANUS coverage

> **Kind:** ledger · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [JANUS checks](../../protocol/janus/checks.md), [Verification categories](categories.md)

| Feature | Status | Executed evidence |
| --- | --- | --- |
| JANUS-F-BASELINE | Supported for logical packets | Exact byte vector, CRC rejection, field widths and inspection |
| JANUS-F-TIMING | Abstract timing verified | 1.1 s original-band transmission with 0.2 s preamble and 0.9 s data |
| JANUS-F-ACCESS | Partial | Fixed-background observation, delayed access, guard, deterministic contention and exhaustion |
| JANUS-F-SHARED-BAND | Model guard verified | Deferred access following recent busy energy |
| JANUS-F-SCHEDULE | Receive-side subset verified | Both interval tables, same-time reservation, corrupt announcement and one-repeat prediction |
| JANUS-F-EMERGENCY | Head-of-line bypass verified | Two emergency transmissions followed by ordinary access |

The model uses a fixed background value. The [test scenarios](../../../../../tests/protocol/janus/access.md) cover in-band measurement and access decisions with that value. Adaptive background estimation remains outside the model.
