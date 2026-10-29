# RTP — model claims

> **Kind:** report · **Status:** snapshot 2026-10-29 · **Seal:** none · **Owns:** — · **Stands on:** [standards.md](../../protocol/rtp/standards.md), [coverage.md](coverage.md)

Step 8 artifact of the standards test workflow. Part 1 records what the model intends: which standards it claims to implement, mapped onto the standards map. Part 2, the conformance matrix, compares the claim with the support of each feature that the level 2 run measured.

Run record of the level 2 pass:

- Date: 2026-10-29 15:41 +0100
- INET: branch `topic/standards-tests-rtp-level2`, commit `72530ca9d1`, tree clean
- Trees: src `23691e83dc`, tests/protocol `9cff4632d1`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass, cloned through the BGP, AODV and DiffServ passes; the src trees are the same
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/rtp$'`

Part 1 was written again at the start of this pass, at `d9b1a9e56f`, src `23691e83dc`, after `8f1c13d673` removed payload type 10. The run of the pass has the same src tree, so every cited line holds the same text. The facts below hold for the run: the checks target RFC 3550 (fact 1), no check needs payload type 10 (fact 2), and no check reads the MPEG payload of RFC 2250 (fact 3). No run of this pass crashed (fact 4), and the octet counts of the SR, which the mismatch of bits and bytes of the note could change, passed.

The level 1 pass of 2026-09-23 read the claims at `e360ca980e`. Since then, `8f1c13d673` removed the payload type 10 modules and the README lines that claimed them, so this part 1 is written again at the base of wave 2. It adds four claims that the level 1 read did not record: the comments of the AV profile and of the MPEG payload modules, and the README of the profile.

## Part 1 — the claims

Every place in the model that names a standard of the RTP family, found with `grep -rn -i -E 'RFC ?[0-9]{3,4}|draft-' src/inet/transportlayer/rtp src/inet/applications/rtpapp src/inet/node/rtp` over the NED, C++, `.msg`, `README` and `__TODO` files, the generated files excluded, plus the user's guide:

| Claim | Where | What it says |
| --- | --- | --- |
| RFC 1889 | [`README:4`](../../../../../src/inet/transportlayer/rtp/README) | "implements subset of rtp v2 (rfc 1889)". |
| RFC 1890 | [`README:9`](../../../../../src/inet/transportlayer/rtp/README) | "provided profile: audio/video profile with minimal control (rfc 1890)". |
| RFC 2250 | [`README:10`](../../../../../src/inet/transportlayer/rtp/README) | "provided packetization scheme: simulated mpeg video (rfc 2250)". |
| RFC 1890 | [`RtpAvProfile.h:26-27`](../../../../../src/inet/transportlayer/rtp/profiles/avprofile/RtpAvProfile.h) | "For for information about the rtp audio/video profile consult rfc 1890." |
| RFC 2250 | [`RtpAvProfilePayload32Receiver.h:29`](../../../../../src/inet/transportlayer/rtp/profiles/avprofile/RtpAvProfilePayload32Receiver.h) | "It expects data in the format defined in rfc 2250." |
| RFC 2250 | [`RtpMpegPacket.msg:11`](../../../../../src/inet/transportlayer/rtp/profiles/avprofile/RtpMpegPacket.msg) | "It stores information about the mpeg data as described in rfc 2250." |
| RFC 2250 | [`profiles/avprofile/README:13`](../../../../../src/inet/transportlayer/rtp/profiles/avprofile/README) | "The packetization scheme accords rfc 2250." The README names payload type 32 as the one payload module of the profile. |
| RFC 3550 | [`Rtcp.cc:233`](../../../../../src/inet/transportlayer/rtp/Rtcp.cc) | "[RFC 3550], by Ahmed ayadi", inside the RTCP reporting-interval formula. The one citation of the current base document anywhere in the model. |

No NED documentation comment names a document: `Rtp.ned` describes the role of the module ("The Rtp module is the center of the Rtp layer of an endsystem"), and `Rtcp.ned` names no standard. The user's guide ([`ch-transport.rst:308-321`](../../../../../doc/src/users-guide/ch-transport.rst)) names the protocols, "The Real-time Transport Protocol (RTP)" and "The RTP Control Protocol (RTCP)", and cites no document.

