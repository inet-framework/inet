# RTP — run results and model analysis

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../../protocol/rtp/checks.md), [features.md](../../protocol/rtp/features.md), [coverage.md](coverage.md)

Step 7 artifact of the standards test workflow for the RTP level 2 pass. This is the first document of the pass that may name the simulation model and reference code, and it does both: the verdicts of the run, the class of every failure, and where the model implements, or fails to implement, each checked behavior.

## Run record

- Date: 2026-10-29 15:41 +0100
- INET: branch `topic/standards-tests-rtp-level2`, commit `72530ca9d1`, tree clean
- Trees: src `23691e83dc`, tests/protocol `9cff4632d1`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass, cloned through the BGP, AODV and DiffServ passes; the src trees are the same
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/rtp$'`

6 tests: 4 PASS, 2 FAIL, none declared expected.

## Verdicts

One row per test, one test per check. The check sections are in [`checks/`](../../protocol/rtp/checks); the statements are those of the `Checks:` line of each section. Each test reads the RTP and RTCP packets from the UDP payload of the datagrams that A and B send, and of those that B receives. Inside a test, a rule for every packet is collected first and judged at the end, so the report of a failure names every observation that failed. Where an observation would judge the statements of several fields, it is divided, so that one wrong field does not hide the verdict of another.

