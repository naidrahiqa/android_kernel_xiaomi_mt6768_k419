# CHANGELOG — EsTehAnget Edition (Xiaomi Selene / MT6768)

Kernel by [@naidrahiqa](https://github.com/naidrahiqa)

---
## 2026-12-28 — Defconfig hardening, EAS and mm/zram/thermal fixes (issues `0138`-`0152`)

+ **defconfig:** unprivileged BPF was disabled by default (`7d13cc87ee72`), then `BPF_UNPRIV_DEFAULT_OFF` was reverted (`f2f568040f39`, issue `0151`) — the revert is the final state. Panic-on-oops and slab freelist hardening enabled (`819187e90a85`, issue `0152`).
+ **sched/EAS:** restore documented energy hysteresis (`2695cb14d269`, `0145`), validate fallback CPU in `select_max_spare_capacity` (`7ea8bbb68fc5`, `0144`), `is_intra_domain` tests `possible_cpus` instead of a stale online snapshot (`dad4f8d2e8e8`, `0143`), fail closed on partial perf domain init (`1469004214d7`, `0142`), derive the `prefer_big` threshold from the slowest perf domain and return the biggest idle CPU (`443443faa73b`, `3a20d8543001`, `0141`), bound `tmp_domain` fill in `find_lowest_rq` (`e0d1a265cdff`, `0140`), initialize `test` in the MTK `select_task_rq_rt` path (`627bfcdeeebb`).
+ **mm/zram:** honor `MMF_OOM_SKIP` under the mmap lock in `process_mrelease` (`f137734ba6ab`, `0149`), reset the contended flag between zones in proactive compaction (`d857cddbb039`, `0148`), pin huge zsmalloc objects only once during migration (`c5efee5da523`, `0147`), snapshot the backing index before unlocking the zram slot on WB read (`b8632667c139`, `0146`), do not end compaction on CMA pages the allocation cannot use (`534653a374f0`), stop zram allocations draining the CMA area (`3e9107b20679`).
+ **thermal/misc:** parse numeric `thermal_message` stores with `kstrtoint` and reject malformed `cpu_limits` writes (`9dda94fb45d7`, `b8589f7d96cf`, `0150`), guard hifi4dsp loopback transfer against bad len/speed (`12b129aedb40`, `0138`), drop `__init` from exported `mtk_cpuidle_framework_init` (`6fa925d85b0d`, `0139`).
+ **validation:** documentation catch-up only (1317 commits since the 2026-11-03 entry) — no new build or flash test was run for this update; build/hardware status follows the cited commits and issues.

## 2026-12-25 — Security backport sweep: bpf/sockmap, sctp, ext4, ALSA, xfrm (Dec 24-25 batch, 66 commits)

+ **bpf/sockmap:** declare `origsize` for 4.19 (`76202c045468`), keep the rest of the cork after a redirect (`a3d64b261fd6`), do not let an SK_PASS verdict cover the next message (`38d63da6da37`), fix verifier model mismatch on `__sk_buff.remote_port` narrow read (`0b264007f484`); Dec 24: `bpf_skb_adjust_room` must not raise `gso_size` to `GSO_BY_FRAGS` (`e3895beba093`), move the transport header with the moved headers (`19f359740577`).
+ **sctp:** pick the AUTH key by the data chunk type sent (`18b8b28f3403`), preserve the stream scheduler across outq teardown (`84e2a874c347`), preserve the peer transport during INIT error cleanup (`5e536db28541`), validate SACK pull length against chunk length, not skb length (`c514a27120c5`).
+ **ext4:** bounds-check `e_value_offs` in inline data (`ec2af1cd6aee`), GROUP_ADD must not read past the UAPI struct (`34c2869b4873`), cap migration extent length at `EXT_INIT_MAX_LEN` (`753218f4191d`), fix logical block counter overflow in indirect migration (`926ca964a706`), fix readdir position truncation on 32-bit (`21f0a0016d64`).
+ **net/xfrm/misc:** hold migrated states through rollback (`8dcccdb94cd9`), reset the mac header in `__dev_direct_xmit` (`ce3c3e616dc1`), keep socket-carrying skbs out of gro_cells gro (`caee62c67af6`), xarray clears the new head's parent before freeing the old head (`971f3d5d9082`), tty resets ldisc to N_TTY on reopen after hangup (`8094a9b7be97`), cgroup `css_task_iter` must not lose a task on failed migration (`0ab0ca929d6d`).
+ **ALSA/USB gadget:** set `metadata_set` only after a successful callback (`285cc88f8afc`), derive the audio timestamp for the DEFAULT type (`ee4256a78761`), skip UAC2/3 mixer controls with short bitmaps (`96dea33dcfa4`); `f_ncm` UAF in `ncm_wrap_ntb`, validate the NDP chain, prevent double-free of the OS descriptor table (`cfe75485520d`, `4a9f1c1ebfda`, `e08483e8b997`), configfs zero-terminates Unicode property data (`11e181eccdf3`), tun clears the socket file pointer on release to fix a struct file UAF (`1334981aaa00`).
+ **validation:** documentation catch-up — no new build/flash for this entry.

## 2026-12-24 — Bluetooth key init, USB gadget UAFs, locking/osq and net fixes

+ **Bluetooth:** check skb length in `hci_scodata_packet` (`53ac221ba0db`), initialize LTK / link key / IRK before publication (`454965776d24`, `d65853ef8f80`, `af48c2dac478`); Dec 25: SMP fails if local and remote public key X coordinates match (`8efc24bf4f59`).
+ **usb/gadget:** `f_mass_storage` takes filesem in the nofua store to fix a backing-file UAF (`475f7346a3f0`), `f_midi` IN-request UAF race (`3136ff8dfb91`), `u_serial` NULL deref in `gs_close` after failed open (`046040a280e4`).
+ **locking/fs/mm:** fix osq unlink queue corruption and `osq_wait_next`/`atomic_cmpxchg` ordering (`ced693737356`, `8257d115737e`, `7e365fe11a13`), reject negative offsets for `SEEK_DATA`/`SEEK_HOLE` (`0144dbe9a8f1`), `MADV_COLD`/`PAGEOUT` skips non-LRU pages (`3f49c8c9c4bc`), aio rejects partial mremap and `exit_aio` completion ordering (`e0eae52e228a`, `acb508f286e4`), KEYS search result is not decided by an unmatched key (`62eb37e50511`).
+ **net/misc:** cfg80211 releases the rejected nontransmitted BSS reference (`d2b7df1782c8`), igmp/cdc_ncm/ipv6/tun/x_tables fixes (`620779dcdb45`, `3db71b9abf99`, `84e67bf020c0`, `20d0b0ebd829`, `f26066489860`, `257685270b75`), destroy the force-feedback device on input unregistration (`ec4b37154cee`), GPT partitions reject `starting_lba > ending_lba` (`2f391137a65f`), fib_trie speculative OOB child access prevented (`11518318fa3d`), TCP Fast Open listener NULL deref on restart (`35d483a22a58`), MTK rpmb waits for the card after RPMB writes (`036efbcf749b`), led191 bails out when the pinctrl handle is missing (`180d0a462be1`).
+ **validation:** documentation catch-up — no new build/flash for this entry.

## 2026-12-19 — Syscall backports, F2FS compression, PPM touch boost (plus Dec 20-22 follow-ups)

+ **syscall/mm:** `FUTEX_LOCK_PI2` (`36853b477720`), `futex_waitv` (`9324b0ed5071`), `process_mrelease` (`794d97389628`), `faccessat2` + `pidfd_getfd` with `file_receive` check (`2fd02587f42d`, `87bfaded75dd`), `MADV_POPULATE_READ/WRITE` including the VMA-gap fix (`54a37c8fc7e4`, `a5e61d935c9d`), `MADV_COLD`/`MADV_PAGEOUT` + `process_madvise` (`c9a741be8ef0`), proactive compaction from 5.10 (`0e0be9868945`), `restrict_cma_redirect` boot parameter (`b31bd159c689`); Dec 20: compat entries for the syscall backports (`e240348d2f5e`).
+ **tcp/fs:** CUBIC/HyStart improvements from 5.15 (`60710d66eebd`); F2FS compression enabled with LZO/LZ4/ZSTD (`0e9b7c4b5974`).
+ **input:** focaltech k19a PPM touch boost, with probe/teardown fixes and boost stopped on suspend/remove (`2b2bac0ebced`, `706b2928f0bd`, `4562bb8d26bf`, `f69111a70b44`, `847d23d4006b`); nt36xxx Novatek PPM touch boost (`fd8d05578668`).
+ **sound:** aw87559 firmware/vmax/teardown hardening, probe NULL deref, monitor-work race, async firmware callbacks waited out on remove, BATSAFE SFGD bit kept in `audio_off` (`fd10d6a89385`, `95e858d8eebd`, `a9a75870ed2d`, `d4aef2eeaabd`, `a663e52a92cf`); fs1815n preset image validation, probe cleanup, misc bounds and open leak (`b61e1a390843`, `6005aaa64f29`).
+ **perf/config/follow-ups:** periodic CCMNI/CCCI dumps and power/charger/backlight logs demoted to debug (`e61776763e84`, `d79078423d13`); BT audio transport and WoWLAN keepalive enabled (`9027d39951c5`); **Dec 20-22:** bakasu sync rev 4648 (`f0961d15a4df`), lcm k19a initial reset pulse restored (`893738befe40`), cameraisp matches the camera HAL PM QoS and VIR_CQCNT ioctls (`11d20545a608`), mtk_ion inverted `fb_register_client` check fixed (`b59be61acbf6`), wlan scan locking and NLA_UNSPEC policy fixes (`33a88dd59d80`, `9b1301142355`).
+ **validation:** documentation catch-up — no new build/flash for this entry.

## 2026-12-18 — NoMount v2.4.0, CUBIC default, lzo-rle, SUSFS/BakaSU hardening (plus Dec 15-17)

+ **fs/nomount:** sync NoMount to upstream v2.4.0 base 24 (`bf803255f7dd`), open-redirect static key enabled only on success (`817cf8431521`), return `NULL` for unresolvable non-SUS vfsmount (`906799dc9633`), clean up the sdcard monitor on setup failure (`e54ebe123531`).
+ **net:** TCP default back to CUBIC on selene (`25d35623e5e4` -> `ec791de643c4` -> `08e32c00195c`; the earlier boot failure was misattributed), drop unused variable in `bbr_register` (`630807f59556`).
+ **mm/lib:** backport the lzo-rle compressor and LZO fixes (`52050e5df1f7`, following the lzo-rle default from Dec 6 `f1cdeaf932cb`), validate the VMA on every `SUS_MAP` check (`ea2009ea3a65`), drop the redundant branch in `compaction_deferred` (`b36c4c431181`); Dec 15: memcg `lru_size` resync from the list on underflow (`8d3db5afa7d7`), ThinLTO enabled then reverted on Dec 14 (`13720cad47a6` -> `26fd1bfc2d49`); Dec 17: userfaultfd commits the memcg charge before LRU add (`1ecb226ea224`).
+ **bakasu/sound/drivers:** supercall fd install restricted to root or manager (`694b3704178a`), exec/stat hooks hardened against NULL paths (`8dcd784eeb80`), PA drivers release the battery power_supply reference (`ad45c6519bfa`), aw87559 shared reset refcount fix (`4bc2134c5e26`), bound the SCP IPI ack wait loop (`4182aa04bf00`), AAL engine disabled for performance (`c35d4e854f45`), zram `backing_dev` uses `blkdev_get_by_dev` (`eea4d43ae26d`), prevent ksoftirqd wakeup during idle load balance (`433411ad14dd`), drop debug-only scheduler/list overhead and compact kallsyms (`e09909bedab8`).
+ **validation:** documentation catch-up — no new build/flash for this entry.

## 2026-12-14 — BBRv3 backport to 4.19 + REA/analyzer audit (issues `0073`, `0074`)

+ **net:** backport TCP BBRv3 to 4.19 (`bc3a46ffde18`, issue `0074` opened in `4692e9c10a12`, marked fixed after full build in `e25efc32a732`, hardware A/B results recorded in `48a2e0aea6a2`). Default remains CUBIC on selene per Dec 18 above.
+ **docs/analysis:** issue `0073` blocky screenshot lattice preview (evidence `f78279bbf93f`, opened `e2001e1d9aba`), `FRAME_CONFIG` audit found no lattice source (`2cfa5e96dd26`), `updateOverlayInputs` only copies port params verbatim (`4e0318ceab79`), ROI xref callers are eh_frame entries, not code (`6b4a0e2fb335`), `DispDevice` is ioctl-only (`b3799626b44d`), REA progress on the virtual-display copy path (`4cbbda659ceb`), analyzer sweep stage-1 findings marked fixed (`08238e7bd969`, triage `14d4b892c393`).
+ **fs/drivers:** initialize `err` in `f2fs_precache_extents` (`00aeb9a43682`), drop dead chip dereference in `ktd_parse_dt` (`37655acd5478`).
+ **validation:** the BBRv3 commits record a passing full build (`e25efc32a732`); this entry is documentation catch-up with no new build/flash.

## 2026-12-13 — Race/UAF and bounds sweep, continued (Dec 12-13 batch, 95 commits)

+ **f2fs/fs/mm:** remove `mappedtodisk` flag usage in the mmap write path (`29f342634f2c`), read `mapping->a_ops->freepage` under `i_lock` (`044655e79d65`), do not inherit `MNT_UMOUNT` in `clone_mnt` (`5870e71cbc36`), dm-integrity requires stable writes for internal hash modes (`77aff4897f6e`), iommu/dma scatterlist length overflow checks (`2535bca9ceb9`).
+ **net:** avoid divide-by-zero in `fib_rebalance` (`1b3d3deddd66`), zero-check `snd_cwnd_clamp` (`b6807757f389`), shorter 120ms post-resume hold for SS root hubs (`0c7f06ee4f9a`), hold sctp transport reference across connect wait (`79ab65ed8a52`), Bluetooth L2CAP accepts connection responses only to outstanding requests (`84af37d320c9`).
+ **Dec 12 batch — usb/HID/block:** usb-storage alauda does no DMA from the stack and checks `alauda_read_map` return (`5f835557c0f8`, `a072e0d3bf34`), gadget composite/f_mass_storage fixes (`52cf111c848b`, `9d79452a2e7c`), usbnet `EVENT_RX_PAUSED` race (`49613142851b`), cdc_ncm does not enable BHs in `tx_fixup` under netpoll (`40e4e791900e`), HID wacom NULL `pen_input` deref (`0708db9c91dd`), loop UAF fixes (`7b3c497e2210`), plus dm-crypt, phy OF race, ALSA compress/pcm/hwdep, OPP/tick races, lockless page-table walk and FUSE freezer fixes — see the Dec 12 log for per-commit detail.
+ **validation:** documentation catch-up — no new build/flash for this entry.

## 2026-12-09 — CMA from swap, UCLAMP_IDLE, freezer and SUSFS O_PATH gate (Dec 8-9 batch)

+ **mm/sched:** `do_swap_page` may allocate from CMA, and `memalloc_nocma_{save/restore}` APIs fixed (`3302726d47b0`, `3702246cd965`), `UCLAMP_FLAG_IDLE` setting fixed (`c630937b1ce2`), cgroup freezer exit and spurious non-frozen transition fixes (`95b14af979aa`, `3258c8a62052`), `fib6_drop_pcpu_from` handles all `fib6_nh` in a nexthop (`4bb1d94b7585`), USB hub flushes delayed post-resume work (`1e621d56a35c`).
+ **fs/bakasu (Dec 8):** SUSFS redirects resolved before opening the original file (`cde3a21ba990`), previous redirect pair retired on replacement (`409f60a1f147`), hash lookups match full inode keys (`5bf11b615c73`), O_PATH redirect gate (Dec 9, see log), failed allowlist save must not become a partial policy (`3412f002f424`), legacy policy allocation failures handled safely (`c04b7c2b5133`), wakelock rules published after successful registration (`64235ae074e2`), fsync guarantees preserved in every screen state (`ec90fe0969e0`).
+ **drivers (Dec 8):** MT6768 SCP power-gate table kept out of init memory (`d82d0ae3b28a`), VCU jobs unwound on submission failure (`4b479839af12`), CM4 DVFS init bounded with error propagation (`9228af2bdbc9`), display frame errors free only owned storage (`eb30a02e729c`), thermal message strings bounded and serialized, unsupported KTD3136 backlight channels rejected (`614db4509b7b`), videobuf2 synchronized buffer wake reverted.
+ **validation:** documentation catch-up — no new build/flash for this entry.

## 2026-12-06 — SUSFS v2.4.0 import + large upstream sync (867 commits)

+ **susfs/bakasu/nomount:** import SUSFS v2.4.0 kernel-side patches for 4.19 (`2b51436055cf`), wire hooks to the BakaSU `struct filename` API (`9c1a49c73c65`), switch KSU hook mode to SUSFS inline in defconfig (`873cd1335524`), NoMount sync to v2.3.1 base 23 (`b3e173d5a262`, then v2.4.0 on Dec 18), bakasu sync rev 4604 (`0280ad0e3997`).
+ **backport sweep:** 867 commits across net (53), wifi (33), nfc (28), scsi (23), media (17), usb (16), staging/clk/sctp/netfilter/mmc/iio/hwmon/ecryptfs/dmaengine — including selinux security fixes (`f6b3176821e4`, `95b95e4c4fda`), f2fs (`7365fd631e37`), bpf (`0a6d25100024`, `0defd2366c58`), zram defaulting to lzo-rle (`f1cdeaf932cb`, `6796c2aed475`), teei trustzone logging disabled with the unbalanced `#ifdef` fixed (`baba45611a11`, `a6504c64bd61`, `2fcca8f44fcc`).
+ **validation:** documentation catch-up — no new build/flash for this entry; the SUSFS-inline behavior change needs a separate flash test before it counts as verified.

## 2026-11-07 — EAS/OPP, watermark, ADIOS and log demotion (122 commits)

+ **sched:** OPP mapping backported (`6bd28dd47fba`), `FIND_BEST_TARGET` enabled for EAS (`550a7e4b29b5`), 20 uclamp buckets with `UCLAMP_MAP_OPP` (`32894e9dc13c`, `8be469bade26`), utilization spreading and load-balance task minimization (`71cb7749ba84`, `f57991f84ad6`), `total_opp_count` scoped file-local (`80cf909fe830`), single-running-task check evaluated before busiest assignment (`9a34c344ab07`).
+ **mm/block:** `watermark_scale_factor` default tuned to 20 for 4GB/6GB RAM (`b9e17e9beff9`); ADIOS adaptive deadline scheduler added and hardened (`1a668ae1c30b`, `790593ffcb63`, `160f23274c26`, `a31cf53dde8a`, `385bc6faa329`); Boeffla generic wakelock blocker, lock-free RCU lookup, enabled in defconfig (`f989d19d598b`, `90ebc2e41d36`, `d5e39a60ab5f`, `b266d1f478fd`, `05681136eece`).
+ **perf/log:** remaining periodic kernel prints moved to `pr_debug` (`0560eeb17d9d`), power/BTIF/DLPT log spam quieted (`ba3a76009372`, `6d179401badc`, `d5119e25376f`), Dynamic Fsync 2.0 (`f1624b4c5e64`, `8d08e7b61980`, `98ea646fcc50`), defconfig BBR/Westwood/Dynamic Fsync enabled and SVE overhead disabled (issue `0040`, `82152c7721e3`).
+ **display/misc:** k19a DFPS 30Hz/45Hz levels and video worker overhead reduction landed then reverted (`cc6a66ccc031`, `f576451fc294`, `7286d6b1e5a2` -> reverts `7160524e3ab4`, `783f6921457c`, `5b0b820d4166`), GPU wakeup sync on event handoff (`8b034808f9d1`), HPS CPU cluster boundaries corrected for the MT6768 6+2 topology (`635b673a09ca`), typec drivers updated (`0443e4010c30`), exfat `time_offset` and f2fs `checkpoint_merge` options accepted (`91cb663baed6`, `074b5a721cc7`), mt635x-ot-debug/dramc tests/eem stress init no longer compiled (`aacc63d00439`, `e16204db9dd2`, `fdc121d8c9d5`).
+ **validation:** issue `0039` was marked verified after hardware boot and stability testing (`ca48a2af4393`, `f1614a96d4e9`); this entry is documentation catch-up with no new build/flash.

## 2026-11-03 — BakaSU rev 4557 sync + I/O & network fix restoration (upstream sync & config restore batch)

+ **bakasu:** sync driver to upstream `Baka-SU/BakaSU@main` rev **4557** (`516d3e87`, +21 commits) — preinit module (`preinit/` + nolibc runner), `shell_su_adb_only` feature, `module_blacklist` parameter standardized (replaces the custom `module_load_filter`), BTF parser for probing newer kernel ABIs, `ksys_unshare`->`ksyscall` migration, cleanup of guards inert on 4.19; `KSU_VERSION` **35229 -> 35257** + `BAKASU_REV_COUNT` 4557 (`9f8cd36fc410`). `include/uapi` symlink repacked to `../uapi` (artifact flatten — the preinit runner build needs `headers_install` first on a fresh out/). Cherry-picked into `EsTehAnget-HyperOS` (`80c3e9ac5c8f`) + force-push `--force-with-lease` succeeded. **Manager APK versionCode >= 35257 MUST be installed before flashing this kernel** (`docs/issues/0008`); version rollback = 2 Kbuild lines.
+ **restore (issue `0034`):** deep I/O & network analysis found that a line of fixes from the old `migrate-xxksu-driver` dev timeline was never carried into the `EsTehAnget24.0` import baseline — the Skyron rebase did not cause the loss, the gap is older. Three restores:
  + **fq_codel default qdisc** (`7b8a5dff33d6` — restores `709b52d0129e`): without `NET_SCH_DEFAULT` the default choice is `pfifo_fast`, i.e. no flow separation for hotspot/tethering.
  + **sysctl swappiness cap 200** (`f743aede6c5d` — restores `826146b2e88e`): anything above `100` was rejected in the baseline; runtime default stays 100, the cap exposed to userspace is 200 for 6GB-RAM units with zram as the main swap.
  + **zram default disksize 50% RAM cap 4GB, kernel-side** (`941dcbda7bca` — restores `adcd3ae96c0c` + final policy `fe325d369c3e`): set in `late_initcall` before userspace; the fstab `zramsize=55%` write gets EBUSY and mkswap/swapon run with the kernel value — the baseline ran without this (the rescue module `zram-fix` patched the boot race).
+ **queued candidates (tier-2, A/B benchmark first):** TCP CC BBR vs westwood vs cubic, page-cluster 0, XANMOD mq-deadline (sequential + front_merges off), rq_affinity=2, NAPI poll weight for wlan/P2P (needs driver `6b6efdb0bc43`), zram CMA alloc (`82298e5dc429`) — also optional restore candidates: the ADIOS series (6 commits), dyn_fsync, FUSE refrigerate, ESP-offload defconfig.
+ **validation:** local build Greenforce Cirrus 24.0.0 `MAKE_EXIT=0` (`NET_SCH_FQ_CODEL`/`NET_SCH_DEFAULT`/`DEFAULT_FQ_CODEL` on in `.config`) -> **hardware flash-test 3 Nov 2026 passed** (zip `EsTehAnget-Greenforce-Clang-745a603-03112026-r1.zip`, device `65cb03c00702`): uname `4.19.325-cip136-st20-EsTehAnget` #3, fq_codel default on `wlan0` (4 queues)/`ccmni0`/`ap0`; swappiness write 200 **accepted** and 250 rejected (cap 200 active, runtime default stays 100); zram0 disksize **2857 MB = exactly 50% of totalram** — kernel-side source (`late_initcall`), the rescue module `zram-fix` was not even installed on the device; root `u:r:ksu:s0` + manager `com.resukisu.resukisu` versionCode **35257** (>= driver). Issues `0034` + `0008` -> **verified**.

## 2026-11-03 — Rebase to upstream `mt6768-S/lineage-24.0` (Skyron rebase) + Mali r56p0

+ **trees:** full rebase of `EsTehAnget24.0` **and** `EsTehAnget-HyperOS` to the new `mt6768-S/lineage-24.0` tip (`ac0b904fc30d` — upstream rewrote its branch: the Xiaomi import was reimported, history straightened to linear). All 21 local commits replayed without patch loss (`git range-diff` all `=`); the only patch delta is the logspam conflict resolution in `mtk_ts_blk_ntc.c` (our hunk vs the equivalent upstream `mtkts_blkntc_dprintk()` — upstream's version kept).
+ **gpu:** upstream replaced the entire Mali DDK **r32p1 -> r56p0** (`9ee8a846c41b`, ~514 files, `drivers/gpu/mediatek/gpu_mali/mali_valhall/mali-r56p0/`). Kept consistent: `selene_defconfig` in both branches bumped `CONFIG_MTK_GPU_VERSION="mali valhall r56p0"` (`6fa7e3cd67f2`, `d495d7b679d5`) — this string directs the MTK GPU Makefile to the `mali-rNNNNpN` directory, so the bump is mandatory, not cosmetic. Vendor k6xxx defconfigs (other chips) intentionally stay at r32p1 following upstream.
+ **upstream fixes pulled into the new base:** CFI connectivity failures fixed (`gen4m` MD RF notify + OID_PNP_SET_POWER, wmt/bt/fmradio callbacks), `chg_type_det` TCPC missing handling, `force_get_tbat_internal` WARN cancelled, `page_alloc` highatomic reserve in the watermark fastpath, zram may allocate CMA, `setlocalversion` no longer adds `+`, vendor `mt6768_defconfig` regenerated (`-Skyron` + LTO/CFI/SHADOW_CALL_STACK — **not** our build target; `selene_defconfig` stays lean and set by hand).
+ **defconfig branding:** the `dieD karnul` commit (`LOCALVERSION="-dieD"` in vendor `mt6768_defconfig`) dropped by choice — the vendor defconfig file is now fully up-to-upstream; our build identity still comes from `selene_defconfig` (`-EsTehAnget` / `-EsTehAnget-HyperOS`).
+ **docs:** local commit SHAs in issues 0029/0031/0033 + `docs/skill-system-audit.md` refreshed to post-rebase SHAs (`fbd5f8b0210a`); SHAs in older changelog entries intentionally left alone (pre-rewrite record).
+ **validation:** local build Greenforce Cirrus 24.0.0 `MAKE_EXIT=0`, `Image.gz-dtb` 12.4 MB produced, `strings out/vmlinux` = `r56p0-19eac0 (UK version 11.46)`, key configs `KSU`/`KSU_MANUAL_HOOK`/`KSU_HOSTSREDIRECT`/`NOMOUNT` all on. **GPU DDK r56p0 not yet hardware-tested** — ROM GPU userspace must be assumed compatible at the next flash-test; silent warnings in the upstream vendor defconfig (LTO/CFI/SCS) not carried because it is not our config.

## 2026-10-23 — EsTehAnget24.0 Baseline: Rebrand + Core Integration + Release Pipeline

+ **trees:** fresh baseline from `creativchic/lineage-24.0` (`fa7077ae`) + `mt6768-S` (`6d3888fc`) + local commits; main branch **`EsTehAnget24.0`**; uname branding moved to the suffix — `4.19.325-cip136-st20-EsTehAnget+` via `CONFIG_LOCALVERSION="-EsTehAnget"` + `localversion-cip`/`localversion-st` (the `localversion` & `VERSION` files are unused). Initial housekeeping commits: `978ac210` (drop in-tree CI), `1b97d049` (carry README/CHANGELOG/docs), `ce36fcc7` + `26a811ce` (gitignore local-only files), `b183043` (selene_defconfig).
+ **bakasu:** import upstream `Baka-SU/BakaSU` rev `4536` (`dac2d186`) as the in-tree copy `drivers/bakasu/` (`23fdab39858c`), manual hook anchored to the core syscalls (`fs/open.c`, `fs/stat.c`, `fs/exec.c`, `kernel/reboot.c` — `fba3aea6e28e`); `KSU_VERSION=35229` **held** (the formula gives 35236 at rev 4536) so a matching manager APK exists; `CONFIG_KSU_HOSTSREDIRECT=y` + the local-only hostsredirect file restored.
+ **fs:** import NoMount **v2.2.0** (`NOMOUNT_BASE_VERSION "22"`) with 5 manual 4.19 guards reapplied (`a45fb26239e3`; the rule-init guard reapplied by hand after the upstream block moved to `nm_resolve_anchor_locked()`), `CFLAGS_nomount.o += -std=gnu11 -Wno-declaration-after-statement`.
+ **defconfig:** enable BakaSU + NoMount + the DroidSpaces v6.6.0 block (`8c3cd3a558d3`) — SYSVIPC, POSIX_MQUEUE, USER_NS, CGROUP_DEVICE/PIDS/NET_PRIO/NET_CLASSID/CFS_BANDWIDTH, TMPFS_POSIX_ACL/XATTR, NF_TABLES, IP6_NF_NAT + MASQUERADE, MACVLAN, XT_MATCH_ADDRTYPE, NF_CT_NETLINK; symbols absent in 4.19 skipped with notes (FW_LOADER_COMPRESS, NF_CONNTRACK_NETLINK->NF_CT_NETLINK, etc.).
+ **docs:** the entire import + config planning recorded in `docs/issues/0030-fresh-import-bakasu-nomount-droidspaces.md`.
+ **ci/release (kit):** green builds x3 (`39899882633`, `39908169846`, `39920527490`) + green lint; zip naming now carries the **kernel sha** (not the kit sha); every successful `example-build` publishes as an `r<N>` release in [`naidrahiqa/selene-releases`](https://github.com/naidrahiqa/selene-releases) — first verification release [`r15`](https://github.com/naidrahiqa/selene-releases/releases/tag/r15): 14.6 MB zip + `.sha256`, body with the build fingerprint (uname, source commit, toolchain, defconfig). This kernel repo stays zero-CI.
+ **remaining:** hardware flash-test (BakaSU root, nomount, DroidSpaces *Check Requirements*) -> issue `0030` moves to *verified* once it passes on device.

## 2026-10-23 — In-Tree CI Removed from the Kernel Repo (Overhaul)

+ **ci:** remove all in-tree CI — `.github/workflows/build-all.yml`, `.github/legacy/*`, `.gitlab-ci.yml` (CIP GitLab pipeline), and `scripts/ci/{build-stats,release,notify-release,notify-failure}.sh` (`cc8199384347`):
  + build/release/notification now run **exclusively** from [`naidrahiqa/kernel-ci-kit`](https://github.com/naidrahiqa/kernel-ci-kit) via `workflow_dispatch` (`example-build.yml`) — run + artifact live in the kit repo
  + push to this repository no longer triggers anything; start builds manually with `gh workflow run example-build.yml -R naidrahiqa/kernel-ci-kit`
  + rationale: the `build-all` wrapper burned ~30 min of Actions time per push (even docs-only commits) while the kit can produce the same AnyKernel3 zip on demand
+ **docs:** README CI section, AGENTS.md (context, CI Toolkit, skill table, gotchas) rewritten for the kit-only workflow
+ **reference:** local reference remotes trimmed to `origin` + `upstream` (`mt6768-S/android_kernel_xiaomi_mt6768`) + `creativchic` (`lineage-24.0`) + `cip` — half-configured mirrors (bbr, gale, shockwave, selene-U, ViP3R, android.googlesource common) and the local `fire` remote removed

## 2026-10-18 — FUSE Scoped Storage Fix, Vendor Bugfix & Upstream CIP Sync

+ **drivers/mmc/host/mtk-sd-dbg:** fix race condition and silent out-of-bounds memory corruption in MMC host debug log ring buffer (`__dbg_add_host_log`):
  + unconditional dedicated `msdc_dbg_lock` spinlock protecting ring buffer writes
  + strictly clamp `dbg_host_cnt` against underflow (`< 0`) and overflow (`>= 40000`)
  + sanitize reading bounds with `READ_ONCE()` in `mmc_cmd_dump` and fix `copy_from_user` in `msdc_debug_proc_write`
  + closes Issue `#0025` (root cause of silent panic / unexpected shutdown clusters)
+ **fs/pstore/pmsg:** switch `pmsg_lock` to `rt_mutex` to avoid priority inversion (upstream backport `f9e761541e87` by Google kernel-team) — eliminates UI frame drops/jank when logd and background tasks contend on `/dev/pmsg0`
+ **mm/shmem:** fix data race in `shmem_getattr()` by wrapping `generic_fillattr()` with `inode_lock_shared()` / `inode_unlock_shared()` (backport `9fb9703cd43e`)
+ **drivers/misc/mediatek/spi_slave:** fix invalid `kfree` on static `spislv_chip_info` struct in `spi_slave_remove` — prevents Bad SLAB free / Kernel Panic during device unbind/teardown
+ **net/wireless:** stop NAN and P2P in `__cfg80211_leave` (upstream backport `e1696c8bd005`) — prevents race / `__cfg80211_disconnected` WARN_ON when hotspot/Wi-Fi is toggled off
+ **net/bluetooth:** backport L2CAP concurrency and lifecycle fixes from CIP:
  + `e2b0b3461e9d`: hold connection reference to fix UAF in channel timeout (`l2cap_chan_timeout`)
  + `35e95dbb72e5`: serialize accept queue access and pin channel to eliminate UAF in `l2cap_sock_cleanup_listen` vs `l2cap_conn_del`
+ **net/ipv6:** use RCU-safe `ipv6_get_lladdr()` in `mcast` (fix `26394fc118d6`) — prevents General Protection Fault in `mld_ifc_work`
+ **net/netfilter:** CIP backport security and boundary hardening:
  + `d182744a2e54`: widen NAT rewrite delta to s32 in `sip_help_tcp()` to prevent buffer wrap and UAF in SIP header parser
  + `b652ba518f2f`: mark malformed IPv6 extension headers for hotdrop in ip6tables
  + `5ad5de1a1c59`: replace unsafe `sprintf` with `scnprintf` in conntrack SIP NAT helper to prevent stack OOB
  + `2ba8bebf745b`: restrict `xt_mac`, `xt_owner`, `xt_physdev`, `xt_realm` to inet family
+ **net/ipv4 & core:** bound `tcp_reordering` sysctl writes and compute `size_needed` as u64 in `tcp_mtu_probe()`; prevent refcount warning on dying rule in `fib_rules_dump()`; introduce `skb_pull_data` helper
+ **scripts/fix-fuse-storage.sh:** standalone & daemon script for Android 15/16 Scoped Storage bypass:
  + dynamic multi-user bind-mount `/data/media/<uid>/Android/{data,media,obb}` -> `/storage/emulated/<uid>/Android/{data,media,obb}` with `--make-shared`
  + eliminates `Rejected access to app-private dir on FUSE` (TikTok 0% download & photo save bug) caused by lack of `fuse_bpf.o` in custom ROM APEX
  + auto-heals media DAC permissions (775/664 `media_rw:media_rw` for DCIM, Pictures, Download, etc.) and app cache staging dirs
  + watchdog daemon recovers mounts automatically if MediaProvider or vold remounts storage
  + self-install option (`--install`) via root or ADB host push
+ **scripts/anykernel.sh & ak3:** auto-deploy storage-fix to `/data/adb/boot-completed.d/` and register `/data/adb/modules/storage-fix/` (v1.3) during kernel flash — eliminates need to manually download or flash a separate module zip
+ **defconfig:** remove duplicate `CONFIG_FW_LOADER_USER_HELPER=y` and `CONFIG_IP6_NF_MANGLE=y` overrides in `selene_defconfig` (100% warning-free build configuration)
+ **docs:** update issue `#0003` and skill `storage-scoped` with repository script and automated AnyKernel3 deployment details

## 2026-10-17 — Anti-Root Detection Hardening (Cmdline Spoofing, SELinux-Hide & /proc Hardening)

+ **fs/proc/task_mmu:** anti memory-inspection — filter sensitive VMAs from `/proc/<pid>/maps` and `/proc/<pid>/smaps` for untrusted UIDs (`uid >= 10000`):
  + hides injected libraries and binaries matching `zygisk`, `lsposed`, `shamiko`, `magisk`, `kernelsu`, `bakasu`, `frida`, `xposed`, `libriru`
  + hides mappings originating from `/data/adb/` and `/data/local/tmp/`
  + leaves system services (`uid < 10000`), root (`uid 0`), and ptrace/admin debuggers with full visibility
+ **kernel/module:** sanitize `/proc/modules` for untrusted apps (`uid >= 10000`) — returns empty list so the kernel appears monolithic without LKMs
+ **fs/proc/version:** sanitize `/proc/version` for untrusted apps — strips non-ASCII bytes (e.g. emoji) and replaces custom branding (`PawwwNunungggg`) with clean standard version string
+ **net/unix:** sanitize `/proc/net/unix` for untrusted apps — hides abstract and pathname sockets containing `zygisk`, `magisk`, `frida`, or `lsposed`
+ **fs/proc/cmdline:** sanitize security parameters in `/proc/cmdline` — stream-based zero-allocation filtering for userspace reads:
  + `androidboot.selinux=permissive` → `androidboot.selinux=enforcing` (aligns cmdline string with real Enforcing state)
  + `androidboot.veritymode=disabled` → `androidboot.veritymode=enforcing`
  + `androidboot.verifiedbootstate=orange` → `androidboot.verifiedbootstate=green`
  + `androidboot.vbmeta.device_state=unlocked` → `androidboot.vbmeta.device_state=locked`
+ **bakasu:** default `ksu_selinux_hide_enabled = true` and provide `ksu_selinux_hide_auto_enable()`:
  + auto-engage `selinux_hide` immediately after `apply_kernelsu_rules()` creates `backup_policydb` and during `on_post_fs_data()`
  + prevents `ksu_selinux_hide_drop_backup_if_unused()` from dropping the clean backup policydb at boot completion
  + app UIDs (`uid >= 10000`) evaluating SELinux types (e.g. `u:object_r:ksu_file:s0` probe by Wondr by BNI, issue #0019) get clean `-EINVAL` matching a stock untampered kernel
+ docs: issue `0019` created with evidence from device capture (`logcat.txt` bounded transition rejection & cmdline flags); issue `0018` fix_commit updated to `61e5b261667c`

## 2026-10-16 — Issue #0017 Verified on R04 + Local-Build Toolchain Guard

+ docs: issue `0017` (perf batch — gate `dprec_logger`, drop `cmdq_test.o`, enable ThinLTO) moved `fixed` → **`verified`** — all 6 checklist items passed on hardware, verified against the **CI R04** artifact (commit `b83b9b0b8d8a`, Greenforce Clang 24.0.0), not a local build
+ verify: `cmdq_test_init` **0 hits** in `System.map`, no real undefined symbols; `DISPMSG`/`DISPCHECK`/`dprec_logger` **0 hits** in dmesg (the `g_mobilelog` gate works); camera 0.6X/1.0X/2.0X + display scroll clean, no freeze/force-close
+ **find:** the local build had silently used **system clang 22.1.8** instead of Greenforce 24.0.0 — the `greenforce-clang/` checkout **is** on disk, but its `bin/` was not in `PATH`, so `make` picked up `CC=clang` from `/usr/bin`. No error, build was valid, but **PGO/Polly were silently lost**; the artifact ended up on the device while `uname` still printed the "Greenforce" name
+ scripts: **`check-toolchain.sh`** (new) — local-build guard: checks the `Cirrus` vendor marker in the clang banner, exits 1 when it is not Greenforce (and prints the `PATH` line to fix it). Wired into skill `build-local-test` step 1 & step 2
+ docs: new gotcha in AGENTS.md — "local build looks successful but uses the wrong toolchain"
+ **fix (issue `0018`):** camera/ISP no longer floods dmesg at **±12,000 lines/min** while the camera is in use — four changes, all keyed to the same `ISP_DBG_INT` mask:
  + `camera_isp.h`: drop `#define KERNEL_LOG` — the vendor's "enforce kernel log enable" left `IspInfo.DebugMask = ISP_DBG_INT` as the boot default (same ENG-code-in-user-build class as `cmdq_test.o` in #0017)
  + `camera_isp.c`: one guard at the top of `IRQ_LOG_KEEPER()` — `_LOG_INF`/`_LOG_DBG` entries are no longer buffered (hence never flushed by `ISP_BH_Workqueue`) unless `DebugMask & ISP_DBG_INT`; closes **all 56 ungated call sites** (`P1_SOF`, `CAMA/CAMB PHY cqcnt`, …) in one place. `_LOG_ERR` stays buffered for `ISP_DUMP_ISR_LOG`
  + `camera_isp.c` `ISP_SET_VIR_CQCNT`: success-path `LOG_NOTICE` → `LOG_DBG` — that ioctl alone produced **9,896 lines / 113 s** (48% of the flood); the `copy_from_user failed` error path stays `LOG_NOTICE`
  + `fdvt/4.0/camera_fdvt.c`: per-IRQ `[FDVT] Receive IRQ` `LOG_INF` → `LOG_DBG` (908 lines)
  + runtime behavior is preserved: `ISP_DEBUG_FLAG` ioctl still turns every layer back on for debugging, no rebuild needed
+ docs: issue `0018` created with the exact per-message breakdown from the R04 capture (20,700 lines / 113 s)

> ⚠️ **Local builds:** run `scripts/check-toolchain.sh` **before** `make`.
> An exit 1 means the build will silently fall back to system clang and the
> result is technically valid but without Greenforce optimizations — exactly
> what happened on Oct 15.

## 2026-10-15 — xxKSU Removed, BakaSU Becomes the Single Root Driver

+ drivers: drop `drivers/kernelsu/` (93 files, 17,986 lines) + `scripts/check-xxksu.sh` — xxKSU `backslashxx/KernelSU` v3.3.1 retired permanently, one root driver only
+ drivers: remove the Kconfig choice `ROOT_SOLUTION` (KSU_XXKSU / KSU_BAKASU); keep only `source drivers/bakasu/Kconfig`
+ drivers: `drivers/Makefile` two obj-conditional lines collapse to one — `obj-$(CONFIG_KSU) += bakasu/`
+ defconfig: `CONFIG_KSU_XXKSU=y` → `CONFIG_KSU=y` + `CONFIG_KSU_MANUAL_HOOK=y`; drop `KSU_LSM_SECURITY_HOOKS` & `KSU_HEURISTIC_IN_TREE_BUILD` (xxKSU-only symbols, silently discarded by `olddefconfig`)
+ ci: multibuild 4 variants → **2 variants** (`bakasu` NoMount off, `bakasu-nomount-droidspaces` NoMount on); DroidSpaces is the default defconfig, so it rides along in both variants
+ ci: `release.sh` zip guard `4` → `2` (**blocker bug** — with 2 variants the old guard would have made every release fail to publish), Root Driver note becomes BakaSU `KSU_VERSION=35229`
+ ci: Telegram notifications (`notify-release.sh` / `notify-failure.sh`) → "2 variants", variant labels + env `RES_BAKASU_NMD` aligned with the workflow (previously mismatched → the 2nd variant always showed as `skipped`)
+ ci: `.github/legacy/build.yml` `ln -sf resukisu drivers/kernelsu` block removed (BakaSU is in-tree, no symlink)
+ bakasu: sync upstream 4523 → **4529** (`main@d7260ca1`) — `KSU_VERSION` **35223 → 35229** (formula `30000 + rev-count + 700`)
+ bakasu: 3 kernel commits landed — rewrite `selinux_hide.c` (time side-channel fix, port tiann/KernelSU#3877), sucompat guard when ksud is absent (#597), `context_add_hash` sidtab (#623); 3 userspace commits (ksud cargo deps, manager translations) deliberately not synced
+ docs: skills `xxksu-*` → `bakasu-{integration,version-management,latest-check}`; AGENTS.md + README follow; add the **"manager rejects the kernel"** gotcha

> ⚠️ **Manager:** `KSU_VERSION=35229` must be covered by the manager APK's
> versionCode. The old manager `me.weishu.kernelsu` v3.3.0-70 (`32671`) sits far
> below that → it will be rejected with *"manager needs update"*. The BakaSU
> manager itself is nightly/WIP only (no GitHub Release). Details: `docs/issues/0008`.

## 2026-10-11 — Multibuild 4 Variants (xxKSU/BakaSU × NoMount) + Automatic Releases

+ ci: multibuild 4 variants per push (xxksu-nomount, xxksu, bakasu-nomount, bakasu) — separate sequential jobs (prepare → 4 builds → release)
+ ci: automatic release to `naidrahiqa/selene-releases` named `R##` (sequence via API); the same tag is used in the zip names and the release, shared across all variants
+ ci: Build Statistics per variant (duration + md5) in the step summary, release notes, and Telegram notifications; 1 variant failing = release skipped + per-job status notification
+ ci: kit enhancement — `config_overrides` input to toggle Kconfig per variant
+ bakasu: import BakaSU v4.2.0-rc3 (KSU_VERSION 35223) into `drivers/bakasu/`
+ bakasu: port hostsredirect (CONFIG_KSU_HOSTSREDIRECT) from xxKSU/FolkSU
+ bakasu: Kconfig choice ROOT_SOLUTION (KSU_XXKSU / KSU_BAKASU) in `drivers/Kconfig`
+ bakasu: conditional build via `drivers/Makefile` (obj-$(CONFIG_KSU_XXKSU) / obj-$(CONFIG_KSU_BAKASU))
+ scripts: `check-bakasu.sh` — upstream version check mirroring `check-xxksu.sh`
+ zip naming: `PawwwNunungggg-{variant}-{R##}-{sha7}-{YYYYMMDD}.zip`

## 2026-10-09 — FolkSU Integration & xxKSU Hosts Redirect

+ folksu: migrate root driver from ReSukiSU to FolkSU (LyraVoid/FolkSU@master, v0.1.0-pre6, KSU_VERSION 32742) in manual hook mode
+ xxksu: cherry-pick CONFIG_KSU_HOSTSREDIRECT — in-kernel systemless /system/etc/hosts redirection to /data/adb/hosts for bindhosts mode 3 / AdAway
+ folksu: add FolkSU release key and xxKSU manager key to multi-manager verification table
+ ci: update Telegram release notifications to provide FolkSU Manager APK, NoMount v20, and kernel zip download links
+ scripts: provide scripts/check-folksu.sh and update generate-ksu-notes.sh for FolkSU version management

## 2026-10-04 — ADIOS Hardening, ReSukiSU Sync & ZRAM Default

- mm/sched: revert schedutil rate limits and vm cache tweaks (vfs_cache_pressure, extra_free_kbytes) — caused lag in daily use, A/B verified
+ block: default zram disksize at boot to min(75% total RAM, 4GB) — 6GB unit gets 4GB, 4GB unit gets ~2.7GB; vendor fstab zramsize write now hits EBUSY and is ignored, kernel value wins
+ block: harden ADIOS against request loss — drain plug list when rd pool exhausted instead of requeue+break
+ block: fall back to priority queue when dl_group allocation fails during merge, no more orphaned requests
+ block: track in-flight ownership with rd->counted and add missing .requeue_request hook (fixes MMC requeue leak that stalls batch refill)
+ block: give each latency model its own aggregation buckets, reset under its own update_lock
+ block: clamp batch_limit, lat_target, and global_latency_window sysfs stores against truncation/overflow
+ resukisu: sync upstream to v4.2.0-rc3 (commit 4c5c8ce, KSU_VERSION 35202) — avtab removal length & xperms fix

## 2026-10-03 — Hardware KCAL, vm.swappiness 200, Dynamic Fsync & Boeffla WL Blocker

+ display: implement MediaTek hardware-accelerated KCAL color control (/sys/devices/platform/kcal_ctrl.0/kcal)
+ mm: allow vm.swappiness up to 200 for aggressive ZRAM swapping
+ power: pre-populate default blocked wakelocks (wlan_ipa, wlan_pno_wl, NETLINK) in Boeffla WL blocker
+ fs: implement Dynamic Fsync 2.0 (bypass fsync while screen on to eliminate I/O lag in MLBB/gaming)
+ power: add Boeffla generic wakelock blocker for MTK modem & Wi-Fi idle sleep drain
+ netfilter: enable xt_HL target (TTL/HL mangling support for tethering bypass)
+ tcp: enable TCP Westwood+ congestion control for unstable mobile connections
+ resukisu: sync upstream to v4.2.0-rc3 (commit 80c0e19, KSU_VERSION 35199)
+ drivers: expose display status via /proc/disp_state & enable DSI ESD check
Note: Hardware KCAL supports RGB gain via /sys/devices/platform/kcal_ctrl.0/kcal (compatible with Franco Kernel Manager). Recommended Zygisk module: Rezygisk/Brezygisk.

## 2026-09-27 — Fast Charge Bypass & Scheduler Tuning

+ mtk_charger: bypass thermal HAL limitation clamp (thermal_icl_ua = -1), boost charging to 10W+
- mtk_cooler_backlight: prevent thermal HAL from dimming or turning off LCD panel
+ block: switch default I/O elevator to mq-deadline for eMMC 5.1
+ net: set BBR as default TCP congestion control
+ net: enable QoS qdiscs (CAKE, FQ_CODEL, NETEM)
- ci: remove untested zip broadcast, streamline build notifications

## 2026-09-26 — Upstream lineage-24.0 Sync & Partition Safety

- anykernel: completely remove LK & DTBO flashing logic (strictly flash boot image only)
+ upstream: rebase to lineage-24.0 with CIP 4.19.325 sync
+ nomount: update to NoMount v20 with keyring-based redirection
+ power: enable USB Power Delivery & dual-charger support ala stock
+ camera: restore missing imx355 ultrawide sensor driver

## 2026-09-23 — Boot Stability, Panic Guards & Hardening

+ clk-mt6768: bounded loop for SPM ACK clock spins (fix MTCMOS boot hang)
+ scp: add bounded wait loop and release mutex on timeout (fix SCP IPI deadlock)
+ power/pmic/cmdq/leds: add NULL pointer checks and panic guards
+ arm64: implement clone3 syscall for Android 14-17 Bionic compatibility
+ defconfig: enable CONFIG_COMPAT=y for 32-bit apps and legacy vendor HALs
- dts: restore safe voltage/current limits in selene.dts to prevent brick risk

## 2026-09-19 — Initial Bringup

+ root: integrate ReSukiSU non-GKI manual hook mode
+ systemless: integrate NoMount path redirection
+ base: Linux 4.19.325 CIP LTS for MT6768 / MT6769 (Helio G88)
