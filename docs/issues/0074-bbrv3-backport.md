---
id: "0074"
title: "Backport BBRv3 congestion control from modern kernel (google/bbr) to 4.19"
status: open
severity: low
area: kernel
opened: 2026-12-14
updated: 2026-12-14
fix_commit: ""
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

Pending.
