![Kodi Logo](docs/resources/banner.png)

<p align="center">
  <strong>
    <a href="https://kodi.tv/">website</a>
    •
    <a href="https://kodi.wiki/view/Main_Page">docs</a>
    •
    <a href="https://forum.kodi.tv/">community</a>
    •
    <a href="https://kodi.tv/addons">add-ons</a>
  </strong>
</p>

<p align="center">
  <a href="LICENSE.md"><img alt="License" src="https://img.shields.io/badge/license-GPLv2-blue.svg?style=flat-square"></a>
  <a href="https://docs.kodi.tv/"><img alt="Documentation" src="https://img.shields.io/badge/code-documented-brightgreen.svg?style=flat-square"></a>
  <a href="https://github.com/xbmc/xbmc/pulls"><img alt="PRs Welcome" src="https://img.shields.io/badge/PRs-welcome-brightgreen.svg?style=flat-square"></a>
  <a href="#how-to-contribute"><img alt="Contributions Welcome" src="https://img.shields.io/badge/contributions-welcome-brightgreen.svg?style=flat-square"></a>
  <a href="http://jenkins.kodi.tv/"><img alt="Build" src="https://img.shields.io/badge/CI-jenkins-brightgreen.svg?style=flat-square"></a>
  <a href="https://github.com/xbmc/xbmc/commits/master"><img alt="Commits" src="https://img.shields.io/github/commits-since/xbmc/xbmc/latest.svg?style=flat-square"></a>
</p>

## About this fork

