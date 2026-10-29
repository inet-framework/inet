# BGP-4 — English check procedures

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [rfc4271/catalog.md](../../standard/rfc4271/catalog.md), [rfc4760/catalog.md](../../standard/rfc4760/catalog.md), [rfc5492/catalog.md](../../standard/rfc5492/catalog.md), [rfc6793/catalog.md](../../standard/rfc6793/catalog.md), [rfc8212/catalog.md](../../standard/rfc8212/catalog.md), [features.md](features.md)

Step 5 artifact of the standards test workflow. The procedures come from the specification only. They name no simulation model and no code. This file holds the common mockups, the rules every check obeys, the index, and the statements that no check of this pass reaches. The checks themselves live in one file per feature group under [`checks/`](checks); the section names are the anchors that the coverage ledger links to.

## Common mockup

**The speakers and the links.** Four BGP speakers, R1 to R4, in three autonomous systems, and three hosts. AS 65001 holds R1 and R2, which have an internal session over the link L1. R3 is AS 65002: it has an external session with R2 over L2, and one with R4 over L3. R4 is AS 65003. Each of R1, R3 and R4 has a stub network with one host. Every link is a point-to-point Ethernet link with an MTU of 1500 octets.

| Link | Prefix | Addresses |
| --- | --- | --- |
| L1 | 10.0.12.0/30 | R1 .1, R2 .2 |
| L2 | 10.0.23.0/30 | R2 .1, R3 .2 |
| L3 | 10.0.34.0/30 | R3 .1, R4 .2 |
| N1 | 192.168.1.0/24 | R1 .1, H1 .2 |
| N3 | 192.168.3.0/24 | R3 .1, H3 .2 |
| N4 | 192.168.4.0/24 | R4 .1, H4 .2 |

**The configuration.** R1 originates N1, R3 originates N3, and R4 originates N4, each from the network on its interface. Every speaker proposes the Hold Time 180 seconds. Every external session has an explicit import and export policy that accepts and advertises every route. The IGP of AS 65001 is one static route of R1 to L2 through R2, so that R1 can resolve the NEXT_HOP of the routes that R2 learns from R3. Each host has a default route through its router. Each speaker starts BGP at the start of the run, unless a check says otherwise.

**What the configuration gives.** Each session comes up, and each speaker learns the routes of the networks that it does not originate: R2 learns N3 and N4 from R3, and N1 from R1; R1 learns N3 and N4 from R2; R3 learns N1 from R2 and N4 from R4; R4 learns N1 and N3 from R3. The AS_PATH of N4 at R1 is (65002 65003).

## The IPv6 mockup

One check needs routes of another address family. The IPv6 mockup has the speakers, the links, the sessions and the configuration of the common mockup, with IPv6 addresses only: L1 2001:db8:12::/64 (R1 ::1, R2 ::2), L2 2001:db8:23::/64 (R2 ::1, R3 ::2), L3 2001:db8:34::/64 (R3 ::1, R4 ::2), N1 2001:db8:1::/64, N3 2001:db8:3::/64 and N4 2001:db8:4::/64. Each speaker has a BGP Identifier of its own: 1.1.1.1 for R1, 2.2.2.2 for R2, 3.3.3.3 for R3 and 4.4.4.4 for R4. The sessions carry IPv6 unicast routes, AFI 2 and SAFI 1.

## Rules every check obeys

- **An observation names the session and the sender.** "On L2, from R2" means the BGP messages that R2 sends to R3 on a TCP connection over L2. The messages are read from the octets of the TCP payload, in the order of the TCP sequence numbers of the connection, and cut at the Length field of each header, by the formats of RFC 4271 §4, RFC 4760 and RFC 5492.
- **A BGP message is on a TCP connection with the port 179 at one end.** An observation of BGP messages is about those connections only.
- **A route shows in the UPDATE messages that advertise it, and in the datagrams that follow it.** A check does not read the routing table of a speaker.
- **One observation confirms the stimulus.** Each procedure has an observation that shows the situation the rule needs before the observation that checks the rule.
- **The fields of a message come last** in a check that also observes a sequence, so that a wrong field does not keep the sequence from a verdict.
- **A rule for "every message" holds for the whole observation**, until 30 seconds unless a check says otherwise.

## Index

