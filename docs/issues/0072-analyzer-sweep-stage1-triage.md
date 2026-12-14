---
id: "0072"
title: "Analyzer sweep stage-1 triage: 2 real findings (ktd3136 dead deref, f2fs uninit return)"
status: fixed
severity: medium
area: drivers
opened: 2026-12-14
updated: 2026-12-14
fix_commit: "4faee3e1013d b4581a71d76b"
verified_on: ""
tags: [audit, analyzer, backlight, f2fs, uninitialized]
related: ["0058"]
---

## Issue

Re-run of the 8 Dec clang static-analyzer sweep over the code that changed
after the audit baseline (`6a37f0c`): 126 changed `.c` files, replaying the
recorded kbuild compile commands from `out/.*.o.cmd` with the system clang
23.1.5 `--analyze` (the in-tree Greenforce clang has no analyzer compiled
in: `error: action RunAnalysis not compiled in`). 109 files analyzed, 17
skipped (not built in `selene_defconfig`), 0 timeouts. 368 warnings total:
191 `deadcode.DeadStores`, 47 cross-file path-diagnostic noise lines, and
~130 candidates in the safety checkers.

## Triage summary

False-positive groups verified by reading the flagged sites (no patch):

- `unix.Malloc` leaks on `_r_a_p__v` / hlist RCU publication — ownership
  transfers into RCU lists the analyzer does not model
  (`boeffla_wl_blocker.c`, `allowlist.c:227/257`, `susfs.c`, `tun.c`,
  `af_netlink.c`, `net/core/dev.c`, `filter.c`).
- `core.NullDereference` on `list_for_each_entry_safe` family and
  `container_of` sentinels (`composite.c`, `nf_tables_api.c:7374`,
  `sound/core/control.c:112/1890`, `page_alloc.c` list.h).
- MMIO base macros (`camera_isp.c` ISP_SENINF*_BASE + offset is the
  intended idiom), segment-boundary invariant in
  `iommu_dma_prepare_map_sg()` (`dma-iommu.c:990`: first iteration has
  `iova_len == 0`, hence `pad_len == 0`, hence the NULL `prev` is never
  dereferenced — documented at `dma-iommu.c:969-981`).
- Out-parameter contracts the analyzer cannot prove: `keyring.c:1294/1375`
  (`__key_link_begin()` sets `*_edit` on every return-0 path,
  `keyring.c:1253`; callers guard on `ret == 0`).
- Verifier-guaranteed BPF helper arguments (`filter.c:1761/1795`
  `memset(to, ...)` with `ARG_PTR_TO_UNINIT_MEM`).
- Correlation the analyzer loses: `nf_conntrack_reasm.c:114`
  `kfree(table)` guarded by `!net_eq(net, &init_net)` exactly where
  `table` is the kmalloc'd copy instead of the global.
- Unreachable on selene: `mtk-afe-fe-dai.c:610` null `reg_back_up` —
  `reg_back_up_list_num` is only set by the mt8173/mt2701 drivers; the
  mt6768 driver never sets it, so the loop body never runs here.
  `wacom_wac.c:2961` divide-by-zero needs a Wacom HID device selene
  does not have.

## Real findings

### 1. ktd3136: probe dereferences an uninitialized `chip` pointer

`ktd3137_probe()` calls `ktd_parse_dt(&client->dev, chip)` at
`ktd3136_bl.c:1056` while `chip` is still an uninitialized local — the
allocation happens later at `ktd3136_bl.c:1067`. Inside
`ktd_parse_dt()`, `chip->pdata` is read at line 151 into a local that is
immediately overwritten by a fresh `devm_kzalloc()` at line 155; the
parsed platform data is published via `dev->platform_data = pdata`
(line 290), which is what the caller actually consumes. The `chip`
parameter is therefore a dead read of a garbage stack pointer on the
`!pdata` probe path — undefined behavior on a built-in
(`CONFIG_KTD3136_SUPPORT=y`) backlight driver.

### 2. f2fs: `f2fs_precache_extents()` can return an uninitialized `err`

`fs/f2fs/file.c:3325` declares `int err;` and returns it at line 3350.
Every non-degenerate path assigns it inside the loop, but if
`end == 0` (`max_file_blocks` of a degenerate superblock) the loop body
never runs and the uninitialized value is returned to the caller.
Formally UB, practically unreachable on a normally mounted f2fs; the
fix is a one-word initialization to the success value the surrounding
code already returns after a completed loop.

## Fix

- `drivers`: drop the dead `chip` parameter from `ktd_parse_dt()` and
  its sole call site; initialize the local `pdata` declaration at
  assignment. Parsed data still lands in `dev->platform_data`.
- `fs`: initialize `err = 0` in `f2fs_precache_extents()`.

## Verification

- `4faee3e1013d` drivers: drop dead chip dereference in ktd_parse_dt —
  Greenforce object build `ktd3136_bl.o` passes; analyzer re-run on the
  file no longer reports the uninitialized-argument warning (only the
  usual header DeadStores remain).
- `b4581a71d76b` fs: initialize err in f2fs_precache_extents —
  Greenforce object build `fs/f2fs/file.o` passes; analyzer re-run no
  longer reports `core.uninitialized.UndefReturn` for the file.
- No full build and no hardware flash in this session, so status is
  `fixed`, not `verified`. A boot test still needs to exercise
  backlight probe and f2fs mount/precache on device.
