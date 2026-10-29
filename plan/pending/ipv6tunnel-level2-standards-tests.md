# IPv6 tunnel level 2 — catalog, feature map, checks and tests for RFC 2473

**Status:** in progress. Started 2026-10-29 on `topic/standards-tests-ipv6tunnel-level2`, from `master` at `3e51de989f` (`origin/master` `a40c4ffcdc` and the wave 2 plan). Worktree: `/home/levy/workspace/inet-standards-tests-ipv6tunnel-level2`.

The first pass of wave 2 ([`standards-tests-wave2.md`](standards-tests-wave2.md) on `master`). It follows [`derive-tests-from-a-standard.md`](../../doc/project/guide/derive-tests-from-a-standard.md), steps 2 to 9, at **level 2, Core**. The level 1 pass of wave 0 wrote the standards map and part 1 of the conformance document; this pass starts from them.

The user's decision of 2026-10-29: the pass writes the tests and repairs nothing. A test of a feature that the model does not implement declares `%# expected-result: FAIL`; a test that fails on a defect declares nothing.

Commit group: `ipv6tunnel-standards-tests`. Gates before the last commit: `check-links.sh`, `check-seals.sh`, and `check-commits.sh` and `check-classification.sh` on `origin/master..HEAD`. The pass delivers every output of the section "What a pass delivers" of the guide.

## Steps

1. [x] **Plan** — this file.
2. [x] **Step 2, the standards map** — `protocol/ipv6tunnel/standards.md`: target level 2, and the sections of level 2.
3. [x] **Step 3, the catalog** — `standard/rfc2473/catalog.md`; every quote checked against its lines. 204 entries in 18 areas.
4. [x] **Step 4, the feature map** — `protocol/ipv6tunnel/features.md` (`IPV6TUNNEL-F-*`). With step 3 in one commit. 19 features: 12 mandatory, 3 optional, 4 unstated; every entry is placed.
5. [x] **Step 5, the checks** — `protocol/ipv6tunnel/checks.md` and `protocol/ipv6tunnel/checks/*.md`, with the closing list of the statements without a check. 18 checks in 5 files; 161 statements are in a check, and the other 43 are in the closing list, in 9 groups of what a check would need.
6. [x] **Step 6, the tests** — `tests/protocol/ipv6tunnel/Rfc2473*.test` and the helper header `Ipv6tunnelChecks.h`. 23 tests for the 18 checks. First full run: 14 PASS, 4 FAIL declared expected (unimplemented features), 5 FAIL.
7. [x] **Steps 7 to 9, and the ledger** — `model/ipv6tunnel/results.md`, `conformance.md` part 2, `categories.md`, `coverage.md`, from one fresh run. Run at `c257a399d8`: 23 tests, 14 PASS, 9 FAIL, 4 of them declared expected. Eight gaps: three defects and five unimplemented features. Level 2 is reached; 2 statements are owed. The matrix holds 7 `confirmed`, 4 `partial`, 3 `defect`, 3 `unverified`, 1 `declined` and 1 `out of claim`.
8. [x] **Notes** — `model/ipv6tunnel/notes.md`: the model quirks, the scenario and tooling traps, and the follow-ups with every gap by number (1 to 8); four tooling quirks that any protocol can meet also have a short entry in `ipv4/notes.md#tooling-quirks`.
9. [ ] Gates, then move this plan to `plan/done/`.

Working scripts: `audit/ipv6tunnel-level2/` in `inet-master` (outside git), with a `README.md` that says what each one does.

## Decisions and facts found on the way

