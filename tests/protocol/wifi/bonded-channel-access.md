# Bonded channel access

Two stations associate with an 80 MHz AP and exchange a UDP datagram through it. A separate radio sends a finite 20 MHz interference pulse close to the originating station. RTS is disabled. The fixture checks the originator's EDCA grant callback, transmitted DATA mode, and end-to-end UDP delivery.

Five runs hold one channel busy across the first contention opportunity. Three occupy the secondary 20 MHz channel or either half of the secondary 40 MHz group on a VHT80 link. One occupies the primary channel. The last uses an HT-only station on the primary 40 MHz and occupies its secondary 20 MHz channel. The secondary cases require repeated grants at increasing simulation times while the queued packet remains in place, unnumbered and without the Retry bit. The primary case requires no DATA grant while the pulse is present. Every run requires wide DATA after the pulse clears and a delivered datagram.

Two more runs use a short pulse to put the end of secondary activity exactly one PIFS, or one simulation tick less than one PIFS, before a fixed 1.000034 s grant. At exactly PIFS, the first grant sends DATA. One tick short, HCF leaves the original packet queued and sends it after a later grant. Backoff optimization is disabled for these two boundary controls to keep the countdown fixed. The persistent HT40 case retains normal backoff optimization and zero contention windows.

The paired module fixture `Ieee80211BondedTxopWidth_1.test` checks positive-limit continuations with two queued frames. It records the granted TXOP and reservation for a same-width SIFS continuation and a primary-20 DATA exchange followed by a wider candidate that waits for a new grant. `Ieee80211BondedCca_1.test` separately covers grouped signal and energy detection thresholds and idle-history transitions.

The weak-primary run sends a 6 Mb/s OFDM frame received at approximately −83.72 dBm. The signal is above receiver sensitivity and below the fixed primary preamble-detection threshold. Before the fix, the station started a local transmission and aborted that reception. The run now requires the station MAC to receive the frame before it submits the queued VHT80 DATA.

The secondary access rule follows IEEE Std 802.11-2024, 10.23.2.5. The fixture uses one deterministic seed and its post-run check requires all eight protocol verdicts to pass.
