# Negotiated VHT aggregate recovery

Two stations associate with the AP on the primary channel. A burst of sixty UDP datagrams causes the production originator to negotiate an immediate 64-entry Compressed Block Ack agreement and forward data in A-MPDUs. The first aggregate from the AP carries three members. The fixture matches feedback to the same addresses, TID and sequence numbers, checks the response bandwidth against the measured exchange and checks delivery of every offered payload identity exactly once.

Twelve runs combine VHT20, VHT80, and fallback HT20 or HT40 with three reception outcomes. The AP stays on its 80 MHz block in both mixed-peer cases.

| Reception outcome | First feedback | Subsequent DATA |
|---|---|---|
| Clean | Immediate bitmap acknowledges all measured sequences. | The receiver delivers all sixty datagrams. |
| Damage inside the second MPDU | Immediate bitmap acknowledges the other measured sequences. | The next aggregate retries the damaged member and the receiver delivers all sixty datagrams. |
| SIG failure | The AP sends a BAR and receives an all-clear bitmap for the measured sequences. | The next aggregate retries all measured sequences and the receiver delivers all sixty datagrams. |

The error model targets the received aggregate addressed to the second station. The DATA fault uses the second member's delimiter-derived bounds. The header fault checks the SIG decision interval from 20 to 28 µs. At VHT80, the AP queues another wide DATA frame on a different TID in the same access category while the measured PPDU is on air. A secondary-channel pulse starts after the measured PPDU. The BAR and explicit bitmap still complete on the primary channel during the pulse. The wide retry and competing DATA wait for the secondary to clear.

Five runs vary where a pulse lands relative to the operating channel. With the VHT80 secondary 20 MHz or secondary 40 MHz occupied, the AP receives a primary-20 aggregate and waits to forward at 80 MHz. HT40 does the same with its secondary occupied. The primary-channel control prevents AP transmission during the pulse. In the VHT20 control, the AP begins its measured aggregate and receives its bitmap while the out-of-channel pulse is still active.

After the clean VHT80 unicast exchange, the first station sends a broadcast. The AP forwards the broadcast as group DATA and the second station receives it in legacy OFDM on primary 20 MHz.

Two further runs repeat the damaged-member case with an HT-only STA at 20 or 40 MHz. After recovery, the STA sends a Normal Ack HT probe on TID 5. The AP receives it at the corresponding width, and the UDP sink on the other station receives the probe.

Two isolated runs offer exactly four datagrams. The destination receives the first datagram before the AP transmits the other three together. In the VHT80 damaged-member run, the retry is a one-member A-MPDU containing only the missing sequence, with Retry set and EOF/Tag clear. In the HT40 failed-header run, the AP sends a primary-20 BAR with an empty pending queue and only the three measured MPDUs retained in progress. The retry contains all three. Both runs verify the bitmap and delivery of each of the four datagrams exactly once.

## Recovery after a damaged VHT delimiter

General runs 3 and 7 exercise VHT20 and VHT80 at seed set 0. The receiver's error model matches only the four-octet DATA region immediately before the second MPDU. The first and third MPDU regions and the SIG field stay intact. The test requires the first Compressed Block Ack to acknowledge the first and third sequence numbers, checks that only the second sequence is retried among the three, and confirms that all sixty offered datagrams arrive exactly once.

On the parent, the VHT parser stops at the failed delimiter. The Block Ack contains only the first sequence and the bitmap assertion fails. With the fix, the parser searches on four-octet boundaries within the PSDU and finds the third MPDU. The invalid delimiter remains in the reception history, so it still breaks the delimiter chain used for in-order release. The parser retains VHT placement checks after a valid S-MPDU or EOF padding marker. IEEE Std 802.11-2024, informative Annex O.2 and Figure O-1, describe the recovery scan.

```mermaid
sequenceDiagram
    participant A as AP
    participant S as Receiving STA
    A->>S: Three-MPDU VHT aggregate with the middle delimiter damaged
    alt Parent
        S-->>A: Compressed Block Ack for MPDU 1
    else Bounded delimiter recovery
        S-->>A: Compressed Block Ack for MPDUs 1 and 3
        A->>S: Retry MPDU 2
        Note over S: Deliver the recovered sequence in order
    end
```

## RTS width during secondary-channel interference

General run 18 uses an 80 MHz VHT AP and an HT40 station. The AP selects primary-20 DATA and leaves the RTS rate at its default. A pulse occupies the adjacent 20 MHz segment while the AP forwards one UDP datagram. The test checks the outgoing RTS width, the received RTS, CTS, and DATA waveforms, and delivery before the pulse ends. On the parent, the AP submits an HT40 RTS and fails the first assertion. The HT40 aggregate control still exercises default-rate non-HT protection.

Run the [fixture](common/WifiNegotiatedAmpduExchange.test) in debug or release with `opp_run_protocol_tests --load . -p inet -m debug -w '^tests/protocol/wifi$' -f 'WifiNegotiatedAmpduExchange\.test$'`. The post-run check requires 25 passing protocol verdicts.