- **The worktree builds from clean in 6 minutes.** `inet-master` had a debug library of 2026-10-16, older than `master`, so the worktree got its own build (`make makefiles; make MODE=debug -j32`) with the feature state of `inet-master`. The tools of `omnetpp-6.x` (`opp_msgtool` and others) are coverage builds without their libraries; the build needs the release libraries under the coverage names on `LD_LIBRARY_PATH` (`/var/tmp/claude-standards-fixes/libfix`), as in the wave 1 repair branches. The runner is `opp_run_protocol_tests` (opp_repl); `inet_run_protocol_tests` no longer exists.
- **Level 2 covers more of RFC 2473 than the level 1 map said.** The level 1 map put §4 (nested encapsulation), §7 (packet size) and §8 (error reporting) at level 3, because they "need a crafted or oversized packet". The guide decides a level by the toolset of a check: "An absence step alone stays at level 2: a don't-fragment discard or a TTL expiry needs only observation". An oversized packet is not a crafted one, a nested tunnel and an encapsulation limit are configuration, and an error inside the tunnel follows from a route that is not there. All of them need only observation, so they are level 2. Level 3 keeps what needs injection: a header that the entry point cannot parse (§4.1.1 (a) (iv)). The standards map changes at step 2.
- **The catalog holds the whole document**: 204 entries in 18 areas. Two agents drafted it in two line ranges with one brief; a script merged the drafts and checked every quote against its lines. The six lower-case "recommended" sentences have the strength `should`, because RFC 2473 adopts RFC 2119 (`rfc2473.txt:101-103`), where RECOMMENDED is SHOULD.
- **The exploration** (`mkexplore.py`, never committed) showed the model before any check:
  - the tunnel header is right for the addresses, Next Header 41 and the Payload Length; the original Hop Limit drops by one at B and at C, and not at I; Traffic Class and Flow Label are 0;
  - the tunnel Hop Limit is 30 at a router, where RFC 2473 gives 64;
  - a 1400-octet original into a tunnel whose first link has an MTU of 1280 is encapsulated and fragmented, where §7.1 (a) asks for a discard and a Packet Too Big;
  - an ICMPv6 error from inside the tunnel (Packet Too Big, Destination Unreachable) stops the simulation at the entry point: the IPv6 layer gives the error indication to the protocol of the payload of the tunnel packet, IPv6 itself, and on its second pass to UDP, the protocol of the original packet, which a router does not have ("Unknown protocol: ... udp");
  - a tunnel whose exit point is the entry point loops inside B until the Hop Limit of the original reaches 0;
  - an inner tunnel whose own packets match the route into it encapsulates without end, at one simulation instant, until the CPU limit; every test of this suite therefore has `cpu-time-limit` and express mode;
  - B's own original packets get the source address `fe80::` of the tunnel interface, and C forwards them to D.
- **The tests come from a generator** (`gen-ipv6tunnel-tests.py`, with the mockup in `tunnelcore.py`). Each test reports the values of the first packet in a step with assertions, and a guard after that step checks every later packet; a guard that starts first fires before the step can report a value.
- **The helper header reads the wire.** It serializes each IPv6 header and decodes its 40 octets, and a Destination Options header for the encapsulation limit option. Its length helper counts the chunks of the frame with the slices closed: with the slice of a first fragment opened, it counted the whole original packet, and the fragmentation test failed for that reason before the correction.
- **The exploration of the loopback test** printed each packet that enters the tunnel: the same datagram enters it again and again at one instant, with the Hop Limit 39, 38, 37 and lower. The failure of that test is the loop, and not a double emission of the signal.
- **A crash is a defect, also where an unimplemented feature waits behind it.** Three tests stop at the entry point when an ICMPv6 error about a tunnel packet arrives (gap 3). The error dispatch exists and stops the run, so the failure is a defect, and the tests declare nothing. Behind it, the tunnel MTU after a Packet Too Big (gap 4) and the relay of the error (gap 5) have no code; after a repair of gap 3, those three tests declare `%# expected-result: FAIL` until the two features exist.
- **The defaults that the model writes pass, a configuration that it lacks fails.** The Traffic Class and the Flow Label of the tunnel header are 0, the defaults of §6.4 and §6.5, so their check passes. A check that needs a configured tunnel hop limit, a configured encapsulation limit or a refused configuration cannot set it: the tunnel interface has the parameters `source`, `destination` and `mtu` only. Those four tests declare the failure expected, as unimplemented features.
- **The claim of the matrix follows the stated limit of the model**: the NED says "tunnels IPv6 traffic in IPv6", so IPv4 original packets are `out of claim`, and the IPv4 rules are in the closing list with `no check`. Every other feature is claimed through RFC 2473.
- **The `defect` of the matrix is not the `defect` class.** The encapsulation limit has no code (an unimplemented feature in `results.md`), and still is `partial` in the matrix, because its rule (e), no option without a configured limit, passes.
- **One cited line of part 1 moved**: `5ac997f379` added two lines to `Ipv6RoutingTable.cc`, so the comment on RFC 2473 is at line 411. The other nine citations hold.
- **The run was repeated after a correction of three test descriptions.** The first ledger run named the error path "through the tunnel interface"; the log shows that the indication goes back into the IPv6 layer by the node dispatchers. The correction went into the test commit, which changed the tree of `tests/protocol`, so the suite ran again on the clean tree, with the same verdicts.

