# RFC 5148 (Jitter Considerations in Mobile Ad Hoc Networks) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC5148-*` · **Stands on:** [aodv/standards.md](../../protocol/aodv/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 5148, of February 2008, Informational: the jitter of periodic, triggered and forwarded messages of a MANET protocol. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc5148.txt`](../../../../../../standards/RFC/rfc5148.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc5148.txt>.

The family of documents and the in-scope set are in [`aodv/standards.md`](../../protocol/aodv/standards.md). The features these statements build are in [`aodv/features.md`](../../protocol/aodv/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`aodv/coverage.md`](../../model/aodv/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc5148.txt:610-613` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §5 (jitter). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC5148-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of an AODV message, its IP destination address or IP TTL, or the presence, absence or order of a message on the air), `end-to-end` (what a node does with data packets: the next hop of a packet, its arrival, its buffer or its drop), `error-signal` (a RERR message, or the content of a RERR that a failure causes), `internal` (state inside a node: a route table entry and its fields, a sequence number, a precursor list, a timer, a buffer, a list of RREQ IDs), `encoding` (the exact bit layout, sizes, reserved bits).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC5148-JIT-1](#rfc5148-jit-1) | Nodes should randomize the transmission time of packets, which is known as jitter. |
| [RFC5148-JIT-2](#rfc5148-jit-2) | A protocol should use three jitter mechanisms to reduce simultaneous transmission and to stop it if it occurs. |
| [RFC5148-JIT-3](#rfc5148-jit-3) | Jitter applies to three cases: periodic message generation, externally triggered message generation and message forwarding. |
| [RFC5148-JIT-4](#rfc5148-jit-4) | For periodic messages, jitter shortens the interval between successive messages by a random amount. |
| [RFC5148-JIT-5](#rfc5148-jit-5) | For triggered and forwarded messages, jitter delays the message by a random amount. |
| [RFC5148-JIT-6](#rfc5148-jit-6) | Each of the three cases uses its own parameter MAXJITTER, the maximum timing variation of the case. |
| [RFC5148-JIT-7](#rfc5148-jit-7) | A protocol may use the same or a different MAXJITTER value for each case. |
| [RFC5148-JIT-8](#rfc5148-jit-8) | A protocol may use the same or different MAXJITTER values by message type and by circumstance. |
| [RFC5148-JPER-1](#rfc5148-jper-1) | Two successive periodic messages are separated by a well-defined interval, MESSAGE_INTERVAL. |
| [RFC5148-JPER-2](#rfc5148-jper-2) | A node may keep more than one MESSAGE_INTERVAL, for different message types or circumstances. |
| [RFC5148-JPER-3](#rfc5148-jper-3) | A node applies jitter to a periodic message by a shorter delay to the next message: delay = MESSAGE_INTERVAL - jitter. |
| [RFC5148-JPER-4](#rfc5148-jper-4) | The subtraction of jitter keeps the message interval at most MESSAGE_INTERVAL. |
| [RFC5148-JPER-5](#rfc5148-jper-5) | A node bases the next transmission time on the previous transmission time, not on a fixed clock. |
| [RFC5148-JPER-6](#rfc5148-jper-6) | A node generates the jitter value uniformly between zero and MAXJITTER. |
| [RFC5148-JTRG-1](#rfc5148-jtrg-1) | A node delays an externally triggered message by a random duration. |
| [RFC5148-JTRG-2](#rfc5148-jtrg-2) | A node may also jitter an internally triggered message. |
| [RFC5148-JTRG-3](#rfc5148-jtrg-3) | A node generates the delay of a triggered message uniformly between zero and MAXJITTER. |
| [RFC5148-JTRG-4](#rfc5148-jtrg-4) | A node bases a rescheduled periodic message on the delayed time, and treats later messages as in periodic generation. |
| [RFC5148-JTRG-5](#rfc5148-jtrg-5) | A protocol may impose a minimum interval, MESSAGE_MIN_INTERVAL, between triggered messages of the same type. |
| [RFC5148-JTRG-6](#rfc5148-jtrg-6) | MESSAGE_MIN_INTERVAL is zero when the protocol does not require a minimum interval. |
| [RFC5148-JTRG-7](#rfc5148-jtrg-7) | After a message, the node allows the next message after MESSAGE_MIN_INTERVAL minus jitter. |
| [RFC5148-JTRG-8](#rfc5148-jtrg-8) | The jitter on MESSAGE_MIN_INTERVAL is uniform between zero and MAXJITTER, with the value for periodic transmission. |
| [RFC5148-JTRG-9](#rfc5148-jtrg-9) | With (MESSAGE_INTERVAL - MAXJITTER) > MESSAGE_MIN_INTERVAL, at least MESSAGE_MIN_INTERVAL elapses between two periodic messages. |
| [RFC5148-JTRG-10](#rfc5148-jtrg-10) | A node applies jitter to MESSAGE_MIN_INTERVAL, so that frequent triggers do not synchronize nodes. |
| [RFC5148-JTRG-11](#rfc5148-jtrg-11) | Jitter on MESSAGE_MIN_INTERVAL permits MESSAGE_MIN_INTERVAL to equal MESSAGE_INTERVAL. |
| [RFC5148-JTRG-12](#rfc5148-jtrg-12) | A node may postpone the generation of a triggered message that jitter delays. |
| [RFC5148-JTRG-13](#rfc5148-jtrg-13) | A second trigger of the same message type during the wait produces a single message. |
| [RFC5148-JTRG-14](#rfc5148-jtrg-14) | When a node generates the message at trigger time and a second trigger comes during the wait, the action is protocol specific. |
| [RFC5148-JFWD-1](#rfc5148-jfwd-1) | A node delays a forwarded message by a random duration. |
| [RFC5148-JFWD-2](#rfc5148-jfwd-2) | A node generates the forwarding delay uniformly between zero and MAXJITTER. |
| [RFC5148-JFWD-3](#rfc5148-jfwd-3) | A node that waits to forward a message may receive a later message of the same type from the same originator; the action is protocol specific. |
| [RFC5148-JFWD-4](#rfc5148-jfwd-4) | A node forwards the messages that it receives in one packet in a single packet. |
| [RFC5148-JFWD-5](#rfc5148-jfwd-5) | A node gives the same forwarding jitter to all messages received in one packet. |
| [RFC5148-JFWD-6](#rfc5148-jfwd-6) | A node uses a single MAXJITTER value for all messages received in one packet. |
| [RFC5148-JFWD-7](#rfc5148-jfwd-7) | A node chooses one random jitter for all messages of a packet. |
| [RFC5148-JFWD-8](#rfc5148-jfwd-8) | A node does not give each message its own jitter and then use the smallest value. |
| [RFC5148-JFWD-9](#rfc5148-jfwd-9) | A protocol may permit a node to combine control messages that it received in different packets, and its own generated messages. |
| [RFC5148-JFWD-10](#rfc5148-jfwd-10) | For combined messages, the node uses one of the independently scheduled times as the single forwarding time, possibly the earliest. |
| [RFC5148-JMAX-1](#rfc5148-jmax-1) | A protocol minimizes MAXJITTER, as long as it still reaches the aim of jitter. |
| [RFC5148-JMAX-2](#rfc5148-jmax-2) | For periodic messages, MAXJITTER is not negative. |
| [RFC5148-JMAX-3](#rfc5148-jmax-3) | For periodic messages, MAXJITTER is not greater than MESSAGE_INTERVAL/2. |
| [RFC5148-JMAX-4](#rfc5148-jmax-4) | For periodic messages, MAXJITTER is not greater than MESSAGE_INTERVAL/4. |
| [RFC5148-JMAX-5](#rfc5148-jmax-5) | If MESSAGE_MIN_INTERVAL is above zero, MAXJITTER is not greater than MESSAGE_MIN_INTERVAL. |
| [RFC5148-JMAX-6](#rfc5148-jmax-6) | If MESSAGE_MIN_INTERVAL is above zero, MAXJITTER is not greater than half of it. |
| [RFC5148-JMAX-7](#rfc5148-jmax-7) | The choice of MAXJITTER suits the medium access control and the lower layers. |
| [RFC5148-JMAX-8](#rfc5148-jmax-8) | MAXJITTER is much larger than any medium access control frame period. |
| [RFC5148-JMAX-9](#rfc5148-jmax-9) | A larger MAXJITTER suits a higher chance of collisions, for example at higher node density. |
| [RFC5148-JMAX-10](#rfc5148-jmax-10) | For forwarded messages, MAXJITTER may account for the number of forwarding steps, so that the total delay is bounded. |

## JIT: Jitter, the introduction of §5

### RFC5148-JIT-1

**Nodes should randomize the transmission time of packets, which is known as jitter.**

> "In order to prevent nodes in a MANET from simultaneous transmission,
> whilst retaining the MANET characteristic of maximum node autonomy, a
> randomization of the transmission time of packets by nodes, known as
> jitter, SHOULD be employed." — §5, `rfc5148.txt:233-236`

- Strength: should. Class: wire.
- Check idea: Make many nodes need to send a message at the same time. Observe that the nodes send the packets at different, randomized times.

### RFC5148-JIT-2

**A protocol should use three jitter mechanisms to reduce simultaneous transmission and to stop it if it occurs.**

> "Three jitter mechanisms, which target
> different aspects of this problem, SHOULD be employed, with the aim
> of reducing the likelihood of simultaneous transmission, and, if it
> occurs, preventing it from continuing." — §5, `rfc5148.txt:236-239`

- Strength: should. Class: wire.
- Check idea: Observe a node that sends periodic messages, externally triggered messages and forwarded messages. Check that jitter changes the timing of all three kinds.

### RFC5148-JIT-3

**Jitter applies to three cases: periodic message generation, externally triggered message generation and message forwarding.**

> "Three cases exist:
>
>    o  Periodic message generation;
>
>    o  Externally triggered message generation;
>
>    o  Message forwarding." — §5, `rfc5148.txt:241-247`

- Strength: description. Class: wire.
- Check idea: Make a node send a periodic message, send a message after a trigger, and forward a message. Observe the timing of each kind.

### RFC5148-JIT-4

**For periodic messages, jitter shortens the interval between successive messages by a random amount.**

> "For the first of these cases, jitter is used to reduce the interval
> between successive message transmission by a random amount;" — §5, `rfc5148.txt:249-250`

- Strength: description. Class: wire.
- Check idea: Observe the intervals between successive periodic messages of a node. Check that each interval is shorter than MESSAGE_INTERVAL by a random amount.

### RFC5148-JIT-5

**For triggered and forwarded messages, jitter delays the message by a random amount.**

> "for the
> latter two cases, jitter is used to delay a message being generated
> or forwarded by a random amount." — §5, `rfc5148.txt:250-252`

- Strength: description. Class: wire.
- Check idea: Trigger a message at a node, and send a message that the node must forward. Observe that the node sends each one after a random delay.

### RFC5148-JIT-6

**Each of the three cases uses its own parameter MAXJITTER, the maximum timing variation of the case.**

> "Each of these cases uses a parameter, denoted MAXJITTER, for the
> maximum timing variation that it introduces." — §5, `rfc5148.txt:254-255`

- Strength: description. Class: wire.
- Check idea: For each of the three cases, collect many jitter values. Check that no value is larger than the MAXJITTER of that case.

### RFC5148-JIT-7

**A protocol may use the same or a different MAXJITTER value for each case.**

> "If more than one of
> these cases is used by a protocol, it MAY use the same or a different
> value of MAXJITTER for each case." — §5, `rfc5148.txt:255-257`

- Strength: may. Class: wire.
- Check idea: Compare the largest jitter values that a node produces for periodic, triggered and forwarded messages. Observe that each case follows its own MAXJITTER, equal or not.

### RFC5148-JIT-8

**A protocol may use the same or different MAXJITTER values by message type and by circumstance.**

> "It also MAY use the same or
> different values of MAXJITTER according to message type, and under
> different circumstances -- in particular if other parameters (such as
> message interval) vary." — §5, `rfc5148.txt:257-260`

- Strength: may. Class: wire.
- Check idea: Change the message type, or change the message interval of a node. Observe whether the largest jitter value changes with it.

## JPER: Periodic message generation

### RFC5148-JPER-1

**Two successive periodic messages are separated by a well-defined interval, MESSAGE_INTERVAL.**

> "When a node generates a message periodically, two successive messages
> will be separated by a well-defined interval, denoted
> MESSAGE_INTERVAL." — §5.1, `rfc5148.txt:267-269`

- Strength: description. Class: wire.
- Check idea: Observe the periodic messages of a node. Check that the interval between two successive messages is at most MESSAGE_INTERVAL and near it.

### RFC5148-JPER-2

**A node may keep more than one MESSAGE_INTERVAL, for different message types or circumstances.**

> "A node MAY maintain more than one such interval,
> e.g., for different message types or in different circumstances (such
> as backing off transmissions to avoid congestion)." — §5.1, `rfc5148.txt:269-271`

- Strength: may. Class: internal.
- Check idea: Make a node send two message types, or change its circumstances. Observe whether the intervals between messages differ by type or circumstance.

### RFC5148-JPER-3

**A node applies jitter to a periodic message by a shorter delay to the next message: delay = MESSAGE_INTERVAL - jitter.**

> "Jitter SHOULD be applied by reducing this delay by a random amount, so that the delay
> between consecutive transmissions of messages of the same type is
> equal to (MESSAGE_INTERVAL - jitter), where jitter is the random
> value." — §5.1, `rfc5148.txt:271-275`

- Strength: should. Class: wire.
- Check idea: Observe the intervals between consecutive messages of the same type from one node. Check that each interval equals MESSAGE_INTERVAL minus a random value.

### RFC5148-JPER-4

**The subtraction of jitter keeps the message interval at most MESSAGE_INTERVAL.**

> "Subtraction of the random value from the message interval ensures
> that the message interval never exceeds MESSAGE_INTERVAL," — §5.1, `rfc5148.txt:277-278`

- Strength: description. Class: wire.
- Check idea: Observe a long series of periodic messages from a node. Check that no interval is longer than MESSAGE_INTERVAL.

### RFC5148-JPER-5

**A node bases the next transmission time on the previous transmission time, not on a fixed clock.**

> "By basing the message
> transmission time on the previous transmission time, rather than by
> jittering a fixed clock, nodes can become completely desynchronized," — §5.1, `rfc5148.txt:288-290`

- Strength: description. Class: wire.
- Check idea: Observe the send times of a periodic node. Check that each send time follows the previous send time by the interval minus jitter, so that the times drift and do not stay on a fixed grid.

### RFC5148-JPER-6

**A node generates the jitter value uniformly between zero and MAXJITTER.**

> "The jitter value SHOULD be generated uniformly in an interval between
> zero and MAXJITTER." — §5.1, `rfc5148.txt:295-296`

- Strength: should. Class: wire.
- Check idea: Collect many intervals between periodic messages. Compute jitter as MESSAGE_INTERVAL minus the interval. Check that the values are uniform between zero and MAXJITTER.

## JTRG: Externally triggered message generation

### RFC5148-JTRG-1

**A node delays an externally triggered message by a random duration.**

> "To
> reduce this likelihood, an externally triggered message SHOULD be
> jittered by delaying it by a random duration;" — §5.2, `rfc5148.txt:310-312`

- Strength: should. Class: wire.
- Check idea: Make several nodes react to the same external event. Observe that each node sends its message after a different random delay.

### RFC5148-JTRG-2

**A node may also jitter an internally triggered message.**

> "an internally triggered
> message MAY also be so jittered if appropriate." — §5.2, `rfc5148.txt:312-313`

- Strength: may. Class: wire.
- Check idea: Make an internal condition trigger a message at a node. Observe whether the node delays the message by a random duration.

### RFC5148-JTRG-3

**A node generates the delay of a triggered message uniformly between zero and MAXJITTER.**

> "This delay SHOULD be
> generated uniformly in an interval between zero and MAXJITTER." — §5.2, `rfc5148.txt:313-314`

- Strength: should. Class: wire.
- Check idea: Trigger the message many times. Measure the delay from trigger to transmission. Check that the delays are uniform between zero and MAXJITTER.

### RFC5148-JTRG-4

**A node bases a rescheduled periodic message on the delayed time, and treats later messages as in periodic generation.**

> "If
> periodically transmitted messages are rescheduled, then this SHOULD
> be based on this delayed time, with subsequent messages treated as
> described in Section 5.1." — §5.2, `rfc5148.txt:314-317`

- Strength: should. Class: wire.
- Check idea: Trigger a node that sends periodic messages so that it reschedules them. Check that the next periodic message follows the delayed triggered transmission by MESSAGE_INTERVAL minus jitter.

### RFC5148-JTRG-5

**A protocol may impose a minimum interval, MESSAGE_MIN_INTERVAL, between triggered messages of the same type.**

> "When messages are triggered, whether or not they are also
> periodically transmitted, a protocol MAY impose a minimum interval
> between messages of the same type, denoted MESSAGE_MIN_INTERVAL." — §5.2, `rfc5148.txt:319-321`

- Strength: may. Class: wire.
- Check idea: Trigger messages of one type at a node more often than MESSAGE_MIN_INTERVAL. Observe the spacing of the messages that the node sends.

### RFC5148-JTRG-6

**MESSAGE_MIN_INTERVAL is zero when the protocol does not require a minimum interval.**

> "In
> the case that such an interval is not required, MESSAGE_MIN_INTERVAL
> is considered to be zero." — §5.2, `rfc5148.txt:321-323`

- Strength: description. Class: internal.
- Check idea: Use a protocol with no minimum interval. Trigger two messages in quick succession. Observe that only jitter limits the spacing of the two messages.

### RFC5148-JTRG-7

**After a message, the node allows the next message after MESSAGE_MIN_INTERVAL minus jitter.**

> "When MESSAGE_MIN_INTERVAL is non-zero, it
> is however appropriate to also allow this interval to be reduced by
> jitter.  Thus, when a message is transmitted, the next message is
> allowed after a time (MESSAGE_MIN_INTERVAL - jitter)." — §5.2, `rfc5148.txt:323-326`

- Strength: description. Class: wire.
- Check idea: Trigger messages continuously at a node with a non-zero MESSAGE_MIN_INTERVAL. Check that the spacing of messages is MESSAGE_MIN_INTERVAL minus a random value.

### RFC5148-JTRG-8

**The jitter on MESSAGE_MIN_INTERVAL is uniform between zero and MAXJITTER, with the value for periodic transmission.**

> "This jitter
> SHOULD be generated uniformly in an interval between zero and
> MAXJITTER (using a value of MAXJITTER appropriate to periodic message
> transmission)." — §5.2, `rfc5148.txt:326-329`

- Strength: should. Class: wire.
- Check idea: Collect many spacings between triggered messages. Check that MESSAGE_MIN_INTERVAL minus the spacing is uniform between zero and the periodic MAXJITTER.

### RFC5148-JTRG-9

**With (MESSAGE_INTERVAL - MAXJITTER) > MESSAGE_MIN_INTERVAL, at least MESSAGE_MIN_INTERVAL elapses between two periodic messages.**

> "For
> periodic messages, setting MESSAGE_INTERVAL, MAXJITTER and
> MESSAGE_MIN_INTERVAL such that (MESSAGE_INTERVAL-MAXJITTER) >" — §5.2, `rfc5148.txt:332-335`
> "MESSAGE_MIN_INTERVAL would ensure at least MESSAGE_MIN_INTERVAL would
> elapse between two subsequent message transmissions." — §5.2, `rfc5148.txt:343-344`

- Strength: description. Class: wire.
- Check idea: Set the parameters so that MESSAGE_INTERVAL minus MAXJITTER is larger than MESSAGE_MIN_INTERVAL. Check that no two periodic messages are closer than MESSAGE_MIN_INTERVAL.

### RFC5148-JTRG-10

**A node applies jitter to MESSAGE_MIN_INTERVAL, so that frequent triggers do not synchronize nodes.**

> "Thus, in order to avoid synchronization in
> this highly dynamic case, jittering SHOULD be applied to
> MESSAGE_MIN_INTERVAL." — §5.2, `rfc5148.txt:349-351`

- Strength: should. Class: wire.
- Check idea: Trigger messages at several nodes more often than MESSAGE_MIN_INTERVAL. Check that the spacing of messages differs between nodes and is shorter than MESSAGE_MIN_INTERVAL by a random amount.

### RFC5148-JTRG-11

**Jitter on MESSAGE_MIN_INTERVAL permits MESSAGE_MIN_INTERVAL to equal MESSAGE_INTERVAL.**

> "This also permits MESSAGE_MIN_INTERVAL to
> equal MESSAGE_INTERVAL, even when jitter is used." — §5.2, `rfc5148.txt:351-352`

- Strength: description. Class: wire.
- Check idea: Set MESSAGE_MIN_INTERVAL equal to MESSAGE_INTERVAL with jitter on. Observe that the node still jitters both periodic and triggered messages.

### RFC5148-JTRG-12

**A node may postpone the generation of a triggered message that jitter delays.**

> "When a triggered message is delayed by jitter, the node MAY also
> postpone generation of the triggered message." — §5.2, `rfc5148.txt:354-355`

- Strength: may. Class: wire.
- Check idea: Trigger a message and watch the delay period. Observe whether the node builds the message at the trigger time or at the send time.

### RFC5148-JTRG-13

**A second trigger of the same message type during the wait produces a single message.**

> "If a node is then
> triggered to generate a message of the same type while waiting, it
> can generate a single message." — §5.2, `rfc5148.txt:355-357`

- Strength: description. Class: wire.
- Check idea: Trigger a message, and trigger the same type again before the node sends it. Observe that the node sends one message.

### RFC5148-JTRG-14

**When a node generates the message at trigger time and a second trigger comes during the wait, the action is protocol specific.**

> "If however the node generates a
> message when it is triggered, and then receives a another trigger
> while waiting to send that message, then the appropriate action to
> take is protocol specific (typically to discard the earlier message
> or to transmit both, possibly modifying timing to maintain message
> order)." — §5.2, `rfc5148.txt:357-362`

- Strength: description. Class: wire.
- Check idea: Trigger a message, and trigger again before the node sends the first one. Observe whether the node discards the earlier message or sends both in order.

## JFWD: Message forwarding

### RFC5148-JFWD-1

**A node delays a forwarded message by a random duration.**

> "When a node forwards a message, it SHOULD be jittered by delaying it
> by a random duration." — §5.3, `rfc5148.txt:366-367`

- Strength: should. Class: wire.
- Check idea: Send a message that several nodes forward. Observe that each node forwards it after a different random delay.

### RFC5148-JFWD-2

**A node generates the forwarding delay uniformly between zero and MAXJITTER.**

> "This delay SHOULD be generated uniformly in an
> interval between zero and MAXJITTER." — §5.3, `rfc5148.txt:367-368`

- Strength: should. Class: wire.
- Check idea: Send many messages through a node. Measure the delay between reception and forwarding. Check that the delays are uniform between zero and MAXJITTER.

### RFC5148-JFWD-3

**A node that waits to forward a message may receive a later message of the same type from the same originator; the action is protocol specific.**

> "a node may receive a message
> while still waiting to forward an earlier message of the same type
> originating from the same node." — §5.3, `rfc5148.txt:382-384`
> "The appropriate action to take is
> protocol-specific (typically, to discard the earlier message or to
> forward both, possibly modifying timing to maintain message order)." — §5.3, `rfc5148.txt:385-387`

- Strength: description. Class: wire.
- Check idea: Send a second message of the same type from the same originator while a node waits to forward the first one. Observe whether the node discards the first message or forwards both in order.

### RFC5148-JFWD-4

**A node forwards the messages that it receives in one packet in a single packet.**

> "For efficiency, this SHOULD be in a single
> packet," — §5.3, `rfc5148.txt:400-401`

- Strength: should. Class: wire.
- Check idea: Send a packet with several messages to a node that must forward them. Observe that the node sends the forwarded messages in one packet.

### RFC5148-JFWD-5

**A node gives the same forwarding jitter to all messages received in one packet.**

> "and hence the forwarding jitter of all messages received in a
> single packet SHOULD be the same." — §5.3, `rfc5148.txt:401-402`

- Strength: should. Class: wire.
- Check idea: Send a packet with several messages to a node. Check that the node forwards all of them at the same time.

### RFC5148-JFWD-6

**A node uses a single MAXJITTER value for all messages received in one packet.**

> "(This also requires that a single
> value of MAXJITTER is used in this case.)" — §5.3, `rfc5148.txt:402-403`

- Strength: description. Class: internal.
- Check idea: Send a packet with messages of different types to a node. Check that the forwarding delay stays within one MAXJITTER for all of them.

### RFC5148-JFWD-7

**A node chooses one random jitter for all messages of a packet.**

> "For this to have the
> intended uniform distribution, it is necessary to choose a single
> random jitter for all messages." — §5.3, `rfc5148.txt:403-405`

- Strength: description. Class: wire.
- Check idea: Send many multi-message packets to a node. Check that each packet leaves at one time, and that the delays are uniform between zero and MAXJITTER.

### RFC5148-JFWD-8

**A node does not give each message its own jitter and then use the smallest value.**

> "It is not appropriate to give each
> message a random jitter and then to use the smallest of these jitter
> values, as that produces a jitter with a non-uniform distribution and
> a reduced mean value." — §5.3, `rfc5148.txt:405-408`

- Strength: description. Class: wire.
- Check idea: Send many packets with several messages each. Check that the mean forwarding delay is MAXJITTER/2, not a lower value.

### RFC5148-JFWD-9

**A protocol may permit a node to combine control messages that it received in different packets, and its own generated messages.**

> "In addition, the protocol MAY permit control messages received in
> different packets to be combined, possibly also with locally
> generated control messages (periodically generated or triggered), as
> supported by [7]." — §5.3, `rfc5148.txt:410-413`

- Strength: may. Class: wire.
- Check idea: Send messages in different packets to a node within a short time. Observe whether the node forwards them in one packet, with or without its own messages.

### RFC5148-JFWD-10

**For combined messages, the node uses one of the independently scheduled times as the single forwarding time, possibly the earliest.**

> "However, in this case, the purpose of the jitter
> will be accomplished by choosing any of the independently scheduled
> times for these events as the single forwarding time; this may have
> to be the earliest time to achieve all constraints." — §5.3, `rfc5148.txt:413-416`

- Strength: description. Class: wire.
- Check idea: Make a node combine messages with different scheduled times. Check that the node sends the combined packet at one of those times, not later than the earliest.

## JMAX: Maximum jitter determination

### RFC5148-JMAX-1

**A protocol minimizes MAXJITTER, as long as it still reaches the aim of jitter.**

> "Thus, MAXJITTER SHOULD always be
> minimized, subject to acceptably achieving its intent." — §5.4, `rfc5148.txt:429-430`

- Strength: should. Class: wire.
- Check idea: Read the MAXJITTER of the protocol. Check that it is small, and that the delays and jitter values that nodes use do not exceed what avoiding collisions needs.

### RFC5148-JMAX-2

**For periodic messages, MAXJITTER is not negative.**

> "When messages are periodically generated, all of the following
> that are relevant apply to each instance of MAXJITTER:" — §5.4, `rfc5148.txt:432-433`
> "it MUST NOT be negative;" — §5.4, `rfc5148.txt:435`

- Strength: must not. Class: internal.
- Check idea: Read each MAXJITTER of periodic messages. Check that the value is zero or positive.

### RFC5148-JMAX-3

**For periodic messages, MAXJITTER is not greater than MESSAGE_INTERVAL/2.**

> "it MUST NOT be greater than MESSAGE_INTERVAL/2;" — §5.4, `rfc5148.txt:437`

- Strength: must not. Class: wire.
- Check idea: Observe the periodic messages of a node. Check that no interval is shorter than MESSAGE_INTERVAL/2.

### RFC5148-JMAX-4

**For periodic messages, MAXJITTER is not greater than MESSAGE_INTERVAL/4.**

> "it SHOULD NOT be greater than MESSAGE_INTERVAL/4." — §5.4, `rfc5148.txt:439`

- Strength: should not. Class: wire.
- Check idea: Observe the periodic messages of a node. Check that no interval is shorter than 3/4 of MESSAGE_INTERVAL.

### RFC5148-JMAX-5

**If MESSAGE_MIN_INTERVAL is above zero, MAXJITTER is not greater than MESSAGE_MIN_INTERVAL.**

> "If MESSAGE_MIN_INTERVAL > 0, then:" — §5.4, `rfc5148.txt:441`
> "MAXJITTER MUST NOT be greater than MESSAGE_MIN_INTERVAL;" — §5.4, `rfc5148.txt:443`

- Strength: must not. Class: wire.
- Check idea: Trigger messages at a node with a non-zero MESSAGE_MIN_INTERVAL. Check that the spacing between messages is never below zero, and that jitter never exceeds MESSAGE_MIN_INTERVAL.

### RFC5148-JMAX-6

**If MESSAGE_MIN_INTERVAL is above zero, MAXJITTER is not greater than half of it.**

> "MAXJITTER SHOULD NOT be greater than MESSAGE_MIN_INTERVAL/2." — §5.4, `rfc5148.txt:445`

- Strength: should not. Class: wire.
- Check idea: Trigger messages often at a node with a non-zero MESSAGE_MIN_INTERVAL. Check that no spacing is shorter than MESSAGE_MIN_INTERVAL/2.

### RFC5148-JMAX-7

**The choice of MAXJITTER suits the medium access control and the lower layers.**

> "o  As well as the decision as to whether to use jitter being
> dependent on the medium access control and lower layers, the
> selection of the MAXJITTER parameter SHOULD be appropriate to
> those mechanisms." — §5.4, `rfc5148.txt:455-458`

- Strength: should. Class: internal.
- Check idea: Run the protocol over different medium access control layers. Check that the MAXJITTER value is set to suit each of them.

### RFC5148-JMAX-8

**MAXJITTER is much larger than any medium access control frame period.**

> "For example, MAXJITTER should be significantly
> greater than (e.g., an order of magnitude greater than) any medium
> access control frame period." — §5.4, `rfc5148.txt:458-460`

- Strength: should. Class: internal.
- Check idea: Compare MAXJITTER with the frame period of the medium access control. Check that MAXJITTER is about ten times larger or more.

### RFC5148-JMAX-9

**A larger MAXJITTER suits a higher chance of collisions, for example at higher node density.**

> "As jitter is intended to reduce collisions, greater jitter, i.e.,
> an increased value of MAXJITTER, is appropriate when the chance of
> collisions is greater." — §5.4, `rfc5148.txt:462-464`

- Strength: description. Class: internal.
- Check idea: Increase the node density in a test network. Check that the MAXJITTER value is larger for the denser network.

### RFC5148-JMAX-10

**For forwarded messages, MAXJITTER may account for the number of forwarding steps, so that the total delay is bounded.**

> "The choice of MAXJITTER used when forwarding messages MAY also
> take into account the expected number of times that the message
> may be sequentially forwarded, up to the network diameter in hops,
> so that the maximum accumulated delay is bounded." — §5.4, `rfc5148.txt:468-471`

- Strength: may. Class: wire.
- Check idea: Send a message over a chain as long as the network diameter. Measure the total delay. Check that it stays within a bound that depends on MAXJITTER.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 to §4 (the introduction, the terms, the applicability statement and the overview), and §6 and §7 (security and references).

**Parts of the in-scope sections that state no behavior of a node**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc5148.txt:231-232`: the section heading "5. Jitter".
- `rfc5148.txt:262-263`: pointer to Section 5.4. It states no rule.
- `rfc5148.txt:265-266`: the heading of §5.1.
- `rfc5148.txt:279-287`: the page break (footer, form feed, header). It holds no text of the standard.
- `rfc5148.txt:278-279` and `rfc5148.txt:287-288`: the end of the sentence of JPER-4: "and does not adversely affect timeouts or other mechanisms that may be based on message late arrival or failure to arrive." This is rationale.
- `rfc5148.txt:290-293`: "which minimizes their probability of repeated collisions. This is particularly useful when combined with externally triggered message generation and rescheduling." Rationale.
- `rfc5148.txt:298-300`: the note that a node knows its own MESSAGE_INTERVAL and can ensure the conditions of Section 5.4. It states no rule beyond JMAX.
- `rfc5148.txt:302-303`: the heading of §5.2.
- `rfc5148.txt:304-308`: description of what can trigger a message. It states no rule.
- `rfc5148.txt:309-311`: "Collision between externally triggered messages is made more likely if more than one node is likely to respond to the same event." Rationale.
- `rfc5148.txt:331-333`, `rfc5148.txt:335-342`, `rfc5148.txt:344-349`: explanation of why MESSAGE_MIN_INTERVAL is reduced by jitter, and the page break. Rationale (the SHOULD sentence is in JTRG-10).
- `rfc5148.txt:364-365`: the heading of §5.3.
- `rfc5148.txt:370-379`: why a forwarding node does not know the originator MESSAGE_INTERVAL, and ways to learn it (prior agreement, value in the message, estimation). Explanation, no rule.
- `rfc5148.txt:381-382`, `rfc5148.txt:384-385`: the lead-in of JFWD-3 ("For several possible reasons ... This is possible without jitter, but may occur more often with it."). Explanation.
- `rfc5148.txt:389-398`: the start of the sentence that JFWD-4 quotes, and the page break. Context.
- `rfc5148.txt:416-418`: "This is because without combining messages, a transmission would be due at this time anyway." Rationale.
- `rfc5148.txt:420-424`: the heading of §5.4 and its lead-in. Introduction.
- `rfc5148.txt:426-428`: "While jitter may resolve the problem of simultaneous transmissions, the timing changes ... will otherwise typically have a negative impact on a well-designed protocol." Rationale for JMAX-1.
- `rfc5148.txt:446-454`: the page break. No text of the standard.
- `rfc5148.txt:464-466`: "This is particularly the case with increased node density, which is significant relative to (the square of) the interference range rather than useful signal range." Example and explanation for JMAX-9.
