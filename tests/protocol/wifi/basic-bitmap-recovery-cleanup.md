# Basic Block Ack retry cleanup

`WifiBasicBitmapRecoveryCleanup.test` uses an active Basic agreement with at least two outstanding DATA MPDUs. The fixture records an RTS failure for each one, clears the last MPDU's bitmap bit, and passes the partial reply to HCF. The counters for the acknowledged MPDUs clear while the unacknowledged one keeps its prior failure and is retried.

```mermaid
flowchart LR
    A["Two or more outstanding MPDUs each have an RTS failure"]
    A --> B["HCF receives a Basic bitmap with one bit clear"]
    B --> C["Acknowledged MPDUs have zero retry counters"]
    B --> D["The unacknowledged MPDU retains its counter and retries"]
```

The parent removes acknowledged DATA without clearing its retry state. The earlier recovery code also assumed that a DATA retry completed by Normal Ack always had a local failure counter. Basic feedback can make a DATA MPDU retryable without recording a Normal Ack failure. The success path uses zero in that case and clears both counters for the acknowledged MPDU. The later protected DATA sizing fixture exercises this fallback with rate control enabled.

The bitmap fixture supplies the preceding RTS failures directly. It verifies the HCF receive transition and per-MPDU cleanup using a real exchange. The peer-identity module fixture covers a counter for another receiver with the same sequence and TID.
