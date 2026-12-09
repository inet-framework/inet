# Terrestrial link quality and mode transition

The functional 100 kHz model supports Link IDs 17 and 19. Both occupy 1,984 symbols at 76.8 ksym/s. Table 8 gives information blocks of 234 and 702 bytes. After the four CRC bytes and 15-byte fragment header, a DC burst can carry up to 215 and 683 bytes respectively.

The receiving MAC converts the average linear carrier SNIR on a decoded burst to symbol SINR using the channel bandwidth and the symbol rate. It applies the A2-1.2.8 conversion to each burst and rounds the mean CQI for the response. A scalar carrier SNIR of 10 dB yields CQI 85 for this channel. CQI 83 is the functional mode-choice threshold. Mode 19 reception also uses Table 8's nominal 10.2 dB symbol-SINR threshold. The threshold is a deterministic research abstraction for signaling tests. Quantitative PER or rate comparisons require independent receiver curves.

For an uplink, the allocator uses a combined DSCH acknowledgment and grant to select the subsequent Link ID. Both messages must agree and all attempted fragments must form a confirmed byte prefix before either endpoint changes mode. The next assignment controls both DC and DSCH. The transmitter preserves the confirmed byte prefix and computes the new fragment boundaries over the remaining bytes.

```mermaid
sequenceDiagram
    participant Shore
    participant Ship
    Shore->>Ship: Mode 17 data in F
    Shore->>Ship: Advance ASC grant for mode 17 in F+1
    Ship->>Shore: Mode 17 DSCH asks for an increase
    Note over Shore,Ship: F+1 DC is idle during replacement
    Shore->>Ship: ASC replacement grant for mode 19 in F+2
    Shore->>Ship: Mode 19 DC in F+2
    Ship->>Shore: Mode 19 DSCH
```

The mode signaling and capacity tests check an independently set 10 dB carrier-SNIR link, actual CQI, both payload capacities and byte-exact reassembly. The transition test checks lost or disagreeing mode control, retention of the old mode while an earlier row has a known gap, uplink upshift and downshift, and the assigned downlink replacement. The error-model test separately checks mode 17 and mode 19 reception at controlled low and high received powers.
