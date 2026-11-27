# Budget a Basic fragment and its feedback before expiry

The batching deadline can make feedback urgent when an outstanding fragment's lifetime is shorter than the remaining delay. With airtime-aware feedback, HCF checks whether the next numbered fragment and the BAR plus reply can both complete before the earliest expiry and the TXOP deadline. The sender also needs a reservation for the next fragment. The option defaults to false.

`WifiBasicFragmentFeedbackAirtime.test` uses a 2,500 B payload, a 250 B fragmentation threshold, seed 9, and a 20 ms batch delay. The parent sends BAR directly after the first Basic fragment when the feedback becomes urgent. With the option enabled and a 10 ms DATA lifetime, fragment one of the same sequence and TID follows fragment zero. The fixture checks the subsequent BAR and matching Block Ack, including their TXOP identity.

With the option enabled and the DATA lifetime shortened to 1 ms, the next fragment and feedback would exceed the expiry bound. The fixture requires BAR to be the next frame and checks its matching reply in the original grant. The disabled 10 ms control also requires the BAR and reply in the original grant.

```mermaid
flowchart TD
    DATA["First Basic fragment becomes outstanding"]
    DATA --> Default["Option disabled or lifetime too short"]
    DATA --> Check["Option enabled and the fragment plus feedback fit"]
    Check --> Fit["Send fragment one in the original grant"]
    Default --> BAR["Send BAR in the original grant"]
    Fit --> BAR
    BAR --> BA["Receive matching Basic Block Ack in the original grant"]
```

The test covers the fitting exchange, the disabled option, and refusal on the lifetime bound. Its observations apply to the fixed seed and single-protection scenario.
