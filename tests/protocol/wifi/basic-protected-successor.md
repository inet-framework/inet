# Reserve eligible DATA in a Basic Block Ack exchange

IEEE Std 802.11e-2005 §7.2.1.7 permits a Basic BAR to reserve airtime beyond SIFS and the immediate reply. In a positive single-protection TXOP, HCF can include airtime for a direct DATA successor of the same peer and TID. Previewing queued DATA leaves sequence allocation and queue ownership untouched. After applying the bitmap, HCF checks the actual candidate against the received Duration/ID, TXOP budget and TXNAV.

`WifiBasicBarOpeningContinuation.test` gives an associated station a 350 µs TXOP. The opening RTS/CTS and DATA consume enough airtime that the required BAR must contend separately. The test matches the receiver and TID in the next grant, checks that the reply leaves a reservation, and requires fresh DATA in that grant. Before the change the BAR makes a reply-only reservation, so the reply assertion detects the missing continuation.

`WifiBasicPostBarContinuation.test` gives the station a 4 ms grant so the first DATA and the BAR fit after RTS/CTS. It observes the BAR at SIFS and checks that the next DATA follows the Block Ack by one SIFS, fits its carried reservation and uses the original grant. On the reply-only implementation, the successor uses a fresh grant instead.

The propagation cases use a 1 µs delay in each direction and check the actual Block Ack arrival time. With `basicPostBarResponseRoundTripTimeBound = 2us`, the sender includes that allowance in the BAR reservation and the next DATA ends by both the sender's BAR endpoint and its TXOP deadline. With the allowance set to zero, the same DATA needs a fresh grant. The previous timing calculation overruns the BAR endpoint in the delayed cases because it omits the round trip in the forecast and the leading SIFS in the live TXNAV check.

`WifiBasicPostBarReservation.test` uses a short grant where the BAR reserves only the reply. Its control requires the next DATA in a later grant. `WifiBasicBarReservation.test` checks that the earlier DATA's Duration/ID covers the feedback exchange.

`WifiBasicPostBarReselection.test` extends the existing bitmap and shortened-reply cases to fragmented traffic. Its tap reports the first fragment missing. When the retry fits, the same sequence and fragment numbers transmit after SIFS in the current grant. When the tap shortens the carried reservation to 20 µs, the retry uses a later grant. Both fragment cases fail on the reply-only implementation at the assertion that the BAR advertises room for a follow-on exchange. The separate queued-source case checks the replacement's identity and sequence number.

```mermaid
sequenceDiagram
    participant STA as Originator
    participant AP as Recipient
    STA->>AP: Basic BAR with reply and DATA airtime
    AP->>STA: Bitmap and remaining Duration/ID
    alt Reply and local reservation cover the selected DATA
        STA->>AP: Same-agreement DATA after SIFS
    else Reply reserves no DATA
        Note over STA: End the grant and contend for DATA
    end
```

The three changed protocol fixtures pass in release mode. Alongside the unchanged short-grant and BAR reservation controls, they cover production frame order, the reply duration and the sender's grant decision. The throughput comparison comes from a separate showcase run.
