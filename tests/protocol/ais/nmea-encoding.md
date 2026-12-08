# AIS NMEA sentence encoding

Plan C6 adds the AIS NMEA encoder. The encoder converts the logical message bits to six-bit armored characters, splits the payload into sentences and appends the XOR checksum. AIS radio framing is a separate operation.

```mermaid
flowchart LR
    B[Logical message bits] --> A[Six-bit armor and fill]
    A --> F[Sentence fragments]
    F --> C[XOR checksum and CRLF]
```

`AisNmeaEncoding.test` checks an exact single sentence, multipart numbering, a seven-bit payload with five fill bits, the 61/62-character boundary and the nine-fragment capacity. It rejects a payload over the capacity. The production library lacked an NMEA encoder before C6. The test exercises the encoder directly and does not send an AIS radio frame.

Run with `opp_run_protocol_tests --load . -p inet -m debug -w '^tests/protocol/ais$' -f 'AisNmeaEncoding\.test$'`. The debug test passed with the current library. Independent typed message vectors, additional invalid-input cases and diagram rendering remain to be verified.