Mapped onto the standards map, [`standards.md`](../../protocol/rtp/standards.md#document-list):

| Document | In the in-scope set | Claimed | Note |
| --- | --- | --- | --- |
| RFC 3550 | yes, `base` | **yes, once by number, and as RTP version 2** | `Rtcp.cc:233`, inside one formula. The model claims RTP version 2 through RFC 1889, which RFC 3550 obsoletes, so the claim of the protocol is a claim of its current text. |
| RFC 3551 | yes, `base` | **the profile, by its obsolete number; not payload type 10** | The model claims the AV profile through RFC 1890, which RFC 3551 obsoletes. Since `8f1c13d673`, the profile has payload type 32 only, so the row of payload type 10 in the in-scope set is a feature that the model does not claim. |
| RFC 1889 | no, obsoleted by RFC 3550 in 2003 | **yes** | `README:4`. The stated scope of the model ("implements subset of rtp v2") names the obsolete document. |
| RFC 1890 | no, obsoleted by RFC 3551 in 2003 | **yes, twice** | `README:9` and `RtpAvProfile.h:26-27`, for the profile. |
| RFC 2250 | no, level 5 | **yes, four times** | `README:10`, `RtpAvProfilePayload32Receiver.h:29`, `RtpMpegPacket.msg:11` and `profiles/avprofile/README:13`. Out of scope for this pass by level. |

**The finding of the survey.** The model claims RTP version 2 and its AV profile, but names the obsolete documents of 1996 for both: RFC 1889 and RFC 1890. The one name of the current base document is a comment inside a formula. The removal of payload type 10 leaves payload type 32, MPEG video by RFC 2250, as the one payload format of the model, and RFC 2250 is at level 5 by the standards map. So the checks of level 2 get their payload from payload type 32, and judge only the rules of the RTP header and of RTCP, which do not depend on the payload format.

## Facts for the level 2 pass

1. **The claim of the protocol is a claim of RFC 3550.** RFC 3550 obsoletes RFC 1889 and keeps RTP version 2. A check of the header, SR, RR, SDES and BYE targets RFC 3550, and a failure is a defect of a claimed behavior where the model has code for it.
2. **Payload type 10 is not claimed.** `8f1c13d673` removed its modules, which the build never compiled, and the README line. The row of payload type 10 of RFC 3551 is out of claim; no check of this pass needs it.
3. **RFC 2250 is claimed, and its wire format is known to differ.** [`tests/serializer/REMAINING_GAPS.md:222-230`](../../../../../tests/serializer/REMAINING_GAPS.md) records that the MPEG payload header that INET writes "is not the one RFC 2250 describes". A check of it belongs to level 5; the checks of this pass do not read the payload.
4. **The maintainer note calls the model unstable.** [`__TODO:4`](../../../../../src/inet/transportlayer/rtp/__TODO): "it compiles, runs, and does *something*, but crashes frequently". The note also names a mismatch of bits and bytes in a packet length, and simulation times cast to integers, both of which a check of a field can show.

## Part 2 — the conformance matrix

The matrix of [the guide](../../../guide/derive-tests-from-a-standard.md#step-8--extract-the-model-claims-and-cross-check-conformancemd), feature by feature. A feature is claimed when the claims of part 1 cover its governing document, and no stated limit of the model leaves it out. The model claims RTP version 2 and its AV profile through RFC 1889 and RFC 1890, which RFC 3550 and RFC 3551 obsolete, so part 1 counts the claim of the protocol as a claim of the current text. The README says "implements subset of rtp v2", but names no part that the subset leaves out, so every feature of RFC 3550 is in the claim. Payload type 10 is not claimed since `8f1c13d673`, so its feature is out of claim. The support comes from the ledger, [`coverage.md`](coverage.md#feature-support), of the run of 2026-10-29 15:41 +0100 at `72530ca9d1`.

| Feature | Level | Claimed | Support | Verdict |
| --- | --- | --- | --- | --- |
| [RTP-F-HEADER-LAYOUT](../../protocol/rtp/features.md#rtp-f-header-layout) | mandatory | yes | supported | `confirmed` |
| [RTP-F-PAYLOAD-TYPE-AND-MARKER](../../protocol/rtp/features.md#rtp-f-payload-type-and-marker) | mandatory | yes | partial | `partial` |
| [RTP-F-SEQUENCE-NUMBER](../../protocol/rtp/features.md#rtp-f-sequence-number) | mandatory | yes | partial | `partial` |
| [RTP-F-TIMESTAMP](../../protocol/rtp/features.md#rtp-f-timestamp) | mandatory | yes | partial | `partial` |
| [RTP-F-SSRC-AND-CSRC](../../protocol/rtp/features.md#rtp-f-ssrc-and-csrc) | mandatory | yes | partial | `partial` |
| [RTP-F-SESSION-MULTIPLEXING](../../protocol/rtp/features.md#rtp-f-session-multiplexing) | mandatory | yes | supported | `confirmed` |
| [RTP-F-HEADER-EXTENSION-AND-PROFILE](../../protocol/rtp/features.md#rtp-f-header-extension-and-profile) | mandatory | yes | untested | `unverified` |
| [RTP-F-COMPOUND-PACKET](../../protocol/rtp/features.md#rtp-f-compound-packet) | mandatory | yes | supported | `confirmed` |
| [RTP-F-RTCP-ENCRYPTION](../../protocol/rtp/features.md#rtp-f-rtcp-encryption) | mandatory | yes | untested | `unverified` |
| [RTP-F-REPORT-SUBSETS](../../protocol/rtp/features.md#rtp-f-report-subsets) | optional | yes | untested | `unverified` |
| [RTP-F-REPORT-PACKETS](../../protocol/rtp/features.md#rtp-f-report-packets) | mandatory | yes | supported | `confirmed` |
| [RTP-F-SENDER-INFO](../../protocol/rtp/features.md#rtp-f-sender-info) | mandatory | yes | partial | `partial` |
| [RTP-F-REPORT-BLOCK](../../protocol/rtp/features.md#rtp-f-report-block) | mandatory | yes | partial | `partial` |
| [RTP-F-REPORT-EXTENSIONS](../../protocol/rtp/features.md#rtp-f-report-extensions) | optional | yes | untested | `unverified` |
| [RTP-F-REPORT-ANALYSIS](../../protocol/rtp/features.md#rtp-f-report-analysis) | optional | yes | untested | `unverified` |
| [RTP-F-SDES-PACKET](../../protocol/rtp/features.md#rtp-f-sdes-packet) | mandatory | yes | supported | `confirmed` |
| [RTP-F-CNAME](../../protocol/rtp/features.md#rtp-f-cname) | mandatory | yes | supported | `confirmed` |
| [RTP-F-OTHER-SDES-ITEMS](../../protocol/rtp/features.md#rtp-f-other-sdes-items) | optional | yes | untested | `unverified` |
| [RTP-F-BYE](../../protocol/rtp/features.md#rtp-f-bye) | mandatory | yes | supported | `confirmed` |
| [RTP-F-AV-PAYLOAD-TYPES](../../protocol/rtp/features.md#rtp-f-av-payload-types) | mandatory | yes | supported | `confirmed` |
| [RTP-F-PAYLOAD-TYPE-10](../../protocol/rtp/features.md#rtp-f-payload-type-10) | mandatory | no | untested | `out of claim` |

21 features: 8 `confirmed`, 6 `partial`, 6 `unverified`, 1 `out of claim`.

- **No row is `defect`**: no claimed mandatory feature is without support. The two features with failures are `partial`: RTP-F-SENDER-INFO ([gap 1](results.md#gap-1-defect--the-rtp-timestamp-of-an-sr-does-not-follow-the-timestamps-of-the-data)) and RTP-F-REPORT-BLOCK ([gap 2](results.md#gap-2-defect--the-first-report-block-counts-the-expected-packets-from-the-sequence-number-0) and [gap 3](results.md#gap-3-defect--the-receiver-does-not-process-an-sr-so-the-jitter-lsr-and-dlsr-stay-0) of [`results.md`](results.md#the-model-gaps)).
- **The other `partial` rows failed nothing**: some of their core statements need level 3 or 4.
- **The `unverified` rows are features whose core rules all need a level above 2**: the header extension, the encryption of RTCP, the subsets and the extensions of the reports, and the SDES items other than CNAME need level 5, and the analysis of a series of reports with loss needs level 4.
- **The `out of claim` row is RTP-F-PAYLOAD-TYPE-10**, which the model does not claim since `8f1c13d673`.
