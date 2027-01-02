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

This is [isarrider/xbmc](https://github.com/isarrider/xbmc), a fork of [xbmc/xbmc](https://github.com/xbmc/xbmc). It follows upstream `master` and adds the changes below. The Android test builds are made from this fork's `master`, which contains all of them.

Last synced with upstream `master` on 1 Jan 2027 (xbmc/xbmc [`60d0381eab`](https://github.com/xbmc/xbmc/commit/60d0381eab)).

### What is different from the official version

| Change | In short | Lines added | State |
|---|---|--:|---|
| **Player Debug Info** | **Everything about playback on one screen**, branch [`player-debug`](https://github.com/isarrider/xbmc/tree/player-debug) | | **Stays in this fork.** [#31777](https://github.com/xbmc/xbmc/pull/31777) was opened for its review comments |
| [Verdict, audio output and network graphic](#verdict-audio-output-and-network-graphic) | Says in one line what is wrong with playback, and shows the buffers | 2,085 | in #31777 |
| [Frame size graph](#frame-size-graph) | Size of every video frame, with the bitrate | 2,117 | in #31777 |
| [Strongest second](#strongest-second) | Marks the highest bitrate in the graph | 127 | in #31777 |
| [Network, cadence, decoder and HDR](#network-cadence-decoder-and-hdr) | More lines, an A/V sync graphic and events in the graphs | 1,615 | in #31777 |
| [System and frame times](#system-and-frame-times) | How long each frame took, clocks, memory and heat | 1,530 | in #31777 |
| [CPU usage per core](#cpu-usage-per-core) | A line, and a graphic with the clock speeds and the memory | 882 | in #31777 |
| [CPU usage per thread](#cpu-usage-per-thread) | The busiest threads, as a line and a graphic | 515 | in #31777 |
| [Recording to a file](#recording-to-a-file) | Every frame as a row in a CSV file, and a self-check of the overlay | 1,058 | in #31777 |
| [Settings menu](#settings-menu) | Lines, layout and graphics can be chosen, lines shown as graphics are hidden | 1,460 | in #31777 |
| [Cheaper text](#cheaper-text) | The overlay itself causes fewer slow frames | 437 | in #31777 |
| [Two-finger gestures](#two-finger-gestures) | Opens the overlays on phones | 2 | in #31777 |
| [Fixes from a review](#fixes-from-a-review) | Memory, playlists and timing, and the findings of three AI reviews | 616 | in #31777 |
| **Playback** | | | |
| [Dolby Vision profile 7](#dolby-vision-profile-7) | No more black screen with UHD Blu-ray remuxes on the Fire TV Stick 4K Max | 15 | Fork only. Works, in HDR10 |
| [Threaded VC-1 decoding](#threaded-vc-1-decoding) | VC-1 without a hardware decoder uses several cores | 1,432 | Belongs in FFmpeg, see [FFmpeg #26273](https://code.ffmpeg.org/FFmpeg/FFmpeg/pulls/26273) |
| **Other fixes** | | | |
| [Crash with list settings](#crash-with-list-settings) | A remote app that changes a list setting can't crash Kodi | 60 | Submitted as a PR of its own |
| [Log for a black screen](#log-for-a-black-screen) | `kodi.log` tells what happened to the display, without debug logging | 95 | Fork only |
| **Fork** | | | |
| [Android test builds](#android-test-builds) | Builds and tags APKs on GitHub | 286 | Stays in this fork |
| [Own icon](#own-icon) | Tells the test builds apart from the official Kodi | 14 | Stays in this fork |
| This README and the rest | Also the workflows that archive branches and read pull requests | 553 | Stays in this fork |
| **Total** | 151 lines removed, 130 files changed | **14,899** | |

`Lines added` counts code, comments and empty lines. Lines that serve several changes are counted once: all settings and texts with the settings menu, and the drawing thread and the canvas with the frame size graph.

By default, all lines of the Player Debug Info except Renderer are shown, and the graphics and the recording are off. How to turn them on is described in [Using the test builds](#using-the-test-builds).

`player-debug` replaces about 90 small branches, which are kept as [tags](https://github.com/isarrider/xbmc/tags) named `archive/<branch>`. Changes to the feature go to this branch first and are merged into `master` from there.

#### Verdict, audio output and network graphic

**`Verdict:`** is the last line. It says `OK` or names up to two problems, so the other lines are only needed to look closer. Red means that playback suffers now, orange that it may. It is judged once a second, mostly over the last 10 seconds:

| Problem | Orange | Red |
|---|---|---|
| Source | – | no data for over 2 s, or playback stopped to buffer |
| Network speed | below 1.5 times the file's average | below the file's average |
| Software decoder | needs 70 % of the time per picture | needs 90 % |
| Late frames in 10 s | – | from 3 |
| Free memory | below 5 % of the total, at most 0.5 GB | – |

- It also reports pictures dropped by a slow decoder, a refresh rate that doesn't match, pictures shown too long or too short, repeated audio corrections (a steady drift or single jumps) and a hot device.
- For 5 s after the start, a seek or a refresh rate switch it says `checking` and only judges the source.
- After a problem, the line goes on with the last one, e.g. `OK · 2 min ago: Kodi drew 3 frames too late in 10 s`, so nothing is missed. It starts over with the next video.
- **Alarm mode** shows nothing while playback is fine. With a problem, the verdict appears, and those of the chosen lines that show more about it. There are no graphics then. For the first 3 s after opening, the verdict is always shown.
- **Highlight problem lines** gives the line that shows more about the problem the same colour, also while the verdict is hidden.

**`Audio out:`** shows what goes to the audio device:

- Passthrough: `passthrough E-AC-3, 48 kHz · delay 180 ms`, also when Kodi packs it for the receiver (the "IEC packer" devices)
- Decoded: `PCM 5.1 float, 48 kHz · from ff-eac3, 6 channels · delay 210 ms`, also with `resampled from` or `encoded to AC-3`
- The delay is the time until audio handed over now is heard.

**The network graphic** shows how fast the file was delivered over the last minutes:

- The curve is the speed of the source: green from twice the file's average bitrate, orange below that, red below the average (the dashed line). It falls before the cache does.
- At the right of the heading, e.g. `19 of 85 Mb/s`, is the file's average and the speed the source can deliver. It isn't the current traffic, because Kodi only reads in short bursts while the cache is full.
- HTTP, WebDAV and FTP servers keep sending while Kodi pauses, so their speed is only measured once Kodi waits for data again. Until then the last value stays, and after a minute the average since the file was opened.
- The bar shows how many times faster the source is than the file needs, e.g. `x3.4`. It is full at 4 times and has the colours of the curve.
- The dot with a number marks the slowest second of the time shown, in Mb/s.
- Without the buffer graphic, it also shows how full the cache is: as a blue area, and in the heading, e.g. `Cache 99%  71.69 MB`.
- It is only shown for files read through the cache.

**The buffer graphic** shows what runs dry before playback stutters. It has all values of the lines `Audio:`, `Video:` and `Player:`:

- **Ready pictures:** the fewest decoded pictures that waited for their time in each second. Orange is one, red is none, then the next picture comes too late.
- **Fill level:** how full the player's queues of the video (blue) and audio (pink) and the file cache (orange) are, with their seconds at the right. The cache runs dry first, then the queues, then playback stops.
- **The heading** has the difference of the audio's and video's time stamps, and the dropped and skipped pictures since the start.
- **`video`:** the queue, the bitrate, the frame rate, and after how many pictures the time stamps repeat (`pc`). **`audio`:** the queue, the bitrate and, if the audio is resampled, its rate. **`cache`:** how full the file cache is in percent and MB, and how far into the file it reaches.
- **No value twice:** the cache is only in this graphic while both are on, and the frame rate is left out while the picture graphic shows it. `a/v` always stays: it compares the time stamps of audio and video, while the `A/V` of the sync graphic is how far the audio is off the player's clock. The recording always has them.

#### Frame size graph

- One dot per video frame, a white line with the average bitrate over the last second, and a grid with labels.
- **Frame types:** I, P and B frames in different colours, with their share in percent.
- **Audio bitrate:** a pink line over the dots or in its own strip below.
- **Height:** 5–90 %, or `Fit below the text`, which fills the space below the lowest line.
- After a seek, the graph starts again from its left edge.
- For interlaced video shown at the field rate, the bitrate comes from the time stamps. Before, it was twice as high as it should be (57 instead of 30 Mb/s at 1080i50).

How it stays cheap:

- It is updated at most four times a second, and only the changed columns are drawn and uploaded: about 90 kB instead of 2.9 MB per update on a 1080p GUI.
- The drawing happens on a thread of its own (`DebugDraw`). A change of scale is uploaded in steps, not as 26 MB in one frame.
- It alternates between two textures, so the GPU can still read one while the other is updated.
- While it is off, no packet sizes are collected. While it is on, they are also collected with the overlay closed, so the graph is filled when it opens. Its memory is freed when the overlay is closed.

Tried and taken back: handling a lost EGL context (Kodi on Android creates it only once), and reusing the texture storage for every full upload (it affected every texture in Kodi and can stall PowerVR and Mali GPUs).

#### Strongest second

The Frame sizes line shows `1 s max`, the highest bitrate over one second in the graph, and a white bracket marks that second. This is what the network or disk has to deliver at the peak, which the average hides. The graph holds about the last 100 s on a 2992-pixel-wide screen at 30 fps.

#### Network, cadence, decoder and HDR

| Line | Example | What it shows |
|---|---|---|
| `Network:` | `212 Mb/s, lowest 148 in 60 s · file needs 26.3 Mb/s · reading 12% of the time` | How fast the source, e.g. an SMB or NFS share, can deliver the file. Only the time spent waiting for it counts, so this also works while the cache is full. Missing for files played without the cache, such as local ones by default. |
| `Player:` | `last seek 1.8 s` | Time until audio and video were in sync again after a seek |
| `Frames:` | `late N (x/min)` | Frames that came over 1.5 refresh intervals after the one before. These are the ones you see as a stutter. |
| `Cadence:` | `23.976 fps on 59.940 Hz · 3:2, refresh not matched · off-pattern 4 in 10 s` | How many refreshes each picture should stay, whether the refresh rate matches within 0.05 %, and how many pictures didn't keep to the pattern |
| `Decoder:` | `ff-vc1 (sw, 6 threads) · waits 0.2 ms/frame, max 0.3 of 41.7 · dropped 0` | How long the player waited for the decoder. This isn't the decoding time: a wait near the frame duration means that the decoder can't keep up. |
| `HDR:` | `Dolby Vision P8.1 L6, HDR10 base · MaxCLL 1000 / MaxFALL 400 nits` | The format, the light levels and the mastering display. A second line shows which formats the display reports, e.g. `display reports: HDR10, HLG`. |

- **What the TV really shows** can't be told: some devices play Dolby Vision with the normal decoder and some TVs don't report it, so only the TV's own display is certain. The `Decoder:` line shows the decoder that Kodi uses. Android's Dolby Vision decoders are `amc-dvhe`, `amc-dvh1` and `amc-dav1`.
- **A/V sync graphic:** how far the audio was ahead or behind, with the limit from which Kodi corrects it. A steady slope means that the clocks drift apart, a jump next to an event points to that event. The bar shows how much of that limit is used: green up to half of it, orange up to the limit, red above. Without a limit, e.g. when audio is resampled, there is no bar.
- **The picture graphic** shows for how many refreshes the pictures stayed on screen, with all values of the `Cadence:` line. Above is the longest one of each second, below each of the last ones. Green ones fit the pattern, e.g. 3 and 2 in turn for 24 fps on 60 Hz, red ones stayed too long or too short. The lower plot moves once a second, by all pictures of that second.
- **VSync, below the A/V sync curve:** how the pictures meet the TV's refreshes, in ms. The value itself doesn't matter, as Kodi evens it out, but jumps do, so they are orange. It only exists if the refresh rate fits the frame rate, e.g. 24 Hz for 24 fps. `lat.` is the time in ms until a picture is on screen. With **Sync playback to display**, a line below shows the measured refresh rate, the missed refreshes and the clock's speed.
- **Events in the graphs:** seeks (white), dialogs (yellow), refresh rate changes (cyan) and buffering (red). Running dry within 5 s of caching isn't marked, since Kodi often does that after a start or seek.
- **Lines at the bottom:** chosen lines are shown at the other edge, on the same side. The frame size graph ends above them.
- Late frames aren't counted for two seconds after a refresh rate switch.

#### System and frame times

- **`System:`** has the CPU clock per cluster, Kodi's and the free memory and, on Android 11 and later, the thermal status and headroom. The headroom is read every 10 s, as Android allows no more.
- **`Frames:`** has the average and slowest frame of the last second against the time available per frame, the render thread's CPU time, and `n over (m in 10 s)`, the frames that took too long. Where the device allows it, also the GPU time, Kodi's share of the GPU and the Mali GPU clock.
- **`Overlay:`** is what the overlay itself adds to the frame times, split into text and each graphic.
- **`Background:`** is what the overlay's own threads did. This costs no frames.
- **The frame time graphic** shows how long Kodi worked on a frame: the average as a line, the most work of each second as a band, a red dot in a second with too much work or late frames, and the GPU time in blue. Its heading, e.g. `max 24 ms` and `late 5`, is the most work for one frame and the number of late frames of the time shown. Waiting for a free buffer isn't counted where the CPU time is known, i.e. on all systems but Windows, as it turned the graphic red although nothing came late. The `Frames:` line and the recording still have the whole time.

What a device doesn't let Kodi read is left out, see [Debug probe results](#debug-probe-results).

#### CPU usage per core

- The `Cores:` line has each core's usage and the total. On Android this is Kodi's own usage, elsewhere the whole system's.
- **The graphic** shows bars, or each core over the last minutes. It reads the clock and the memory itself, so the `System:` line can be off.
- **Bars:** a dashed line marks the average of all cores, and a white mark each core's clock.
- **History:** each core has a dashed line at its own average in its colour. The total's bar is made of one piece per core in that core's colour.
- **Clock speed:** white, with the current value in GHz at each core. The top is the core's highest clock, or the highest one seen so far where Kodi can't read it. Cores that share a clock show the same one.
- **Late frames:** the history has a red mark in each second in which Kodi drew a frame too late, so load, clock and memory can be compared with the stutter.
- **Memory:** in GB, purple is Kodi's, grey is everything else, and the rest is free. The history shows it over time. The free memory turns orange below 10 % of the total (at most 1 GB), and red below 5 % (at most 0.5 GB). Below about 0.1 GB, a value is in MB, e.g. `82M`. The memory can be switched off.
- **Temperature:** the history has a strip with Android's thermal status in the colours of the `System:` line. It needs Android 11, so the Fire TV Stick 4K Max doesn't show it.
- Clock and memory need Linux or Android.

#### CPU usage per thread

The `Threads:` line has the busiest threads of the last second in percent of one core, e.g. `VideoPlayerVide x3 184%, ActiveAE 14%`. Threads with the same name are combined, and those under 1 % are left out. It works on Linux and Android, which read `/proc/self/task`. The number of threads can be set from 1 to 10.

**The thread graphic** shows the three threads that were busiest over the time shown, with their usage now at the right. The next ones are below as text, up to the number that is set. 100 % is one core. Threads with the same name are one curve, also when their number changes.

#### Recording to a file

While the Player Debug Info is shown, every rendered frame is written to a CSV file, to find the cause of slow frames afterwards.

- **Where:** next to the video as `<video file>.playerdebug-<date>_<time>.csv`, also on SMB and NFS shares. Where that isn't possible, also because the share is full, and for FTP and WebDAV, in `special://temp/`. Each video of a playlist gets its own file, also when it is repeated. `kodi.log` and the settings menu say where.
- **When:** once a minute, when the overlay is closed and when playback stops. At most the last minute is lost in a crash. A slow share can't freeze Kodi. If a write fails, a line in the file says that rows are missing.
- **Header:** device, Kodi version, screen, the video's name, decoder and settings. A setting changed during playback gets its own line.
- **One row per frame:** the time of each phase, e.g. presenting (`swap_ms`), the GUI (`gui_ms`), the video (`video_ms`), subtitles (`subs_ms`), the overlay (`overlay_ms`) and between frames (`process_ms`, `framemove_ms`, `begin_render_ms`), the CPU time (`ran_ms`), and the player's view, e.g. new, late and skipped pictures.
- **One `S` row per second:** the cache, the read rate, the open window and dialogs, and the values of the lines, also of hidden ones.
- **`# summary` lines at the end:** length, late frames, dropped pictures, bitrates, audio corrections, the slowest network speed, the lowest cache level, seeks, and how long the verdict was OK. What happens while the overlay is closed is left out. The same lines go to `kodi.log`.
- `late_frames` is the number of late frames in a row, not a total.

**The self-check** runs once a second of a recording, from 6 s after the overlay opened. It compares what is really on the screen with the settings, so a test needs only the log. Its lines are in `kodi.log` and in the CSV file, and start with `self-check:`.

| It checks | It writes, e.g. |
|---|---|
| Which graphics are shown, how large, and how much time they cover | `graphics: cores 692x200 frames 692x188, no data or room for: network (960 px free), 480 s shown of 480 s chosen, 1 px/s` |
| A line that should be hidden by its graphic, or is missing | `FAILED: line cores is shown, but should be hidden` |
| Alarm mode without a problem shows nothing, and with one shows its lines | `FAILED: text in alarm mode without a problem` |
| A graphic leaves the screen or lies on the text | `FAILED: graphic cores and the text overlap` |
| A graphic wasn't drawn again for 5 s, e.g. after a pause | `FAILED: graphic sync stands still` |
| A thread has two curves | `FAILED: thread ActiveAE is listed twice` |

- A failure is written when it lasts for two checks, and only once. The summary says for how long: `summary: self-check of 412s, 1 failed, line cores is missing for 5s`.
- A graphic without data is no failure, e.g. the network graphic for a source that isn't read through the file cache.
- It can't tell whether the text is easy to read, and doesn't check the frame size graph.

What the recordings on the Fire TV Stick 4K Max with a 4K GUI have shown so far:

| Finding | What changed |
|---|---|
| Slow frames came from the refresh rate, not from 1080p: at 50 and 60 Hz there are only 17–20 ms per frame. Display, GPU and decoder were fine. | Graphics are drawn on the `DebugDraw` thread, text is prepared on `DebugText` |
| Late frames per minute fell from 24.6 to 2.1 at 50 Hz, and from 40.1 to 8.2 at 59.94 Hz | – |
| The first second after opening the overlay had frames of over 100 ms | Textures are filled in steps of about 4 ms per frame and in tiles of 480 columns |
| 62 minutes of 4K at 24 Hz had no late frame | – |
| Tiles of 240 columns weren't faster | Back to 480 |
| The driver waits for a free buffer either while presenting or at the start of the next frame, so the frame times jump although the work stays the same | The Frames line also shows the CPU time, and the colours, `over` and the frame time graphic go by it |
| Reading the threads and the system values took 4–5 ms | Read on the `DebugDraw` thread |

#### Settings menu

Settings → Services → Player debug, at the Expert level. It has the lines, presets, text size and background, positions, graphics and the recording. All of them are listed in [Using the test builds](#using-the-test-builds). If text and graphics are set to the same corner, the graphics move to the other side.

**Verdict only for problems** hides the `Verdict:` line while everything is fine. It is off by default, because otherwise "all fine" and "not checked yet" look the same.

**The graphics' width** follows from two settings: pixels per second × time shown. They are pixels of the screen, so with a menu in 4K, 1 pixel and 8 minutes are 480 of 3840 pixels. The graphics are at most a third of the screen wide and show less time otherwise. Their text also needs some width, 420 pixels in 4K or 210 in 1080p at the graphics size 100 %. If the time chosen needs less, they show more: with 1 pixel in 4K, the options 1, 2 and 4 minutes all show 7. More pixels per second make the short times useful. Otherwise, the graphics size only changes the text and the height.

**Hide lines shown as graphics** keeps the text short:

| Line | Hidden while this is on screen |
|---|---|
| `Cores:` | the CPU graphic |
| `System:` | the CPU graphic with the memory. With bars only while the device is not warm, as they have no temperature |
| `Frames:` | the frame time graphic |
| `Network:` | the network graphic |
| `VSync:` | the A/V sync graphic. The line comes back for 10 s when refreshes were missed |
| `Audio:` | the buffer graphic and the A/V sync graphic, which has the corrections |
| `Video:` and `Player:` | the buffer graphic |
| `Cadence:` | the picture graphic |
| `Threads:` | the thread graphic |

- `System:`, `Frames:`, `Network:`, `Audio:`, `Player:` and `Cadence:` come back while they are about a playback problem, in red or orange if problem lines are highlighted. `Cores:` stays hidden, as the verdict has no problem that points to it.
- If a graphic is missing, e.g. the network graphic for local files or without room for it, its line is shown.
- The graphics leave out some details, e.g. the time available per frame in numbers for each second, the thermal headroom and the GPU's clock. They are in the recording, or on screen with this setting off.

#### Cheaper text

Kodi had libass lay out the whole text for every frame, even when nothing had changed. This took 5.8 of the overlay's 6.4 ms per frame on the Pixel 8 Pro, and up to 40 ms on the Fire TV Stick 4K Max.

- The text is now only laid out when a line changed, four times a second at most, on a thread of its own (`DebugText`). The last text stays on screen until then.
- The render thread only uploads the result, into textures that are used in turn. The whole overlay takes about 2.5–2.8 ms on the Pixel 8 Pro now.
- New text waits for the next frame while a graphic is updated, so both don't fall into the same one.
- Tried and taken back: spreading the upload over several frames. Each piece costs several ms on the Fire TV, whatever its size.

#### Two-finger gestures

In fullscreen video, a long press with two fingers opens and closes the Player Debug Info, and a swipe right with two fingers the Player Process Info. Both gestures were unused there. Remotes and keyboards aren't affected. On iPhones, iPads and Windows, the long press doesn't work, because Kodi doesn't get the second finger there.

#### Fixes from a review

- The overlay's memory (about 35 MB with the graph at a 4K GUI) is freed when the next video of a playlist closes it.
- Changed text settings apply when the overlay is opened again.
- Seeks that the player skips no longer restart the graph or the verdict, and two quick seeks leave no old dots.
- Everything sampled once a second now really is. Before, 10 s could take up to 11.2 s.
- Closing the overlay waits for the Threads line's reading, and the recorder no longer reads the played item while it is replaced.

From CodeRabbit's review of [#31777](https://github.com/xbmc/xbmc/pull/31777), 24 of its 27 points:

- The settings show the last recording. Kodi dropped this row before.
- Passthrough through an "IEC packer" device no longer shows as PCM, and the HDR line no longer guesses what goes to the display.
- A recording loses no rows if a share takes only a part of a write (879 of 1,000 in a test).
- The audio line in the frame size graph has no gaps with long audio packets such as FLAC, and the graph stays when its settings change while paused.
- The network line starts anew when the overlay is shown again, and the verdict counts several audio corrections within a second.
- Setting a preset and a line at the same moment from two places can't freeze Kodi.
- Smaller ones for 3D videos, EDL cuts, a cache on disk, macOS, X11, old Direct3D and graphics without enough room.

From `kodi-review`'s review of the same PR, with 60 findings:

- The path of the last recording and the preset are set on Kodi's main thread. Otherwise Kodi could crash with the settings window open.
- `No data from the source` only appears when the source really is asked. Before, it could also appear while the cache only waited.
- The lowest cache level in the summary leaves out the end of the file, where the cache always runs empty.
- The frame size graph no longer joins packets from before and after a jump, or from before it was switched off.
- The sync error has fractions of a millisecond, so slow drifts are measured correctly.
- After opening, no line starts with old values. Each second in the frame time graphic is judged by its own refresh rate.
- Another text position chosen while the overlay is open applies the next time it opens. Before, the lines were turned upside down.
- Many texts, comments and includes.

From CodeRabbit's look at those fixes: recordings of repeated videos are kept apart, live streams that have to buffer get no seek mark, and settings changed while the overlay was closed are noted in the recording.

From a third review and CodeRabbit's next look:

- The usage per core is read on the overlay's own thread, so the render thread no longer opens a file per Kodi thread once a second.
- A chapter seek that fails leaves no seek mark, and the HDR line says `display reports: nothing` where the platform can't tell.
- A recording's frames are handed over to the writer instead of copied.
- The Cores line can't show a wrong 0% when the overlay's thread was busy.
- On Linux, CPU cores that come online later no longer make Kodi write past its list of cores, and they show their right number and usage. This is an older bug in Kodi, submitted as [#31790](https://github.com/xbmc/xbmc/pull/31790).
- On Android, an add-on that reads the CPU usage while the system info window shows it can't make Kodi crash any more. This is also an older bug in Kodi, fixed there since 1 January 2027 with [#31814](https://github.com/xbmc/xbmc/pull/31814).
- On Linux, Kodi doesn't crash any more when it shows the CPU usage and `/proc/stat` can't be opened, e.g. with too many files open. It keeps the last usage. This is also an older bug in Kodi, submitted as [#31827](https://github.com/xbmc/xbmc/pull/31827).

Not done yet:

- The strongest second in videos with a variable frame rate can be too high or too low.
- While the cache is full, some sources (e.g. HTTP) can deliver what the system has already received, so the network speed can read far too high. The lowest speed and the verdict aren't affected.
- There are no unit tests.

Left as they are: what happens while the overlay is hidden counts in the summary on purpose, and two points make hardly any difference.

#### Dolby Vision profile 7

UHD Blu-ray remuxes stayed black with sound on the Fire TV Stick 4K Max. If the TV doesn't report Dolby Vision, Kodi uses the normal decoder to show the film in HDR10. On this stick, that decoder also plays Dolby Vision data it finds in the stream, and it can fail with profile 7.

| `Dolby Vision compatibility mode` | What happens | Tested with a TCL TV |
|---|---|---|
| Off (default) | The Dolby Vision data is removed, the film plays in HDR10 | Picture in HDR10 |
| On | Profile 7 is converted to 8.1 and played with the Dolby Vision decoder | Picture, also in HDR10 (build 167) |

- The setting is Kodi's own (Settings → Player → Videos, at the Advanced level). It was hidden for TVs that don't report Dolby Vision, and is now always shown on Android.
- Other files aren't affected. Profile 5 has no HDR10 picture and always uses the Dolby Vision decoder, also on a TV that doesn't report Dolby Vision.
- The decoder doesn't decide what the TV gets. The TV reports only HDR10 and HLG to the stick, so Fire OS most likely sends HDR10 in all these cases. Kodi can't change that.
- Branches: [`android-dovi-profile7-hevc`](https://github.com/isarrider/xbmc/tree/android-dovi-profile7-hevc) (removes the data), [`android-dovi-convert-visible`](https://github.com/isarrider/xbmc/tree/android-dovi-convert-visible) (shows the setting), [`android-dovi-convert-decoder`](https://github.com/isarrider/xbmc/tree/android-dovi-convert-decoder) (uses the Dolby Vision decoder).

#### Threaded VC-1 decoding

Kodi's FFmpeg 9.1 gets frame threading for VC-1 and WMV3, as two patches on top of Kodi's own 001–008:

- **`009`** is [FFmpeg PR #26273](https://code.ffmpeg.org/FFmpeg/FFmpeg/pulls/26273) as of its commit `8a20a7c`, unchanged. It replaced this fork's own patch, whose PR #26126 was closed in favour of it. When the PR changes, 009 is replaced as a whole.
- **`010`** has two follow-ups from [isarrider/FFmpeg](https://github.com/isarrider/FFmpeg), branch `test/vc1-26273-followups-v2` (`e2684209`): rows are reported two behind instead of three, and threads start earlier for sliced pictures. With 8 threads, sliced samples decode 1.8–1.9 instead of 1.7 times as fast as with one. Other content gains little or nothing. It is dropped once the PR includes them.
- Four earlier follow-ups were dropped: progress per field brought no measurable gain, its concealment fix is only needed with it, the edge emulation fix is now part of 009, and going back to three rows was based on a wrong claim (none of 10,452 reported rows changes later).
- Branches: [`ffmpeg-vc1-pr26273`](https://github.com/isarrider/xbmc/tree/ffmpeg-vc1-pr26273), [`ffmpeg-vc1-two-follow-ups`](https://github.com/isarrider/xbmc/tree/ffmpeg-vc1-two-follow-ups).

#### Crash with list settings

Settings that hold a list were read without their lock. A remote app that changed one over JSON-RPC while Kodi read it could crash Kodi. Readers now get a copy taken under the lock, and resetting such a setting no longer holds the lock while Kodi reacts to the change. Branch: [`settings-list-thread-safe`](https://github.com/isarrider/xbmc/tree/settings-list-thread-safe).

#### Log for a black screen

Once, everything went black during a film on the Fire TV, also the overlay, and came back when the film was stopped. `kodi.log` had nothing about it, as Kodi writes most of what Android tells it only with debug logging. These lines are now always there:

| Line | Meaning |
|---|---|
| `Android: display 0 changed, now 3840x2160 @ 23.976 Hz, HDR formats: HDR10 HLG` | The refresh rate or the connected display changed. The formats are those the display supports, not the one in use |
| `Android: HDMI audio connected` / `disconnected` | The HDMI connection came or went. Not reported by TVs that run Android themselves |
| `Android: no vsync for 2.5 s` | Android gave no display signal to Kodi for that long |
| `Android: app paused`, `no longer visible`, `lost the focus`, `window destroyed` | Something else was in front of Kodi, and the opposite when it came back |
| `CRenderManager: no new picture for 3.0 s, 0 waiting, 4 free` | The film stood still although it wasn't paused. With `0 waiting`, the decoder delivered nothing. `new picture after 7.2 s` follows when it goes on |
| `CRenderManager: nothing was rendered for 5.1 s` | Kodi itself stood still |

- If none of them is there, Kodi and Android went on as usual, and the picture was lost after them: in the device's output, on the cable or in the TV.
- Branch: [`android-display-log`](https://github.com/isarrider/xbmc/tree/android-display-log).

#### Android test builds

- **Android build** makes a signed APK for `armeabi-v7a` or `arm64-v8a` from any branch, `master` by default. The package is `org.xbmc.kodi.isarrider`, so it installs next to the official Kodi.
- **Tag a build** marks a tested build with a tag such as `playerdebug-2026.12.27`. Without changes to its fields, it tags the last commit on `master`.
- **Archive branches** keeps finished branches as tags and deletes them in a second run.
- **Read pull requests** writes the public comments, reviews and checks of pull requests in xbmc/xbmc to its log, compressed and as Base64. It has no permissions and posts nothing.

#### Own icon

The Kodi logo in orange on a dark background, upside down: as the app icon, on the banner on Fire TV and Android TV, and as the notification icon. Inside the app, it is on the start screen, in Estuary's home and login screens and its top bar, on the splash while Kodi loads (the contributor names stay), and in the middle of the "Kodi love" QR code.

### Upstream PR history

| PR | What | State |
|---|---|---|
| [#30132](https://github.com/xbmc/xbmc/pull/30132) | Kodi's own CPU usage on Android, in total and per core. Since Android 8 apps can't read `/proc/stat`, so the debug overlay showed `CPU: N/A`. | merged (master, Kodi 23) |
| [#30309](https://github.com/xbmc/xbmc/pull/30309) | Backport of #30132 to Kodi 22 "Piers" | merged (in 22.0 RC2) |
| [#30548](https://github.com/xbmc/xbmc/pull/30548) | Thread names on Android, and names longer than 15 characters cut instead of rejected | merged (master, Kodi 23) |
| [#30549](https://github.com/xbmc/xbmc/pull/30549) | Backport of #30548 to Kodi 22 "Piers" | merged |
| [#30498](https://github.com/xbmc/xbmc/pull/30498) | Frame size graph with audio line in the Player Debug Info | closed, replaced by #31777 |
| [#30547](https://github.com/xbmc/xbmc/pull/30547) | GitHub Actions on Node 24 | merged (master, Kodi 23) |
| [#30573](https://github.com/xbmc/xbmc/pull/30573) | CPU usage per thread in the Player Debug Info | closed, replaced by #31777 |
| [#30596](https://github.com/xbmc/xbmc/pull/30596) | CPU usage per core in the Player Debug Info, graphic in the top right | closed, replaced by #31777 |
| [#31777](https://github.com/xbmc/xbmc/pull/31777) | Extended Player Debug Info with graphs, a verdict and recording, from branch [`player-debug`](https://github.com/isarrider/xbmc/tree/player-debug) | open |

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

1. **Get an APK.** Run the "Android build" workflow under Actions (branch `master`, `armeabi-v7a` for 32-bit devices such as the Fire TV Stick 4K Max, `arm64-v8a` for 64-bit phones) and download the APK from the finished run, e.g. `kodi-armeabi-v7a-164-fork-601982dd-upstream-72175c20.apk` (up to build 163 inside a zip): the build's number, the fork's commit and the newest upstream commit in it. Downloads need a GitHub login and expire after 90 days.
2. **Install it.** The package is `org.xbmc.kodi.isarrider`, so it installs next to the official Kodi as a separate app, and newer test builds install over older ones and keep their settings. These builds are Kodi master (currently v23 alpha) plus the changes above; binary add-ons for v23 may be missing.
3. **Copy your settings from the official Kodi (optional).** In the official Kodi, add `special://home` as a source in the file manager and copy `userdata` and `addons` to `Download/kodi-backup/`. In the test build, add `special://home` the same way and copy both folders back into it. Then stop the test build with Android Settings → Apps → Force stop instead of exiting Kodi, because Kodi saves its settings on exit and would overwrite the copied ones. The Backup add-on by robweber does the same in fewer steps.
4. **Turn the features on.** In Settings, switch the settings level to Expert (the cog at the bottom left of the settings screens), then open Services → Player debug, right after Caching. By default, all lines except Renderer are shown, and the graphics and the recording are off:

| Group | Setting | Default |
|---|---|---|
| Show | Preset: Custom, Verdict only, Basic, Performance, Bitrate, Everything. Sets the lines, the CPU graphic, the frame time graphic, the A/V sync, network, buffer, picture and thread graphics and the frame size graph with its frame types for a purpose; changing one of them switches back to Custom | Custom |
| Show | Lines, in this order on screen: Audio, Video, Player, Network, Frame sizes, Cores, System, Frames, Cadence, Decoder, Overlay, Background, Threads, VSync, Content geometry, Audio output, HDR, Renderer (the Video Debug Info's lines), Verdict. Each line is switched here only | all but Renderer |
| Show | Highlight problem lines: names of lines with a playback problem in red or orange | on |
| Show | Hide lines shown as graphics: Cores, System, Frames, Network, VSync, Cadence, Threads, Audio, Video and Player, while there is no problem with them | on |
| Show | Verdict only for problems | off |
| Show | Alarm mode: nothing but the lines about a problem | off |
| Layout | Text size | 100 % |
| Layout | Text background (dark box behind each line) | off |
| Layout | Text position | top left |
| Layout | Lines at the bottom: lines shown at the other edge, on the same side (at the top when the text is at the bottom); the frame size graph ends above them. Whatever is at the bottom of the screen ends with HDR, Audio output, Audio and Verdict, the verdict being the lowest line | none |
| Layout | Graphics size (CPU, frame time, A/V sync and network graphics) | 100 % |
| Layout | Graphics: pixels per second, 1 to 5 | 1 |
| Layout | Graphics: time shown, 1, 2, 4, 8 or 15 minutes | 8 minutes |
| Layout | Graphics position | top right |
| CPU & threads | Number of threads (Threads line) | 5 |
| CPU & threads | CPU graphic: off, bars, history | off |
| CPU & threads | Memory in the CPU graphic | on |
| CPU & threads | Thread graphic | off |
| Frames & GPU | Frame time graphic | off |
| Frames & GPU | A/V sync graphic | off |
| Frames & GPU | Network graphic | off |
| Frames & GPU | Buffer graphic | off |
| Frames & GPU | Picture graphic | off |
| Frame size graph | Frame size graph | off |
| Frame size graph | Scale: logarithmic, linear / Mode: sweep, scroll | logarithmic / sweep |
| Frame size graph | Height: 5–90 % of the video height, or Fit below the text | 35 % |
| Frame size graph | Frame types (colour I, P and B frames) | off |
| Frame size graph | Audio bitrate: off, overlay, band | off |
| Recording | Record to file | off |
| Recording | Last recording (where the last file was written, read only) | – |

   The presets: **Verdict only** the Verdict line without graphics. **Basic** Audio, Video, Player, VSync. **Performance** adds Verdict, Network, Cores, System, Frames, Cadence, Decoder, Overlay, Background, Threads, the CPU history, and the frame time, A/V sync, network, buffer, picture and thread graphics. **Bitrate** is Basic with Verdict, Network, Frame sizes, Frames, Overlay and the frame size graph with frame types. **Everything** shows all lines and graphics. Until the menu was reworked (branch [`debug-menu`](https://github.com/isarrider/xbmc/tree/archive/debug-menu)), the Threads, Cores, System and Frames lines also had switches of their own; those are gone, so after updating, the Lines setting alone decides, and Overlay and Background may need to be added to it once.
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
* **Add-ons:** **[Add-ons](https://kodi.tv/addons)** are what make Kodi the most extensible and customizable entertainment hub available. **[Get started building an add-on](https://kodi.wiki/view/Add-on_development)**.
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
