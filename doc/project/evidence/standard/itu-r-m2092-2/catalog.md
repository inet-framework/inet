# ITU-R M.2092-2 checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** M20922-* · **Stands on:** [VDES standards family](../../protocol/vdes/standards.md)

The locators use printed pages in the official [February 2026 recommendation](https://www.itu.int/dms_pubrec/itu-r/rec/m/R-REC-M.2092-2-202602-I%21%21PDF-E.pdf). Its one-based PDF pages are two higher than the printed page numbers listed below.

| ID | Source | Checkable statement |
| --- | --- | --- |
| M20922-PRIORITY | Annex 1 §2.6 and Annex 6 §2 | AIS position and safety traffic has priority over ASM and VDE. |
| M20922-CRC | Annex 2 §1.2.5, p. 20 | The ASM information block uses a 32-bit non-reflected CRC, with initial register `0xffffffff`, polynomial `0x04c11db7`, and zero residue over the padded information and appended CRC. |
| M20922-ASM-MODES | Annex 2 Table 7, pp. 21–22, and Annex 3 Table 18, p. 40 | For Link ID 1, the 16 kHz band carries one slot at 9.6 ksym/s. The RF occupies 248 symbols and the information block is 48 bytes, including CRC and padding. Link IDs 2, 3 and 5–7 supply the other terrestrial ASM combinations in this profile. |
| M20922-ASM-TIME | Annex 3 §§4.3.4, 4.3.6 and 4.5.3, pp. 38–42 | A minute contains 2,250 slots. Candidate selection distinguishes unavailable slots and externally allocated slots. Multislot feasibility applies to every slot of the candidate burst. |
| M20922-ASM-ACCESS | Annex 3 §§4.5.7.2–4.5.7.6, pp. 43–45, and Table 20, p. 48 | RATDMA uses a selection interval and a probability sequence. MITDMA announcements identify later starts and lengths. A newly started station listens before autonomous access. |
| M20922-ASM-LOAD | Annex 3 §5.3 and Table 21, pp. 49–50 | Channel load, quiet time, ordinary traffic and addressed retries are separate accounting rules. |
| M20922-ASM-ADDRESS | Annex 3 §§6.4–6.5, pp. 51–53, and §7 Tables 27–33, pp. 57–62 | Scheduled addressed blocks have an advertised ACK slot and selective retry. Individual addressed data uses a distinct exchange. Broadcast, rectangle addressing and shore reservation announcements have their own fields. |
| M20922-ASM-BROADCAST | Annex 3 §§7.1, 7.3 and 7.5, pp. 54–58 | Message 2 starts with 56 bits of header and Link ID 1 carries up to 296 application-data bits. Its initial 16 application-data bits identify the application. Message 0 carries an eligible encapsulated AIS message. |
| M20922-TER | Annex 4 | Terrestrial VDE uses published or decoded time-frequency resource maps and distinct signaling, data and acknowledgment opportunities. |
| M20922-TER-PHY | Annex 2 Table 8, pp. 22–23, Annex 4 §§4.8.1 and 4.13–14, pp. 73 and 89–90, and Radio Regulations Appendix 18 | BBSC uses Link ID 11 on 25 kHz at 157.200 or 161.800 MHz. Its 496 symbols at 19.2 ksym/s carry a 54-byte information block. Link ID 17 uses 100 kHz and 1,984 symbols at 76.8 ksym/s for 234 information bytes. Both take one physical slot. Figures 27 and 28 define separate lower- and upper-leg default maps. |
| M20922-SAT | Annex 5 | Satellite VDE uses acquisition and announced resources with direction-dependent timing, mode and acknowledgment rules. |
| M20922-SHARING | Annex 6 §§3–4 | Shore operator coordination governs overlapping TER areas. VDE-SAT use respects terrestrial assignments where resources are shared. |

| Pinned source | SHA-256 |
| --- | --- |
| M.2092-2 recommendation PDF | `3203b66127ef69a25ae9fbac995702fb947d67feaec30bb812381c36d448523b` |
| M.1371-5 recommendation PDF | `51227da7b51e94d301ebfce8c2cd94f3b1e00763f803fa13c7e9ade86126550c` |
| M.1371-6 recommendation PDF | `126025db40f545454bbfc192c85353bd24bded48016f853ec184ef46f704a1dd` |
| 2024 Radio Regulations Volume 2 PDF | `764d42e06ad8a6ee01a3c0cb609539555cb158eb6e054b966e066ed37686b6ac` |