| Test | Check | Verdict | Class |
| --- | --- | --- | --- |
| `Rfc3550RtpHeader` | [The RTP header](../../protocol/rtp/checks/data.md#the-rtp-header) | PASS | — |
| `Rfc3550SenderReport` | [The SR packet](../../protocol/rtp/checks/reports.md#the-sr-packet) | FAIL at observation 6 | defect, [gap 1](#gap-1-defect--the-rtp-timestamp-of-an-sr-does-not-follow-the-timestamps-of-the-data) |
| `Rfc3550ReportBlock` | [The report block of an RR](../../protocol/rtp/checks/reports.md#the-report-block-of-an-rr) | FAIL at observations 4, 7, 8, 9 | defect, [gap 2](#gap-2-defect--the-first-report-block-counts-the-expected-packets-from-the-sequence-number-0), [gap 3](#gap-3-defect--the-receiver-does-not-process-an-sr-so-the-jitter-lsr-and-dlsr-stay-0) |
| `Rfc3550CompoundRtcp` | [The compound RTCP packet](../../protocol/rtp/checks/rtcp.md#the-compound-rtcp-packet) | PASS | — |
| `Rfc3550SdesCname` | [The SDES packet and the CNAME](../../protocol/rtp/checks/rtcp.md#the-sdes-packet-and-the-cname) | PASS | — |
| `Rfc3550Bye` | [The BYE packet](../../protocol/rtp/checks/rtcp.md#the-bye-packet) | PASS | — |

## The class of every failure

All three failures are of the class **defect** of [the guide](../../../guide/derive-tests-from-a-standard.md#the-class-of-a-failure-and-when-to-declare-it-expected): the model has code for the behavior and gets it wrong. The sender writes an RTP timestamp into each SR, but from another time origin than its data and without their random offset ([gap 1](#gap-1-defect--the-rtp-timestamp-of-an-sr-does-not-follow-the-timestamps-of-the-data)). The receiver computes the fraction lost of each interval, but counts the expected packets of the first interval from the sequence number 0 ([gap 2](#gap-2-defect--the-first-report-block-counts-the-expected-packets-from-the-sequence-number-0)). And the receiver has code for the jitter, for LSR and for DLSR, but its function for an SR is never called, so the three fields stay 0 ([gap 3](#gap-3-defect--the-receiver-does-not-process-an-sr-so-the-jitter-lsr-and-dlsr-stay-0)). Neither failing test declares a result.

No failure is an unimplemented feature: each failing rule has code in the model.

No failure of this run is a test error or a misread of the specification. The first runs found some, and the pass corrected the tool and the checks before this run:

- With 40 frames, A sent its first SR after the end of its data, and B, which leaves a fixed time after it enters, left before that SR. So no report block came after an SR, and the observations of LSR and DLSR had nothing to judge. The mockup now has 16 seconds of video, and B stays 30 seconds.
- The tests first read the sends at the PPP layer. An SR can wait in the queue of the interface behind the packets of a frame, so its time there is later than the time in its NTP timestamp. The tests now read the sends where UDP passes them to IPv4.
- The catalog summaries of RFC3550-REP-3 and REP-4 were narrower than their quotes: an SR follows data since the last report or the report before, and a report block is for a source of RTP data. The summaries and the checks now follow the quotes.

The four tests that pass can fail. Before the run of record, the pass ran one mutation of each of the six tests, with a wrong expected value: a frame increment of 3601, a packet count one too large, an extended highest sequence number one too large, at least three packets in a compound packet, the CNAME `a@example.com` for A, and a BYE without the SSRC of its sender. Each mutant failed at the observation of its mutation.

## The model gaps

The code that each gap cites is that of this run, src `23691e83dc`. The paths are below `src/inet/transportlayer/rtp/`.

### Gap 1 (defect) — the RTP timestamp of an SR does not follow the timestamps of the data

- **Test**: `Rfc3550SenderReport`, observation 6: the SR of A at 8.02 s has the RTP timestamp 385951. The first data packet of A has the timestamp 39302 at 4.73 s, and the timestamps of the data grow by 90000 each second, so they give 335254 at 8.02 s. The SR is 50697 units, 0.56 s, ahead. RFC 3550 §6.4.1 gives the RTP timestamp of an SR the same time as its NTP timestamp, in the units and with the random offset of the data, calculated from the NTP timestamp. The other observations held: the NTP timestamp, the packet count and the octet count.
- **Statements**: RFC3550-SR-19, SR-21; the covered RFC3550-HDR-38, HDR-40 and HDR-42 take the same FAIL.
- **The code**: the sender of payload type 32 writes the timestamp of a frame from the frame number: the random base, plus the initial delay and the frame number over the frame rate, times the clock rate ([`RtpAvProfilePayload32Sender.cc:157`](../../../../../src/inet/transportlayer/rtp/profiles/avprofile/RtpAvProfilePayload32Sender.cc)). The SR takes the time since `_startTime` times the clock rate, without the base ([`RtpSenderInfo.cc:87`](../../../../../src/inet/transportlayer/rtp/RtpSenderInfo.cc)). `_startTime` is the time at which RTCP learns of the sender module ([`Rtcp.cc:174`](../../../../../src/inet/transportlayer/rtp/Rtcp.cc)), one `transmissionStartDelay` before the first frame. RTCP stores the base ([`Rtcp.cc:176`](../../../../../src/inet/transportlayer/rtp/Rtcp.cc)), and no code reads it again. In the run, the base is 32102 and the initial delay 7200 units, so the SR is 90000 − 32102 − 7200 = 50698 units ahead, which agrees with the observation to within the rounding.
- **Scope**: every SR. A receiver that maps the RTP timestamps of the data to the wallclock by the SR, for the synchronization of media or for the playout, is wrong by the difference of the two time origins and the base. The receiver of the model uses the SRs only for the clock rate, from the difference of two SRs, which the offset does not change, but see [gap 3](#gap-3-defect--the-receiver-does-not-process-an-sr-so-the-jitter-lsr-and-dlsr-stay-0).

### Gap 2 (defect) — the first report block counts the expected packets from the sequence number 0

- **Test**: `Rfc3550ReportBlock`, observation 4: the first report block of B, at 7.67 s, has the fraction lost 254, and the link lost no packet. RFC 3550 §6.4.1 makes the fraction lost the packets lost in the interval divided by the packets expected in the interval. The later report blocks have the fraction lost 0, and observations 5 and 6 held: the cumulative number lost is 0, and the extended highest sequence number is that of the last packet.
- **Statements**: RFC3550-SR-31; the covered RFC3550-SR-30 takes the same FAIL.
- **The code**: the packets expected in the interval are the highest sequence number less `_highestSequenceNumberPrior` ([`RtpReceiverInfo.cc:164-165`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.cc)). That member starts at 0 ([`RtpReceiverInfo.h:116`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.h)), and only the end of an interval sets it to the highest sequence number ([`RtpReceiverInfo.cc:200`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.cc)). In the first interval with data, the packets expected are the sequence number itself, 42215 in the run, where B received 223 packets, so the fraction is (41992 × 256) / 42215, which is 254. The cumulative count is right, because it starts from the first sequence number ([`RtpReceiverInfo.cc:160-161`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.cc)).
- **Scope**: the first report block for each source. The fraction is near 255 unless the random first sequence number is small. A sender that adapts its rate to the reported loss takes a total loss at the start of each session.

### Gap 3 (defect) — the receiver does not process an SR, so the jitter, LSR and DLSR stay 0

- **Test**: `Rfc3550ReportBlock`, observations 7, 8 and 9. Every report block of B has the jitter 0; for the first, at 7.67 s, the formula of RFC 3550 §6.4.1 gives 88 from the arrival times at B. Every report block after an SR of A has LSR 0 and DLSR 0; the first, at 9.95 s, follows the SR of A of 8.02 s, whose middle 32 bits are 525629, by 1.93 s, which is 126544 units. Observations 8 and 9 held for the block before the first SR, which has LSR 0 and DLSR 0 as RFC 3550 says.
- **Statements**: RFC3550-SR-43, SR-45, SR-46, SR-48; the covered RFC3550-SR-39 to SR-42 and SR-44 take the FAIL of observation 7.
- **The code**: RTCP passes each SR to the participant with `processSenderReport(const SenderReport&, simtime_t)` ([`Rtcp.cc:421`](../../../../../src/inet/transportlayer/rtp/Rtcp.cc)), the virtual function of the base class ([`RtpParticipantInfo.h:75`](../../../../../src/inet/transportlayer/rtp/RtpParticipantInfo.h)), whose body is empty ([`RtpParticipantInfo.cc:67-70`](../../../../../src/inet/transportlayer/rtp/RtpParticipantInfo.cc)). The receiver declares `processSenderReport(SenderReport *, simtime_t)`, with a pointer and without `override` ([`RtpReceiverInfo.h:63`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.h)), so it does not override the base function, and its body ([`RtpReceiverInfo.cc:127-145`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.cc)) never runs. So the time and the NTP timestamp of the last SR stay 0, and LSR and DLSR, which come from them ([`RtpReceiverInfo.cc:180-186`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.cc)), are 0. The receiver also learns the clock rate only in that function, from two SRs ([`RtpReceiverInfo.cc:134-139`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.cc)), and the jitter is updated only when the clock rate is known ([`RtpReceiverInfo.cc:111-118`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.cc)), so the jitter stays 0.
- **Scope**: every report block of every receiver. A sender cannot compute the round-trip time from LSR and DLSR (RFC 3550 §6.4.1), and a monitor sees no jitter. Behind this gap, the body of the function keeps the timestamps of the first SR only ([`RtpReceiverInfo.cc:130-133`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.cc)), so LSR would name the first SR and not the last one, and the jitter would stay 0 until the second SR.

## What the model does well

Every check of these behaviors passed:

- **The RTP header**: the version 2, no CSRC list, the sequence number plus one for each packet, one SSRC, equal timestamps for the packets of a frame and 3600 more for each frame, and the payload type 32 of MPV.
- **The SR**: an RR before the first data and an SR after it, by the rule of §6.4; the length and the SSRC; the NTP timestamp of the time of the report; and the packet and octet counts of the data.
- **The RR**: no sender information; one report block for A after data, and none in the intervals with no data; the cumulative number lost 0 and the extended highest sequence number; and LSR and DLSR 0 before the first SR.
- **The compound RTCP packet**: the report packet first, an empty RR before any data, an SDES packet with a CNAME in each compound packet, no padding bit before the last packet, and the BYE last, with nothing after it.
- **The SDES packet and the BYE packet**: the types, the counts and the lengths; the SSRC of the sender; the CNAME items with the configured text; the null octets at the end of a chunk; and the own SSRC in each BYE.

## Other findings

These findings are outside the checks of this pass. `notes.md` keeps them as follow-ups.

- **The receiver would learn the clock rate from the SRs, not from the payload type.** RFC 3551 Table 5 gives 90000 Hz for payload type 32, but the receiver estimates the rate from two SRs ([`RtpReceiverInfo.cc:134-139`](../../../../../src/inet/transportlayer/rtp/RtpReceiverInfo.cc)). Even after a repair of [gap 3](#gap-3-defect--the-receiver-does-not-process-an-sr-so-the-jitter-lsr-and-dlsr-stay-0), the report blocks before the second SR would have the jitter 0. The estimate also divides the NTP difference by 0xFFFFFFFF in place of 2^32, a small error.
- **A receiver leaves a fixed time after it enters.** The application of a receiver schedules the leave `sessionLeaveDelay` after the session is entered ([`RtpApplication.cc:176-179`](../../../../../src/inet/transportlayer/rtp/../../applications/rtpapp/RtpApplication.cc)), whatever the sender does. In the first time line of this pass, B left before the first SR of A.
- **The NTP timestamp is the simulation time.** The sender writes the simulation time as the NTP timestamp ([`RtpSenderInfo.cc:83-86`](../../../../../src/inet/transportlayer/rtp/RtpSenderInfo.cc)). RFC 3550 §6.4.1 lets a sender without a wallclock use a relative time, so no check fails on it.
- **No run of this pass crashed**, unlike the note of the maintainer ("crashes frequently", `__TODO:4`), with the one mockup of two end systems and one sender.

## Sharpening candidates for the next pass

- At level 3: a data packet of an unknown payload type, a lost, late or duplicate data packet, which a check of the fraction lost and the cumulative number lost needs, and an SSRC collision.
- At level 4: the random initial values over several seeds, the report interval and its randomization, and a series of reports with loss.
- After a repair of [gap 3](#gap-3-defect--the-receiver-does-not-process-an-sr-so-the-jitter-lsr-and-dlsr-stay-0): the check of the report block then judges the jitter formula itself, and the LSR of the last SR.
