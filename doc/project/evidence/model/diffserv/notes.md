# DiffServ — quirks and follow-ups

> **Kind:** reference · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [coverage.md](coverage.md)

What this document is for. The workflow's artifacts each answer one question: what the standard says, what a run showed, what the model claims. This one holds what a person learned while doing the work and would otherwise have to learn again — the behaviors of the model behind the verdicts, the traps of the mockup and of the tools, and the next steps in the order to do them.

The tooling quirks that apply to every protocol are in [`ipv4/notes.md`](../ipv4/notes.md#tooling-quirks). What follows is what DiffServ added, in one pass: level 2 on 2026-10-29, over slices of RFC 2474, RFC 2475, RFC 2597, RFC 3246, RFC 2697, RFC 2698 and RFC 3260. The run found no gap; [`results.md`](results.md#the-model-gaps) says so. The paths below are in `src/inet/networklayer/diffserv/`.

## Model quirks

### The meters count in bits and truncate each update

`SingleRateThreeColorMeter` and `TwoRateThreeColorMeter` keep their buckets in bits, and add `(long)(elapsed * rate)` bits at each packet (`SingleRateThreeColorMeter.cc:77-111`, `TwoRateThreeColorMeter.cc:78-114`). RFC 2697 and RFC 2698 count octets and add one token CIR times per second. The two agree when each interval between packets gives a whole number of bits, as in the checks. A rate that gives a fraction loses less than one bit for each packet, and over a long stream a color at the boundary of a bucket can differ. A check of it is level 4.

### The precolor is a parameter of the packet, not its DSCP

A meter writes the color into the parameter `dscolor` of the packet, and a meter in Color-Aware mode reads it there (`DiffservUtil.cc:191-203`). So the Color-Aware mode works for two meters in one node, and a packet that another node precolored by its DSCP counts as green. The RFCs leave the coding of the precolor open; a model that reads the AF drop precedence as the precolor would need a configuration of its own.

### A color goes to an output gate, and the marker decides the codepoint

A meter has one output gate per color, and a `DscpMarker` with one input gate per color writes the codepoint (`DscpMarker.cc:106`). So the coding of the color as the drop precedence of RFC 2697 §4 is a configuration of the traffic conditioner, not of the meter.

### The AF class keeps one queue for its three drop precedences

`AFxyQueue` has a RED dropper for each drop precedence in front of one queue (`AFxyQueue.ned:83-93`). So the packets of one microflow keep their order whatever their drop precedence, as RFC 2597 §2 asks.

## Scenario quirks

### The traffic conditioner sits in the ingress of the interface

The ingress traffic conditioner of the interface of R on L1 sees each datagram when the PPP layer passes it up, at the time at which R receives it. So the arrival time of a meter is the time of the signal `packetSentToUpper` of that PPP layer, and the size B is the length of the IPv4 datagram, without the PPP header, as the RFCs ask.

### The clock does not pass the conditioner

The streams of H1 stop before the last step, so H2 sends a clock stream to H1. It goes through the other interface of R, so no meter sees it and no observation of L2 records it.

### One codepoint table, many streams

The check of the recommended codepoints sends 21 streams to 21 ports, and an MF classifier gives each port to one input of one marker with 21 codepoints. One run so checks every recommended codepoint.

## Tooling quirks

### The DS field comes from the octets of the IPv4 header

`DiffservChecks.h` serializes the IPv4 header of each datagram and takes its second octet. The serializer needs a computed IPv4 checksum; see the shared quirk [the IPv4 header needs a computed checksum to serialize](../ipv4/notes.md#the-ipv4-header-needs-a-computed-checksum-to-serialize).

### The tests of the meters compute the RFC algorithm

Each test of a meter counts the updates of a bucket as whole numbers, from the arrival time in picoseconds and the rate in octets per second, and computes the color of each packet by the steps of the RFC. A change of an expected parameter makes the test fail at the expected observation; the pass did this before the run of record.

### The exploration test

`mkexplore.py <scenario> [until]` writes `tests/protocol/diffserv/ZzExplore.test`, which prints each datagram where R receives it, where R forwards it and where H2 receives it, with its DS field; `explore.sh` runs it. The scenarios are `srtcm`, `trtcm`, `mf`, `ba`, `cp`, `sraware` and `order`. Never commit it, and delete it after use: a clean tree is the condition of the run record.

## Follow-ups, in the order I would do them

1. Correct the citation of `Dscp.msg:36` from RFC 2598 to RFC 3246 (part 1 of [`conformance.md`](conformance.md#part-1--the-claims)).
2. At level 3, the unknown codepoints of RFC 2474 §3 and RFC 3260 §6, a fragment at an MF classifier, and the parameters of a meter that the RFCs forbid.
3. At level 4, the equations of EF of RFC 3246 §2.2, the forwarding resources of the AF classes, the loss of each drop precedence, and a long stream at a rate that does not give a whole number of bits for each interval.