| Check | File | Statements |
| --- | --- | --- |
| [The message header](checks/messages.md#the-message-header) | `checks/messages.md` | RFC4271-HDR-2, HDR-6, HDR-8, HDR-11, HDR-7, HDR-12, HDR-13, HDR-14, HDR-16, KA-6; covers RFC4271-HDR-1, HDR-3, HDR-4, HDR-5, HDR-10, OPS-4, HDR-9 |
| [The OPEN message](checks/messages.md#the-open-message) | `checks/messages.md` | RFC4271-OPEN-1, OPEN-3, OPEN-4, OPEN-5, OPEN-10, OPEN-11, OPEN-12, OPEN-13, OPEN-14, OPEN-19, OPEN-7; covers RFC4271-OPEN-15, OPEN-16, OPEN-17, OPEN-18, OPS-6 |
| [The UPDATE message](checks/messages.md#the-update-message) | `checks/messages.md` | RFC4271-UPD-5, UPD-7, UPD-8, UPD-12, UPD-14, UPD-17, UPD-27, UPD-28, UPD-59, UPD-60, UPD-61, UPD-62, UPD-20, UPD-22, UPD-24, UPD-70; covers RFC4271-UPD-1, UPD-2, UPD-4, UPD-6, UPD-9, UPD-10, UPD-13, UPD-15, UPD-16, UPD-18, UPD-19, UPD-21, UPD-23, UPD-26, UPD-29, UPD-58, UPD-64, UPD-65, UPD-66, UPD-69, OPS-13, OPS-14 |
| [The KEEPALIVE messages](checks/messages.md#the-keepalive-messages) | `checks/messages.md` | RFC4271-KA-3, KA-5; covers RFC4271-KA-1, OPS-10, OSENT-10, KA-4 |
| [The TCP connection](checks/session.md#the-tcp-connection) | `checks/session.md` | RFC4271-OPS-4, OPS-5, IDLE-3, CONN-9, ACTV-10, CONN-12, TCPEV-11, FSMD-3; covers RFC4271-OPS-6, FSMD-2, FSMD-9, FSMD-11, TCPEV-3, TCPEV-9, TCPEV-10, IDLE-1, ADMEV-1, ADMEV-6, TCPEV-7, ADMEV-7, TCPEV-2, TCPEV-6 |
| [The exchange of OPEN and KEEPALIVE messages](checks/session.md#the-exchange-of-open-and-keepalive-messages) | `checks/session.md` | RFC4271-OPEN-2, OSENT-9, OCONF-14, ESTAB-1, UPDH-1; covers RFC4271-OSENT-1, OSENT-11, OCONF-1, MSGEV-1, MSGEV-13, MSGEV-14, ESTAB-15, FSMD-7, CONN-14, ACTV-14 |
| [A connection collision](checks/session.md#a-connection-collision) | `checks/session.md` | RFC4271-COLL-1, COLL-4, FSMD-1, COLL-3, COLL-8, COLL-9, FSMD-12, COLL-12; covers RFC4271-COLL-2, COLL-6, COLL-7, COLL-11, FSMD-13, OCONF-11, OSENT-13, OSENT-15, OCONF-13, MSGEV-7, MSGEV-10, FSMD-14, MSGEV-9, MSGEV-8 |
| [The mandatory path attributes](checks/attributes.md#the-mandatory-path-attributes) | `checks/attributes.md` | RFC4271-ATTR-2, ATTR-18, ATTR-15, ATTR-17, ATTR-20, UPD-30, UPD-32, ORIGIN-2, ORIGIN-3; covers RFC4271-ATTR-1, ATTR-4, ATTR-3, UPD-31, UPD-33, ORIGIN-1, UPD-36, UPD-43, UPD-44 |
| [The AS path](checks/attributes.md#the-as-path) | `checks/attributes.md` | RFC4271-UPD-40, UPD-42, ASPATH-4, ASPATH-5, ASPATH-8, ASPATH-9, ASPATH-10, ASPATH-3; covers RFC4271-ASPATH-1, ASPATH-2, UPD-37, UPD-38, UPD-41 |
| [The next hop](checks/attributes.md#the-next-hop) | `checks/attributes.md` | RFC4271-UPD-45, NHOP-3, NHOP-4, NHOP-8, NHOP-2, NHOP-12; covers RFC4271-NHOP-1, UPD-43, UPD-44, NHOP-13 |
| [The local preference](checks/attributes.md#the-local-preference) | `checks/attributes.md` | RFC4271-LPREF-1, LPREF-5, UPD-49, UPD-50; covers RFC4271-LPREF-2, UPD-51, ATTR-22 |
| [The routes of the autonomous systems](checks/routes.md#the-routes-of-the-autonomous-systems) | `checks/routes.md` | RFC4271-OPS-23, DEC-25, DEC-28, UPDH-10, UPDH-11, USEND-3, DEC-24, OPS-2, DEC-62, USEND-4; covers RFC4271-OPS-8, OPS-22, DEC-9, DEC-10, NHOP-15, DEC-67, USEND-1, OPS-1, OPS-7, OPS-27, NHOP-16, DEC-34, DEC-36, DEC-21, DEC-30, USEND-6, UPDH-8, NHOP-14, NHOP-17, NHOP-18, DEC-35, ORIGR-1, ORIGR-3 |
| [Overlapping routes](checks/routes.md#overlapping-routes) | `checks/routes.md` | RFC4271-OVL-1, OVL-2, OVL-4; covers RFC4271-OPS-3, DEC-62 |
| [The default policy of an external session](checks/routes.md#the-default-policy-of-an-external-session) | `checks/routes.md` | RFC8212-EBGP-2, EBGP-3; covers RFC8212-EBGP-1 |
| [Routes of another address family](checks/capabilities.md#routes-of-another-address-family) | `checks/capabilities.md` | RFC4760-MPREACH-1, MPREACH-5, MPCAP-2, MPCAP-3, MPCAP-4, RFC5492-CAPPAR-1, CAPPAR-3, RFC4760-MPREACH-13, MPREACH-19, MPREACH-20, MPCAP-9, MPREACH-17, MPCAP-1, RFC5492-CAPPAR-12, RFC4760-MPREACH-21, MPREACH-23, RFC5492-CAPOV-3; covers RFC4760-MPINTRO-3, MPINTRO-5, MPREACH-2, MPREACH-3, MPREACH-4, MPREACH-6, MPREACH-11, MPREACH-12, MPREACH-15, MPCAP-5, MPCAP-7, NLRI-1, NLRI-2, NLRI-3, NLRI-5, SAFI-2, RFC5492-CAPPAR-2, CAPPAR-4, CAPPAR-5, CAPPAR-6, CAPPAR-7, CAPOV-4, CAPOV-5, RFC4760-MPINTRO-1, MPINTRO-2, MPREACH-8, MPREACH-9, MPREACH-16, MPREACH-18, SAFI-1, MPCAP-6, RFC5492-CAPPAR-13, CAPOV-6, RFC4760-MPREACH-7, MPREACH-10, RFC5492-CAPPAR-8 |
| [The four-octet AS number capability](checks/capabilities.md#the-four-octet-as-number-capability) | `checks/capabilities.md` | RFC6793-AS4NEW-1, AS4NEW-2; covers RFC6793-AS4EXT-1, AS4EXT-2, AS4EXT-3 |

## Statements this pass wrote no check for

The statements below are in no check of this pass. Each group says what a check would need.

**A malformed, unexpected or unknown message**, level 3: a crafted or changed message — a NOTIFICATION message; a header, OPEN or UPDATE message with an error; an attribute that the receiver does not recognize, an attribute out of order, a LOCAL_PREF from an external peer, a received ATOMIC_AGGREGATE, an AS_PATH too long for one segment, and a route too large for one message; a message or an event in a state that does not accept it, and a connection request to a speaker in Idle or to another port; an OPEN message with an unknown capability, with a capability twice, or from a speaker without capabilities; and an UPDATE message with a wrong multiprotocol attribute — RFC4271-OPS-11, HDR-15, OPEN-8, UPD-11, UPD-25, UPD-63, UPD-71, UPD-72, ATTR-5 to ATTR-14, ATTR-16, ASPATH-6, LPREF-6, ATOMIC-4 to ATOMIC-6, OPTEV-20, OPTEV-21, MSGEV-5, MSGEV-6, MSGEV-11, MSGEV-12, MSGEV-15, IDLE-2, IDLE-4, IDLE-9, CONN-2, CONN-15, CONN-17, CONN-18, ACTV-2, ACTV-15, ACTV-17, ACTV-18, OSENT-2, OSENT-7, OSENT-12, OSENT-16, OSENT-17, OCONF-2, OCONF-8, OCONF-10, OCONF-12, OCONF-15, ESTAB-2, ESTAB-10, ESTAB-16, ESTAB-17, UPDH-2 to UPDH-6, OVL-5, USEND-7, USEND-8, RFC4760-MPINTRO-6, MPREACH-14, MPREACH-22, MPREACH-24, NLRI-4, NLRI-6, MPERR-1 to MPERR-4, RFC5492-CAPOV-1, CAPOV-2, CAPOV-7 to CAPOV-15, CAPPAR-9, CAPPAR-14, CAPPAR-15, CAPERR-1 to CAPERR-6.

**A route that changes, a session that stops, or a connection that fails**, level 3: a route that a speaker withdraws or replaces, a NEXT_HOP that becomes unresolvable, an administrative stop of a session, a TCP connection that fails or closes in OpenSent, OpenConfirm or Established, and a second connection while a session is Established — the withdrawal and the replacement of a route, the routes that a closed session removes, the NOTIFICATION message with the Error Code Cease, and the withdrawal of IPv6 routes in MP_UNREACH_NLRI — RFC4271-OPS-17 to OPS-20, UPD-3, UPD-67, UPD-68, COLL-10, ADMEV-8, CONN-3, ACTV-3, ACTV-12, OSENT-3, OSENT-6, OSENT-8, OSENT-14, OCONF-3, OCONF-7, OCONF-9, ESTAB-3, ESTAB-9, ESTAB-11 to ESTAB-13, UPDH-7, UPDH-9, DEC-29, DEC-31 to DEC-33, DEC-37, DEC-38, DEC-60, DEC-64, DEC-65, USEND-5, RFC4760-MPINTRO-4, MPUNR-1 to MPUNR-11.

**A timer**, level 4: a value over time, with a tolerance — the Hold Time of a session and the HoldTimer, the KeepaliveTimer and its interval of one third of the Hold Time, the ConnectRetryTimer, and the stability of the routes over time — RFC4271-OPEN-6, OPEN-9, KA-2, TMREV-1 to TMREV-3, IDLE-6, CONN-4, CONN-10, ACTV-4, ACTV-6, ACTV-11, OSENT-5, OCONF-5, OCONF-6, ESTAB-6 to ESTAB-8, ESTAB-14, SELC-2, SELC-3.

**Several paths to one destination**, a mockup with two paths from one speaker to one destination: two external peers, or an internal and an external peer, that advertise one prefix, and a path that would come back to its own autonomous system — the degree of preference, LOCAL_PREF from the policy, the AS loop, and each step of the tie-breaking — RFC4271-LPREF-3, LPREF-4, DEC-15 to DEC-18, DEC-22, DEC-23, DEC-40 to DEC-45, DEC-55 to DEC-59, SELC-1.

**Three speakers in one autonomous system**, a mockup with a third speaker in AS 65001, with internal sessions to R1 and R2 — the full mesh of internal sessions, and a route from an internal peer that a speaker does not send to another internal peer — RFC4271-OPS-12, USEND-2.

**Multihop sessions and third-party next hops**, a mockup with an external session between speakers that are not on a common link, and a common link with a third router — the NEXT_HOP toward a multihop peer, and the third-party NEXT_HOP — RFC4271-NHOP-5 to NHOP-7, NHOP-9 to NHOP-11.

**Routes from another source**, a mockup with a route that a speaker learns from another protocol or from a static route and injects into BGP — the ORIGIN EGP or INCOMPLETE, and the configuration that controls the injection — RFC4271-UPD-34, UPD-35, ORIGR-4.

**The optional attributes and aggregation**, level 5 by the standards map: MULTI_EXIT_DISC, AGGREGATOR, and the aggregation of routes with AS_SET and ATOMIC_AGGREGATE — RFC4271-UPD-39, UPD-46 to UPD-48, UPD-52 to UPD-57, ATTR-21, ATTR-23, ASPATH-7, ATOMIC-1 to ATOMIC-3, DEC-46 to DEC-54, DEC-66, OVL-3.

**The optional session attributes and events**, a speaker with the optional session attributes of §8 set: automatic start and stop, passive TCP establishment, the damping of peer oscillations, the delay of the OPEN message, the tracking of the TCP state, and the detection of a collision in Established — RFC4271-FSM-6, FSM-7, OPTEV-1 to OPTEV-19, OPTEV-22 to OPTEV-24, ADMEV-2 to ADMEV-5, ADMEV-9 to ADMEV-20, TMREV-4 to TMREV-9, TCPEV-1, TCPEV-4, TCPEV-5, TCPEV-8, MSGEV-2 to MSGEV-4, FSMD-15 to FSMD-21, IDLE-5, IDLE-7, IDLE-8, CONN-5 to CONN-8, CONN-11, CONN-13, CONN-16, ACTV-5, ACTV-7 to ACTV-9, ACTV-13, ACTV-16, OSENT-4, OCONF-4, ESTAB-4, ESTAB-5.

**Four-octet AS numbers between speakers**, a pair of speakers that both advertise the four-octet AS number capability, and a speaker with a four-octet AS number toward a speaker without it — the AS numbers of four octets in AS_PATH and AGGREGATOR, AS_TRANS, AS4_PATH and AS4_AGGREGATOR — RFC6793-AS4EXT-4 to AS4EXT-15, AS4NEW-3 to AS4NEW-7, AS4OLD-1 to AS4OLD-18.

**Rules for the implementer, and choices that no observation can fail**, no observation can fail: the data structures and the processes inside a speaker, the freedom to implement them another way, and the choices that the text leaves to the speaker or to its policy — RFC4271-OPS-9, OPS-15, OPS-16, OPS-21, OPS-24 to OPS-26, ATTR-19, ASPATH-11, COLL-5, FSM-1 to FSM-5, FSMD-4 to FSMD-6, FSMD-8, FSMD-10, CONN-1, ACTV-1, DEC-1 to DEC-8, DEC-11 to DEC-14, DEC-19, DEC-20, DEC-26, DEC-27, DEC-39, DEC-61, DEC-63, RED-1 to RED-3, ORIGR-2, RFC4760-SAFI-3, SAFI-4, MPCAP-8, RFC5492-CAPPAR-10, CAPPAR-11.
