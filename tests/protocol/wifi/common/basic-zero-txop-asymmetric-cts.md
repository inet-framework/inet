# Basic DATA after a slower CTS

`WifiBasicZeroTxopAsymmetricCts` associates two stations with an AP and sends
two unfragmented DATA frames back to back under an accepted Basic agreement.
The first DATA opens a zero-limit TXOP. Its following DATA keeps the group
below the feedback threshold. Both runs use 6 Mbps CTS at the AP.

The matched 6 Mbps prediction sends DATA after the first CTS. With a 24 Mbps
prediction, the 6 Mbps CTS uses 16 µs more airtime than HCF budgets, so DATA
cannot fit. The parent protects fragments and sends this unfragmented DATA
below its RTS threshold, so the opening RTS is missing. Enabling protection
alone exposes a second failure. With the predicted CTS cost in every grant,
the next RTS repeats the short reservation and fails the next-grant assertion.
HCF remembers the received CTS cost for
that MPDU. The next RTS reserves enough time, DATA fits after SIFS, and the
bitmap acknowledges it.

```mermaid
flowchart TD
    Start["Queue Basic DATA at zero TXOP limit"]
    Start --> Matched["Predict and receive 6 Mbps CTS"]
    Start --> Asymmetric["Predict 24 Mbps and receive 6 Mbps CTS"]
    Matched --> First["First reservation fits DATA"]
    Asymmetric --> Refuse["Refuse DATA in the short grant"]
    Refuse --> Predicted["Reusing the prediction repeats the short RTS Duration"]
    Refuse --> Fixed["Next RTS covers the received CTS cost"]
    First --> Check["DATA fits at SIFS and the bitmap acknowledges it"]
    Fixed --> Check
```

The test observes the live RTS, accepted CTS, DATA and bitmap at the
station MAC. It covers the slower-than-predicted CTS and a matched-rate
control, with immediate feedback at an empty queue.
