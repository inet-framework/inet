# ASM addressed, geographic and repeat delivery

The sender's addressed ID allocation is per peer and channel and serves both Message 3 and Message 4. Message 3 advertises one ACK return in its last one to three data bursts. Message 4 uses one ordinary RATDMA reply search on the channel on which it arrived. Both reply paths use Message 5 in Link ID 5. The scheduled reply must match the sender's reserved opportunity. An individual reply must match the peer, channel and session and arrive within the sender's 16-second response window.

```mermaid
sequenceDiagram
    participant Sender
    participant Receiver
    Sender->>Receiver: Message 3 data, selected ACK return
    Receiver->>Sender: Message 5 at return, NACK mask
    Sender->>Receiver: Retry block 0 and unconfirmed blocks
    Receiver->>Sender: Same-channel response for the retry
```

In the scheduled path, receiver state extends through the original attempt's fourth UTC frame. Each ACK describes its attempt. The sender retains confirmations from earlier attempts and checks the whole retry against the separate 22-slot rolling allowance. An individual retry follows an unfulfilled ACK window and can deliver a duplicate indication. A scheduled broadcast with a repeat sends a second full chain on the same channel and session and delivers the assembled payload once. The receiver can assemble bytes from either pass.

Message 6 positions are signed tenths of arcminutes with inclusive bounds. A western longitude greater than the eastern longitude defines a rectangle crossing the antimeridian. The geographic predicate uses the current position from the node's reporting module.

| Fixture | Observed behavior |
|---|---|
| `M20922AsmAddressedDelivery.test` | Same-channel ACKs, concurrent addressed sessions with different IDs, an erased first individual ACK, one actual retry and two individual indications. The scheduled ACK completes only the scheduled request. |
| `M20922AsmRetransmission.test` | One- and two-block selective retransmissions, cumulative confirmations, a repeated NACK, the actual reserved ACK return, and terminal failure after loss of a scheduled ACK. |
| `M20922AsmRetryAllowance.test` | A received NACK demands more than 22 slots. The sender produces no retry RF and ends the request. |
| `M20922AsmScheduledMessages.test` | Both passes keep the same session and channel. One receiver reconstructs missing bytes from the repeat. Another first receives data on the repeat. |
| `M20922AsmGeographicalMulticast.test` | Inside, outside and inclusive-boundary reception for a local rectangle, with a second scenario crossing the antimeridian. |
| `M20922AsmFrameEncoding.test` | Independent Message 5 vector using the A3-8 example's identifiers, quality and session. |

Receiver history rollover with ID wrap, stale ACK injection and simultaneous saturation of both allowance counters remain open fixture variants.
