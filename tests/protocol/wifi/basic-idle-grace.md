# Retain Basic agreements during a short idle gap

When the queue and outstanding DATA for a Basic agreement drain, HCF can defer transfer-completion DELBA for a configured idle grace. New DATA for that peer and TID cancels the deadline. Agreement teardown or association reset clears that state. The default of zero uses the immediate completion path.

`WifiBlockAckTransferCompletion.test` sends a small transfer with an ordinary window or a one-position window. It repeats each setup at zero and 5 ms grace, with feedback batching disabled. It checks the last Block Ack, the DELBA time and its acknowledgment. The parent starts DELBA directly after the final bitmap and cannot satisfy the 5 ms timing assertion. The window case also checks feedback before the sender can use the next position.

```mermaid
sequenceDiagram
    participant STA as Originator
    participant AP as Recipient
    AP->>STA: Final Basic Block Ack
    Note over STA: Configured grace starts when DATA drains
    STA->>AP: DELBA after the deadline
    AP->>STA: ACK
```

Two more runs use the ordinary window and add a matching DATA burst at 1.003 s. The opening burst starts at 1 s. At 5 ms grace, the first relevant originator transmission after the opening bitmap must be Basic DATA to the same AP and TID. A DELBA or a new ADDBA request at that point fails the reuse assertion. The test then observes the second bitmap and checks the grace before the final DELBA. The parent tears the agreement down before the second burst, as the zero-grace control does. The control checks that the subsequent DATA uses Normal Ack and is acknowledged. The second burst sends one datagram, so the originator has no queued successor that would trigger a new ADDBA exchange.

```mermaid
flowchart LR
    A["The opening burst drains and the AP sends its final bitmap"]
    A --> Grace["5 ms grace keeps the agreement for DATA at 1.003 s"]
    A --> Immediate["Zero grace sends DELBA before the second burst"]
    Grace --> Reuse["The second burst sends Basic DATA on the same agreement"]
    Reuse --> Finish["The second bitmap starts a new grace before DELBA"]
    Immediate --> Normal["The second burst uses Normal Ack"]
```

The reuse comparison covers one originator, one recipient, and one TID.
