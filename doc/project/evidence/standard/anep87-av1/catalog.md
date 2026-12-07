# ANEP-87 Edition A Version 1 statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** ANEP87-AV1-* · **Stands on:** [Source and edition](../../protocol/janus/standards.md)

| Statement | Locator |
| --- | --- |
| [ANEP87-AV1-BASELINE](#anep87-av1-baseline) | §2.1.1 and Table I, pp. 16–17 |
| [ANEP87-AV1-CRC](#anep87-av1-crc) | §2.1.2, p. 17 |
| [ANEP87-AV1-TIMING](#anep87-av1-timing) | §§2.1.3, 2.1.7–2.1.8 and 2.1.11, pp. 17–18, 21, 23 |
| [ANEP87-AV1-SCHEDULE](#anep87-av1-schedule) | Table I, §2.2 and Annexes B/C, pp. 17, 24, 33–36 |
| [ANEP87-AV1-ESTIMATE](#anep87-av1-estimate) | §2.2.1, pp. 24–25 |
| [ANEP87-AV1-BUSY](#anep87-av1-busy) | §2.2.1, p. 25 |
| [ANEP87-AV1-BACKOFF](#anep87-av1-backoff) | §2.2.2, pp. 25–26 |
| [ANEP87-AV1-GUARD](#anep87-av1-guard) | §2.2.3, p. 26 |
| [ANEP87-AV1-EMERGENCY](#anep87-av1-emergency) | §2.2, p. 24 |

### ANEP87-AV1-BASELINE

**A baseline packet contains the 64 information bits allocated by Table I.** Read the four-bit version, four flags, eight-bit user class, six-bit application type, 34-bit application data block and eight-bit CRC in their assigned positions. The edition specifies version 3. [§2.1.1 and Table I, PDF pp. 16–17](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=16)

### ANEP87-AV1-CRC

**The last octet is the CRC of the preceding 56 bits.** The generator polynomial is x⁸+x²+x+1 and the initial state is zero. [§2.1.2, PDF p. 17](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=17)

### ANEP87-AV1-TIMING

**At the initial band and baseline chip duration, the unextended baseline packet occupies 176 chips.** The initial band is 11520 Hz with bandwidth 4160 Hz. Chip duration is 26 divided by bandwidth in Hz. A 32-chip preamble precedes the 144 coded symbols without a gap. [§§2.1.3, 2.1.7–2.1.8 and 2.1.11, PDF pp. 17–18, 21, 23](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=21)

### ANEP87-AV1-SCHEDULE

**A decoded scheduling announcement identifies a busy interval.** With the schedule flag set, the first application data bit selects reservation or repeat, and the next seven bits index the corresponding table. Annex B index 85 prints 10.95620604 s while the adjacent recurrence gives 11 s. Annex C index 0 prints 0.03321100 s while the formula gives 0.0033211 s. [Table I, PDF p. 17](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=17) · [§2.2, PDF p. 24](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=24) · [Annexes B and C, PDF pp. 33–36](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=33)

### ANEP87-AV1-ESTIMATE

**Before ordinary transmission, sense the full band for at least 352 chips to estimate background acoustic power.** The estimation method is open. [§2.2.1, PDF pp. 24–25](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=24)

### ANEP87-AV1-BUSY

**A 16-chip observation is busy when in-band acoustic power exceeds the background estimate by more than 3 dB.** The condition concerns energy in the band, including other systems. [§2.2.1, PDF pp. 24–25](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=25)

### ANEP87-AV1-BACKOFF

**After a busy observation, wait for an idle observation and use probabilistic access with 176-chip slots.** Initialize C to 1, increment at most once per slot containing a busy observation and drop on reaching 8. The lower branch of the printed probability table has reversed inequalities. The printed upper branch includes 8, while the subsequent text requires dropping at 8. [§2.2.2, PDF pp. 25–26](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=25)

### ANEP87-AV1-GUARD

**In the band shared with underwater telephone signals, allow at least 176 chips after the last busy condition before attempting transmission.** The specification recommends this guard to cover gaps in acoustic speech. [§2.2.3, PDF p. 26](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=26)

### ANEP87-AV1-EMERGENCY

**Emergency traffic may transmit at any time.** This is an exception to ordinary channel access. [§2.2, PDF p. 24](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=24)

This partial catalog omits detailed convolutional coding, interleaving, frequency hopping, chip windowing, optional timing multiples, wake-up signaling, cargo and user-class services.
