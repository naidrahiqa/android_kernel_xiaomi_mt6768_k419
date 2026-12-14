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

- Belum ada capture pembanding. Reproduksi yang direncanakan:
  `adb exec-out screencap -p` (PNG lossless langsung dari
  SurfaceFlinger, tanpa kompresi app) pada layar yang sama dengan
  SS bermasalah, lalu bandingkan piksel-per-piksel dengan file SS
  yang diterima app.
- Device sempat lepas dari USB saat percobaan pertama, jadi capture
  belum berhasil dilakukan.

## Hypotheses (none proven)

1. **Kompresi app chat.** App pengirim mengecilkan screenshot dan
   mengompresi JPEG; macroblock terlihat saat gambar diperbesar di
   sisi penerima. Bukan bug kernel — screencap adb akan bersih.
2. **Readback display saat partial update.** `DISP_OPT_PARTIAL_UPDATE=1`
   (`disp_helper.c:394`); ROI yang berubah ditransmisikan ke panel
   per-rect. Screenshot yang diambil saat rect setengah ter-update
   bisa menangkap campuran dua frame berbentuk kotak.
3. **Capture saat animasi.** SS tombol-power+volume saat animasi
   berjalan menangkap frame komposit di tengah transisi; terlihat
   sebagai jitter/blocky terutama saat di-zoom.
4. **Render resolusi rendah di-upscale.** App yang di-render di
   resolusi lebih kecil dari panel lalu di-scale SurfaceFlinger;
   hasil screenshot ikut low-res lalu tampak blocky saat diperbesar.

## Next experiment

1. Colokkan device, buka layar/aplikasi yang SS-nya blocky.
2. `adb exec-out screencap -p > /tmp/opencode/screencap-test.png`
   dan baca gambarnya; bandingkan dengan file SS yang dikirim ke app.
3. Screencap bersih → tutup sebagai kompresi app (wontfix dengan
   bukti). Screencap ikut blocky → lanjut ke hipotesis 2/3:
   capture berurutan saat animasi vs diam, dan cek flag partial
   update di `disp_helper.c` serta dmesg display (`_primary_path_unlock`,
   RDMA) pada sesi yang sama.
