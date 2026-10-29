# RFC 2474 (Definition of the Differentiated Services Field in the IPv4 and IPv6 Headers) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC2474-*` · **Stands on:** [diffserv/standards.md](../../protocol/diffserv/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 2474, of December 1998, Proposed Standard: the DS field and the Class Selector codepoints. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc2474.txt`](../../../../../../standards/RFC/rfc2474.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc2474.txt>.

The family of documents and the in-scope set are in [`diffserv/standards.md`](../../protocol/diffserv/standards.md). The features these statements build are in [`diffserv/features.md`](../../protocol/diffserv/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`diffserv/coverage.md`](../../model/diffserv/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc2474.txt:120-123` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §3 (the DS field) and §4.2.2.1 (the Class Selector codepoints). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC2474-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (the DSCP or another field of the IP header of a packet that a node sends, or the presence or absence of a packet), `end-to-end` (what happens to the packets of a traffic stream: which are forwarded, dropped, delayed or reordered, at which rate), `error-signal` (what a node does with a packet that has an unknown or an improperly mapped DSCP), `internal` (state inside a node: a token bucket, a meter parameter, a classifier rule, a queue), `encoding` (the exact bit layout of the DS field and the codepoints).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC2474-DSF-1](#rfc2474-dsf-1) | The DS field supersedes the IPv4 TOS octet and the IPv6 Traffic Class octet. |
| [RFC2474-DSF-2](#rfc2474-dsf-2) | Six bits of the DS field form the DSCP, which selects the PHB of a packet at each node. |
| [RFC2474-DSF-3](#rfc2474-dsf-3) | Two bits of the DS field are the currently unused (CU) field, reserved, and defined outside this document. |
| [RFC2474-DSF-4](#rfc2474-dsf-4) | DS-compliant nodes ignore the value of the CU bits when they find the PHB of a received packet. |
| [RFC2474-DSF-5](#rfc2474-dsf-5) | The DSCP notation 'xxxxxx' puts bit 0 of the DS field at the left and bit 5 at the right. |
| [RFC2474-DSF-6](#rfc2474-dsf-6) | A DS-compliant node selects the PHB by matching against the entire 6-bit DSCP field. |
| [RFC2474-DSF-7](#rfc2474-dsf-7) | A DS-compliant node ignores the value of the CU field when it selects the PHB. |
| [RFC2474-DSF-8](#rfc2474-dsf-8) | The DSCP field is an unstructured field, to allow the definition of future PHBs. |
| [RFC2474-DSF-9](#rfc2474-dsf-9) | The mapping of codepoints to PHBs is configurable, except for the codepoints 'xxx000'. |
| [RFC2474-DSF-10](#rfc2474-dsf-10) | A DS-compliant node supports the logical equivalent of a configurable table from codepoints to PHBs. |
| [RFC2474-DSF-11](#rfc2474-dsf-11) | A PHB specification includes a recommended default codepoint that is unique in the standard space. |
| [RFC2474-DSF-12](#rfc2474-dsf-12) | An implementation supports the recommended codepoint-to-PHB mappings in its default configuration. |
| [RFC2474-DSF-13](#rfc2474-dsf-13) | Operators may use other codepoints for a PHB, in addition to or in place of the recommended one. |
| [RFC2474-DSF-14](#rfc2474-dsf-14) | The exceptions to the configurable mapping are the codepoints 'xxx000'. |
| [RFC2474-DSF-15](#rfc2474-dsf-15) | A DS node forwards a packet with an unrecognized codepoint as if the packet had the Default behavior. |
| [RFC2474-DSF-16](#rfc2474-dsf-16) | A DS node does not change the codepoint of a packet that has an unrecognized codepoint. |
| [RFC2474-DSF-17](#rfc2474-dsf-17) | A packet with an unrecognized codepoint does not cause the network node to malfunction. |
| [RFC2474-DSF-18](#rfc2474-dsf-18) | The DS field structure is incompatible with the IPv4 TOS octet definition of RFC 791. |
| [RFC2474-DSF-19](#rfc2474-dsf-19) | DS domains are presumed to protect themselves with re-marking boundary nodes. |
| [RFC2474-DSF-20](#rfc2474-dsf-20) | Correct operational procedure follows RFC 791 on the control of access to the precedence designations. |
| [RFC2474-DSF-21](#rfc2474-dsf-21) | Validating the DS field value at DS boundaries is sensible, as an upstream node can set any value. |
| [RFC2474-DSF-22](#rfc2474-dsf-22) | A DS domain that is not isolated by configured boundary nodes may deliver unpredictable service. |
| [RFC2474-DSF-23](#rfc2474-dsf-23) | A node may rewrite the DS field as needed to give a local or end-to-end service. |
| [RFC2474-CS-1](#rfc2474-cs-1) | The DS field values 'xxx000|xx' are reserved as the set of Class Selector codepoints. |
| [RFC2474-CS-2](#rfc2474-cs-2) | A PHB that a Class Selector codepoint selects satisfies the Class Selector PHB requirements. |
| [RFC2474-CS-3](#rfc2474-cs-3) | A PHB that a Class Selector codepoint selects keeps the Default PHB requirement on codepoint '000000'. |

## DSF: The DS field definition

### RFC2474-DSF-1

**The DS field supersedes the IPv4 TOS octet and the IPv6 Traffic Class octet.**

> "A replacement header field, called the DS field, is defined, which is
> intended to supersede the existing definitions of the IPv4 TOS octet
> [RFC791] and the IPv6 Traffic Class octet [IPv6]." — §3, `rfc2474.txt:367-369`

- Strength: description. Class: encoding.
- Check idea: Inspect the IP header of a packet from a DS node. Check that the octet that held the TOS or Traffic Class now holds the DS field.

### RFC2474-DSF-2

**Six bits of the DS field form the DSCP, which selects the PHB of a packet at each node.**

> "Six bits of the DS field are used as a codepoint (DSCP) to select the
> PHB a packet experiences at each node.  A two-bit currently unused" — §3, `rfc2474.txt:371-372`

- Strength: description. Class: encoding.
- Check idea: Send packets with different DSCPs through a DS node. Check that the PHB of each packet follows the six DSCP bits.

### RFC2474-DSF-3

**Two bits of the DS field are the currently unused (CU) field, reserved, and defined outside this document.**

> "PHB a packet experiences at each node.  A two-bit currently unused
> (CU) field is reserved and its definition and interpretation are
> outside the scope of this document.  The value of the CU bits are" — §3, `rfc2474.txt:372-374`

- Strength: description. Class: encoding.
- Check idea: Inspect the DS field of packets that a DS node sends. Check that the DSCP uses six bits and the CU field uses the other two.

### RFC2474-DSF-4

**DS-compliant nodes ignore the value of the CU bits when they find the PHB of a received packet.**

> "outside the scope of this document.  The value of the CU bits are
> ignored by differentiated services-compliant nodes when determining
> the per-hop behavior to apply to a received packet." — §3, `rfc2474.txt:374-376`

- Strength: description. Class: end-to-end.
- Check idea: Send two packets with the same DSCP and different CU bits. Check that the DS node gives both the same PHB.

### RFC2474-DSF-5

**The DSCP notation 'xxxxxx' puts bit 0 of the DS field at the left and bit 5 at the right.**

> "In a DSCP value notation 'xxxxxx' (where 'x' may equal '0' or '1')
> used in this document, the left-most bit signifies bit 0 of the DS
> field (as shown above), and the right-most bit signifies bit 5." — §3, `rfc2474.txt:399-401`

- Strength: description. Class: encoding.
- Check idea: Send a packet with a known DSCP, for example 101110. Check that bit 0 of the DS field is the left-most digit and bit 5 the right-most.

### RFC2474-DSF-6

**A DS-compliant node selects the PHB by matching against the entire 6-bit DSCP field.**

> "Implementors should note that the DSCP field is six bits wide.  DS-
> compliant nodes MUST select PHBs by matching against the entire 6-bit
> DSCP field, e.g., by treating the value of the field as a table index
> which is used to select a particular packet handling mechanism which
> has been implemented in that device.  The value of the CU field MUST" — §3, `rfc2474.txt:403-407`

- Strength: must. Class: end-to-end.
- Check idea: Send packets whose DSCPs differ in one bit each. Check that the DS node gives each distinct DSCP the PHB that is configured for exactly that value.

### RFC2474-DSF-7

**A DS-compliant node ignores the value of the CU field when it selects the PHB.**

> "has been implemented in that device.  The value of the CU field MUST
> be ignored by PHB selection.  The DSCP field is defined as an" — §3, `rfc2474.txt:407-408`

- Strength: must. Class: end-to-end.
- Check idea: Send packets with the same DSCP and all four values of the CU field. Check that the DS node gives all of them the same PHB.

### RFC2474-DSF-8

**The DSCP field is an unstructured field, to allow the definition of future PHBs.**

> "be ignored by PHB selection.  The DSCP field is defined as an
> unstructured field to facilitate the definition of future per-hop
> behaviors." — §3, `rfc2474.txt:408-410`

- Strength: description. Class: encoding.
- Check idea: Send packets with different DSCPs that have the same leading bits. Check that the DS node does not group the PHBs by any bit pattern of the DSCP.

### RFC2474-DSF-9

**The mapping of codepoints to PHBs is configurable, except for the codepoints 'xxx000'.**

> "With some exceptions noted below, the mapping of codepoints to PHBs
> MUST be configurable.  A DS-compliant node MUST support the logical" — §3, `rfc2474.txt:412-413`

- Strength: must. Class: internal.
- Check idea: Change the PHB of a codepoint other than 'xxx000' in the DS node. Check that packets with that codepoint get the new PHB.

### RFC2474-DSF-10

**A DS-compliant node supports the logical equivalent of a configurable table from codepoints to PHBs.**

> "MUST be configurable.  A DS-compliant node MUST support the logical
> equivalent of a configurable mapping table from codepoints to PHBs." — §3, `rfc2474.txt:413-414`

- Strength: must. Class: internal.
- Check idea: Configure each codepoint of the table with a different PHB. Check that the DS node applies the configured PHB to each codepoint.

### RFC2474-DSF-11

**A PHB specification includes a recommended default codepoint that is unique in the standard space.**

> "PHB specifications MUST include a recommended default codepoint,
> which MUST be unique for codepoints in the standard space (see Sec.
> 6).  Implementations should support the recommended codepoint-to-PHB" — §3, `rfc2474.txt:415-417`

- Strength: must. Class: encoding.
- Check idea: Compare the recommended codepoints of all PHBs that the DS node supports. Check that no two PHBs share a recommended codepoint.

### RFC2474-DSF-12

**An implementation supports the recommended codepoint-to-PHB mappings in its default configuration.**

> "6).  Implementations should support the recommended codepoint-to-PHB
> mappings in their default configuration.  Operators may choose to use" — §3, `rfc2474.txt:417-418`

- Strength: should. Class: internal.
- Check idea: Start the DS node with its default configuration. Send packets with the recommended codepoint of each PHB and check that each gets its PHB.

### RFC2474-DSF-13

**Operators may use other codepoints for a PHB, in addition to or in place of the recommended one.**

> "mappings in their default configuration.  Operators may choose to use
> different codepoints for a PHB, either in addition to or in place of
> the recommended default.  Note that if operators do so choose, re-" — §3, `rfc2474.txt:418-420`

- Strength: may. Class: internal.
- Check idea: Map a PHB to a codepoint that is not the recommended one. Check that packets with that codepoint get the PHB.

### RFC2474-DSF-14

**The exceptions to the configurable mapping are the codepoints 'xxx000'.**

> "The exceptions to general configurability are for codepoints 'xxx000'
> and are noted in Secs. 4.2.2 and 4.3." — §3, `rfc2474.txt:426-427`

- Strength: description. Class: internal.
- Check idea: Try to map each codepoint 'xxx000' to another PHB than the one that the specification requires. Check which codepoints stay fixed.

### RFC2474-DSF-15

**A DS node forwards a packet with an unrecognized codepoint as if the packet had the Default behavior.**

> "Packets received with an unrecognized codepoint SHOULD be forwarded
> as if they were marked for the Default behavior (see Sec. 4), and" — §3, `rfc2474.txt:429-430`

- Strength: should. Class: error-signal.
- Check idea: Send a packet with an unrecognized DSCP through the DS node. Check that the packet gets the Default PHB.

### RFC2474-DSF-16

**A DS node does not change the codepoint of a packet that has an unrecognized codepoint.**

> "as if they were marked for the Default behavior (see Sec. 4), and
> their codepoints should not be changed.  Such packets MUST NOT cause" — §3, `rfc2474.txt:430-431`

- Strength: should not. Class: error-signal.
- Check idea: Send a packet with an unrecognized DSCP through the DS node. Check that the DSCP of the forwarded packet is unchanged.

### RFC2474-DSF-17

**A packet with an unrecognized codepoint does not cause the network node to malfunction.**

> "their codepoints should not be changed.  Such packets MUST NOT cause
> the network node to malfunction." — §3, `rfc2474.txt:431-432`

- Strength: must not. Class: error-signal.
- Check idea: Send packets with every unrecognized DSCP at a high rate. Check that the node keeps forwarding other traffic and does not fail.

### RFC2474-DSF-18

**The DS field structure is incompatible with the IPv4 TOS octet definition of RFC 791.**

> "The structure of the DS field shown above is incompatible with the
> existing definition of the IPv4 TOS octet in [RFC791].  The
> presumption is that DS domains protect themselves by deploying re-" — §3, `rfc2474.txt:434-436`

- Strength: description. Class: encoding.
- Check idea: Send a packet with a RFC 791 Precedence value in the DS field. Check that the DS node reads the six bits as a DSCP.

### RFC2474-DSF-19

**DS domains are presumed to protect themselves with re-marking boundary nodes.**

> "presumption is that DS domains protect themselves by deploying re-
> marking boundary nodes, as should networks using the RFC 791
> Precedence designations.  Correct operational procedure SHOULD follow" — §3, `rfc2474.txt:436-438`

- Strength: description. Class: end-to-end.
- Check idea: Send packets with arbitrary DS fields into a DS domain. Check that the DS boundary node re-marks them before the interior nodes see them.

### RFC2474-DSF-20

**Correct operational procedure follows RFC 791 on the control of access to the precedence designations.**

> "Precedence designations.  Correct operational procedure SHOULD follow
> [RFC791], which states: "If the actual use of these precedence
> designations is of concern to a particular network, it is the
> responsibility of that network to control the access to, and use of,
> those precedence designations."  Validating the value of the DS field" — §3, `rfc2474.txt:438-442`

- Strength: should. Class: end-to-end.
- Check idea: Send packets with high precedence values from an untrusted source. Check that the network controls the use of these values.

### RFC2474-DSF-21

**Validating the DS field value at DS boundaries is sensible, as an upstream node can set any value.**

> "those precedence designations."  Validating the value of the DS field
> at DS boundaries is sensible in any case since an upstream node can
> easily set it to any arbitrary value.  DS domains that are not" — §3, `rfc2474.txt:442-444`

- Strength: description. Class: end-to-end.
- Check idea: Send packets with arbitrary DSCPs from an upstream node to a DS boundary node. Check that the node validates or re-marks the DS field.

### RFC2474-DSF-22

**A DS domain that is not isolated by configured boundary nodes may deliver unpredictable service.**

> "easily set it to any arbitrary value.  DS domains that are not
> isolated by suitably configured boundary nodes may deliver
> unpredictable service." — §3, `rfc2474.txt:444-446`

- Strength: description. Class: end-to-end.
- Check idea: Connect an unconfigured source directly to an interior node and send marked packets. Check whether the service becomes unpredictable.

### RFC2474-DSF-23

**A node may rewrite the DS field as needed to give a local or end-to-end service.**

> "Nodes MAY rewrite the DS field as needed to provide a desired local
> or end-to-end service.  Specifications of DS field translations at DS" — §3, `rfc2474.txt:455-456`

- Strength: may. Class: wire.
- Check idea: Configure a DS node to rewrite the DS field of a packet. Check that the forwarded packet carries the new DS field.

## CS: The Class Selector codepoints

### RFC2474-CS-1

**The DS field values 'xxx000|xx' are reserved as the set of Class Selector codepoints.**

> "The DS field values of 'xxx000|xx', or DSCP = 'xxx000' and CU
> subfield unspecified, are reserved as a set of Class Selector
> Codepoints.  PHBs which are mapped to by these codepoints MUST" — §4.2.2.1, `rfc2474.txt:600-602`

- Strength: description. Class: encoding.
- Check idea: Inspect the codepoints of the DS node. Check that every DSCP 'xxx000', with any CU value, is a Class Selector codepoint.

### RFC2474-CS-2

**A PHB that a Class Selector codepoint selects satisfies the Class Selector PHB requirements.**

> "Codepoints.  PHBs which are mapped to by these codepoints MUST
> satisfy the Class Selector PHB requirements in addition to preserving" — §4.2.2.1, `rfc2474.txt:602-603`

- Strength: must. Class: end-to-end.
- Check idea: Send packets with each Class Selector codepoint. Check that the PHB of each meets the Class Selector PHB requirements.

### RFC2474-CS-3

**A PHB that a Class Selector codepoint selects keeps the Default PHB requirement on codepoint '000000'.**

> "satisfy the Class Selector PHB requirements in addition to preserving
> the Default PHB requirement on codepoint '000000' (Sec. 4.1)." — §4.2.2.1, `rfc2474.txt:603-604`

- Strength: must. Class: end-to-end.
- Check idea: Send packets with codepoint '000000'. Check that they get the Default PHB.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 and §2 (the introduction and the terms), §4.1 (the Default PHB), §4.2.1 and §4.2.2.2 to §4.3 (the history of IP Precedence and the Class Selector PHB requirements), §5 (the guidelines for PHB standards), and §6 to §9 (IANA, security, acknowledgements and references).

**Parts of the in-scope sections that state no behavior of a node**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc2474.txt:365-366`, `rfc2474.txt:378-380`, `rfc2474.txt:597-598`: section headings and the line that introduces the figure.
- `rfc2474.txt:381-388`: the figure of the DS field. The fields are cataloged from the text.
- `rfc2474.txt:389-398`, `rfc2474.txt:447-454`: blank lines, page footers, form feeds and page headers.
- `rfc2474.txt:403`: "Implementors should note that the DSCP field is six bits wide." is a reminder; the rule is in DSF-6.
- `rfc2474.txt:420-422`: "re-marking of DS fields may be necessary" is a consequence note, no rule on a node.
- `rfc2474.txt:423-425`: blank line and the pointer to [ARCH] on re-marking.
- `rfc2474.txt:456-458`: the translation of DS fields at boundaries belongs to service level agreements and is outside this document.
- `rfc2474.txt:459-462`: rationale for standardized PHBs.
- `rfc2474.txt:599`: an incomplete sentence ("A specification of the packet forwarding treatments selected by the") with no rule.
- `rfc2474.txt:605`: blank line.
