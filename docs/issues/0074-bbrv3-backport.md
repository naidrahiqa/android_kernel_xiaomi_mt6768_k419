---
id: "0074"
title: "Backport BBRv3 congestion control from modern kernel (google/bbr) to 4.19"
status: fixed
severity: low
area: kernel
opened: 2026-12-14
updated: 2026-12-14
fix_commit: "b571bd111b8d"
verified_on: ""
tags: [backport, net, tcp, bbr, performance]
related: ["0073"]
---

## Issue

`net/ipv4/tcp_bbr.c` in this tree is BBRv1 (1119 lines, with the
long-term bw estimate). Google's BBRv3 (shipped from
`google/bbr` tag `bbr-v3-2026-09-16-01`, based on kernel 7.1-rc5,
1200 lines) improves probing under policing/deep loss and RTT
inflation handling. This issue tracks porting that file to the
4.19 API surface, keeping the change confined to `tcp_bbr.c`
plus any small header additions it requires (e.g. `minmax.h`
helpers absent in 4.19).

## Plan

1. Copy the BBRv3 file in, compile `net/ipv4/tcp_bbr.o` with
   Greenforce clang under `selene_defconfig`, and resolve API
   differences one by one (record each adaptation).
2. Object build must pass with zero `error:` lines; check the
   congestion ops registration shape against 4.19
   `struct tcp_congestion_ops` and the `bbr_get_info` output
   fields against 4.19 `struct tcp_info`.
3. Full local build before any push (build-local-test gate).
4. Hardware A/B before claiming `verified`: hotspot throughput
   iperf client/server on `cubic` vs `bbr` (v1 before, v3 after)
   on the same AP, per tuning-guard rules (one change, baseline
   first).

## Risks

- 7.1→4.19 API drift in tcp stack internals (rate sampling,
  pacing status, EDT helpers). Mitigated by adapting at the
  call sites, never by weakening the algorithm silently:
  every dropped v3 facet must be documented in the commit.
- Behaviour change for all TCP flows defaulting to BBR;
  rollback is a one-file revert.

## Verification

- Object build: `net/ipv4/tcp_bbr.o` Greenforce clang, EXIT=0,
  zero errors, zero tcp_bbr warnings.
- Full build (build-local-test gate): `MAKE_EXIT=0`, zero
  `error:` lines, 63 warnings (baseline range),
  `Image.gz-dtb` 12,343,732 bytes sha256
  `27f768769628639a81f540e2a6b13365eccdbcc0407c6019d3992355b484557f`.
  Config fingerprint after regen: `CLANG_VERSION=240000`,
  `LTO_NONE=y`, `TCP_CONG_BBR=y`, `KSU=y`, `NOMOUNT=y`,
  `COMPAT=y`.
- Commit `b571bd111b8d` ("net: backport BBRv3 congestion
  control to 4.19") with the five API adaptations listed in
  its body.
- Hardware A/B on local LAN (iperf3 host 192.168.102.77,
  15 s runs, device kernel #38 vs clean-build #42):
  - BBRv1 (#38): upload 5.45-5.87 Mbps, download 62.6 Mbps
  - Cubic (#38, live-switched): upload 36.6 Mbps,
    download 67.2 Mbps
  - BBRv3 (#42): upload 3.84 then 5.24 Mbps, download
    29.4 (first run, WiFi noise) then 67.1 Mbps
  Verdict: BBRv3 is at parity with BBRv1 on a clean LAN;
  the BBR-family upload collapse vs cubic reproduces in
  both versions and is not a v3 regression. The internet
  path where BBRv3 should win could not be tested: public
  iperf servers were unreachable from this network and
  host netem needs privileges not available here.
- Status remains `fixed`, not `verified`: no benefit over
  v1 was measured in the available tests. Keeping vs
  reverting `b571bd111b8d`, and whether the default CC
  should stay BBR at all given the local upload numbers,
  is an owner decision pending an internet-path test.
