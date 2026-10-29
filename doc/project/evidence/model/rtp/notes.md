# RTP — quirks and follow-ups

> **Kind:** reference · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [coverage.md](coverage.md)

What this document is for. The workflow's artifacts each answer one question: what the standard says, what a run showed, what the model claims. This one holds what a person learned while doing the work and would otherwise have to learn again — the behaviors of the model behind the verdicts, the traps of the mockup and of the tools, and the next steps in the order to do them.

The tooling quirks that apply to every protocol are in [`ipv4/notes.md`](../ipv4/notes.md#tooling-quirks). What follows is what RTP added, in one pass: level 2 on 2026-10-29, over RFC 3550 §5, §6.1 and §6.4 to §6.6, and RFC 3551 §6. The run found three gaps, all defects; [`results.md`](results.md#the-model-gaps) has them. The paths below are in `src/inet/transportlayer/rtp/`.

## Model quirks

### The timestamps of the data follow the frame number

The sender of payload type 32 gives each frame the random base, plus the initial delay of the frame list and the frame number over the frame rate, times the clock rate (`profiles/avprofile/RtpAvProfilePayload32Sender.cc:157`). So the timestamps of a stream grow by exactly 3600 for each frame at 25 frames per second, whatever the time of the send, and the line "Initial Delay" of the frame list adds a constant to all of them.

### The time origin of the SR is the start of the sender module

RTCP sets the start time of the sender when the sender module reports that it is ready (`Rtcp.cc:174`), one `transmissionStartDelay` before the first frame, and the SR counts its RTP timestamp from that time without the base (`RtpSenderInfo.cc:87`). This is gap 1. The NTP timestamp is the simulation time (`RtpSenderInfo.cc:83-86`), which RFC 3550 permits for a sender without a wallclock.

### The receiver has two faults behind gap 3

The function of the receiver for an SR does not run (gap 3), and its body has two more faults that a repair will show. It keeps the timestamps of the first SR only (`RtpReceiverInfo.cc:130-133`), so LSR would name the first SR and not the last one. And it learns the clock rate only from two SRs (`RtpReceiverInfo.cc:134-139`), not from the payload type, so the jitter stays 0 until the second SR. RFC 3551 Table 5 gives the clock rate of payload type 32, 90000 Hz.

### The model sends the minimum of RTCP

The SDES packet holds only the CNAME item (`Rtcp.cc:165-166`), and the BYE packet only the SSRC, with no reason. The CNAME is the parameter `commonName` of the application, with no default (`applications/rtpapp/RtpApplication.ned:22`), so a mockup must give it, and no observation can fail its format.

### A receiver leaves a fixed time after it enters

The application of a receiver schedules its leave `sessionLeaveDelay` after the session is entered (`applications/rtpapp/RtpApplication.cc:176-179`), whatever the sender does. A sender leaves `sessionLeaveDelay` after its file ends or after `transmissionStopDelay` (`applications/rtpapp/RtpApplication.cc:199-208`). So a mockup in which the receiver must hear the SRs of the sender gives the receiver its own, longer `sessionLeaveDelay`.

## Scenario quirks

### The frame list must start on its first line

The sender reads the frame rate from the first line of the frame list. A blank first line gives a frame rate of garbage and a stop of the run with a simulation time out of range. The writer of the tests, `write_test` of `aodvcore.py`, now puts the content of a `%file` directly after its line.

### The receiver needs its output file parameters

A receiver of payload type 32 writes the frames that it receives. The mockup sets `autoOutputFileNames = false`, `outputFileName = ""` and `outputLogFileName = ""`; without them, a parameter has no value and the run stops.

### A short stream gives no SR during the data

With 40 frames, 1.6 seconds of video, A sent its first SR after the end of its data, and B left before that SR, so no report block followed an SR. The mockup has 400 frames, 16 seconds, and B stays 30 seconds: the reports of A and B then alternate with the data, B reports before and after the first SR, and B reports also after A has left.

### Any new module changes the time line

The report intervals are random, and the runs use one seed set. The clock application of B changed the draws of the random numbers, and with them the times of all reports: the first SR of A moved from 9.14 s to 8.02 s. So a check must not depend on one order of the reports, only on an order that the time line gives for every seed, as a long stream does.

### The last step needs a clock

No RTP or RTCP packet comes after the BYE of B, so B sends a UDP datagram named Clock every second to the port 9 of A, outside the session, and the last step judges on the first one after 50 s. The reader of the tests takes only the ports 5004 and 5005.

## Tooling quirks

### The packets come from the octets of the UDP payload

`RtpChecks.h` serializes the chunks after the UDP header, up to the length of the UDP header, and decodes the RTP header and each packet of a compound RTCP packet by the formats of RFC 3550 §5 and §6. The SDES parser reads to the end of the packet and not to its source count, so a wrong count shows. The sends are read where UDP passes them to IPv4; see the shared quirk [the IPv4 layer emits no send signal](../ipv4/notes.md#the-ipv4-layer-emits-no-send-signal).

### The tests compute the expected values

The test of the SR computes the RTP timestamp that the data give at the time of each SR, and the test of the report block computes the jitter by the formula of RFC 3550 from the arrival times at B, the extended highest sequence number from the sequence numbers that B received, and LSR and DLSR from the SRs that B received. A mutation of each test, with a wrong expected value, made it fail at the observation of the mutation; the pass did this before the run of record.

### The exploration test

`mkexplore.py base [until]` writes `tests/protocol/rtp/ZzExplore.test`, which prints each RTP and RTCP packet that A and B send, with its fields (`PKT` lines), and each one that B receives (`ARR` lines); `explore.sh` runs it and shows only the `PKT` lines, so read the `ARR` lines in `work/ZzExplore/test.out`. Never commit it, and delete it after use: a clean tree is the condition of the run record.

## Follow-ups, in the order I would do them

1. Repair gap 3: make the function of the receiver override the function of the base class, keep the timestamps of the last SR, and take the clock rate from the payload type. Then the check of the report block judges the jitter formula itself.
2. Repair gap 2, with the prior highest sequence number that starts at the sequence number before the first packet, and gap 1, with the base and the time origin of the data in the RTP timestamp of the SR.
3. Correct the claims of the model: the README names RFC 1889 and RFC 1890, which RFC 3550 and RFC 3551 obsolete (part 1 of [`conformance.md`](conformance.md#part-1--the-claims)).
4. At level 3, a data packet of an unknown payload type, a lost, late or duplicate data packet, which a check of the fraction lost needs, and an SSRC collision.
5. At level 4, the random initial values over several seeds, and the report interval and its randomization.
