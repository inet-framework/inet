Changing Packet Length
======================

.. TODO

  tplx -> tpx
  ha csak mondjuk az app csomaghossza valtozott 1-rol 2-byte-ra, ethernet padding miatt min csomag length 64
  vagy
  tplx -> px
  ha nagyobb a valtozas

  workflow -> ha megváltoztatjuk a csomag hosszát de belefér a min ehternet frame-be akkor az az expectation hogy nem változik meg a fingerprint (a csomag hossza a network-ön nem változik) és így az időzítések se
  de ha nagy a változás akkor igen

  TODO minden stepnél -> expectation -> a mögöttes gondolkodás

  l -> minden eseménynél figyelembe veszi a csomag hosszát

  mit gondolsz az adott change-nél

  so

  - what happens when you change the packet length? the tplx fingerprints change
  - the packet length is part of the ingredients
  - it affects fingerprints in all stages of the packet -> as it travels down the protocol stack
  - so the packet length should be dropped
  - what is the point in this ? you change the header length and you think it doesnt alter the model
  and want to make sure it doesn't ? or just show what fingerprints break or not break when
  the packet length is changed
  - the thinking is that when the packet is small it doesn't break the fingerprints

  - change something in the model that causes the packet length to change, e.g. a change in a protocol header

Some changes in the model, e.g. adding fields to a protocol header, can cause the packet lengths to change.
This in turn leads to changes in the ``tplx`` fingerprints. The ``l`` stands for packet length, and the length of packets anywhere in the network (inlcuding host submodules) is taken into account at every event.
If we drop the packet length from the fingerprint ingredients, the fingerprints might still change due to the different timings of the packets.

.. **TODO** is there a missing logical step here? that we drop the packet length from the fingerprints to see if the model behaves the same way as before?

.. **V1** Even if we drop the packet length from the fingerprint ingredients, the fingerprints might still change due to the different timings of the longer/shorter packets/frames.

.. Our expectation is that we change the packet length, but if the packets are small and still fit in a minimum Ethernet frame size of 64 bytes, the frame is padded, and the packet length change doesn't matter in terms of fingerprints/doesn't affect fingerprints. If the packet is smaller than the minimum ethernet size, the frame is padded.

.. However, packets that are small enough to fit in a minimum-size Ethernet frame are padded

However, small packets are padded to fit into a minimum-size Ethernet frame of 64 bytes.
In this case, the changed protocol header size wouldn't affect ``tpx`` fingerprints, as the Ethernet frame sizes, and thus the timings, are the same.
A similar padding effect happens in 802.11 frames. The data contained in the frame is a multiple of the bits/symbol times the number of subcarriers for the given modulation. For QAM-64, this is around 30 bytes.
Thus we expect that for small packets the fingerprints wouldn't change; for larger ones, they would
(assuming small changes in the header size).

.. **TODO** this is for small changes in the header size

.. **TODO** so we expect that for small packets the fingerprints don't change; for larger ones they do

In the following example, we'll increase the Udp header size from 8 bytes to 10 bytes.

.. **TODO** do we need additional configs for that? a short packet version of each of the configs?

.. **TODO** do we want to use the ethernet and the wifi padding as well ?

Before making the change, we drop the packet length from the fingerprints. We use the ``tpx`` ingredients.
We record the ``tpx`` fingerprints of the four configurations in the store. Without the ``-c`` option, the command uses all configurations of the tutorial directory:

.. code-block:: fp

  $ opp_update_fingerprint_test_results --ingredients tpx --no-stored-only
  [1/6] ▶ inet Updating update fingerprint (4 concurrent)
  [2/6]   ⏺ Updating fingerprint tutorials/fingerprint -c Ethernet for 0.2s INSERT (unexpected) in 4.903 XXXX-XXXX/tpx
  [3/6]   ⏺ Updating fingerprint tutorials/fingerprint -c EthernetShortPacket for 0.2s INSERT (unexpected) in 6.507 XXXX-XXXX/tpx
  [4/6]   ⏺ Updating fingerprint tutorials/fingerprint -c Wifi for 5s INSERT (unexpected) in 17.946 XXXX-XXXX/tpx
  [5/6]   ⏺ Updating fingerprint tutorials/fingerprint -c WifiShortPacket for 5s INSERT (unexpected) in 26.379 XXXX-XXXX/tpx
  [6/6] ◉ Updated update fingerprint (4 concurrent): 4 INSERT (unexpected) in 26.383
    tutorials/fingerprint -c Ethernet for 0.2s INSERT (unexpected) in 4.903 XXXX-XXXX/tpx
    tutorials/fingerprint -c EthernetShortPacket for 0.2s INSERT (unexpected) in 6.507 XXXX-XXXX/tpx
    tutorials/fingerprint -c Wifi for 5s INSERT (unexpected) in 17.946 XXXX-XXXX/tpx
    tutorials/fingerprint -c WifiShortPacket for 5s INSERT (unexpected) in 26.379 XXXX-XXXX/tpx

The model did not change, so the new values are correct.
The store had no ``tpx`` values for these configurations. The ``--no-stored-only`` option makes the update command add them. Without it, the update command changes only the values that the store already has.

Then we increase the Udp header size:

.. literalinclude:: ../sources/udp-header-length.patch
   :language: diff
   :start-at: --- a/src/inet/transportlayer/udp/UdpHeader.msg
   :end-before: diff --git a/src/inet/transportlayer/udp/UdpHeaderSerializer.cc

The change needs to be followed in ``UdpHeaderSerializer.cc`` as well:
(otherwise the packets couldn't be serialized, leading to dropped packets)

.. literalinclude:: ../sources/udp-header-length.patch
   :language: diff
   :start-at: --- a/src/inet/transportlayer/udp/UdpHeaderSerializer.cc

We build INET, and run the fingerprint tests with the ``tpx`` ingredients:

.. code-block:: fp

  $ opp_run_fingerprint_tests --ingredients tpx
  [1/6] ▶ inet Testing fingerprint test (4 concurrent)
  [2/6]   ⏺ Checking fingerprint tutorials/fingerprint -c Ethernet for 0.2s FAIL (unexpected) (Fingerprint mismatch) in 4.989 calculated XXXX-XXXX/tpx (correct XXXX-XXXX/tpx)
  [3/6]   ⏺ Checking fingerprint tutorials/fingerprint -c EthernetShortPacket for 0.2s PASS in 6.567
  [4/6]   ⏺ Checking fingerprint tutorials/fingerprint -c Wifi for 5s PASS in 18.125
  [5/6]   ⏺ Checking fingerprint tutorials/fingerprint -c WifiShortPacket for 5s PASS in 26.741
  [6/6] ◉ Tested fingerprint test (4 concurrent): 4 TOTAL, 3 PASS, 1 FAIL (unexpected) in 26.745
    tutorials/fingerprint -c Ethernet for 0.2s FAIL (unexpected) (Fingerprint mismatch) in 4.989 calculated XXXX-XXXX/tpx (correct XXXX-XXXX/tpx)

As expected, the fingerprints match when the packet size is small. The ``Wifi`` configuration sends 1200-byte packets, but its fingerprint matches as well: the longer header doesn't change the timing of the frames there. Only the ``Ethernet`` configuration, which sends 1000-byte packets, has a different fingerprint.
Restore the store with ``git checkout tests/fingerprint/store.json`` before the next step.

.. TODO why the two fingerprints didn't change -> for small packets, the fingerprints didn't change because described earlier. For normal/large ones, they did.

.. ----

.. **TODO** finish later
