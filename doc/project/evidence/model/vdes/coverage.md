# VDES research profile and evidence

> **Kind:** ledger · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [VDES standards family](../../protocol/vdes/standards.md), [VDES implementation plan](../../../../../plan/pending/vdes.md)

The implementation starts at AIS commit `2705edf7e4f538768eee063ea39a81a6db77aa12`. The branch uses the approved plan's research scope. C1 records the physical and protocol contracts for the first release. Evidence for later releases is added with the relevant implementations.

| Area | Scope and evidence |
| --- | --- |
| ASM PHY | Packet-level capacity, CRC, exact burst duration, and configurable threshold reception. Waveform coding and calibrated error rates require independent evidence. |
| ASM access | Two 16 kHz channels, autonomous RATDMA, announced MITDMA chains and shore-managed fixed resources. Designated mobile schedules are local scenario inputs. |
| TER control and access | Bulletin discovery, controlled simplex and duplex signaling, and autonomous upper-leg operation. Tests cover assignment validity, short-data reply windows and fixed-band receive switching. |
| TER data delivery | Allocated unsigned segments, selective acknowledgment, controlled broadcasts and relay, and functional Link ID 17/19 switching. [Terrestrial verification](r2-verification.md) records the release evidence. |
| Co-located equipment | AIS, ASM and TER use local RF admission. Already active RF completes even when a higher-priority commitment arises late. Track such conflicts and missed opportunities in experiments. |
| AIS regression | All 57 protocol tests passed against a fresh debug library at the pinned AIS base on the checkout's OMNeT++ 6.5.0 toolchain. |

The [standards catalog](../../standard/itu-r-m2092-2/catalog.md) defines the clauses and initial wire limits. The plan lists the reachability conditions, independent fixtures and tests for each implementation step.

## AIS baseline

The checkout had the local `AGENTS.md` edit and the reviewed plan. The baseline build excluded the untracked VDES sources while the protocol tests used the unchanged AIS source and expected results. At the repository root, source the checkout's OMNeT++ 6.5.0 and INET environments, then run:

```sh
make MODE=debug CONFIGNAME=debug-vdes65 \
  EXTRA_MAKEMAKE_OPTIONS='-Xinet/linklayer/vdes -Xinet/physicallayer/wireless/vdes' -j5
opp_run_protocol_tests --load . -p inet -m debug --no-build -w '^tests/protocol/ais$'
```

The wrapper ran from the available `opp_repl` source checkout with its Python dependencies and the 6.5.0 tools on `PATH`. The build and tests exited zero. The test phase took 47.89 seconds with each fixture's own seed, duration and case settings. The local artifacts are `ais-baseline-rebuild-65.log` and `ais-baseline-protocol-65.log` under `~/workspace/.codex-artifacts/inet-vdes-implementation/`. An earlier 6.4 toolchain run stopped in two cases on the unsupported `unused-entry-check` option before simulation.