This is [isarrider/xbmc](https://github.com/isarrider/xbmc), a fork of [xbmc/xbmc](https://github.com/xbmc/xbmc). It follows upstream `master` and adds the changes below, which are not in upstream yet. This fork's `master` contains all of them, and the Android test builds are made from it. Each change also lives on its own branch, from which it is (or is meant to be) proposed upstream. Once upstream merges a change, its row is removed here, and all upstream PRs are listed in the PR history below.

Last synced with upstream `master` on 7 Dec 2026 (xbmc/xbmc [`801b94f7461`](https://github.com/xbmc/xbmc/commit/801b94f74618feffc07d94e042b3eedede90d4f9)).

| Change | Settings | Upstream |
|---|---|---|
| **Frame size graph in the Player Debug Info.** One dot per video frame with its size, a white line with the average bitrate over the last second, a grid with labels, and a legend line between `Player` and `VSyncOff`. Optionally colours I, P and B frames differently and shows their share of the visible frames in percent in the legend, parsed continuously while enabled so the history is already coloured when the overlay opens (branches [`OpenCode-Gemini4Neon-always-parse-frame-types`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-always-parse-frame-types), [`OpenCode-Gemini4Neon-frame-type-guard`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-frame-type-guard) and [`OpenCode-Gemini4Neon-frame-type-percent`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-frame-type-percent)). Optionally adds a pink line with the audio bitrate over the last second, aligned with the video frames, either over the frame dots or in its own strip below them. Off by default; while it is off, no frame or audio packet sizes are collected. While it is shown, it is updated at most four times a second, and only the rectangles of the graph that changed are redrawn and uploaded, with only the packets in the changed columns drawn again. The changed rectangles are uploaded with `glTexSubImage2D`; a full update allocates new texture storage as before. The graph alternates between two textures, so the GPU can still read the previous frame while the next one is uploaded; a rectangle missed on a texture is replayed when that texture is next used. Because an update usually changes only about 30 columns, at a 35% graph height on a 1080p GUI that is about 90 kB per update instead of 2.9 MB for the whole graph (branches [`OpenCode-texture-storage`](https://github.com/isarrider/xbmc/tree/OpenCode-texture-storage), [`OpenCode-upload-rect`](https://github.com/isarrider/xbmc/tree/OpenCode-upload-rect), [`OpenCode-Gemini4Neon-upload-rect-harden`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-upload-rect-harden), [`OpenCode-debug-graph-buffers`](https://github.com/isarrider/xbmc/tree/OpenCode-debug-graph-buffers), [`OpenCode-Gemini4Neon-lazy-graph-buffer`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-lazy-graph-buffer), [`OpenCode-Gemini4Neon-graph-scroll-shift`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-graph-scroll-shift), [`OpenCode-Gemini4Neon-cache-graph-stats`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-cache-graph-stats), [`OpenCode-Gemini4Neon-gles-texture-context-loss`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-gles-texture-context-loss), [`OpenCode-Gemini4Neon-gles-context-gen`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-gles-context-gen) and [`OpenCode-Gemini4Neon-debug-minor-cleanups`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-debug-minor-cleanups)). Handling of a lost EGL context in the GLES textures and the GPU timer was reverted (branch [`revert-context-loss`](https://github.com/isarrider/xbmc/tree/revert-context-loss)): Kodi on Android creates the EGL context once and only recreates the surface on resume. Reusing the texture storage for every full upload (branch [`OpenCode-texture-storage`](https://github.com/isarrider/xbmc/tree/OpenCode-texture-storage)) was reverted (branch [`revert-texture-reuse`](https://github.com/isarrider/xbmc/tree/revert-texture-reuse)): it applied to every texture in Kodi, and on tile-based GPUs such as PowerVR and Mali overwriting a texture still in use tends to stall, while new storage lets the driver keep the old one for the GPU. Its memory is freed when the Player Debug Info is closed. | Player debug → Frame size graph: on/off (default off), Scale logarithmic (default) or linear, Mode sweep (default) or scroll, Height 10–90 % (default 35), Frame types on/off (default off), Audio bitrate off (default), overlay or band. In the upstream PR: `video/playerdebugframegraph` in `advancedsettings.xml` | [#30498](https://github.com/xbmc/xbmc/pull/30498), branch [`video-frame-graph`](https://github.com/isarrider/xbmc/tree/video-frame-graph) |
| **Strongest second in the frame size graph.** The Frame sizes line also shows `1 s max`, the highest 1 s average bitrate among the packets in the graph (about the last 100 s on a 2992-pixel-wide screen at 30 fps), and a white bracket over the white line marks that second, with its rate above it (below the line if there is no room). This is what a network or disk has to deliver at the peak, which the average hides. When another second becomes the strongest, only the columns of the old and new marker are redrawn. | on with the frame size graph | fork only, branch [`debug-bitrate-max`](https://github.com/isarrider/xbmc/tree/debug-bitrate-max) |
| **CPU usage per thread in the Player Debug Info.** A `Threads:` line with the busiest threads of the last second in percent of one core, threads with the same name combined, e.g. `VideoPlayerVide x3 184%, ActiveAE 14%`. Entries under 1% are left out. The thread times come from `CCPUInfo::GetThreadCpuTimes()`, which Linux and Android implement by reading `/proc/self/task` with `openat()` and 1024-byte stack buffers (branches [`OpenCode-Gemini4Neon-fast-proc-task`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-fast-proc-task) and [`OpenCode-Gemini4Neon-proc-stat-buf-size`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-proc-stat-buf-size)); other platforms don't show the line. Off by default. Read once a second at whole seconds, only while the overlay is shown. | Player debug → CPU: Threads line on/off (default off), Number of threads 1–10 (default 5). In the upstream PR: `video/playerdebugcpu` in `advancedsettings.xml` | [#30573](https://github.com/xbmc/xbmc/pull/30573), branch [`debug-thread-cpu`](https://github.com/isarrider/xbmc/tree/debug-thread-cpu), uses the thread names from #30548 |
| **CPU usage per core in the Player Debug Info.** A `Cores:` line above `Threads:` with each core's usage and the total, and a graphic in the top right corner: one bar per core, or each core's usage over the last minute. On Android this is Kodi's own usage, elsewhere the whole system's. Sampled once a second while the overlay is shown, a third of a second after the `Threads:` line, so the two don't read `/proc` in the same frame; the graphic alternates between two small textures with its own pixel font (branch [`OpenCode-Gemini4Neon-double-buffer-small-graphs`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-double-buffer-small-graphs)), freed when the overlay is closed. | Player debug → CPU: Cores line on/off (default off), CPU graphic off (default), bars or history. In the upstream PR: `video/playerdebugcpu` in `advancedsettings.xml` | [#30596](https://github.com/xbmc/xbmc/pull/30596), branch [`debug-cpu-cores`](https://github.com/isarrider/xbmc/tree/debug-cpu-cores), needs #30573 |
| **System and Frames lines and frame time history in the Player Debug Info.** A `System:` line below `Cores:` with the CPU clock per cluster, Kodi's and the free memory and, on Android 11+, the thermal status and headroom. A `Frames:` line below it with the render thread's time per frame (average and maximum of the last second) against the frame budget of the current refresh rate and how busy that kept the render thread in percent, coloured green, amber or red; where the device allows it, also the GPU time per frame (`GL_EXT_disjoint_timer_query`, using 64-bit queries when available, branch [`OpenCode-Gemini4Neon-gpu-timer-context-loss`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-gpu-timer-context-loss)), Kodi's share of the GPU in percent and the Mali GPU clock. After the maximum, `n over (m in 10 s)` counts the frames that took longer than a refresh interval, in the last second and in the last 10 seconds (branch [`debug-frames-over`](https://github.com/isarrider/xbmc/tree/debug-frames-over)). A single slow frame can be a stray one; the count says how often the picture really stutters. Below it, shown together with the Frames line, the line `Overlay: x.x ms, max x.x (text max t.t (ran r.r, layout l.l), graphics y.y, max y.y: graph a.a (draw d.d, ran r.r, n rects, x kB), cpu b.b (draw d.d, ran r.r), frames c.c (draw d.d, ran r.r))` is the render thread's time per frame for the overlay itself, on average and in the slowest frame of the last second: in total, for the text (gathering the player info and uploading the laid out text), for the graphics together, and for each graphic on its own (frame size graph, CPU graphic, frame time graphic, each drawn and uploaded). For each graphic, `draw` is the part of its slowest frame spent drawing the pixels; the rest is mostly the texture upload, which shows whether the driver waits for the GPU. For the frame size graph, `n rects` is how many texture rectangles that frame uploaded: one or two for new packets, one wide rect per update across the two textures after a full redraw or change of scale, and `x kB` is how many bytes those rectangles contained (shown in MB above 1 MB). On a Fire TV Stick 4K Max, the graph's slowest frame spent about 10 ms on the upload; few small rects there mean the upload waits for the GPU, a single full-width rect means a full redraw or scale change, and `x kB` shows how much was actually uploaded. The graph alternates between two textures, so the GPU can keep reading the previous frame while the next one is uploaded (branch [`OpenCode-debug-graph-buffers`](https://github.com/isarrider/xbmc/tree/OpenCode-debug-graph-buffers)). `ran` is how long the render thread actually ran on a CPU during the text's slowest frame or while drawing a graphic (its thread CPU time); much less than the time that passed means the thread was waiting, e.g. paused for other threads or for the CPU clock to ramp up, rather than working. `layout` is the slowest time libass took to lay out the text in the last second, on its own thread, so it is not part of the frame times (branch [`debug-text-thread`](https://github.com/isarrider/xbmc/tree/debug-text-thread)). On a Fire TV Stick 4K Max in a 4K scene, the CPU graphic took up to 34.7 ms, far more than drawing it should take (branch [`debug-overlay-line`](https://github.com/isarrider/xbmc/tree/debug-overlay-line)). The drawing times showed that the CPU graphic's 14–17 ms were spent drawing, at four times the pixels of 1080p on the 4K GUI. Opaque areas of the CPU and frame time graphics are now filled without blending (branch [`debug-graphics-faster`](https://github.com/isarrider/xbmc/tree/debug-graphics-faster)), about 40% faster standalone. Drawing them at half size on the 4K GUI was tried as well and reverted: with a quarter of the pixels, the CPU graphic still took 14.5 ms on the Fire TV, so the time is not spent on the pixels, which led to the `ran` values. It shows how much of the frame time the debug view adds, and whether the slowest frames in `max` are its own. On a Fire TV Stick 4K Max at 24 Hz, the overlay took 40.7 of the slowest frame's 42.0 ms, because new text was laid out in the same frame as a graphic was redrawn. New text therefore waits for the next frame while a graphic is redrawn, for at most three frames, and the old text stays on screen meanwhile. In the same way, new packets in the frame size graph wait for the next frame while the CPU or frame time graphic is redrawn (branch [`debug-graphics-apart`](https://github.com/isarrider/xbmc/tree/debug-graphics-apart)). Anything the device doesn't let Kodi read is left out (see the probe results below). Optionally a graphic below the CPU graphic, in the same style and scale, with the last minute of frame times: average as a line with a fill, the slowest frame of each second as a light band with a red dot where it missed the budget, GPU time as a blue line, and the frame budget as a dashed line labelled in ms. The bar on the right shows the last second's GPU load in percent, or the render thread's where the GPU can't be timed. Frames are only timed while the Frames line or the graphic is shown. Sampled once a second, two thirds of a second after the `Threads:` line. Android only allows the thermal headroom to be read once every 10 s and returns nothing more often, so it is read every 10 s and the last value is shown in between. | Player debug → System and frames: System line, Frames line and Frame time graphic, each on/off (default off) | fork only, branches [`debug-system`](https://github.com/isarrider/xbmc/tree/debug-system), [`debug-overlay-cost`](https://github.com/isarrider/xbmc/tree/debug-overlay-cost) (overlay time) and [`debug-overlay-spread`](https://github.com/isarrider/xbmc/tree/debug-overlay-spread) (text apart from graphics), needs #30596 |
| **Cheaper text in the Player Debug Info.** Kodi gave libass every line again for each rendered frame, had it lay them out and uploaded the result as a new texture, even when nothing had changed; on the Pixel 8 Pro this took 5.8 of the overlay's 6.4 ms per frame. With this change, the whole overlay takes about 2.5–2.8 ms there. Now the text is only laid out when a line changed, and the last texture is drawn in between. On a Fire TV Stick 4K Max at a 4K GUI, the `ran` values then showed that laying out the text really takes the CPU up to 40 ms, a whole frame at 24 Hz, and that it caused the frames over budget. So the info is now gathered four times a second, in step with the frame size graph, instead of ten, and the text is laid out on a thread of its own (`DebugText`, shown in the `Threads:` line), which also copies the images. The render thread only uploads the finished text and draws the last text until then (branch [`debug-text-thread`](https://github.com/isarrider/xbmc/tree/debug-text-thread)); flushing and adding lines also runs on `DebugText` so the render thread never stalls on libass's lock (branch [`OpenCode-Gemini4Neon-debug-text-no-stall`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-debug-text-no-stall)), and glyph bitmaps are packed into a single contiguous pool while removing the duplicate 250 ms update check (branch [`OpenCode-Gemini4Neon-text-pool-and-graph-beat`](https://github.com/isarrider/xbmc/tree/OpenCode-Gemini4Neon-text-pool-and-graph-beat)). The `Overlay:` line shows the effect. | none, always on | fork only, branches [`debug-text-cache`](https://github.com/isarrider/xbmc/tree/debug-text-cache) and [`debug-text-thread`](https://github.com/isarrider/xbmc/tree/debug-text-thread) |
| **Player debug settings menu.** Everything above can be set in Settings → Services → Player debug, right after Caching, shown at the Expert settings level. It also sets which lines the Player Debug Info shows (`Lines`, always in the default order; a line whose feature is off stays hidden), the text size, a dark box behind each line and the text's corner, and the size and corner of the CPU and frame time graphics, which stay stacked; if text and graphics are set to the same corner, the graphics move to the other side. The frame size graph stays at the bottom. With the default settings the Player Debug Info looks as it does upstream. In this fork the `<playerdebug…>` blocks in `advancedsettings.xml` are no longer read. | Player debug → Display: Lines, Text size 50–200 % (default 100), Text background off (default) to 100 %, Text position (default top left), Graphics size 50–200 % (default 100), Graphics position (default top right) | fork only, branches [`debug-lines`](https://github.com/isarrider/xbmc/tree/debug-lines) and [`debug-settings`](https://github.com/isarrider/xbmc/tree/debug-settings) |
| **Two-finger gestures for the debug overlays.** In fullscreen video, a two-finger long press toggles the Player Debug Info and a two-finger swipe right the Player Process Info, so phones need no keymap file of their own. Both gestures were unused there; remotes and keyboards are unaffected. | – | fork only, branch [`debug-touch`](https://github.com/isarrider/xbmc/tree/debug-touch) |
| **GitHub Actions on Node 24.** Kodi's own workflows use the current major versions of their actions, and the deprecated `set-output` command is replaced. | – | [#30547](https://github.com/xbmc/xbmc/pull/30547), branch [`workflows-node24`](https://github.com/isarrider/xbmc/tree/workflows-node24) |
| **Threaded VC-1 decoding.** The internal FFmpeg 9.1 gets frame threading for the VC-1 and WMV3 decoders, so VC-1 without a hardware decoder uses several cores. `009-ffmpeg-all-vc1-frame-threading-pr26273.patch` is the series of [FFmpeg PR #26273](https://code.ffmpeg.org/FFmpeg/FFmpeg/pulls/26273) as of its commit `8a20a7c` (7 commits, unchanged), which replaced the fork's own patch from [isarrider/FFmpeg](https://github.com/isarrider/FFmpeg) after its upstream PR #26126 was closed in favour of #26273. `010-ffmpeg-all-vc1-frame-threading-follow-ups.patch` adds 6 follow-ups proposed in that PR's discussion, as on branch `test/vc1-26273-followups` of isarrider/FFmpeg (`a9422d83`): tighter progress margins, earlier thread setup for sliced pictures, progress per field of field-coded pictures, waiting for them before any concealment, the last line read by edge emulation, and back to reporting rows three behind, since the loop filter still changes a row's last line at a lag of two. Both apply on FFmpeg 9.1 with Kodi's patches 001–008. When the PR changes, 009 is replaced as a whole; 010 is dropped once the PR includes the follow-ups. | – | fork only, branch [`ffmpeg-vc1-pr26273`](https://github.com/isarrider/xbmc/tree/ffmpeg-vc1-pr26273); belongs upstream in FFmpeg |
| **Android test builds.** A manually started workflow builds signed APKs for `armeabi-v7a` or `arm64-v8a` from any branch (`master` by default), as package `org.xbmc.kodi.isarrider`, so they install next to the official Kodi. | – | fork only |
| **Own icon for the test builds.** The Kodi logo in orange on a dark background, upside down, so the test builds can be told apart from the official Kodi: as the app icon (also the themed and the Android 7 icons), on the banner that Fire TV and Android TV show on the home screen and in the recently used apps, and as the notification icon. Inside the app too: on the start screen, on the splash while Kodi loads (the wall of contributor names stays), in Estuary's home and login screens and its top bar, and in the middle of the "Kodi love" QR code. | – | fork only |
| **Probe for more debug lines (temporary).** At startup, Kodi writes to `kodi.log` which GPU load and clock files, CPU clocks, temperatures, Android thermal status and GPU timer query extensions this device lets it read. Every line starts with `DebugProbe:`. Used to decide which of them a future debug line could show. | – | fork only, branch [`debug-probe`](https://github.com/isarrider/xbmc/tree/debug-probe) |

### Upstream PR history

| PR | What | State |
|---|---|---|
| [#30132](https://github.com/xbmc/xbmc/pull/30132) | Kodi's own CPU usage on Android, in total and per core. Since Android 8 apps can't read `/proc/stat`, so the debug overlay showed `CPU: N/A`. | merged (master, Kodi 23) |
| [#30309](https://github.com/xbmc/xbmc/pull/30309) | Backport of #30132 to Kodi 22 "Piers" | merged (in 22.0 RC2) |
| [#30548](https://github.com/xbmc/xbmc/pull/30548) | Thread names on Android, and names longer than 15 characters cut instead of rejected | merged (master, Kodi 23) |
| [#30549](https://github.com/xbmc/xbmc/pull/30549) | Backport of #30548 to Kodi 22 "Piers" | merged |
| [#30498](https://github.com/xbmc/xbmc/pull/30498) | Frame size graph with audio line in the Player Debug Info | open |
| [#30547](https://github.com/xbmc/xbmc/pull/30547) | GitHub Actions on Node 24 | open |
| [#30573](https://github.com/xbmc/xbmc/pull/30573) | CPU usage per thread in the Player Debug Info | open |
| [#30596](https://github.com/xbmc/xbmc/pull/30596) | CPU usage per core in the Player Debug Info, graphic in the top right | open, needs #30573 |

### Debug probe results

What the probe found Kodi is allowed to read, as a base for further debug lines:

| Metric | Source | Pixel 8 Pro (Android 17, Tensor G3, Mali-G715) | Fire TV Stick 4K Max (Fire OS 7 / Android 9, MT8696, PowerVR GE9215) |
|---|---|---|---|
| GPU time per frame | `GL_EXT_disjoint_timer_query` | 🟢 supported | 🔴 not supported |
| GPU load % | Mali / Adreno / MediaTek sysfs files | 🔴 permission denied | 🔴 no such files |
| GPU clock | `/sys/class/misc/mali0/device/cur_freq` | 🟢 readable | 🔴 no such file |
| CPU clock per core | `cpuN/cpufreq/scaling_cur_freq` | 🟢 all 9 cores | 🟢 all 4 cores |
| CPU clock limit | `cpuN/cpufreq/scaling_max_freq` | 🟢 readable | 🔴 permission denied |
| Thermal status and headroom | Android thermal API | 🟢 available | 🔴 needs Android 11 |
| Temperatures per sensor | `/sys/class/thermal` | 🔴 permission denied | 🔴 permission denied |
| devfreq / platform devices | `/sys/class/devfreq`, `/sys/devices/platform` | 🔴 permission denied | 🔴 permission denied |
| Memory (Kodi and total) | `/proc/self/statm`, `/proc/meminfo` | 🟢 readable | 🟢 readable |

### Using the test builds

1. **Get an APK.** Run the "Android build" workflow under Actions (branch `master`, `armeabi-v7a` for 32-bit devices such as the Fire TV Stick 4K Max, `arm64-v8a` for 64-bit phones) and download the APK from the finished run. Downloads need a GitHub login and expire after 90 days.
2. **Install it.** The package is `org.xbmc.kodi.isarrider`, so it installs next to the official Kodi as a separate app, and newer test builds install over older ones and keep their settings. These builds are Kodi master (currently v23 alpha) plus the changes above; binary add-ons for v23 may be missing.
3. **Copy your settings from the official Kodi (optional).** In the official Kodi, add `special://home` as a source in the file manager and copy `userdata` and `addons` to `Download/kodi-backup/`. In the test build, add `special://home` the same way and copy both folders back into it. Then stop the test build with Android Settings → Apps → Force stop instead of exiting Kodi, because Kodi saves its settings on exit and would overwrite the copied ones. The Backup add-on by robweber does the same in fewer steps.
4. **Turn the features on.** In Settings, switch the settings level to Expert (the cog at the bottom left of the settings screens), then open Services → Player debug, right after Caching. Everything is off by default:

| Group | Setting | Default |
|---|---|---|
| Display | Lines: Audio, Video, Player, Frame sizes, Cores, System, Frames, Threads, VSync, Content geometry | all |
| Display | Text size | 100 % |
| Display | Text background (dark box behind each line) | off |
| Display | Text position | top left |
| Display | Graphics size (CPU and frame time graphics) | 100 % |
| Display | Graphics position | top right |
| CPU | Threads line / Number of threads | off / 5 |
| CPU | Cores line | off |
| CPU | CPU graphic: off, bars, history | off |
| System and frames | System line / Frames line / Frame time graphic | off |
| Frame size graph | Frame size graph | off |
| Frame size graph | Scale: logarithmic, linear / Mode: sweep, scroll | logarithmic / sweep |
| Frame size graph | Height | 35 % |
| Frame size graph | Frame types (colour I, P and B frames) | off |
| Frame size graph | Audio bitrate: off, overlay, band | off |

   Changes apply the next time the Player Debug Info is opened, also during playback.

5. **Show the Player Debug Info** during playback:
   - **Phone or tablet:** two-finger long press on the video, the same again to close it. A two-finger swipe right opens the Player Process Info. Both are built into this fork's touch keymap, so no keymap file is needed.
   - **Keyboard:** `Ctrl+Shift+O`.
   - **Remote, e.g. Fire TV:** the touch gestures don't apply; map `PlayerDebug` to a button with a keymap in `userdata/keymaps/`.

To see the exact difference against upstream: [compare xbmc:master...isarrider:master](https://github.com/xbmc/xbmc/compare/master...isarrider:xbmc:master).

<a href="https://play.google.com/store/apps/details?id=org.xbmc.kodi" target="_blank">
  <img src="https://play.google.com/intl/en_us/badges/images/generic/en-play-badge.png" height="80"/>
</a>

<h1 align="center">
  Welcome to Kodi Home Theater Software!
</h1>

Kodi is an award-winning **free and open source** software media player and entertainment hub for digital media. Available as a native application for **Android, Linux, BSD, macOS, iOS, tvOS and Windows operating systems**, Kodi runs on most common processor architectures.

Created in 2003 by a group of like minded programmers, Kodi is a non-profit project run by the XBMC Foundation and developed by volunteers located around the world. More than 500 software developers have contributed to Kodi to date, and 100-plus translators have worked to expand its reach, making it available in more than 70 languages.

While Kodi functions very well as a standard media player application for your computer, it has been designed to be the perfect companion for your HTPC. With its **beautiful interface and powerful skinning engine**, Kodi feels very natural to use from the couch with a remote control and is the ideal solution for your home theater.

## Give your media the love it deserves
Kodi can be used to play almost all popular audio and video formats around. It was designed for network playback, so you can stream your multimedia from anywhere in the house or directly from the internet using practically any protocol available.

Point Kodi to your media and watch it **scan and automagically create a personalized library** complete with box covers, descriptions, and fanart. There are playlist and slideshow functions, a weather forecast feature and many audio visualizations. Once installed, your computer or HTPC will become a fully functional multimedia jukebox.

<p align="center">
  <img src="docs/resources/kodi.gif" alt="Kodi">
</p>

## Getting Started
Kodi's developers work hard to make it support a large range of devices and operating systems. We provide final as well as development builds. To get started, head over to the **[downloads section](https://kodi.tv/download)** and simply select the platform that you want to install it on. A **[quick start guide](https://kodi.wiki/view/quick_start_guide)** to help you get acquainted with Kodi is available in our wiki.

## How to Contribute
Kodi is created by users for users and **we welcome every contribution**. There are no highly paid developers or poorly paid support personnel on the phones ready to take your call. There are only users who have seen a problem and done their best to fix it. This means Kodi will always need the contributions of users like you. How can you get involved?

* **Coding:** Developers can help Kodi by **[fixing a bug](https://github.com/xbmc/xbmc/issues)**, adding new features, making our technology smaller and faster and making development easier for others. Kodi's codebase consists mainly of C++ with small parts written in a variety of coding languages. Our add-ons mainly consist of python and XML. For more information, please have a look at our **[contributing guide](docs/CONTRIBUTING.md)**.
* **Helping users:** Our support process relies on enthusiastic contributors like you to help others get the most out of Kodi. The #1 priority is always answering questions in our **[support forums](https://forum.kodi.tv/)**. Everyday new people discover Kodi, and everyday they are virtually guaranteed to have questions.
* **Localization:** Translate **[Kodi](https://kodi.weblate.cloud/projects/kodi-core/kodi-main/)**, **[add-ons, skins etc.](https://kodi.weblate.cloud/)** into your native language.
* **Add-ons:** **[Add-ons](https://kodi.tv/addons)** are what make Kodi the most extensible and customizable entertainment hub available. **[Get started building an add-on](https://kodi.tv/create-an-addon)**.
* **Documentation:** Kodi's **[wiki pages](https://kodi.wiki/)** are the hub for information about Kodi and surrounding ecosystem. Help make our documentation better by writing new content or correcting existing material.

**Not enough free time?** No problem! There are other ways to help Kodi.

* **Spread the word:** Share Kodi with the world! Tell your friends and family about how Kodi creates an amazing entertainment experience. Stay up to date on the latest stories about Kodi reading our **[news](https://kodi.tv/blog)** section, follow us on **[Twitter](https://twitter.com/koditv)** and **[Facebook](https://www.facebook.com/XBMC/)**, or **star Kodi's repo** if you want to follow development.
* **Donate:** We are always happy to receive a **[donation](https://kodi.tv/contribute/donate)**. Donations are typically used for travel to attend conferences, any necessary paperwork and legal fees, and the yearly XBMC Foundation Developers Conference, where a great deal of coding and planning for the following year occurs. Donations may also be used to purchase necessary hardware and licenses for developers, along with t-shirts, stickers, and other accessories for conferences.
* **Buy Kodi merchandise:** Purchasing Kodi gear helps just as much as a donation, and you get something in return! Checkout our **[store](https://kodi.tv/store)** for Kodi branded gear. We regularly add new products so check back often.

## Building
Kodi uses CMake as its building system but instructions are highly dependent on your operating system and target platform. Fortunately **[we've got you covered](docs/README.md)**.

## Acknowledgements
Kodi couldn't exist without

* All the **[contributors](https://github.com/xbmc/xbmc/graphs/contributors)**. Big or small a change, it does make a difference.
* All the developers that write the fantastic **software and libraries** that Kodi uses. We stand on the shoulders of giants.
* Our **[fantastic community](https://forum.kodi.tv/)** for the never ending support, inspiration, feedback, and for keeping us on our toes when we screw up!
* **[Our sponsors](https://kodi.tv/sponsors)**. Without them, keeping a huge project like this alive would be next to impossible.
* **[BrowserStack](https://www.browserstack.com)**. This project is tested with BrowserStack.

## License
Kodi is **[GPLv2 licensed](LICENSE.md)**. You may use, distribute and copy it under the license terms.

<a href="https://github.com/xbmc/xbmc/graphs/contributors"><img src="https://forthebadge.com/images/badges/built-by-developers.svg" height="25"></a>
<a href="https://github.com/xbmc/xbmc"><img src="https://forthebadge.com/images/badges/certified-cousin-terio.svg" height="25"></a>
<a href="https://github.com/xbmc/xbmc"><img src="https://forthebadge.com/images/badges/approved-by-george-costanza.svg" height="25"></a>
<a href="https://kodi.tv/download"><img src="https://forthebadge.com/images/badges/check-it-out.svg" height="25"></a>
<a href="https://github.com/xbmc/xbmc"><img src="https://forthebadge.com/images/badges/winter-is-coming.svg" height="25"></a>
