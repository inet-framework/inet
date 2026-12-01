# Size protected Basic DATA

The configured A-MSDU limit can admit a queue prefix whose complete MPDU is too long for the Basic ACK policy or the current reservation. The aggregate policy now tests each prefix with the actual header, FCS and inter-subframe padding included. HCF budgets the opening RTS, CTS and SIFS before selecting DATA. If a smaller prefix would leave room for a predictable BAR and reply, the preview uses that space for feedback.

- `WifiBasicContinuationAggregateLimit.test` fills the station queue during an exchange with its AP. With the Basic byte limit binding, the station sends a 2,132-byte two-subframe A-MSDU one SIFS after the Block Ack.

  Two further runs give the station room for a pair. With seed 0, a 4 ms TXOP and a 2,500-byte A-MSDU limit, the stock data service sends both MSDUs. A service that allows only one MSDU through its original `prepareFrame(queue, allowAggregation)` override sends a 1,066-byte MPDU. Both runs inspect the A-MSDU Present bit, complete length and transmission time one SIFS after the bitmap.

  Two runs replace the ACK policy with a subclass that overrides the original packet-based eligibility method. One permits a 2,132-byte A-MSDU even though its inherited length limit is 1,200 bytes. The parent of the sizing change sends that pair, while the initial sizing implementation sends a 1,066-byte single MSDU. The second policy rejects any A-MSDU and the fixture checks that none is sent in the immediate post-bitmap window. Both policies inspect the actual A-MSDU Present header field.

  A third policy accepts a pair but rejects a 3,184-byte three-MSDU aggregate. The fixture confirms that it sees the larger candidate during the second burst and observes the 2,132-byte pair at SIFS after the bitmap. The initial sizing implementation rejects the larger candidate without sending a fitting prefix in that window.

  ```mermaid
  flowchart LR
      BA["Basic Block Ack arrives"] --> Select["Prepare the continuation"]
      Select --> Stock["Stock service permits a pair"]
      Select --> Single["Custom service permits one MSDU"]
      Select --> Accept["Custom ACK policy accepts the pair"]
      Select --> Reject["Custom ACK policy rejects aggregates"]
      Select --> Prefix["Custom ACK policy rejects three MSDUs"]
      Stock --> A["2,132 bytes, A-MSDU Present"]
      Single --> B["1,066 bytes, A-MSDU Present clear"]
      Accept --> A
      Reject --> C["No rejected aggregate after the bitmap"]
      Prefix --> A
  ```

- `WifiBasicContinuationAirtimeLimit.test` queues several 1,000-byte application messages during the first Basic DATA. At 6 Mbps, the remaining airtime in the 4 ms TXOP permits a single MSDU. The fixture checks that the station sends a 1,066-byte MPDU with the A-MSDU Present bit clear one SIFS after the Block Ack.
- `WifiBasicOpeningAggregateLimit.test` covers the size and airtime limits for the DATA immediately following CTS. It checks the complete MPDU length and Basic ACK policy. `WifiBasicOpeningBarBudget.test` checks the first aggregate and BAR in the same TXOP and covers later DATA after a reply.
- `WifiBasicPostBarContinuation.test` repeats the RTS-opening exchange with a low RTS threshold and with the default threshold. The default-threshold case checks that HCF protects the opening even though the ordinary threshold would allow direct DATA.
- `WifiBasicTxopAdmission.test` checks actual TXOP and TXNAV bounds for every accepted continuation and still requires refusals. With a 300 µs single-protection limit the additional opening protection leaves no continuation, while the 3 ms control admits protected continuations.

```mermaid
flowchart TD
    Queue["Queued MSDUs for one Basic agreement"]
    Queue --> Budget["Subtract protection and predictable feedback airtime"]
    Budget --> Prefix["Fit an A-MSDU prefix by encoded length and PHY duration"]
    Prefix --> Send["Send DATA and any reserved feedback in the grant"]
```

Two further runs of `WifiBasicOpeningAggregateLimit.test` configure a subclass that overrides only the original queue selector. At 54 Mbps it can refuse aggregation or select just two MSDUs while the grant has room for three. After CTS the station must send a single 1,066-byte MPDU or the selected 2,132-byte pair, respectively. Both cases check the A-MSDU Present bit and Basic ACK policy.

```mermaid
flowchart LR
    Q["Queued MSDUs for one peer and TID"] --> P{"Configured selector"}
    P -->|Refuse| S["DATA after CTS carries one MSDU"]
    P -->|Select two| A["DATA after CTS carries exactly that pair"]
```

For a fresh aggregate opening, RTS protects a preview while its source MSDUs stay in the queue. When CTS arrives, HCF selects the fitting prefix using the current DATA mode, the remaining TXOP and the received CTS Duration/ID. If RTS fails, HCF charges the first eligible MSDU with the RTS failure and leaves the other previewed sources queued.

`WifiBasicOpeningTightTxop.test` uses a 2,986 µs TXOP. In the first run at 6 Mbps, the nominal forecast admits a 2,132-byte A-MSDU. The earlier model finished DATA about 0.992 µs after the TXOP limit. The test requires the eventual DATA to use the previewed sequence number and checks every accepted fresh A-MSDU against the actual TXOP deadline.

```mermaid
flowchart LR
    Input["Queue a burst behind an established agreement"] --> Action["Receive CTS and size DATA against both live limits"]
    Action --> Result["Send QoS DATA and check every fresh aggregate finishes inside the TXOP"]
```

