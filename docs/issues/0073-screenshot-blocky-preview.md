---
id: "0073"
title: "Screenshot layar terlihat kotak-kotak (blocky) di preview dan saat diperbesar"
status: open
severity: low
area: device
opened: 2026-12-14
updated: 2026-12-14
fix_commit: ""
verified_on: ""
tags: [display, screenshot, surfaceflinger, partial-update]
related: ["0055"]
---

## Issue

Gambar hasil screenshot layar yang dikirim ke app terlihat
kotak-kotak (blocky) di preview, dan makin jelas saat diperbesar.
Belum jelas apakah artefaknya ada di framebuffer yang ditangkap
SurfaceFlinger, atau baru muncul setelah app chat mengompresi /
mengecilkan gambar sebelum mengirim.

## Evidence

Measured on device (kernel #38, 14 Dec 2026), screencap PNG
1080x2400 pulled via adb:

- Pixels at (even column, even row) intersections are pure black
  `(0,0,0)` across the whole frame: pure-black fraction is 0.37-0.39
  on even columns/rows and 0.000 on odd ones. In a flat white
  notification card, each 2x2 block reads `[~0, 249; 248, 249]` —
  only the top-left pixel of every 2x2 block is missing.
- Horizontal/vertical neighbour-difference oscillates with period 2
  (offset 1: ~41-52, offset 2: ~6), confirming a 2-pixel
  lattice in both axes, not JPEG macroblocking and not app-side
  downscale (the adb PNG is produced before any app compression).
- `screenrecord` frames show the identical lattice, so the defect
  is in the shared virtual-display capture path, not in the
  `screencap` binary.
- `ro.surface_flinger.force_hwc_copy_for_virtual_displays=true` on
  this ROM. Toggling it to `false` via resetprop + reboot made
  SurfaceFlinger fail to reach boot (device absent from adb for
  150 s, recovered on the next reboot when the in-memory prop
  reverted to `true`): the HWC-copy path cannot be switched off
  for an A/B comparison on this ROM.

## Hypotheses

1. **HWC copy for virtual displays drops the top-left pixel of each
   2x2 block** (leading hypothesis). Both capture paths that go
   through virtual displays (`screencap`, `screenrecord`) show the
   identical lattice; the copy is forced on
   (`force_hwc_copy_for_virtual_displays=true`) and cannot be
   disabled off on this ROM, which is consistent with the defect
   living inside that copy — either the vendor HWC userspace copy
   or the kernel MDP/display copy it drives.
2. **Kompresi app chat** — ruled out as the primary cause: the
   lattice exists in the lossless adb PNG before any app touches it.
3. Partial-update readback and capture-during-animation do not
   explain a stable lattice on a static lockscreen.

## REA progress on hwcomposer.mt6768.so (14 Dec 2026)

Pulled `/vendor/lib64/hw/hwcomposer.mt6768.so` (sha256
`e0065ebb28350bb223d4b6ffe2802f9881d636298ba0638e4a8e78676c8154ac`)
and analyzed with REA/Ghidra:

- `calculateMdpDstRoi` @ `0x16f6c8` — ROI rect math only (dst
  x/y/w/h at layer+0xbd0), no copy. Its two call sites
  (`0x1497b0`, `0x14e830`) fall in code Ghidra did not create
  functions for (`not_in_procedure`), likely runtime-dispatched
  composition code.
- `dump_buf` (xref of the `src_buf_width … downsample` log string)
  — debug-only dump-to-file helper with its own downsample
  handling; not the production copy.
- `AsyncBlitDevice::prepareOverlayInput` @ `0x1aca58` — ion import
  bookkeeping into `MdpJobInfo` only, no stride/ROI math.
- Kernel-side candidates identified but not yet indicted:
  `DISP_MODULE_WDMA_VIRTUAL0/1` (`ddp_wdma_ex.c`, `DST_W_IN_BYTE`
  pitch programming), `ddp_rsz.c` resizer `rsz_dst_roi`, and the
  MDP ioctl path (`mdp_ioctl_ex.c`) that userspace HWC drives.
- `DispDevice::prepareOverlayInput` @ `0x1d0220` and
  `DispDevice::frameConfig` @ `0x1ceac8` are thin ioctl wrappers
  (`DISP_IOCTL_PREPARE_INPUT_BUFFER` 0x40244fcc,
  `DISP_IOCTL_FRAME_CONFIG` 0x40584fdd) over per-session structs
  (`this + session*0x7d8 + 0x18/0x1c`); the layer/ROI/pitch
  values are filled by mediator/compose code before the ioctl,
  and executed kernel-side from that struct. `WDMA_VIRTUAL`
  modules are registered in dispsys tables but have no call sites
  in `videox/` — the virtual-display copy therefore most likely
  runs through the MDP ioctl engine, not dispsys WDMA.

- Seed plan invalidated (14 Dec 2026): the two REA xref
  "callers" of `calculateMdpDstRoi` (`0x1497b0`, `0x14e830` in REA
  VA space) map to ELF VAs `0x497b0` / `0x4e830`, inside
  `.eh_frame_hdr` / `.eh_frame` — unwind metadata, not code and
  not a dispatch table. There is no direct `bl` to the function
  in the disassembly either; it is reached indirectly. Seeding
  functions at those addresses would target eh_frame data.
  Next REA target instead: `DispDevice::updateOverlayInputs`
  @ `0x1d0720`, which should fill the MDP job/session struct
  (ROI/stride fields) that `DISP_IOCTL_FRAME_CONFIG` consumes.
- `DispDevice::updateOverlayInputs` @ `0x1d0720` (REA, 14 Dec
  2026): copies `OverlayPortParam` fields verbatim into per-layer
  session structs (0x88 stride): src rect, dst rect (as
  x/y/w/h shorts), format via `mapDispInFormat`, color range,
  alpha/blend. No stride, pitch, downsample or ROI computation
  of its own — those values arrive from the mediator/compose
  side that fills `OverlayPortParam`, or are derived kernel-side
  from format+width. The TL-missing lattice is not explained by
  any code read so far in either userspace or kernel display
  paths; remaining suspects are the mediator-side `MdpJobInfo`
  fill (runtime-dispatched, unanalyzed region) and the MDP
  hardware scaler/writeback configuration consumed from the
  packed session struct in `primary_display`.

### Kernel audit (14 Dec 2026, source reading)

- `DISP_IOCTL_FRAME_CONFIG` → `_frame_config()` →
  `DISP_SESSION_MEMORY` → `ovl2mem_frame_cfg()` in
  `mtk_ovl.c`. Input conversion `_convert_disp_input_to_ovl`
  (memory-session copy) is functionally identical to the
  primary-display converter in `primary_display.c` (same
  `src_pitch * Bpp` pitch math, rects copied verbatim; only the
  dst_w/h clamp differs: `min(src,tgt)` vs raw `tgt`).
- Output side (`ovl2mem_frame_cfg_output`): `dstPitch =
  output_cfg.pitch * Bpp`, clip = full output rect, format via
  `disp_fmt_to_unified_fmt` — units consistent with the
  byte-pitch register `DISP_REG_WDMA_DST_W_IN_BYTE` programmed
  in `ddp_wdma_ex.c:wdma_config`.
- RSZ: `rsz_dst_roi` is only ever written by the primary path
  (`primary_display.c:6349`); the memory session never sets
  `rsz_enable`/src/dst ROI, so with in==out dimensions the
  resizer runs bypassed (H/V enable bits clear). `WDMA_VIRTUAL`
  modules are registered in dispsys tables with no call sites in
  `videox/`; the copy runs OVL→(RSZ bypass)→WDMA0.
- No code read in the kernel path iterates in 2x2 blocks or
  computes a downsample/pitch that would drop block origins.
  Remaining suspects: mediator-side `MdpJobInfo` fill
  (userspace, runtime-dispatched, unanalyzed by Ghidra) and
  MDP hardware tile/writeback behaviour for the dst format
  selected by HWC. No kernel patch is justified yet.

## Next experiment (offline, no device risk)

- Locate the virtual-display copy implementation: strings/symbols
  of the vendor composer library on device, and the kernel-side
  MDP/display copy used by HWC (`drivers/misc/mediatek/mdp*`,
  `videox` display copy paths). Look for a copy loop configured
  in 2x2 blocks or a stride/width unit mismatch (pixels vs bytes,
  RGBA_8888 vs 16-bit formats) that would skip block origins.
- Do not toggle `force_hwc_copy_for_virtual_displays` on a live
  device again: with it `false` the device did not reach adb
  within 150 s (recovered only after the in-memory prop reverted
  on the following reboot).