On the second run the radio tap drops CTS for the first fresh aggregate. At the RTS timeout the fixture lowers the DATA rate from 54 to 6 Mbps. It requires the eventual DATA to carry the previewed sequence number and the original first IPv4 datagram. It also checks fresh aggregate airtime at the lower rate.

```mermaid
flowchart LR
    Preview["Preview a fresh aggregate at 54 Mbps"] --> Timeout["Lose CTS and lower the DATA rate to 6 Mbps"]
    Timeout --> Recover["Charge the first MSDU and retain the later queued sources"]
    Recover --> Check["Observe QoS DATA with the original queue-head sequence"]
```

The last two runs use a 24 Mbps CTS forecast at the station and a 6 Mbps CTS at the AP. With 10-byte application messages, neither the aggregate nor the queue head fits the first CTS. The next RTS protects a single preview while the original head is still queued, and budgets the observed CTS airtime. With 100-byte messages, one MSDU fits the first CTS. The fixture lowers the selectable DATA rate immediately before transmission and requires the admitted mode on the air. Both runs check the received CTS covers SIFS and DATA, and identify the original IPv4 datagram at the AP.

```mermaid
flowchart LR
    CTS["AP sends CTS at 6 Mbps"] --> None["Neither frame fits"]
    None --> Retry["New grant protects the queued head alone"]
    CTS --> One["One MSDU fits"]
    One --> Send["Send at the admitted DATA mode"]
    Retry --> Receive["AP receives original head"]
    Send --> Receive
```

**Observed failures.** On the [parent used for the original sizing comparison](https://github.com/mgonzalezlopezudc/inet/commit/63d3761c6a7341d3f04759f9e3db8d0fd301257d), runs 2 and 3 both fail the AP assertion for a single Block Ack MPDU with the previewed sequence number and the original IPv4 datagram. The same fixture passes on the [corrected PR tip used in that comparison](https://github.com/mgonzalezlopezudc/inet/commit/d13da89621061ceea37301bd6e52e1ea6a5b1659). The AP receives the original head after two RTS attempts in run 2 and one attempt in run 3.

The two specific opening failures reproduce with the PR fixture on the [historical PR tip](https://github.com/mgonzalezlopezudc/inet/commit/aa9314b3ecf84232087076c74b3b86f6a7ed7763). Its original fixture covers runs 0 and 1. Use the [fixture pinned at the sizing commit](https://github.com/mgonzalezlopezudc/inet/blob/602f0d55a41d648e7e4d1b917c0fadb2ea7ddf2a/tests/protocol/wifi/common/WifiBasicOpeningTightTxop.test) for the asymmetric CTS cases. Run them separately because the run 2 error stops a batched execution.

From the PR checkout with the OMNeT++ and opp_repl environment loaded, build and run the historical comparison in a temporary worktree.

```sh
git fetch https://github.com/mgonzalezlopezudc/inet.git aa9314b3ecf84232087076c74b3b86f6a7ed7763
scratch="$(mktemp -d)"
git worktree add --detach "$scratch/inet" FETCH_HEAD
cd "$scratch/inet"
source setenv
make MODE=release -j4

fixture=tests/protocol/wifi/common/WifiBasicOpeningTightTxop.test
for run in 2 3; do
    git show "602f0d55a41d648e7e4d1b917c0fadb2ea7ddf2a:$fixture" |
        sed "s/^%extraargs: -r 0\.\.3$/%extraargs: -r $run/" >"${fixture%.test}Control${run}.test"
done

opp_run_protocol_tests --load . -p inet -m release --no-build \
    -w '^tests/protocol/wifi$' -f 'WifiBasicOpeningTightTxopControl[23][.]test$'
```

The runner reports two failures and exits with status 1. In `tests/protocol/wifi/work/WifiBasicOpeningTightTxopControl2/test.err`, the fixture rejects the second RTS because it must protect a single preview of the still-queued head. In the corresponding `WifiBasicOpeningTightTxopControl3/test.err`, the fixture rejects DATA at the assertion that the single MSDU must use the admitted mode and fit the received CTS.

For the sizing parent comparison, use `63d3761c6a7341d3f04759f9e3db8d0fd301257d` as the worktree revision and run the same commands from `cd` onward. Both cases report the AP assertion failure in their respective `test.out`. These release checks used seed set 0, OMNeT++ `6.4.0aipre2` build `260526-7b9114f72c`, and opp_repl `78dcb602f7`.

**Coverage.** Runs 2 and 3 exercise a fresh Basic A-MSDU opening under single protection with a positive TXOP limit. Both use the same 24 Mbps forecast and 6 Mbps CTS response. The evidence covers these two packet sizes and the rate change injected immediately before DATA submission in run 3.

Scenario 15 of `Ieee80211CompressedBlockAckAdmission_1.test` exercises the Basic opening with a rate control that alternates 24 and 6 Mbps. When the second rate decision rejects the aggregate, the first RTS protects one numbered MSDU while the second source is still queued. The first DATA must carry the original queue-head payload.

```mermaid
flowchart LR
    Prepare["Two queued MSDUs fit at 24 Mbps"] --> Recheck["The aggregate exceeds the budget at 6 Mbps"]
    Recheck --> Send["Send one numbered MSDU and keep the second queued"]
```
