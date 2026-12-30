# Santoyi DAR — Modern DAW Research (facts only)
_Purpose: Luis's quality bar (2026-12-02, 5:43–5:45 PM) is that DAR1 should be on par with Ableton Live and Bitwig Studio while being simpler and more efficient. This file records how leading DAWs handle the audio engine, latency, stability and workflow, with praise and complaints from sources actually opened. Facts only. No product advice beyond the Top Picks / Crossroads rule in notes.md._

## 2026-12-02 — Ableton Live 12 and Bitwig Studio 5.x

### Ableton Live 12
**Audio engine / sound quality (Ableton manual, ch. 39 "Audio Fact Sheet")**
- Ableton says every Live release passes a suite of automated audio tests and that it won't ship an update that fails one.
- The manual defines **"neutral operations,"** which leave audio bit-for-bit unchanged. One example is undithered rendering at the same sample rate as the hardware setting, with no processing. Their phase-cancellation tests: rendering at the same or a higher bit depth cancels completely; rendering to a lower bit depth gives the smallest distortion possible in a 32-bit system.
- Warping, grooves, transposing and detuning, and sample-rate mismatches are listed as **non-neutral** (they change the audio).
- Ableton's own tips for best quality: choose the project sample rate up front, avoid mixed sample rates, turn off Warp and Fades on audio clips, don't transpose or detune, and render at 32-bit. The manual says these tips switch off Live's stretching and sync features.
- Source: https://www.ableton.com/en/live-manual/12/audio-fact-sheet/

**Latency (Ableton Help Center, "How to reduce latency")**
- Two sources of latency: (1) the audio interface buffer (bigger buffer = more latency; smaller buffer = more CPU and possible dropouts), and (2) latency added by devices and plug-ins, which **Delay Compensation** lines up across all tracks at the cost of extra overall latency.
- Steps Ableton lists: shrink the buffer; raise the sample rate (Ableton says higher rates lower latency but add CPU stress); set the input device to "No device" when not recording; use ASIO on Windows (ASIO4ALL if there's no native driver), since MME/DirectX struggle at low buffers; use a dedicated interface; avoid Bluetooth/Wi-Fi audio; freeze and flatten tracks whose devices add latency; reset track delays; close open Max for Live editors (an open editor adds latency).
- Source: https://help.ableton.com/hc/en-us/articles/209072289-How-to-reduce-latency

**Workflow, praise, complaints (Sound On Sound review, Nick Rothwell, Feb 2024)**
- Praise: the Session mixer can now be shown in the Arrangement ("makes such obvious sense"); the device chain and clip can be viewed at once; new keyboard navigation; a revamped tag-filter browser; scale awareness and alternate tunings; MIDI generators and transformers; new devices; true (non-destructive) Max for Live modulation.
- Cons listed: scale/tuning support isn't complete in Max for Live; alternate tunings work only in MPE-capable plug-ins. The reviewer also notes the screen gets crowded on a laptop and calls the layout historically "regimented."
- Source: https://www.soundonsound.com/reviews/ableton-live-12

### Bitwig Studio 5.x
**Architecture / stability (Bitwig, "The Modern Foundations of Bitwig Studio")**
- Bitwig says its architecture is "unusual among DAWs." The application, the audio engine and the plug-ins are kept separate. If the audio engine crashes, the program stays open and the engine can be reloaded. If a plug-in crashes, playback continues.
- Projects open immediately and plug-ins load afterward, so big projects don't freeze the UI. Several projects can be open in tabs, and a clip can be dragged in from another project while audio plays.
- Device/DSP code compiles in parallel and is cached (since 5.3), which enables audition-in-place in the browser. Supports VST2.4, VST3 and CLAP on all platforms, with built-in 32/64-bit bridging on Windows/Linux. Bitwig states that its plug-in delay compensation "simply works." Native Linux support. Supports DAWproject exchange with Studio One/Fender Studio and Cubase 14, and opens Ableton and FL project files directly.
- Source: https://www.bitwig.com/modern-foundations/

**Plug-in hosting modes (Bitwig Studio 5.3 User Guide §16.3; Bitwig "Plug-in Hosting & Crash Protection")**
- Five modes, from lightest to safest: **Within Bitwig** (in the engine; least RAM; one crash can take down all audio), **Together** (default; all plug-ins in one sandbox separate from the engine), **By manufacturer**, **By plug-in** (instances of the same plug-in share a sandbox), and **Individually** (every instance isolated; most RAM). Specific plug-ins can be forced to run individually. A crashed plug-in shows a Reload button in the device panel.
- Sources: https://www.bitwig.com/media/bitwig_userguide/pdf/Bitwig_Studio_User_Guide_English_XfuP7Nz.pdf (search-result excerpt of §16.3); https://www.bitwig.com/learnings/plug-in-hosting-crash-protection-in-bitwig-studio-20/ (search-result excerpt); the stability claims are from the Modern Foundations page, which was opened in full.

**Workflow, praise, complaints (Sound On Sound review of 5.1, Nick Rothwell, Apr 2024)**
- Praise: MSEG curve modulators (Segments, Curves, Keytrack+); new Grid filters and waveshapers; modulators and remote controls at track and project level; new clip-launch modes; a markedly better browser; a cleaner, clearer interface overall. Summary: a "no-brainer" upgrade.
- Con: "increases yet again in power and sophistication, which means more time is needed to master the details." The reviewer also says Bitwig is turning into "a sophisticated modular toolbox." He notes small gaps too: the remote-control nudge arrows can't be MIDI-mapped, and the navigation panel won't go into nested device chains.
- Source: https://www.soundonsound.com/reviews/bitwig-studio-5-1

### Cross-DAW facts relevant to DAR1 (observations, not advice)
- Both DAWs treat **latency compensation** as automatic and global. Ableton documents the cost: compensating a high-latency device delays the whole set.
- **Plug-in crash isolation** is the clearest architectural difference found today. Bitwig isolates plug-ins and the engine, and by Bitwig's own account that is unusual among DAWs. Neither opened Ableton source describes plug-in sandboxing. (Absence in today's sources is not proof Ableton lacks it; to verify.)
- Reviewers' main complaint about both is **growing complexity**, which bears on Luis's "simpler and more efficient" bar.
- To dig into next: Ableton's own documentation on plug-in crash handling; how each engine uses CPU cores (multicore scheduling); recording/punch-in behavior; REAPER and Pro Tools for comparison.

## 2026-12-03 — Reason 12 (Reason Studios) and Pro Tools 2026.11

### Reason 12 — rack visual language and what makes it feel convoluted (Reason 10 reference point, per Luis 5:54 PM)
**Visual language (Sound On Sound review, Simon Sherbourne, Jan 2022)**
- Reason's appeal has always been visual: a virtual rack of skeuomorphic hardware-style devices, and the Rack spins round to show "wobbly patch cables" on the back.
- Before v12 the fixed-width Rack looked "poky" on HD monitors and grainy on retina screens. Reason 12 rebuilt the graphics engine: Rack, Browser and Mixer now render at double resolution on retina/UHD/4K, device panels were reworked with more detail and lighting, and the whole app scales independently of the OS setting. Device guidelines had required high-resolution panel art for years before the Rack could show it.
- Gap noted by the reviewer and early users: you can't zoom the Rack separately from the rest of the app.
- Since v11 the Rack also runs as a plug-in inside other DAWs; Reason Studios added the Reason+ subscription route.
- Source: https://www.soundonsound.com/reviews/reason-studios-reason-12

**Why users call it convoluted (forum)**
- A long-time user on r/reasoners says that once a template grows (routing sampler pads to separate mix channels, buses, Combinator patches for controller mapping) it becomes "one big mess of wires, rack devices, mix channels," that hiding cables "seems to do nothing," and that the clutter is "killing the joy of making music."
- Source: https://www.reddit.com/r/reasoners/comments/u8fof9/reason_turns_into_a_mess_once_your_project_and/
- Observation (fact pattern, not advice): the praised part is the hardware look and patching metaphor; the complaint is that cable patching and nested Combinators don't scale to big sessions.

### Pro Tools 2026.11 (Avid release notes, released Nov 3, 2026; .1 Nov 18; .2 Dec 3)
- New **Extensions** framework: Avid and third-party tools open inside Pro Tools from an Extensions menu, even with no session open, with a refreshed tabbed side panel.
- **Stem Separator** Extension: splits audio into up to six stems (vocals, drums, bass, guitar, keys, other); Avid states all AI processing runs locally, no cloud upload.
- **MPE** support: per-note pitch, timbre and amplitude, edited in dedicated automation lanes.
- **Windows native High-DPI**: per-monitor DPI awareness; all Avid plug-ins HiDPI-aware, plus a new scaling option for third-party plug-ins.
- Requirements listed: 16 GB RAM, iLok licence, dedicated audio drive recommended; macOS up to "Golden Gate 27.2.x" and Windows 11.
- Electrical Audio (Albini's studio) still runs Pro Tools Ultimate 2024.10 rigs alongside its Studer A820s, with Sync HD units to SMPTE-lock Pro Tools to tape and splitter boxes to dump tape to Pro Tools (https://www.electricalaudio.com/recorders).
- Source: https://kb.avid.com/pkb/articles/en_US/Knowledge/Pro-Tools-2026-11-Release-Notes

## Trends — 2026-12-03 (last few months, dated sources opened today)
- **Cubase 16** (Steinberg release notes, Nov 4, 2026): Instrument Stacks (layer several instruments on one track), a redesigned searchable non-modal Settings workspace, six-category stem separation (zplane), in-house spectral AudioWarp modes, redesigned tempo detection. https://www.steinberg.net/cubase/release-notes/16/
- **Ableton Live 13 public beta** (MusicRadar, Matt Mullen, Nov 10, 2026; Ableton beta notes up to 13.0b29, Dec 2, 2026): Step Sequencer (8–128 steps, per-lane rate/direction/swing), Drum Synth, ARA 2 in Clip View, Clipper and Transient Shaper, and Looplet, a four-playhead looper "inspired by classic tape looping techniques" with a tape-style pitch glide on stop/start; MusicRadar notes "no AI anywhere to be seen." https://www.musicradar.com/music-tech/ableton-live-13-is-here-everything-you-need-to-know-about-lives-latest-update · https://www.ableton.com/en/release-notes/live-13-beta/
- **Pro Tools 2026.11** (Nov 3, 2026): local AI stem separation, Extensions, MPE, Windows HiDPI (details above).
- **Plug-in formats** (Sonore blog, Oct 27, 2026): Steinberg moved the VST3 SDK to the MIT licence with VST 3.8 (Oct 2025; current 3.8.1, Aug 2026), no signed agreement needed; CLAP is at 1.2.10 (Jul 2026) with stable hosts Bitwig, REAPER, FL Studio and Studio One; Apple calls AUv2 "in maintenance mode" and Logic for iPad takes only AUv3; Rosetta stays through macOS 27. https://sonore.dev/blog/plugin-formats-clap-vst3-au-aax-lv2/
- **Tape emulation** (Audio Plugin Guy, Oct 26, 2026): Carbon Fiber's free Casetera emulates cassette and studio tape with four formulations (Warm ferric, Classic chrome, Crisp, Ruin), Drive/Bias, Wear (crinkle, HF loss, stereo drift), separate Wow/Flutter/Hiss, a "Servo Locked" switch to remove transport pitch drift, and auto-gain; VST3/CLAP/AU. https://www.audiopluginguy.com/news-carbon-fiber-plugins-has-released-casetera-a-free-audio-plugin-that-emulates-compact-cassette-and-studio-tape/
- Cross-release pattern (observation): three of four major November releases added built-in stem separation; two of them stress local/offline processing (Pro Tools explicitly).

## 2026-12-04 — REAPER 7 and Logic Pro

### REAPER 7 (Cockos)
- Source: REAPER "About" page (official): https://www.reaper.fm/about.php
- One version for hobbyists and pro studios. Full 60-day evaluation. Installer is about 20 MB. Cockos says it starts and loads fast, and almost everything can be done during playback or recording: adding or removing FX, editing, even editing other project tabs.
- Engine: "native bridging and firewalling," meaning plug-ins can run separately to protect against and recover from crashes (compare Bitwig's sandbox and DAR1's Q10 decision B). Automatic plug-in delay compensation. Cockos claims "industry-leading performance and multiprocessor utilization."
- Recording: the number of inputs is limited only by the hardware. Arm or disarm tracks without stopping. Tape-style varispeed record and playback. It can record to several disks at once for backup. Up to 128 channels per track.
- Formats: VST, VST3, LV2, CLAP, AU (macOS), DX (Windows), JSFX. Thousands of assignable actions and scripting in Lua, EEL and Python. The look is customizable.
- Known trade-off: REAPER's Anticipative FX processing renders ahead of the playhead, so a plug-in's playhead can drift from REAPER's. Fix: shorten the render-ahead time or turn the setting off (Preferences > Buffering) (Synchro Arts support article, Dec 29, 2025): https://synchroarts.zendesk.com/hc/en-us/articles/37327215247255-Reaper-s-playhead-and-my-plugin-s-playhead-are-offset

### Logic Pro (Apple)
- Macworld review of Logic Pro 11 (Jon L. Jacobi, Jun 17, 2024): https://www.macworld.com/article/2334703/logic-pro-for-mac-11-review.html. Praise: huge scope and $199.99 one-time price. Complaints: "complex" and an "occasionally clunky workflow." It describes Logic as "very much old-school in emulating the classic mixing console, recorders, and outboard," with a workflow aimed more at engineers than artists. The three user guides run to nearly 2,600 pages.
- Sound On Sound review of Logic Pro 11.2 (John Walden, Aug 2025): https://www.soundonsound.com/reviews/apple-logic-pro-11-2. Flashback Capture saves a performance even when you weren't recording. Long faders in the Mixer. Stem Splitter goes up to six stems (Apple silicon only); separation quality is improved but still depends on how busy the mix is.
- Apple's Logic Pro 11 release notes (https://support.apple.com/en-us/126835): the 11.2.1 and 11.2.2 point releases are mostly crash fixes (projects, Step Sequencer, Flex Time, the Surround Panner) and Audio Unit plug-in manager fixes.
- Plug-in format: Logic loads only Audio Units. Apple's auval validation hides any plug-in that fails (Audio Tech Hub, Oct 4, 2026).

### Cross-DAW facts (observations, not advice)
- REAPER and Bitwig both separate plug-ins from the engine for crash safety. REAPER also renders ahead of the playhead for performance, which has a timing trade-off.
- Reviewers' main complaint about Logic is the same one made about Ableton and Bitwig: complexity.

## Trends — 2026-12-04 (dated sources opened today)
- **Logic Pro 13** (Synth Anatomy, Nov 5, 2026: https://synthanatomy.com/category/music-tech-news/software/daw ; Mac Observer, Nov 6, 2026: https://www.macobserver.com/news/apple-rolls-out-creator-studio-updates-starting-with-logic-pro/): free update with a "Liquid Glass" redesign, a smart browser that includes Splice sounds, stem splitting of drums into kick, snare, hi-hat and cymbals, and an iPad as a multi-touch controller via Sidecar. The new AI assistant needs a subscription ($12.99/month or $129/year), Apple silicon and macOS 27; one-time buyers don't get it.
- **Fender Studio Pro 8** (formerly Studio One; SoundSchooled, Sep 30, 2026: https://soundschooled.co.uk/blog/studio-one-is-now-fender-studio-pro): renamed Jan 13, 2026, with a new UI, Channel/Arrangement Overviews, audio-to-note conversion and Fender amp models. The SOS review it cites complains that the Channel Overview can't be resized, and that the rename cuts users off from almost 20 years of Studio One tutorials.
- **CLAP plug-in format** (Audio Tech Hub, Oct 4, 2026: https://audiotechhub.com/blogs/music-production/au-vs-vst3-vs-clap-plugin-formats): MIT-licensed. Adds per-note modulation, keeps modulation separate from automation, and lets the host manage plug-in threads. Hosts that load it: Bitwig, REAPER, FL Studio 21.2+, Studio One 6.5+. Not yet: Logic, Live, Cubase, Pro Tools.
- **AI generation workspaces** (Stability AI, Nov 4, 2026: https://stability.ai/guides/whats-new-in-stable-audio-november-2026-release-notes): Stable Audio added one workspace, "Generate" and "Sampler" apps, and a multitrack "Sessions" beta in Labs.
- **Tape-machine DAWs** (Synth Anatomy listing, Jun 22, 2026): Gulf Coast Synthesis released GCS Model 8, a studio environment built around a reel-to-reel machine, for macOS, Windows and iPadOS.

## 2026-12-05 — Cubase 15 (Steinberg) and FL Studio 2025/2026 (Image-Line)

### Cubase 15 (Steinberg)
- Source: MusicTech review by Clovis McEvoy (Jan 6, 2026; score 9/10): https://musictech.com/reviews/digital-audio-workstations/cubase-15-review/
- Praise: a pro-level MIDI environment, solid stock instruments, a refreshed Score Editor that exports to Dorico, Drum Track sequencer with a new melodic mode, 11 Bitwig-inspired Modulators plus a JavaScript Mod Scripter, and audio recording/editing/mixing the reviewer calls "top-notch," from bedroom work to studio tracking with outboard gear. Expression Maps now take per-articulation delay compensation.
- Complaints: "steep learning curve"; the reviewer says the breadth "can be overwhelming at first blush" and calls it "really not a beginner DAW." Stem separation lags third-party tools. Price: Pro $579, Artist $329, Elements $99.
- Note: Cubase 16 (Nov 4, 2026) was logged under Trends on 2026-12-03.

### FL Studio 2025 and 2026 (Image-Line)
- Source: MusicTech review by Garling Wu (Jul 17, 2025; score 8/10): https://musictech.com/reviews/digital-audio-workstations/fl-studio-2025-review/
- Praise: a unique sequencer-centred workflow, excellent piano roll and MIDI editing, a clean UI, strong stock plug-ins, and "free updates since 1998," meaning lifetime free updates with one purchase. Gopher, the built-in AI help chatbot, taught the reviewer the program fast, though its answers were slow.
- Complaints: audio and MIDI recording are "unintuitive." Creating a recording channel is a manual process. During MIDI recording, nothing shows up in the Playlist, and finished clips sometimes land in odd places. The grid- and sequencing-first design steers users toward beat-based genres, and the reviewer found ambient or live-audio work "uninspiring at best."
- FL Studio 2026 (official "What's new" page: https://www.image-line.com/fl-studio/release/2026): a rebuilt FLEX synth engine described as quicker to load and lighter on CPU, project backup to FL Cloud (500 MB free, "private, encrypted, and never used to train AI"), a Transmitter plugin that splits transient and sustain, and a Gopher that now acts inside the project (organizes tracks, sets levels, routes audio, writes scripts).

### Cross-DAW facts (observations, not advice)
- Same pattern as earlier entries: reviewers praise depth but name complexity or a steep learning curve as the main cost (Cubase), or say one workflow is favoured at the expense of recording (FL Studio).
- Recording ergonomics is a real differentiator: FL Studio's weakest-rated area is getting audio in, which is the core act of a tape machine.


## Trends — 2026-12-05 (dated sources opened today)
- **FL Studio 2026.2** (rekkerd.org, Dec 4, 2026: https://rekkerd.org/fl-studio-2026-2-pitchhiker-pitch-correction-pressure-compressor-and-6-stem-separation/): real-time pitch correction (PitchHiker), a "Pressure" compressor with ten algorithms from transparent to analog-inspired plus adaptive attack/release, faster 6-stem separation, and up to 25 effects per mixer track (up from 10). Free under lifetime updates.
- **Agentic in-DAW assistants** (Image-Line FL Studio 2026 page: https://www.image-line.com/fl-studio/release/2026): Gopher moved from answering questions to acting inside the project (adding a reverb, lowering a track by 6 dB, writing piano-roll scripts), with a stated no-data-collection, no-training policy.
- **Small-team DAW shipping nightly** (dawm changelog, 0.1.1031 Nightly, Dec 5, 2026: https://dawm.studio/changelog): added punch-in/punch-out recording, MIDI loop overdub with record quantization, hot-swapping a device's preset during playback, and a 3-band multiband compressor. Weekly releases plus daily nightly notes.
- **Hardware-layout plug-in UIs and character processors** (Audio Plugin Guy roundup, Dec 4, 2026: https://www.audiopluginguy.com/apg-news-roundup-drumfold-snipper-and-eva-instruments-plusone-fx-4-december-2026/): Waltner Musik's Drumfold has an interface "based on the layout of physical audio hardware"; fedDSP's BOROZ combines compression, saturation and tonal shaping in one character processor.
- **Tape-machine market reference** (The Audio Magazine, Nov 29, 2026: https://www.theaudiomagazine.com/mci-jh-24-review/): a long-time owner's review of the MCI JH-24 multitrack (see Research Log 2026-12-05), showing that vintage tape machines still draw current editorial coverage.


## 2026-12-06 — Harrison Mixbus 11 (console-modelled DAW)

### Harrison Mixbus 11 (Harrison Audio)
- Source: Sound On Sound review by John Walden (June 2025): https://www.soundonsound.com/reviews/harrison-mixbus-11
- Concept: a DAW built to "replicate the experience of using a large-format console." There are four main working pages (Cue, Record, Edit, Mix), now switched by larger toolbar buttons. The fully expanded mixer shows Gate, EQ, Comp and Send panels on every channel. SOS calls it "a rather magnificent sight" on a 4K screen, but notes it "occupies a large amount of screen real estate."
- UI ideas in v11: a new lower "edge" panel shows the selected channel's whole strip laid out left to right in signal-chain order, plus generic panels for inserted plug-ins, so you don't need to open plug-in windows. Larger transport controls with lesser-used options hidden by default. Multi-touch on Windows and Linux. MIDI clips open in their own resizable window.
- Earlier milestones (same review): Mixbus 10 added Dolby Atmos (Pro) and an SSL 9000J EQ module emulation. v11 is called "evolutionary rather than revolutionary."
- Price and licensing: tiers simplified to Mixbus ($49.99, formerly Plus at $349.99) and Mixbus Pro ($149.99, formerly $499.99). New machine-based "token" activation allows 2 installs (Pro: 3).
- Fixed console signal flow, as Harrison documents it for the 32C bus processing (Harrison 32C Bus manual: https://cdn.shopify.com/s/files/1/2422/2859/files/Harrison_32C_Bus_Manual.pdf?v=1647348070): Input Trim → Tape Drive (analog tape saturation, with a VU-style meter showing how much distortion is happening) → Compressor → EQ (a PRE COMP button flips EQ ahead of the compressor) → Output Trim → Limiter → VU-style output meter. The GUI is laid out left to right in that same order.
- Complaints (user forums):
  - Stability under load: a long-time user on Harrison's forum (June 1, 2025) wrote that Mixbus 11 "under load ... is utterly unreliable," naming MIDI editing, large VST counts and adding tracks, and said bug reports got no developer response: https://forum.harrisonconsoles.com/archive/index.php/thread-12519-1.html
  - Licensing: on the v11.1 thread (Oct 24, 2025), a user calls "the same licensing fiasco" a deal-breaker: https://forum.harrisonconsoles.com/archive/index.php/thread-12698-6.html (search excerpt only; page not opened).
  - Paid upgrades: on Gearspace, "Mixbus 11 ... paying again and again" (Jul 6, 2025): https://gearspace.com/threads/mixbus-11-paying-again-and-again.1450703/ (search excerpt only; page not opened).

### Cross-DAW facts (observations, not advice)
- Mixbus is the closest commercial example of a DAW whose mixer is a modelled analog console: every channel has a fixed strip, and bus processing has a fixed order with tape drive first, shown left to right like hardware.
- Same tension seen in earlier entries: a full console view impresses but eats screen space, so Mixbus added a one-channel-at-a-time strip panel for laptops.
- The complaints are about stability under heavy load and licensing, not the console concept.

## Trends — 2026-12-06 (dated sources opened today)
- **Ardour 9.11** (official release notes, Dec 3, 2026: https://ardour.org/a3_features_session_overview): mainly fixes VST3 crashes (catching uncaught exceptions from plug-in binaries, working around recursive plug-in latency callbacks, reactivating plug-ins on the real GUI thread). Adds multi-touch on the virtual keyboard, source/target BPM for time stretching, a LUFS integration start/stop API, and real-time-safety work on the music-scale code.
- **MultiTrack DAW 7.1 for iPhone** (The Beat Community, Dec 3, 2026: https://thebeatcommunity.com/2026/12/03/harmonicdog-update-multitrack-daw-2/): adds a mastering limiter, a 12-band EQ, metronome echo cancellation for built-in-mic recording, and "Verify Audio," which checks and repairs a project's audio as it opens. Version 7 (rebuilt engine) offers 32 tracks, up to 32 inputs at once, chirp-based latency detection, takes that survive a phone call or a lost interface, and non-destructive regions.
- **Field recorder mix automation stored in the WAV** (ProSoundWeb, Dec 3, 2026: https://www.prosoundweb.com/sound-devices-introduces-mix-automation-with-new-8-series-version-12-firmware/): Sound Devices 8-Series v12 records fader and pan moves alongside the audio in the WAV file, editable later in Wave Agent X. It also adds automatic cloud upload to Dropbox, Google Drive or Frame.io via VC2 hardware, and background copying to USB.
- **Airwindows BezEQ4** (Airwindows, Dec 6, 2026: https://www.airwindows.com/bezeq4/): the EQ from ConsoleX3 released standalone. Its crossovers are Bézier splines that "follow the shape" of the waveform rather than frequency filters. CLAP/AU/VST3/LV2 in Airwindows Consolidated. The same site lists ToTape9 (Mar 22, 2026) and TapeHack2 (Jan 18, 2026) tape models.
- **PhotonDSP TapeEngine** (Bedroom Producers Blog, Oct 8, 2026: https://bedroomproducersblog.com/2026/10/08/photondsp-tapeengine/): a free Windows tape plug-in with twenty adjustable modules. One "Tape Character" slider moves all of them together (clean → Premium → Ordinary → Worn Out → Broken), and saturation can be used without wobble or hiss. The reviewer still rates ChowTape above it.


## 2026-12-07 — Fender Studio Pro 8 / 8.1 (formerly PreSonus Studio One)

### Fender Studio Pro 8 / 8.1 (Fender)
- Sources: Audiofanzine review by Arnaud Cueff (9/10, updated Jan 22, 2026): https://en.audiofanzine.com/general-sequencer/fender/studio-pro-8/editorial/reviews/test-fender-studio-pro-8.html ; MusicTech review of 8.1 by James Langley (8/10, Jul 15, 2026): https://musictech.com/reviews/digital-audio-workstations/fender-studio-pro-8-1-review/
- What changed: Studio One became Fender Studio Pro 8 (desktop), alongside the free Fender Studio app for phones, tablets and computers. Audiofanzine says the interface is essentially version 7's with small changes (charcoal grey instead of black, Inspector/Track List icons moved), a new Channel view showing a track's plug-ins left to right "reminiscent of Ableton Live," and freeze from a track's banner. It also notes v7 got no notable updates during its year.
- UI language: Audiofanzine notes most built-in plug-ins got a facelift with "a more realistic 3D look that we thought had been abandoned in the 2000s, but which is making a comeback." MusicTech highlights Arrangement Overview and Channel Overview (device controls next to the timeline, no separate plug-in windows), and praises that "nothing is forced upon you": unused tools can be hidden entirely.
- What reviewers praise: "immensely customisable"; Moises stem separation "among the best I've heard"; Mustang Native and Rumble Native amp sims; 2290- and Space Echo-inspired delays "sound fantastic"; perpetual licence £170 with a year of updates (MusicTech).
- What they complain about: the new Fender plug-ins (Mustang, Rumble, Voice FX) use touch-app ergonomics that are "laborious with the mouse (no right-click)"; Voice FX can only run one effect at a time; still no transient processor (Audiofanzine). Studio Assistant (an LLM chatbot, Pro+ subscription only) is slow, sometimes misunderstands, and can't show what a button looks like or act in the DAW. Moises stem generation is inconsistent, and bundled content lags the biggest players (MusicTech). Small newcomer hurdles, e.g. the QWERTY keyboard must be set up as an external device before note entry.

### Cross-DAW facts (observations, not advice)
- Second console-style lesson in a row: Studio Pro joins Harrison Mixbus (2026-12-06) in showing a whole channel's chain in one panel, in signal order, instead of floating plug-in windows.
- Skeuomorphic, hardware-like plug-in faces are returning in a mainstream DAW (Audiofanzine's observation), relevant to the Reason rack-look reference point.

## Trends — 2026-12-07 (dated sources opened today)
- **KVR Readers' Choice Awards 2026** (KVR, Dec 4, 2026: https://www.kvraudio.com/best-audio-and-midi-software---2026-kvr-readers-choice-awards-winners-announced): community votes across 29 categories. Favorite DAW: Bitwig Studio 6. Favorite EQ: FabFilter Pro-Q 4 (linear, zero-latency and Natural Phase modes). Favorite interface: RME Babyface Pro FS (SteadyClock FS clocking), after last year's Scarlett 18i20 4th Gen. Favorite performance host: Gig Performer, praised because its "primary ambition is not to crash in front of an audience."
- **DAWVault** (KVR, Dec 7, 2026: https://www.kvraudio.com/news/matthewazega-releases-dawvault-70384): a local project manager and backup app across 11 DAWs, with incremental backups to up to 5 destinations (USB, NAS, S3/R2/B2, Google Cloud, Azure, SFTP), a missing-plug-in checker, and a web-server edition for listening to bounces on a phone over the local network.
- **In-DAW cloud AI as "table stakes"** (MusicTech, Jul 15, 2026, link above): Studio Pro 8.1 builds Moises stem separation, stem generation and voice replacement into the DAW, with no export/upload round trip. The reviewer calls in-DAW AI features "already table stakes."
- **3D hardware-style plug-in faces coming back** (Audiofanzine, Jan 22, 2026, link above): Studio Pro 8's built-in plug-ins moved back toward a realistic 3D look.

## 2026-12-08 — Ableton Live 13 (public beta) and Tracktion Waveform 13

### Ableton Live 13 (Ableton; public beta from Nov 10, 2026)
- Sources: CDM hands-on by Peter Kirn (Nov 10, 2026): https://cdm.link/ableton-live-13-hands-on-whats-new/ ; MusicRadar by Matt Mullen (Nov 10, 2026): https://www.musicradar.com/music-tech/ableton-live-13-is-here-everything-you-need-to-know-about-lives-latest-update ; Bonedo beta test by Felix Klostermann (Nov 16, 2026): https://www.bonedo.de/artikel/ableton-live-13-beta-test-mehr-bewegung/
- What's new: a Step Sequencer view for clips (8–128 steps, per-lane length, rate, direction and swing, per-step velocity/offset/length/repeat/pitch/chance), a new multi-model Drum Synth, multi-band and mid-side Racks with up to 32 reorderable macros (usable as buttons and modulators, custom mapping curves), Round Robin chains, Envelope Clips on Return tracks, Capture Automation (recover knob moves you just made, like MIDI Capture), Devices visible in the Mixer, and ARA 2 in the Arranger.
- Tape-related: Looplet (Max for Live, Suite) is a four-playhead looper that MusicRadar describes as inspired by classic tape-looping techniques.
- What reviewers praise: CDM calls the Drum Synth "deceptively simple" and the step sequencer "a terrific breakthrough"; MusicRadar says the sequencer has largely replaced the piano roll for their drum programming. Both note there is no AI anywhere in the release. Bonedo's pros: ARA 2, more macros, and a look that stayed the same.
- What they complain about: CDM finds the reuse of the "Drum Synth" name confusing in the browser (Live already had a "DrumSynth") and wanted more sequencer direction options. MusicRadar calls the step sequencer "long overdue."

### Tracktion Waveform Pro 13 / 13.5 (Tracktion)
- Sources: MusicRadar review by Andy Jones (Aug 17, 2024): https://www.musicradar.com/reviews/tracktion-waveform-pro-13-review ; Sound On Sound news (Jul 10, 2025): https://www.soundonsound.com/news/tracktion-release-waveform-135
- Workflow: a customisable panel-based UI; v13 adds a Clip Launcher (follow actions, action probability, performance recording) and a wavetable synth; 13.5 adds Gate/Toggle/Repeat launch modes, clip-level automation, and four colour-coded automation modes including classic Touch and Latch.
- What reviewers praise: "great value, great features and a very slick workflow"; MusicRadar says Waveform integrates borrowed ideas "like it's been there from the start."
- What they complain about: the basic $199 bundle comes with few instruments (MusicRadar). MusicRadar also calls it a "best of" compilation of other DAWs' features.

### Cross-DAW facts (observations, not advice)
- Two big releases in a row (Live 13 and Bitwig 6.2) add ARA 2, and both show devices or automation inside the mixer, continuing the "channel chain in one panel" pattern noted for Mixbus and Studio Pro.
- Live 13 shipped with reviewers pointing out that it contains no AI features, while Studio Pro 8.1 and Bitwig 6.2 add stem separation; the industry is split.

## Trends — 2026-12-08 (dated sources opened today)
- **Bitwig Studio 6.2 public beta** (KVR, Dec 8, 2026: https://www.kvraudio.com/news/bitwig-studio-6-2-enters-public-beta-with-event-modulators-stem-separation-and-ara-2-70440): Event Modulators (each note or audio event carries its own modulation curve that moves with it), local offline six-stem separation via zplane (no credits or subscription), a Stems view in the Mixer, ARA 2, Track Presets, Wayland support on Linux. Release planned for early 2027.
- **Ardour 9.10** (Ardour, Nov 10, 2026: https://bit.ly/37JgPsE): audio region waveforms can now redraw live as you drag the gain envelope (off by default), plus multi-lane automation dragging and MIDI editing fixes.
- **Free tape-emulation wave** (Bedroom Producers Blog, Oct 26, 2026: https://bedroomproducersblog.com/2026/10/26/pulsar-audio-digitape/): Pulsar DigiTape revisits early-2000s tape-plugin sound; the same month brought TapeEngine (20 adjustable modules) and PortaTwin (a TASCAM Porta Two-style cassette channel strip with preamp and noise reduction).
- **Analog Obsession TheMachine** (Production Expert, 2026, exact date not shown: https://www.production-expert.com/production-expert-1/analog-obsession-releases-themachine-a-free-tube-driven-tape-emulation): a free tube-driven tape plug-in with gain-compensated input, clean output, bias, wow and flutter, and 7.5/15 ips. The reviewer flags no 30 ips and no tape formulation, EQ standard or head-bump control as gaps for mastering.

## 2026-12-09 — Reason 13 (Reason Studios) and Tape 16 (EMR Music Group)

### Reason 13 (Reason Studios) — Reason 10 reference point (rack visual language + what makes it convoluted)
- Sources: Sound On Sound review by Simon Sherbourne (Jan 2025): https://www.soundonsound.com/reviews/reason-studios-reason-13 ; Music Nation in-depth review (Nov 28, 2025): https://www.musicnation.co.nz/reason-13-big-rack-energy/
- What's new: Polytone synth (two layers with A/B Morph), a new effect, a tag-and-search floating patch browser, and a split-screen sequencer with tab-like Slice/Vocal/Comp edit modes and top-bar view selectors.
- Rack visual language (facts): Music Nation calls the "virtual studio" concept "a dream for anyone who grew up in hardware studios," with physical patching and visible signal flow, but notes younger producers may find it "confusing or overly literal." It praises the SSL-inspired mixer as "a full working and real-world correct desk." SOS notes Polytone drops the "spreadsheet-esque" mod matrix for in-context, on-panel modulation "like on a Jupiter/OB-8."
- What makes it convoluted (user complaints): SOS says views stack on top of each other, so "using Reason feels like making music through a letterbox." It also criticises the new floating browser (it blocks the Rack, can't move to another screen, and favourites are gone) and MIDI editing one clip at a time. Music Nation calls the patch browser "a labyrinth" and says CC lanes open only one at a time, projects over 20–30 tracks get lost, and there's no internal MIDI routing; it finds the Rack inside another DAW stronger than Reason's own sequencer.
- What users praise: the device sound ("wide, full, and somehow alive"), the Combinator for cutting rack clutter, over 30,000 sounds, and the Reason Companion installer.

### Tape 16 (EMR Music Group) — tape-style DAW
- Source: Sean Kim review (May 29, 2026): https://blog.imseankim.com/tape-16-daw-review-tape-machine-workflow-no-undo-commit-recording-2026/
- What it is: released May 6, 2026 (v0.9.220 early build), $29 standalone for macOS/Windows. It has 16 fixed tracks, destructive punch-in/overwrite recording with no undo, MIDI printed to audio, third-party plug-in support, and wow, flutter, saturation, tape age and damage controls applied while recording.
- Praise: it removes choice paralysis and enforces "record, commit, keep moving."
- Complaints/limits: no undo is a real hazard (a misjudged punch-in can't be undone), it's an early build with possible rough edges, and the 16-track ceiling and lack of routing or automation limit bigger productions. The reviewer frames it as a sketchpad next to a main DAW.

### Cross-DAW facts (observations, not advice)
- Reason's convoluted reputation in these reviews comes from layout and browsing (stacked views, floating browser, one-lane editing), not from the rack look itself, which reviewers with hardware backgrounds praise.
- Tape 16 and DAR1 share the fixed-track tape model; Tape 16's character controls are user-dialed knobs (wow/flutter/age/damage), while its destructive no-undo record is the most criticised trait.

## Trends — 2026-12-09 (dated sources opened today)
- **Orchestral Tools "Eclectic" DAW public beta** (DawCrash/rekkerd, Dec 9, 2026: https://www.dawcrash.com/2026/12/09/orchestral-tools-introduces-eclectic-daw-and-berlin-contextual-orchestra/): a sample-library maker launches its first DAW, aimed at film/media scoring, alongside "Precision Models" contextual orchestra instruments.
- **Cantabile build 4410, new audio engine** (Cantabile community, Nov 23, 2026: https://community.cantabilesoftware.com/t/cantabile-4400-with-new-audio-engine-available-now/12403): a new execution planner, node clusterizer and scheduler, a lock-free real-time memory heap, awareness of performance vs efficiency CPU cores, about 95% less audio↔UI thread messaging, and a new sandbox mode (experimental).
- **Past To Future "Zoo Tape"** (Audiofanzine, Dec 8, 2026: https://fr.audiofanzine.com/simulateur-de-bande-vinyle/past-to-future-reverbs/zoo-tape/news/a.play,n.83862.html): a stereo tape processor built from 12 neural captures of a real machine (two deck modes × three headroom settings × two channels, keeping the left/right hardware differences). It adds no artificial wow, flutter or hiss, and the UI marks which positions are captured vs modelled; $29.
- **Past To Future "CSA-A77"** (DawCrash, Dec 1, 2026: https://www.dawcrash.com/2026/12/01/past-to-future-plugins-releases-csa-a77-two-track-tape-recorder/): a two-track reel-to-reel plug-in learned from the maker's own machine at 7½ and 15 ips, at normal and hot levels (frequency response and saturation).


## 2026-12-10 — GCS Model 8 (Gulf Coast Synthesis) and Bitwig Studio 6 (Bitwig)

### GCS Model 8 (Gulf Coast Synthesis) — tape-style DAW
- Sources: Synth Anatomy (Jun 22, 2026): https://synthanatomy.com/2026/06/gcs-model-8-a-reel-to-reel-machine-based-studio-environment-for-mac-win-and-ipados.html ; Synth Magazine write-up of Espen Kraft's hands-on video (2026): https://synthmagazine.com/espen-krafts-model-8-tape-dreams-in-a-daw-nightmare/
- What it is: a standalone 24-track "reel-to-reel machine-based studio environment" for macOS, Windows and iPadOS. The maker says it replicates the physics and sound of Ampex, 3M, TEAC and Otari machines, with adjustable wow, flutter, "stickiness" and head gap.
- Engine/stability facts: the tape is held in RAM, so track count and tape length depend on memory. On standard 3–4 GB iPads it's typically 8 tracks for a 10-minute tape or 16 tracks for 5 minutes, and M-series iPads with 8 GB or more run all 24 tracks for 10–15 minutes. The developers advise testing your tape length and track count before buying.
- Workflow: a channel strip per track (trim, 3-band EQ, two aux sends, pan, level), built-in effects (opto compressor, EQ, analog-style reverb) and instruments, third-party plug-ins (AUv3 on iPad), and write/read/latch automation with fader groups. $59.99 intro price (from $69.99) with a 10-day trial; iOS is free, with a $14.99 Pro unlock for saving, export and snapshots.
- Praise: Espen Kraft gets "a clear Akai MG1212 sort of vibe" from the interface, likes the input-drive saturation, and says the missing undo and copy-paste push him to focus on song structure and decisions ("a great alternative to get some creativity and inspiration going").
- Complaints/limits: Synth Anatomy says it is "not quite" a DAW because certain elements are missing. Kraft hits some latency while layering parts, and the piece frames it as a creative alternative, not a replacement for a main DAW (r/audioengineering undo complaints are already in research-reddit-tape-daws.md).

### Bitwig Studio 6 (Bitwig) — follow-up to the 2026-12-02 Bitwig 5.x entry
- Source: Sound On Sound review (2026): https://www.soundonsound.com/reviews/bitwig-studio-6
- What's new: a visual refresh (darker greys, gradient fills on clip loops and automation curves), key-signature support in the editors and MIDI devices, and clip aliasing, where pasted "aliases" share one event pattern so an edit to one changes all of them (single track only; tagged with a small paperclip icon that SOS says is hard to see). Automation now lives in its own clips, one per automation type.
- Praise: SOS calls the move of automation into clips "the winning feature," merging automation and modulation, and ends with "A recommended upgrade." Bitwig 6 was also voted Favorite DAW in the 2026 KVR Readers' Choice Awards (already in Top Picks).
- Complaints: SOS's only listed con is "some minor restrictions when launching automation clips from MIDI controllers."

### Cross-DAW facts (observations, not advice)
- GCS Model 8, Tape 16 and DAR1 all use a fixed-track tape model. Model 8 and Tape 16 both expose wow and flutter as user knobs; DAR1's notes say movement comes only from head wear over time.
- Model 8 keeps its whole tape in RAM, which ties track count times tape length to the device's memory. That's an engine trade-off reviewers point out on iPad.

## Trends — 2026-12-10 (dated sources opened today)
- **Omni build de4d8d0** (KVR, Dec 10, 2026: https://www.kvraudio.com/news/tomasz-gluc-updates-omni-to-build-de4d8d0-with-project-ear-composition-midi-effects-recording-calibrated-physical-models-and-control-surfaces-69775): this free Windows/Linux DAW adds an optional "Project Ear" key-and-chord listener (when it's off, nothing is computed and devices play bit-for-bit as before), composition MIDI effects including a live neural melody generator, and hot-reloading JavaScript control surfaces.
- **Goodhertz v3.15 + Tupe Wow** (KVR, Nov 25, 2026: https://www.kvraudio.com/news/goodhertz-releases-tupe-wow-and-v3-15-update-with-new-tape-modes-for-tupe-70039): one plug-in for tube, tape and wow-and-flutter, with amounts up to 200% ("past its real-world behavior"), new "8 Track" 15/7.5 ips tape models, an "AC Power Frequency" control, and better performance at small buffer sizes.
- **TapeSaturator 1.2.1** (notpumbaa.de, released Nov 14, 2026: https://notpumbaa.de/plugins/tapesaturator/): a free, open-source (AGPL-3.0) tape plug-in using Jiles-Atherton hysteresis at 4× oversampling, a 7.5/15 ips head-bump/bias-tilt EQ, and VU meters calibrated to 0 VU = −18 dBFS.
- **Analog Obsession TheMachine** (Plugin Sphere, Nov 3, 2026: https://pluginsphere.com/analog-obsession-themachine-free-tape-saturation/): a free tube-tape emulation with 7.5/15 IPS, bias, noise and wow-and-flutter controls (VST3/AAX/AU).


## 2026-12-11 — Logic Pro 13 (Apple) and REAPER 7.80–7.86 (Cockos)

### Logic Pro 13 (Apple) — follow-up to the 2026-12-04 Logic Pro entry and Logic 13 trend line
- Sources: CDM review (Peter Kirn, Nov 9, 2026): https://cdm.link/logic-pro-13-touch-and-intelligence/ ; AMAZONA.de test (Nov 9, 2026): https://www.amazona.de/test-apple-logic-pro-13-digital-audio-workstation/ ; Clever Dood review (Jason Ross, Nov 27, 2026): https://www.cleverdood.ca/blog/logic-pro-13-review-solo-artist
- What it is: still a one-time purchase (AMAZONA: €229.99, free update for version 12 owners; Clever Dood paid $199) or part of the Apple Creator Studio subscription (€12.99/month or €129/year). AMAZONA lists an M1 or later Mac and at least macOS Tahoe as requirements and advises zipping the old app as a rollback backup before updating.
- Workflow: a very dark Liquid Glass theme with no light option (CDM). There's a Unified Browser with tags, "Find Similar" and natural-language search, and drum stem splitting into kick, snare, hi-hat, toms, cymbals and "other." A new Play Surface (keyboard and drum-grid layouts, Cmd-K) takes over from Musical Typing. Multi-touch works through Sidecar on an iPad or the touchscreen MacBook Pro, and plug-in windows resize to fit the iPad (CDM). Undo history is now on by default (CDM).
- Engine/stability facts: CDM says the release notes focus on fixes to the Step Sequencer, Takes and comping, Sample Alchemy and video. An AMAZONA reader comment (Dec 1, 2026) says the audio engine reacts noticeably faster, for example when setting a cycle during playback (one user's report, not a measurement).
- Praise: CDM says the touch features "work really well" and are done in a "seamless, refined way." Clever Dood gives the Play Surface a B+, "the one new feature I'll actually use."
- Complaints: the intelligent assistant (beta, subscription only, English only, powered partly by Google Gemini per CDM) mostly returns manual text without pictures and is slower than Help (CDM). AMAZONA rates the update 3.4/5, calls it "more a 12.5 than a major update," and criticizes missing ARA support and dated plug-in UIs like the ES2. Clever Dood says Logic *has* supported ARA since 10.4, but only through Audio Unit versions, so it's clunkier than in other DAWs. (The two reviews disagree on ARA; both are logged as stated.) Clever Dood also asks for "less bloat" and no background spinning beachball.

### REAPER 7.80–7.86 (Cockos) — follow-up to the 2026-12-04 REAPER 7 entry
- Sources: REAPER official changelog (whatsnew.txt; v7.86, Nov 13, 2026): https://www.reaper.fm/whatsnew.txt ; PCMag UK review (updated May 4, 2026): https://uk.pcmag.com/audio-editing/91529/reaper
- Release cadence: 27 dated releases from v7.60 (Jan 31, 2026) to v7.86 (Nov 13, 2026), about one every 11 days, all inside REAPER 7.
- Engine/stability facts (changelog): v7.86 skips some unneeded multi-core work when rendering a single file and fixes a mid-render reset with some CLAP plug-ins, plus two VST3 I/O-reconfiguration crash fixes. v7.83 (Oct 24) improves multi-core use when rendering several tracks in parallel, adds a 2× realtime offline-render limit and an option to skip loudness calculation, and adds a "Hidden FX" folder (many legacy JSFX moved there by default). A March 2026 release improved UI responsiveness under very heavy audio-thread load. v7.80 (Sep 13) added CLAP live-event and bus-size support.
- Workflow: v7.86 adds a new .ReaperPkg package format for one-file install and uninstall of JSFX, extensions and scripts, plus take-marker editing upgrades. v7.83 adds open-source ports of effects and instruments as JSFX (e.g., an automatic double-tracking effect and a Dexed port) and MIDI/OSC learn for track and send volume, pan and mute.
- Praise (PCMag, 4.0 "Excellent"): "nearly all the features and flexibility of powerhouse" DAWs "at a fraction of the cost." It's "fast, with an extremely light memory footprint" (12–26 MB installers), and the Mac version was "rock-solid in testing." Licenses cost $60 (or $225 commercial over $20,000/yr), with free updates through 8.99.
- Complaints (PCMag): "Nonintuitive interface," with a blank-slate first screen, dated dialogs, and stock plug-ins that "look like Settings dialogs." No built-in instruments or loops. No new flagship features since 7.0.

### Cross-DAW facts (observations, not advice)
- Logic 13 and REAPER show two opposite update philosophies: Logic does one big yearly release built around new surfaces (touch, AI browser, assistant), and REAPER ships small dated fixes every week or two inside one major version, with no headline features.
- Reviewers repeat the same complaint about both: Logic gets "bloat" and an assistant that adds steps, and REAPER gets an unintuitive, settings-dialog look. Speed and a light footprint are REAPER's most-praised traits.

## Trends — 2026-12-11 (dated sources opened today)
- **UA Universe + LUNA Builder public beta** (KVR, Dec 10, 2026: https://www.kvraudio.com/news/universal-audio-launches-ua-universe-public-beta-for-luna-70497): Universal Audio now lets users build LUNA "Add-Ons" by describing them in natural language in their own AI coding tool, then publish and share them with usage analytics. Builders can reach nearly every LUNA feature, UAD Spark/Explore plug-ins and installed third-party plug-ins.
- **Bitwig Studio 6.2 Beta 2** (Bitwig changelog posted on KVR forum, Dec 11, 2026: https://www.kvraudio.com/forum/viewtopic.php?t=636341): ARA fixes (edits saved with newer plug-in versions are kept, and a reload is offered once the plug-in scan finishes), Windows audio-engine crash reports with fuller details, and a memory-leak fix. Same-day user replies report plug-in loading loops and "audio engine appears to be hung" on startup in this beta.
- **Modbap Tape Theory** (Hummingbird Media press release, Dec 10, 2026: https://news.hummingbirdmedia.com/modbap-launches-tape-theory-tape-emulation-plug-in): one TAPE knob moves transport speed and tape tension together from stable to worn. Head misalignment softens the top end, and dropouts drop the highs before the level. VHS, cassette and reel formats, NORM/OVER/UNDER bias, live readouts of pitch deviation in cents and wow/flutter rate in Hz, and 768 samples of host-compensated latency at 48 kHz.
- **Analog Legends DeLorean 2** (MMR, Dec 2, 2026: https://mmrmag.com/analog-legends-adds-six-effects-and-a-limiter-to-its-tape-emulation-plug-in/): 126 modeled playback responses (tape and reel-to-reel among them), now with six effect modules and a lookahead limiter, automatable tape stops and reversals, in VST2/VST3/AU/AAX/CLAP.
- **REAPER .ReaperPkg packages** (REAPER v7.86 changelog, Nov 13, 2026: https://www.reaper.fm/whatsnew.txt): a new single-file package format to install and uninstall JSFX, extensions and scripts.

## 2026-12-12 — Ardour 9.0–9.11 (open source) and FL Studio 2026.2 (Image-Line)

### Ardour 9 (Paul Davis and contributors) — first full entry (earlier Ardour trend lines: 2026-12-06 and 2026-12-08)
- Sources: Ardour 9.0 release notes (Feb 5, 2026): http://ardour.org/news/9.0.html ; Ardour 9.10 (Nov 10, 2026): http://ardour.org/news/9.10.html ; Ardour 9.11 (Dec 3, 2026): https://ardour.org/whatsnew.html ; AMAZONA.de test (Aug 14, 2026): https://www.amazona.de/test-ardour-9-digital-audio-workstation/ ; Ardour forum, "Global undo in Ardour? (again)" (Feb 3, 2026): https://discourse.ardour.org/t/global-undo-in-ardour-again/112885
- What it is: GPL open-source DAW, developed for about 27 years (AMAZONA). Free to self-compile on Linux; ready-built versions from US$1 with updates through 9.9, or from US$45 / subscription for updates beyond version 9 (AMAZONA). Harrison's Mixbus is technically an Ardour fork with Harrison DSP and console workflow; SSL (2006) and the SAE Institute (2007) helped fund it (AMAZONA).
- Engine history (AMAZONA): a new MIDI playback engine plus full plug-in delay/latency compensation in 6.0 (2020); clip launching (cue grid) in 7.0 (2022).
- 9.0 workflow: pianoroll windows, cue recording (a looper like Live/Bitwig), **Region FX** (a plug-in attached to one audio region, applied offline when the region is read from disk, so "no additional DSP load"), a realtime multi-source spectrum analyzer, note brushing, multi-touch on Linux/Windows. The 9.0 notes invite feedback instead of "assume that we don't know what we're doing."
- 9.10: optional waveforms that redraw as you drag the gain envelope; macOS GUI now renders through an off-screen image surface, which "appears to improve performance quite noticeably," and direct OpenGL rendering was removed; a wall-clock transport master.
- 9.11 (Dec 3, 2026): "primarily a bugfix release" for VST3 crashes (catching uncaught exceptions from plug-in binaries, recursive latency callbacks, mono bus layouts), plus real-time-safety work on the music-scale code.
- Praise (AMAZONA, Plus list): better MIDI, better clip launching, Region FX and multi-track analyzer, price/performance, strong Linux version, open source, "very flexible and comprehensive routing"; low CPU load and stable.
- Complaints: AMAZONA Minus list: steep learning curve, GUI "somewhat cluttered and not very intuitive," no software instruments or loops. On the forum, users ask again for global undo across mixer and plug-in controls (they say Ableton, Logic and Bitwig have it). Paul Davis replies that the hard part is deciding "what constitutes a change" when a control-surface knob can make hundreds of undo points, that timeouts are "a hack," and that "we will never provide undo for track deletion."

### FL Studio 2026.2 (Image-Line) — follow-up to the 2026-12-05 FL Studio entry
- Sources: Image-Line, "What's new in FL Studio 2026.2": https://www.image-line.com/fl-studio/release/2026-2 ; Dubspot (Theo Nakamura, Dec 7, 2026): https://blog.dubspot.com/fl-studio-2026-2-update
- Release: dated Dec 1, 2026, with a 26.2.1 follow-up on Dec 4 (Dubspot); free under Lifetime Free Updates.
- Workflow: up to 25 effects per mixer track (up from 10), added as needed and drag-reorderable (all editions). Faster stem separation: 6 stems (vocals, drums, bass, guitar, piano, instruments) in All Plugins Edition, faster 4-stem in Producer and up. PitchHiker real-time pitch correction ("no rendering and no waiting"). Pressure stereo compressor with adaptive attack/release and Auto Threshold/Gain. Nebula preset explorer, Chord Stamp, custom toolbar/menu shortcuts, gamepad control, vector UIs for Morphine and Soundgoodizer.
- Discrepancy logged as stated: Image-Line's page says Pressure has "ten algorithms"; Dubspot says eleven.
- Pricing (Dubspot, quoting Image-Line US pricing): Fruity $99, Producer $139, Signature $199, All Plugins $224.

### Cross-DAW facts (observations, not advice)
- Ardour's Region FX shows one way to put an effect on a piece of tape without adding live CPU load: render it when the region is read from disk.
- Undo scope is a real design question: Ardour's lead developer says control-surface gestures make "one change" hard to define, which is why Ardour keeps undo to the editor.
- Mixer-slot limits keep rising (FL: 10 → 25), with slots that appear only when needed so the mixer "stays clean."

## Trends — 2026-12-12 (dated sources opened today)
- **Bitwig Studio 6.2 released (Dec 8, 2026)** (Bitwig release notes: https://downloads.bitwig.com/6.2%20Beta%201/Release-Notes-6.2-Beta-1.html): Event Modulators let individual notes or audio events modulate any device or mixer parameter for their own length (a Modulation tool in the Detail Editor), plus stem separation, stem workflows, ARA work, arranger clips and track presets.
- **FL Studio 2026.2 (Dec 1, 2026)** (Image-Line: https://www.image-line.com/fl-studio/release/2026-2): six-stem separation built into the DAW, real-time pitch correction, and 25 effect slots per mixer track. Dubspot notes Bitwig shipped six-stem separation a week later, so in-DAW stem splitting is now standard across Logic, FL and Bitwig.
- **Ardour 9.11 (Dec 3, 2026)** (https://ardour.org/whatsnew.html): VST3 robustness focus, catching uncaught exceptions thrown by plug-in binaries so they don't take the host down.
- **Tapeminded Rawnetic Master Tape (free; KVR announcement Dec 10, 2026)** (https://tapeminded.com/plugins/rawnetic-master-tape/): mix-bus/master tape with a calibration screw (0 VU at −30 to −6 dBFS, −18 default), two formulations at 15 and 30 ips, head bump ±5 dB, bias ±20%, solid-state/tube/germanium playback electronics, 8× or 16× oversampling, level-matched bypass and a delta mode. The maker says it was developed through blind, loudness-matched tests against twelve tape plug-ins.

## 2026-12-13 — Pro Tools 2026.11–2026.11.2 (Avid) and Pro Tools metering

### Pro Tools 2026.11 (Avid) — follow-up to the 2026-12-03 Pro Tools 2026.11 entry
- Sources: Avid KB, "Pro Tools 2026.11 Release Notes" (last updated Dec 3, 2026): https://kb.avid.com/pkb/articles/en_US/Knowledge/Pro-Tools-2026-11-Release-Notes ; Sound On Sound, "Pro Tools: Metering Options": https://www.soundonsound.com/techniques/pro-tools-metering-options ; VI-Control, "Enjoying Protools 26.11 Update?" (Nov 5, 2026): https://vi-control.net/community/threads/enjoying-protools-26-11-update.176449/
- Releases: 2026.11 on Nov 3, 2026.11.1 on Nov 18, 2026.11.2 on Dec 3, 2026. One installer for Intro, Artist, Studio and Ultimate; the iLok license decides the tier. Minimum 16 GB RAM, and Avid still asks for one or more drives dedicated to audio record and playback.
- New in 2026.11: native MPE (per-note pitch, timbre and amplitude in automation lanes); an **Extensions** framework (Avid and third-party tools in a tabbed side panel, usable with no session open; launch partners Pro Sound Effects, Forte, Soundly, Pibox); an Avid **Stem Separator** (up to six stems, with "all AI analysis and processing" done locally, no cloud upload); native high-DPI and dark theme on Windows, with a scaling option for plug-ins that can't resize; automatic take coloring across tracks for comping.
- 2026.11.2 fix: in Touch/Latch Trim, volume changes made while stopped now revert to the written level when playback starts. 2026.11.1 fixes include a crash when running as a Satellite and slow or jerky video after rapid stop/play.
- Metering (SOS): Intro and Artist get four types (Sample Peak, Pro Tools Classic, Legacy, VENUE Peak and RMS). Studio and Ultimate add two linear types, two VU styles, another RMS option, five broadcast PPM variants and three Bob Katz K-system types. The type is global for tracks, but master faders can have their own. Pre- or post-fader is a global switch. Peak hold is none, infinite or 3 s (default 3 s), and colour break points and return time are adjustable. SOS notes no LUFS loudness option in the track meters.
- What users say: the VI-Control thread opener calls 2026.11 "a good update" and asks whether Avid fixed a crash when editing MIDI in the Edit window with more than one track selected (no answer in the thread when opened).

### Cross-DAW facts (observations, not advice)
- Meter ballistics are a user setting in pro DAWs: Pro Tools exposes VU, PPM and K-system types, with peak hold and return time as preferences.
- In-DAW stem separation is now standard in Pro Tools too (after Logic, FL and Bitwig, logged 2026-12-12), and Avid says its version runs fully locally.

## Trends — 2026-12-13 (dated sources opened today)
- **Pro Tools 2026.11.2 (Dec 3, 2026)** (https://kb.avid.com/pkb/articles/en_US/Knowledge/Pro-Tools-2026-11-Release-Notes): the 2026.11 cycle adds an in-app Extensions platform and local, on-device AI stem separation; 11.2 is an automation fix.
- **Ableton Live 13.0b30 (Dec 9, 2026)** (https://www.ableton.com/en/release-notes/live-13-beta/): Beats-mode clips now start at the waveform position shown, which Ableton says prevents big transients from causing disk dropouts (the old behavior stays available as a debug option), and ARA edits always bounce in stereo.
- **Relic 0.5.5 with RF-37 tape machine (free; BPB, Dec 13, 2026)** (https://bedroomproducersblog.com/2026/12/13/relic-tape-machine/): RiverFlux's third tape model, based on a 1960s valve studio recorder, with three tape types, 15/7.5 ips (slower = more low bump, softer highs), an echo whose repeats go back through the tape stage, and wow, flutter and noise that can each go to zero. It ships as VST3 and CLAP on Windows, macOS and Linux.

## 2026-12-14 — Universal Audio LUNA 3.1 (tape- and console-native DAW) and Reason 14.2.0 (Reason Studios)

### LUNA 3.0–3.1.2 (Universal Audio) — first full entry (earlier LUNA trend line: 2026-12-11)
- Sources: UA, "LUNA Release Notes" (updated Nov 24, 2026): https://help.uaudio.com/hc/en-us/articles/360041532452-LUNA-Release-Notes ; UA, "LUNA Neve Summing Extension Manual": https://help.uaudio.com/hc/en-us/articles/360041911771-LUNA-Neve-Summing-Extension-Manual ; UA, "LUNA Studer A800 Tape Extension Manual": https://help.uaudio.com/hc/en-us/articles/360041911791-LUNA-Studer-A800-Tape-Extension-Manual ; Brad Watts, "Review: Universal Audio Luna Studio," AudioTechnology (Nov 9, 2026): https://www.audiotechnology.com/reviews/universal-audio-luna-studio ; Gearspace, "Universal Audio Introduces LUNA 3.0," page 4 (Sep–Oct 2026): https://gearspace.com/threads/universal-audio-introduces-luna-3-0.1468679/page-4
- What it is: UA's DAW (released 2020), which UA's 3.0 press release calls "the first DAW to offer authentic analog channel strips, summing, and tape extensions from Neve, API, Studer, and Ampex." Free tier (unlimited tracks, Oxide tape extension, eight UAD plug-ins); LUNA Studio $199 or in the UAD Spark Studio subscription ($19.99/month).
- Engine design: tape and console processing are **Extensions built into the mixer**, not plug-ins. Each channel strip has dedicated "Console" and "Tape" sections. UA's Neve Summing manual says it emulates "both the source and bus channels," including the Neve 80-series fader taper and pan law and the 1272 bus amplifiers, with per-bus Headroom, Trim and Impedance controls; UA says it studied multiple vintage 80-series consoles and original service manuals for more than two years. The Studer A800 extension models the Input, Sync and Repro paths of one A800 (Allen Sides / Ocean Way), developed with magnetic recording expert Jay McKnight, and is applied only on playback on audio tracks.
- Latency: lowest with UA's Apollo/Volt interfaces (DSP "Record FX" printed to the track, "near-zero latency via ARM monitoring," per AudioTechnology); otherwise runs on ASIO and Core Audio.
- What reviewers praise (AudioTechnology): "comfortable console environment," "great processing and tape emulation extensions," fast learning curve, very fast plug-in scanning, stereo channels with independent L/R pans. Cons listed: "not a thoroughbred MIDI editor," weaker stem separation.
- What users complain about (Gearspace page 4, opened): paid upgrade path from Luna Pro to Luna Studio felt like being charged for features other DAWs already have (one poster tallies $249 + $80 within a year, comparing it with Logic and Pro Tools); another user corrects parts of that account. 
- LUNA 3.1.2 (Nov 19, 2026): runs web-based "Add Ons" built with the free, open-source (Apache 2.0) LUNA Builder SDK, as floating windows, side browsers or full-screen apps on top of the LUNA engine; also fixes very large memory growth when editing in the Timeline.

### Reason 14.2.0 (Reason Studios) — Reason 10 reference point (rack visual language + what makes it convoluted); follow-up to the 2026-12-09 Reason 13 entry
- Source: Reason Studios, "Reason 14.2.0 released!" (Dec 14, 2026): https://help.reasonstudios.com/hc/en-us/articles/36240294169874-Reason-14-2-0-released
- New: **Bus Folders** (a track folder that is also an output bus; tracks inside route to it automatically, and folders can nest); **Sort Devices and Channels in Track Order** (replaces "Sort Selected Device Groups"); macOS **System Audio** as an audio device option that follows system input/output changes.
- Rack-language facts visible in the fixes: the Rack, the Mixer and the Sequencer each keep their own ordering of devices, and several fixes are about those orders disagreeing (Send FX landing in reverse order in the Rack; new instruments placed out of order with "No Grouping"; a sort command needed to line the Rack up with track order). A fix note also says keyboard focus could stay in the track list when recording started, so Backspace deleted the track instead of the new clip.

### Cross-DAW facts (observations, not advice)
- LUNA is the closest commercial precedent for tape and console character living *inside* the mixer rather than as inserted plug-ins, the same structural idea as the Santoyi sound card stages.
- Folder-as-bus routing is now in Reason 14.2 and LUNA 3.0 (both list folder tracks that route audio).

## Trends — 2026-12-14 (dated sources opened today)
- **Reason 14.2.0 (Dec 14, 2026)** (https://help.reasonstudios.com/hc/en-us/articles/36240294169874-Reason-14-2-0-released): Bus Folders and macOS System Audio as an input/output device.
- **LUNA Builder SDK (LUNA 3.1.2, Nov 19, 2026)** (https://help.uaudio.com/hc/en-us/articles/360041532452-LUNA-Release-Notes): a DAW opening its engine to web-based add-ons under an open-source Apache 2.0 SDK, with a community add-on browser.
- **Modbap Tape Theory (Dec 10, 2026)** (https://news.hummingbirdmedia.com/modbap-launches-tape-theory-tape-emulation-plug-in): one TAPE knob ties transport speed and tape tension together, so turning it moves from stable playback to pitch wander, softer highs "as the head falls out of alignment," and more dropouts, creases and snags; $29.99 intro.


## 2026-12-15 — Cubase 16 (Steinberg) and Bitwig Studio 6.2 public beta (Bitwig)

### Cubase 16 (Steinberg) — follow-up to the 2026-12-05 Cubase 15 entry
- Source: Steinberg, "Cubase 16 Release Notes" (16.0.0, Nov 4, 2026): https://www.steinberg.net/cubase/release-notes/16/
- Audio engine: **Extended ASIO-Guard** adds processing levels that raise the pre-processing buffer from a previous maximum of about 100 ms to up to 280 ms, for playback stability in heavy sessions (more audio processed ahead of time).
- Workflow: Instrument Stacks (several instruments layered on one playable track with key/velocity ranges), a redesigned searchable, non-modal Settings workspace, Ableton Link, expanded MIDI 2.0 support, a contextual Quick Help system being rolled out gradually, a redesigned Tempo Detection workflow, six-part zplane stem separation, new spectral AudioWarp modes, DrumChain and VocalTouch effects, Omnivocal Basic vocal synthesis and Waves Illugen sample-generation integration.
- What users complain about (Steinberg forum threads opened): "Cubase 16 numerous crashes!" (Nov 22, 2026) has one user reverting to Cubase 15, while several other users report Cubase 16 running well and point to third-party plug-ins and setups; a tempo-detection issue is mentioned as still waiting on a fix. "Cubase 16.0.05 MAC OS 26.1 crashing every 20 min" (Dec 3–7, 2026): a Steinberg staff member confirmed from the crash report that it happens while drawing the track-drag indicator line, called it "a bug on our side," and gave a workaround of disabling GPU acceleration in Preferences. Links: https://forums.steinberg.net/t/cubase-16-numerous-crashes/1046918 ; https://forums.steinberg.net/t/cubase-16-0-05-mac-os-26-1-crashing-every-20-min/1047788

### Bitwig Studio 6.2 public beta (Bitwig) — follow-up to the 2026-12-10 Bitwig Studio 6 entry
- Source: Synthtopia, "Bitwig Studio 6.2 Enters Public Beta With Event Modulators, Stem Separation & ARA 2" (Dec 9, 2026): https://www.synthtopia.com/content/2026/12/09/bitwig-studio-6-2-enters-public-beta-event-modulators-stem-separation-ara-2/
- New: Event Modulators (individual notes and audio events modulate parameters and the modulation travels with the clip when moved or copied); offline zplane stem separation into up to six parts with no internet, credits or subscription; a Stems Mixer view and export by stem; ARA 2 plug-ins applied directly to Arranger clips; Track Presets that save device chains plus timeline content; Linux Wayland support. Full release planned for early 2027.

### Cross-DAW facts (observations, not advice)
- Six-stem local separation powered by zplane now appears in both Cubase 16 and Bitwig 6.2 (and Cubasis 3.9 on mobile).
- Cubase's answer to heavy sessions is a deeper look-ahead buffer (up to 280 ms), the same family of idea as REAPER's render-ahead that Luis chose in Q13.
- A GPU-accelerated UI can introduce its own crash class separate from the audio engine (Cubase 16 on macOS, Dec 2026).

## Trends — 2026-12-15 (dated sources opened today)
- **Cubase 16 Extended ASIO-Guard (Nov 4, 2026)** (https://www.steinberg.net/cubase/release-notes/16/): pre-processing buffer up to 280 ms, up from about 100 ms.
- **Bitwig Studio 6.2 public beta (Dec 9, 2026)** (https://www.synthtopia.com/content/2026/12/09/bitwig-studio-6-2-enters-public-beta-event-modulators-stem-separation-ara-2/): modulation attached to individual notes and audio events, plus fully offline stem separation.
- **CLAP spreads (Dec 8, 2026)** (https://sonictoolz.com/clap-plugin-format-melda-dune/): MeldaProduction's free v18 adds CLAP to its whole catalog (and native Windows on ARM); Synapse DUNE 3.7 adds CLAP the same day.
- **Cubasis 3.9 (Dec 15, 2026)** (https://forums.steinberg.net/t/cubasis-3-9-for-ios-and-android-is-available-now/1048743): Steinberg's mobile DAW adds the Magneto tape saturation effect and six-stem separation on iOS and Android.
- **Weekly roundup (Dec 12, 2026)** (https://daw-library.com/en/weekly-daw-roundup-cubase-16-ableton-live-13-beta-fl-studio-2026-2-bitwig-studio-6-2-beta.htm): Ableton Live 13 public beta lists ARA 2, a Step Sequencer and Capture Automation; FL Studio 2026.2 raises mixer slots to 25 effects per track.

## 2026-12-16 — Fender Studio Pro 8.1–8.2.2 (formerly PreSonus Studio One) and Harrison Mixbus 12

### Fender Studio Pro 8.x (Fender) — first full entry (earlier trend line: Studio One renamed Fender Studio Pro 8)
- Sources: Guitar World review by Phil Weller (Feb 5, 2026): https://www.guitarworld.com/gear/electric-guitars/fender-studio-one-pro-8-review · Sound On Sound review of 8.1 by Robin Vincent (Aug 2026): https://www.soundonsound.com/reviews/fender-studio-pro-8-1 · Fender newsroom, 8.2 (Oct 20, 2026): https://www.fender.com/newsroom/273556-fender-studio-pro-8-2-expands-mixing-and-creative-production-tools/ · Studio One & Fender Studio Pro User Forum, 8.2.2 release notes (Dec 8, 2026): https://studiooneforum.com/threads/fender-studio-pro-8-2-2-is-online.2942/
- What it is: PreSonus Studio One Pro rebranded by Fender (owner of PreSonus since 2021) as Fender Studio Pro 8, with a cleaner look and workflow refresh, plus 39 guitar amps, 18 bass amps and 125 modelled pedals built in, and Studio Verb (Guitar World). Runs on Mac and Windows; 8.2 adds MIDI 2.0 on macOS and Linux.
- What reviewers praise: "really easy to use," built-in plug-ins of "great quality," and audio-to-MIDI conversion (Guitar World). SOS calls the in-app Studio Assistant (natural-language help) "really rather brilliant" when asked specific questions, and the Moises stem separation "remarkable" (up to 20 instrument options vs four locally).
- What reviewers complain about: no search inside the Mustang and Rumble amp sims, no customisable parameters on the Channel Overview, note extraction struggles with low registers (Guitar World). The Studio Assistant is beta, "occasionally utter[s] garbled nonsense," has no real link to your project (it insisted a track was at minus infinity when it wasn't), and is only for Studio Pro+ subscribers (SOS). SOS also notes AI in DAWs is "very much up for debate" in the creative industries.
- 8.2 (Oct 20, 2026): Trim Automation (a separate volume layer over existing automation), Dim Solo (dims other channels by a set amount instead of muting), multiple Marker Tracks, guitar and piano stems, Vocal Tune Low Latency mode under 3 ms, replace a plug-in from a menu, Freeze that renders inserts while keeping volume and pan.
- Stability signal: 8.2.2 (Dec 8, 2026) is a bug-fix release of about 20 fixes, including an FX send that stops processing after its FX channel is removed, plug-in settings resetting when copied between tracks, and MIDI Clock Start latency compensation failing.

### Harrison Mixbus 12 (Harrison Audio) — follow-up to the 2026-12-06 Mixbus 11 entry
- Source: Harrison forum, "Mixbus 12 Release is here!!!" (Nathan@Harrison, Jun 30, 2026; thread also lists later hotfixes up to 12.1.21): https://forum.harrisonconsoles.com/archive/index.php/thread-13183.html
- Console-native look: a darker theme drawn from Harrison's 32 Classic console, with darker buses to separate tracks from buses; the backlight on needle-style meters is always on.
- Channel strip: adds a DeNoiser and DeEsser taken from Harrison's MPC digital film console; Focus Channel sections can be collapsed per track or across all tracks.
- Metering: the K-14 and stereo-correlation meters now stay visible whatever is selected on the strip (before, they disappeared when some elements were chosen).
- Other: track templates and plug-in chains, 16 cue slots (up from 8) with clip recording, multi-region piano roll, and control-surface follow-selection (SSL UF8, Behringer X-Touch, Icon V1-M). On Windows, the splash screen now appears before audio/MIDI device scanning, because broken drivers could make startup take minutes and look like a hang.

### Cross-DAW facts (observations, not advice)
- Both entries put a fixed, console-style meter in permanent view (Mixbus 12's always-visible K-14 and correlation meters); compare crossroads Q20 (VU vs PPM).
- AI help inside the DAW is spreading (Studio Pro's Studio Assistant, Maschine+ MCP control), and reviewers describe the same limits: no real awareness of the open project, and beta reliability.
- "Dim solo" (turn others down, not off) is now a built-in mixer option in Studio Pro 8.2, a console monitor-section habit.

## Trends — 2026-12-16 (dated sources opened today)
- **Fender Studio Pro 8.2.2 (Dec 8, 2026)** (https://studiooneforum.com/threads/fender-studio-pro-8-2-2-is-online.2942/): bug-fix release; fixes FX-send, plug-in-copy and MIDI Clock latency-compensation bugs.
- **Fender Studio Pro 8.2 (Oct 20, 2026)** (https://www.fender.com/newsroom/273556-fender-studio-pro-8-2-expands-mixing-and-creative-production-tools/): Vocal Tune low-latency mode under 3 ms for tracking, MIDI 2.0 on macOS and Linux (Windows pending), trim automation.
- **Studio Pro 8.1 AI (SOS, Aug 2026)** (https://www.soundonsound.com/reviews/fender-studio-pro-8-1): a built-in AI help assistant (beta, subscribers only) and Moises stem separation, voice conversion and text-prompt stem generation.
- **Maschine+ 2.4.0 (Dec 16, 2026)** (https://www.noiseharmony.com/post/today-in-gear-2026-12-16): Native Instruments' standalone groovebox gets experimental Linux VST loading, scripting, MCP control for AI agents and SSH root access.
- **Excite Audio Dream FX Rack (Dec 16, 2026)** (same roundup): a 25-module effects rack that can host third-party effects so its modulators control them.

## 2026-12-17 — MOTU Digital Performer 11 and Orchestral Tools Eclectic

### MOTU Digital Performer 11 (first full entry)
- **Platform & philosophy:** Cross-platform macOS and Windows DAW (Windows support added in 2016; 30+ year history), historically strongest among film, TV, and media composers. Sound On Sound (John Walden, Jan 2022, https://www.soundonsound.com/reviews/motu-digital-performer-11 and https://www.soundonsound.com/reviews/motu-digital-performer-11?page=2) characterizes DP's development as "evolution rather than revolution" to avoid breaking long-established user workflows.
- **Audio engine & workflow:** Performed smoothly throughout SOS's review. Standout workflow features include **Chunks** (holding multiple cues, songs, or versions inside a single project file, with folder/playlist organization and split-list search), a **Clips Window** for live performance triggering, **always-on retrospective audio recording**, **Nanosampler 2.0**, and **Articulation Maps** (capable of importing Cubase Expression Maps).
- **What users/reviewers praise:** Rock-solid stability, deep media-composition and multi-cue project management, always-on audio capture as a session lifesaver.
- **What users/reviewers complain about:** Significant initial learning curve for newcomers; stock virtual instruments still require third-party supplementation; complex articulation/notation formatting requires manual setup effort.

### Orchestral Tools Eclectic (launched Dec 17, 2026 — first entry)
- **Scope & engine:** Newly launched composing environment and DAW for macOS and Windows focused on film and media composition (Audio Plugin Guy, Dec 17, 2026, https://www.audiopluginguy.com/news-orchestral-tools-has-released-eclectic-a-composing-environment-and-daw-for-film-and-media-composers/). Designed specifically to cut memory and CPU demands of huge orchestral templates by loading instruments on the fly during arranging.
- **Workflow & features:** Combines recording, editing, mixing, third-party instrument/effect hosting, mic-position management, and stereo/quad/5.1 stem export with neural MIDI voice-splitting, automatic articulation and CC1 curve generation, and in-paint re-rendering (re-rendering only changed notes).

### Cross-DAW facts (observations, not advice)
- **Monitoring latency workarounds are becoming a standalone product category:** null.audio's Lowtency (Dec 1, 2026) runs an armed track's plug-in chain on a separate tiny buffer outside the main DAW so tracking stays low-latency even when the mix requires a large buffer — showing that tracking-vs-mixing buffer friction remains an unsolved pain point across all eight major DAWs.
- **CLAP adoption continues expanding across plug-in catalogs:** United Plugins' catalog-wide CLAP rollout (Dec 17, 2026) reinforces CLAP as a real cross-DAW standard alongside VST3/AU/AAX.

## Trends — 2026-12-17 (dated sources opened today)
- **United Plugins adds CLAP support across its entire product range (Dec 17, 2026)** (https://www.kvraudio.com/news/united-plugins-updates-its-entire-product-range-adding-clap-support-70662): free update across all United Plugins titles, citing CLAP host support in Bitwig Studio, REAPER, FL Studio, Fender Studio Pro (formerly Studio One Pro), MultitrackStudio, n-Track, MuLab, Zrythm, and Qtractor.
- **Orchestral Tools launches Eclectic DAW (Dec 17, 2026)** (https://www.audiopluginguy.com/news-orchestral-tools-has-released-eclectic-a-composing-environment-and-daw-for-film-and-media-composers/): new macOS/Windows composing DAW aimed at cutting template RAM/CPU overhead, pairing full mixing/stem export with neural MIDI voice separation and in-paint note re-rendering.
- **Arvital Audio AudioRoute v1.3.3 — bit-exact 24-bit capture & macOS 15 filter bypass (Dec 16, 2026)** (https://www.kvraudio.com/news/arvital-audio-updates-audioroute-to-v1-3-3---full-top-end-on-macos-15-and-bit-exact-24-bit-recordings-70607): undoes macOS 15's hidden system-capture high-frequency roll-off (up to 6 dB), replaces Apple's sample-rate converter with its own, and delivers bit-exact 16- and 24-bit recordings.
- **null.audio releases Lowtency low-latency monitoring utility for 8 DAWs (Dec 1, 2026)** (https://www.kvraudio.com/news/null-audio-releases-lowtency---low-latency-monitoring-for-eight-daws-70310): hosts VST3, CLAP, and AU plug-ins for an armed track on an independent small buffer so musicians hear low-latency effects while the main DAW mix runs on a large buffer.
## 2026-12-18 — Renoise 3.5 and Ableton Live 13 (Public Beta) + Cakewalk Sonar ASIO notes

### Renoise 3.5 (vertical tracker DAW)
- **Source:** James Langley, "I swapped Ableton Live for Renoise 3.5 — here's what I learned," MusicTech (Feb 20, 2026) — https://musictech.com/reviews/digital-audio-workstations/renoise-3-5-review/
- **Workflow & architecture:** Replaces the horizontal timeline and piano roll with a vertical, top-to-bottom pattern tracker grid (rooted in Amiga tracker heritage) paired with a Pattern Matrix for arrangement, built-in sample editor, always-visible native effects chain (similar in visibility to Ableton Live and Bitwig), in-line hexadecimal FX commands per step, and Lua scripting extensibility. Priced at $88 / €76.
- **What users/reviewers praise:** Exceptional precision and speed for drum programming and breaks once muscle memory builds; in-line FX commands; always-visible native effects; fluid Pattern Matrix arrangement; low price; Lua scripting customization.
- **What users/reviewers complain about:** Steep learning curve with initial creative friction ("feel like a programmer rather than a musician"); heavy reliance on keyboard hotkeys (full keyboard with numpad recommended); much smaller bundled sound library than mainstream DAWs.

### Ableton Live 13 (Public Beta) & Cakewalk Sonar latency notes
- **Sources:** Matt Mullen, "Ableton Live 13 is here: everything you need to know about Live's latest update," MusicRadar (Nov 10, 2026) — https://www.musicradar.com/music-tech/ableton-live-13-is-here-everything-you-need-to-know-about-lives-latest-update · Cakewalk Help Center, "Troubleshooting Latency and Audio Dropouts in Cakewalk Sonar" (Oct 13, 2026) — https://help.cakewalk.com/hc/en-us/articles/360021858253-Troubleshooting-Latency-and-Audio-Dropouts-in-Cakewalk-Sonar
- **Live 13 highlights (facts only):** Public beta introduces long-requested ARA 2 integration, an X0X-style Step Sequencer (8 to 128 steps, per-lane step count, playback rate, direction, swing, plus velocity/offset/length/repeat/pitch-bend/probability lanes and one-click MIDI clip conversion), and Drum Synth (25 percussive models across 9 categories). MusicRadar specifically notes "no AI anywhere to be seen" in the release.
- **Cakewalk Sonar latency/engine note:** Official troubleshooting documentation confirms standard Windows low-latency recording still depends on manufacturer-specific ASIO drivers and tight buffer-size trade-offs (small buffers for live monitoring, larger buffers to prevent clicks/dropouts on dense mixes).

## Trends — 2026-12-18 (dated sources opened today)
- **United Plugins adds open-source CLAP format across its entire product range (Dec 17, 2026)** (https://unitedplugins.com/news/detail/149): free update ships CLAP alongside VST/VST3/AU/AAX for faster plug-in scanning, better multicore CPU core distribution, and flexible modulation in CLAP-capable hosts (Bitwig, REAPER, FL Studio, etc.).
- **MeldaProduction Version 18 brings CLAP support and native Windows on ARM across its whole lineup (Dec 8, 2026)** (https://www.meldaproduction.com/about/news/338): free upgrade adds CLAP, native Windows-on-ARM builds, and MReverbDesigner (real-time curve-drawn impulse-response rebuilding up to 60 seconds while audio plays).
- **Bitwig Studio 6.2 public beta adds Event Modulators and built-in local stem separation (Dec 8, 2026)** (https://musictech.com/news/music/bitwig-studio-6-2-enters-beta/): brings per-event modulation and on-device stem separation into Bitwig's beta cycle.
- **REAPER v7.86+dev1218 pre-release branch (Dec 18, 2026)** (https://club.reaget.com/t/topic/17275): Cockos development build testing granular, element-by-element project import.

## 2026-12-19 — Logic Pro 13.0.1 (Apple) and REAPER 7.69–7.86 (Cockos)

### Logic Pro 13.0.1 (Apple) — follow-up entry
- **Sources:** Agen Schmitz, "Logic Pro 13.0.1," TidBITS (Dec 18, 2026) — https://tidbits.com/watchlist/logic-pro-13-0-1/ · Apple Support, "Avoid system overloads in Logic Pro for Mac" — https://support.apple.com/en-us/108295
- **Audio engine, latency & stability:** Official Apple documentation details separate **I/O Buffer Size** and **Process Buffer Range** settings (larger buffers reduce CPU load at the cost of higher recording latency), dedicated **Processing Threads** (per-core/per-thread CPU) and **Drive I/O** performance meters, optional **Software Monitoring** bypass (monitoring directly from the interface with a 256-sample buffer for both recording and mixing), configurable **Sample Accurate Automation** (turning it off or limiting scope reduces sampler CPU load), and send-bus effects to avoid duplicate per-track DSP load.
- **Logic Pro 13.0.1 release notes (Dec 18, 2026):** First maintenance release following the Nov 2026 Apple Creator Studio subscription-bundle upgrade. Adjusts track-header and list-editor text color and opacity for legibility under Apple's Liquid Glass UI design, fixes a Play Surface window opening bug, fixes Plug-in Manager new-category creation, fixes vertical note dragging in Score Editor, and resolves Drum Splitter stems drifting out of sync with the source file in 48 kHz projects.

### REAPER 7.69–7.86 (Cockos) — follow-up entry
- **Source:** "REAPER 7.69 Review: The Ultimate DAW for Sound Design and Electronic Music in 2026," Cycles Audio (Sep 2, 2026) — https://cyclesaudio.com/reaper-769-review-the-ultimate-daw-for-sound-design-and-electronic-music-in-2026/
- **Audio engine, latency & stability:** Under 19 MB installer footprint, launches in under two seconds, runs natively on macOS, Windows, and Linux; stress-tested at 150 stereo tracks with multi-band processing consuming under 28% total CPU.
- **What users/reviewers praise:** Tiny footprint, low CPU latency across all three desktop OSes, deep ReaScript customization, and one-time license model without subscriptions.

## Trends — 2026-12-19 (dated sources opened today)
- **Apple releases Logic Pro 13.0.1 (Dec 18, 2026)** (https://tidbits.com/watchlist/logic-pro-13-0-1/): maintenance update refining Liquid Glass UI legibility and fixing 48 kHz Drum Splitter stem sync drift after the Nov 2026 Creator Studio upgrade.
- **Native Instruments Maschine+ firmware 2.4.0 adds experimental third-party Linux VST hosting and AI control (Dec 16, reported Dec 19, 2026)** (https://www.audiartist.com/maschine-plus-2-4-custom-vst-ai-control/): opens standalone hardware production to third-party x86-64 Linux VST2/VST3 plug-ins and custom UIs, paralleling Akai's standalone MPC plug-in SDK.
- **PhotonDSP releases interactive 3D rotatable VST3 hardware plugins (3D GammaDelay & 3D WideEngine) plus free 20-module TapeEngine simulator (Dec 15–16, 2026)** (https://musictech.com/news/gear/these-new-plugins-from-photondsp-are-3d/ and https://pianoandsynth.com/tapeengine-free-advances-tape-simulator-by-photondsp-launched/): pairs 20-module tape modeling (wow/flutter, azimuth error, crosstalk, dropouts, asymmetric saturation, soft-knee tape dynamics) with 32-band spectral unmasking and rotatable 3D device UIs.

## 2026-12-20 — Avid Pro Tools 2026.11 and Image-Line FL Studio 2026.2

### Avid Pro Tools 2026.11 (Avid) — follow-up entry
- **New session-wide architecture ("Pro Tools Extensions"):** Released Nov 5, 2026, Pro Tools 2026.11 adds **Pro Tools Extensions**, a new plugin format that spans multiple tracks or the entire session (unlike track-scoped AAX plugins), accessible directly from the Edit window. Launch partners include Soundly and Pro Sound Effects (SFX libraries), Forte (track import/organization/delivery), and Pibox (collaboration/feedback), plus existing Splice and SoundFlow integrations (https://www.avid.com/press-room/2026/11/avid-accelerates-music-creation-and-audio-post-production-with-new-pro-tools-extensions-and-ai).
- **On-device AI Stem Separator & MPE:** Includes a built-in AI **Stem Separator Extension** splitting audio locally into up to 6 stems (vocals, drums, bass, guitar, keys, other) with no cloud upload, included in all tiers including free Pro Tools Intro; also adds **MIDI Polyphonic Expression (MPE)** and Windows workflow improvements (https://www.avid.com/press-room/2026/11/avid-accelerates-music-creation-and-audio-post-production-with-new-pro-tools-extensions-and-ai).
- **OS-update stability friction (user pain point):** In December 2026, Avid posted an urgent DUC warning confirming that Pro Tools' *Import Audio* dialog fails silently on the latest macOS updates (Sequoia 15.8.4, Tahoe 26.7.4, Golden Gate 27.3), forcing users to drag-and-drop audio files until patched (https://www.production-expert.com/production-expert-1/avid-pro-tools-import-audio-issue-with-latest-macos-updates).

### Image-Line FL Studio 2026.2 (Image-Line) — follow-up entry
- **Mixer expansion & workflow:** Released Dec 4, 2026 (free to all owners under Lifetime Free Updates), FL Studio 2026.2 raises the longtime 10-effect ceiling to **up to 25 effects per Mixer Track**, adding slots dynamically as needed with drag-and-drop reordering across all Editions (https://www.image-line.com/fl-studio/release/2026, https://rekkerd.org/fl-studio-2026-2-pitchhiker-pitch-correction-pressure-compressor-and-6-stem-separation/).
- **New built-in tools & format support:** Adds **PitchHiker** (real-time vocal pitch correction while playing/recording with no render wait, All Plugins Edition), **Pressure** (10-algorithm stereo compressor from transparent to analog-inspired with Auto Threshold/Gain, Producer Edition+), faster local **6-stem separation** (All Plugins Edition; faster 4-stem in Producer+), **Nebula** unified preset browser, and Piano Roll Chord Stamp. FL Studio also natively supports the open **CLAP** plugin format (https://www.image-line.com/fl-studio/release/2026, https://unitedplugins.com/news/detail/149).

## Trends — 2026-12-20 (dated sources opened today)
- **2026-12-17 — CLAP plugin adoption expands across major catalogs:** UnitedPlugins updated its entire product range to ship native CLAP alongside VST, VST3, AU, and AAX, citing faster host scanning, better multicore CPU distribution, and flexible modulation; native DAW support now spans Bitwig Studio, REAPER, FL Studio, and Fender Studio Pro (https://unitedplugins.com/news/detail/149).
- **2026-11-05 to 2026-12-04 — Local 6-stem AI separation becomes a standard built-in DAW utility:** Both Avid Pro Tools 2026.11 (Nov 5, 2026) and Image-Line FL Studio 2026.2 (Dec 4, 2026) rolled out on-device 6-stem separation directly inside the DAW without external apps or cloud uploads (https://www.avid.com/press-room/2026/11/avid-accelerates-music-creation-and-audio-post-production-with-new-pro-tools-extensions-and-ai, https://www.image-line.com/fl-studio/release/2026).
- **2026-12-20 — Indie tape-emulation plugins stay active:** Analog Obsession released *TheMachine*, a free tube-driven 7.5/15 ips tape emulation with AAX Native + AudioSuite support (https://www.production-expert.com/production-expert-1/analog-obsession-releases-themachine-a-free-tube-driven-tape-emulation), and HoRNet updated *HoRNet Tape MK2* to v2.1.3 fixing cross-platform UI and DAW spacebar-capture issues (https://www.hornetplugins.com/plugins/hornet-tape-mk2/).

## 2026-12-21 — Ardour 9.0–9.11 (open-source DAW) and Tracktion Waveform 14 Pro / 14.1

### Ardour 9.0–9.11 (open-source DAW)
- **Sources opened:** Ardour 9.11 official release notes (Dec 3, 2026, https://ardour.org/a3_features_session_overview); Phoronix Ardour 9.0 release coverage (Feb 5, 2026, https://www.phoronix.com/news/ardour-9.0-daw); 9to5Linux Ardour 9.11 report (Dec 3, 2026, https://9to5linux.com/ardour-9-11-open-source-daw-adds-multi-touch-support-to-the-virtual-keyboard).
- **Engine, stability, and workflow facts:** Cross-platform open-source DAW for Linux, macOS, and Windows. Major 9.0 release (Feb 2026) introduced multi-touch GUI support on Linux and Windows, piano-roll windows, GUI editing for MIDI cues/clips, direct recording into cue slots, a real-time perceptual analyzer window, keyboard-driven automation editing, and expanded Lua scripting.
- **Host stability focus (9.11, Dec 3, 2026):** Primarily a VST3 stability hardening release: catches uncaught exceptions thrown by third-party plugin binaries, works around recursive plugin latency callbacks, reactivates plugins on the actual GUI thread rather than the disk/butler thread, fixes mono-capable plugin bus layouts on mono tracks, and adds multi-touch virtual keyboard support plus source/target BPM time-stretching.

### Tracktion Waveform 14 Pro / 14.1 (Tracktion)
- **Sources opened:** MusicTech review of Tracktion Waveform 14 Pro by James Langley (Sep 8, 2026, https://musictech.com/reviews/digital-audio-workstations/tracktion-waveform-14-pro-review/); Bedroom Producers Blog on Waveform 14.1 (Nov 5, 2026, https://bedroomproducersblog.com/2026/11/05/tracktion-waveform-14-1/).
- **Workflow and architecture facts:** Descended from Julian Storer's 2002 Tracktion, maintaining a streamlined single-window workspace with deep layout customization across both Free and Pro editions. Waveform 14.1 (Nov 5, 2026) rebuilt the Export/Render window and added AI-powered plugin generation and mix analysis across paid and free tiers.
- **What users/reviewers praise:** MusicTech (7/10) praises deep customization and power-user flexibility, solid bundled effects and instruments, a mature feature set on par with mainstream DAWs, fast workflow for many tasks, and strong value in Waveform Free (which BPB calls widely viewed as a benchmark among free DAWs).
- **What users/reviewers complain about:** MusicTech notes that the abundance of choices makes some workflows less intuitive, cites noticeable glitches and bugs, points to a smaller user community than Ableton/Logic/FL Studio, and flags that the AI Assistant requires a user-supplied API key (adding usage costs).

## Trends — 2026-12-21 (dated sources opened today)
- **2026-12-01 — Browser DAWs adopt WebCLAP (CLAP compiled to WebAssembly):** openDAW 1.1 shipped with WebCLAP support, letting desktop-standard CLAP plugins compile to WebAssembly and run with their own interfaces directly inside a browser DAW, alongside MIDI 2.0 clip files and Mid/Side split (https://opendaw.org/news).
- **2026-12-03 — Host-level VST3 crash & latency-callback hardening:** Ardour 9.11 added uncaught-exception catching around third-party VST3 binaries, GUI-thread plugin reactivation, and workarounds for recursive plugin latency callbacks to keep the audio engine from crashing on misbehaving plugins (https://ardour.org/a3_features_session_overview).
- **2026-11-05 — Free-tier DAWs add rebuilt export pipelines and AI mix analysis:** Tracktion Waveform 14.1 brought a rebuilt Export/Render window plus AI plugin generation and mix analysis to both Waveform Pro and Waveform Free (https://bedroomproducersblog.com/2026/11/05/tracktion-waveform-14-1/).

## 2026-12-22 — Reason 14 (Reason Studios) and Bitwig Studio 6 / 6.2 Beta 2 (Bitwig)

### Reason 14 (Reason Studios) — follow-up entry (Luis's Reason 10 reference point: hardware-rack look, less gimmick / more substance)
- **Visual language & rack workflow:** Built around a virtual hardware rack with 68 native Rack Devices, drag-and-drop auto-routing, and free rear-panel audio/CV cabling, plus an SSL-style multi-stage mixing console with a master bus compressor and Reason 14's new Track Panel for inserts/sends. Reviewer Hollin Jones (MusicTech, Jul 17, 2026 — rating 8/10) praises the hardware-style layout as approachable, fun, and more graphically intuitive for routing than Cubase.
- **What users/reviewers say makes it convoluted or limited:** Lacks depth compared to flagship DAWs — no native video playback, no notation tools, no Audio Unit (AU) plugin support, no VCA faders, no ARA 2 or VariAudio-class pitch editing, no surround/Atmos, and no iOS controller app. Running the Reason Rack as a VST plugin inside another DAW avoids those gaps but adds extra routing and bouncing friction.
- **Audio engine & multicore:** Official Reason Studios performance documentation specifies a configurable "Max audio threads" setting defaulting to physical CPU cores (or high-performance cores on Apple Silicon), with optional hyper-threading audio rendering and troubleshooting advice to step thread count down one by one if performance glitches occur.
- **Sources:** MusicTech Reason 14 review (Jul 17, 2026): https://musictech.com/reviews/digital-audio-workstations/reason-14-review/ ; Reason Studios "Optimizing Performance" docs: https://docs.reasonstudios.com/reason12/optimizing-performance

### Bitwig Studio 6 / 6.2 Beta 2 (Bitwig) — follow-up entry
- **Workflow, modulation & audio editing:** MusicTech's Logic-user review (Clovis McEvoy, Oct 30, 2025 — rating 9/10) highlights the seamless Clip Launcher ↔ Arrangement workflow, DAW-wide modular modulation (LFOs, envelope followers, per-voice MIDI modulation, preset automation curves), Step Recording, and full audio comping/stretching. Main criticisms: no native video file support and basic stock sample instruments.
- **6.2 Beta 2 refinements (Dec 11, 2026):** Official KVR beta changelog notes restored ability to hide both Mixer Panel Clip Launcher and Big Meters sections via view toggles, Shift-click clip height toggle, and Pitch Quantize Grid module improvements during the 6.2 public beta (which introduces Event Modulators, Stem Separation, and ARA 2).
- **Sources:** MusicTech Bitwig Studio 6 review (Oct 30, 2025): https://musictech.com/reviews/digital-audio-workstations/bitwig-studio-6-review-logic-pro-user/ ; KVR Bitwig Studio 6.2 Beta 2 changelog (Dec 11, 2026): https://www.kvraudio.com/forum/viewtopic.php?t=636341

## Trends — 2026-12-22 (dated sources opened today)
- **2026-12-19 — Steinberg Cubasis 3.9 adds 6-part stem separation & tape saturation on mobile:** https://en.zicos.com/proaudio/i32836359-Steinberg-Cubasis-39-Adds-Stem-Separation-Tape-Saturation-And-A-New-Arpeggiator.html — Brings up-to-6-part stem separation, AUv3 MIDI Learn, and a tape saturation effect to mobile DAW workflows.
- **2026-12-17 — United Plugins adds CLAP format across its entire catalog:** https://www.kvraudio.com/news/united-plugins-updates-its-entire-product-range-adding-clap-support-70662 — Ships free-for-life CLAP versions alongside VST/VST3/AU/AAX for hosts including Bitwig, REAPER, FL Studio, and Fender Studio Pro.
- **2026-12-11 — Bitwig Studio 6.2 Beta 2:** https://www.kvraudio.com/forum/viewtopic.php?t=636341 — Iterates on Mixer Panel view toggling (Clip Launcher / Big Meters) and Grid Pitch Quantize during the 6.2 public beta (Event Modulators, Stem Separation, ARA 2).
- **2026-12-08 — MeldaProduction v18 ships CLAP & native Windows on ARM across its whole range:** https://www.meldaproduction.com/about/news/338 — Adds universal CLAP support, native Windows-on-ARM builds, cleaner spectral/pitch DSP, and MReverbDesigner (real-time curve-drawn IR builder).

## 2026-12-23 — Universal Audio LUNA 3.1.3 / 3.1.4 and Harrison Mixbus 12.1

### Universal Audio LUNA 3.1.3 & 3.1.4 (Universal Audio) — follow-up entry
- **Source:** Official LUNA Release Notes (updated Dec 22, 2026): https://help.uaudio.com/hc/en-us/articles/360041532452-LUNA-Release-Notes
- **What's new (3.1.4 on Dec 22, 2026; 3.1.3 on Dec 15, 2026):** Adds Top Bar Navigation on macOS putting Home, Session, and open Add Ons as title-bar tabs; launches **LUNA Build** / UA Universe Add-On builder access; upgrades Add Ons with secure WebSocket (`wss`) remote control, preset save/recall, fixed-aspect resizing, reduced CPU in large sessions, and automatic pause on close. Also adds a keypad **Chord Builder**, chord extraction from both audio and MIDI tracks, and exact numeric typing in the **LUNA Channel** Feature Preview.
- **Engine, stability, and fixes:** Addresses real-world analog-emulation and plug-in stability bugs: fixes an **ATR-102 LUNA Extension** meter failing to respond to right-panned signals, a crash when instantiating Waves v15 VST3 plug-ins, a macOS bug where LUNA's temporary cache could fill the system drive when sessions lived on external volumes, and an AU identifier bug that could break the Dashboard.

### Harrison Mixbus 12.1 (Harrison Consoles) — follow-up entry
- **Source:** Official Harrison Consoles forum release announcement (Oct 21, 2026): https://www.forum.harrisonconsoles.com/showthread.php?mode=threaded&tid=13316&pid=75948
- **Workflow & console-style features:** Built around Harrison's analog-console mixer architecture; 12.1 adds portable USB-drive licensing (locking a license to a `HARRISON`-labeled drive for moving between machines), hierarchical session/track musical scales with MIDI Key Enforcement and chord arpeggios, makeup gain on the per-channel DeNoiser, sequential track renaming (`Stem 1..8`), inline aux/external send level controls in the Focus panel, and a 3-state mixer-strip rec-arm button (Off, Armed, Recording).
- **Engine, recording safety & stability:** Greatly improves crash and unexpected power-loss session recovery (restoring tracks and audio with typically 5 seconds or less lost), locks out destructive session operations (cleanup, renaming, strip import/archive) while recording is active, adds standing LTC/MTC timecode with latched master record-enable on resync, and disables VST3 micro-edit inline controls by default to stop third-party plug-ins from flooding the mixer processor box.

## Trends — 2026-12-23 (dated sources opened today)
- **Acon Digital Mix & Mastering Suite 2 ("Analogue Precision") & Acoustica 8.1 (Dec 23, 2026):** Introduces continuous-time DSP replacing brute-force oversampling in Saturate, Dynamics 2, Multiband Dynamics 2, and Limit 2—claiming 25–44 dB less aliasing than 8× oversampling at roughly one-third the CPU cost and ~1 ms latency. https://rekkerd.org/acon-digital-launches-mix-mastering-suite-2-with-analogue-precision-and-acoustica-8-1/
- **Universal Audio LUNA 3.1.4 WebSocket Add-On Ecosystem (Dec 22, 2026):** Expands native DAW extensibility with title-bar tabbed Add Ons, `wss` remote control, and preset recall alongside native tape/console extensions. https://help.uaudio.com/hc/en-us/articles/360041532452-LUNA-Release-Notes
- **Ableton Live 12.4.15–12.4.17 Maintenance & EQ Eight Adaptive Q (Oct 28–Dec 10, 2026):** Live 12.4.17 (Dec 10) fixes AU plug-in initialization, 12.4.16 (Oct 30) resolves Windows Defender false-positive launch blocks, and 12.4.15 adds an Adaptive Q shelving toggle in EQ Eight's Options menu plus Launchkey MK4 / Akai MPK Mini IV controller scripts. https://www.ableton.com/en/release-notes/live-12/
- **MKS Mixing AutomatIR v1.7 — Apple Silicon-Only macOS Support (Dec 23, 2026):** Ships macOS AU/VST3 natively for Apple silicon while dropping Intel Macs entirely, adding tempo-synced IR auditioning and a rebuilt note-alternating ~4–5 ms guitar Doubler. https://www.kvraudio.com/news/mks-mixing-brings-automatir-to-mac---v1-7-adds-apple-silicon-au-and-vst3-70772


## 2026-12-24 — Steinberg Cubase 16 / 16.0.10 and Fender Studio Pro 8.1

### Steinberg Cubase 16 & 16.0.10 (Steinberg) — follow-up entry
- **Audio engine & ASIO-Guard architecture:** Official Steinberg documentation (*Details on ASIO-Guard in Cubase and Nuendo*, updated Nov 4, 2026) details Cubase's hybrid dual-path engine: a high-priority Real-Time Path (running at the audio interface's 64–256 sample buffer) handles record-enabled tracks, monitored tracks, and external instruments/effects, while the ASIO-Guard Path pre-calculates non-monitored playback tracks into a prefetch queue using a much larger buffer to prevent CPU spikes and dropouts. https://helpcenter.steinberg.de/hc/en-us/articles/32332964360978-Details-on-ASIO-Guard-in-Cubase-and-Nuendo
- **Cubase 16 & 16.0.10 (Nov 4 & Dec 16, 2026):** Cubase 16 extended ASIO-Guard's maximum pre-processing buffer from ~100 ms up to **280 ms** for heavy track-count sessions, unified Preferences/Key Commands/Project Setup/Audio Connections into a redesigned Settings workspace, streamlined external hardware instrument/effect setup, and added Spectral AudioWarp modes. Maintenance update **16.0.10** (Dec 16, 2026) improved Windows MIDI Services stability (fixing loop-preview freezes and USB MIDI hot-plugging), resolved sample-rate mismatch preview artifacts, sped up waveform rendering on long audio files, restored the audio-driver reset key command, and added ALAC and FLAC-in-MP4/M4A support. https://www.steinberg.net/cubase/release-notes/16/
- **What users praise / complain about (facts from docs/release notes):** Praise centers on the hybrid low-latency tracking + high-headroom playback split (now up to 280 ms prefetch) and deep MIDI/Note Expression/Polyphonic Aftertouch handling; maintenance fixes in 16.0.10 highlight earlier pain points around Windows MIDI Services stability, mismatched sample-rate preview glitches, and long-file waveform UI lag.

### Fender Studio Pro 8.1 (formerly PreSonus Studio One) — follow-up entry
- **Rebrand, pricing, and workflow:** MusicTech's July 15, 2026 review (8/10) documents the 2026 transition from PreSonus Studio One to Fender Studio Pro 8/8.1 (perpetual license with one year of updates at £170, or Pro+ subscription). https://musictech.com/reviews/digital-audio-workstations/fender-studio-pro-8-1-review/
- **What users praise:** High customizability, competitive perpetual licensing, strong bundled Fender Mustang Native and Rumble Native amp/cab plugins, native CLAP plug-in host support (noted in United Plugins' Dec 17, 2026 CLAP rollout), and integrated Moises stem separation.
- **What users complain about:** MusicTech flags slow Studio Assistant responses lacking visual guidance, inconsistent Moises stem generation, and bundled content still lagging the biggest DAWs; long-term Studio One users also expressed skepticism over the Fender rebrand, update cadence, and pricing-model shifts introduced around v7–8.

## Trends — 2026-12-24 (dated sources opened today)
- **Steinberg Cubase 16.0.10 & Extended 280 ms ASIO-Guard Prefetch (Dec 16, 2026):** Ships Windows MIDI Services stability fixes, mismatched sample-rate preview fixes, ALAC/FLAC-in-M4A support, and builds on Cubase 16's extended 280 ms hybrid ASIO-Guard pre-processing buffer. https://www.steinberg.net/cubase/release-notes/16/
- **United Plugins Adds Native CLAP Across Entire Catalog (Dec 17, 2026):** Free update brings CLAP format alongside VST/VST3/AU/AAX across all United Plugins products, highlighting growing CLAP host support in Bitwig Studio, REAPER, FL Studio, and Fender Studio Pro. https://www.kvraudio.com/news/united-plugins-updates-its-entire-product-range-adding-clap-support-70662
- **PhotonDSP TapeEngine Free 20-Module Tape Simulator (Dec 15, 2026):** Releases a free modular tape emulator exposing separate controls for asymmetric harmonic saturation, HF softening, LF boost, speed fluctuations, crosstalk, dropouts, noise, and soft-knee Tape Dynamics. https://pianoandsynth.com/tapeengine-free-advances-tape-simulator-by-photondsp-launched/
- **Maurizio AI MIDI Orchestrator v1.6 — Fully Local Neural Arranger (Dec 24, 2026):** Updates its on-device Windows AI MIDI arranger with performance-trained neural drummers/pianists, true-counterpoint horn/string ensembles, and arrange-window energy curves running 100% locally with no cloud dependency. https://www.kvraudio.com/news/maurizio-updates-ai-midi-orchestrator-to-v1-6-70803

## 2026-12-25 — Ableton Live 12.4 / 12.4.17 (Ableton) and MOTU Digital Performer 12 (DP12)

### Ableton Live 12.4 / 12.4.17 (Ableton)
- **Sources:** Official Ableton Live 12 Release Notes (updated Dec 10, 2026, https://www.ableton.com/en/release-notes/live-12/) and Dubspot Live 12.4 feature review (May 5, 2026, https://blog.dubspot.com/ableton-live-12-4-update).
- **Audio engine, latency & stability:** Live 12.4 introduced **Link Audio**, extending Ableton Link from tempo/clock sync into multi-channel local-network audio streaming between Live, Move, Note, and Push Standalone (wired LAN recommended, Wi-Fi fallback) without extra hardware routing or manual latency math. The rebuilt **Erosion** device cut algorithmic latency from ~5 ms down to **2 ms** while adding real-time spectral visualization, Noise Blend, and Stereo Width morph. Maintenance releases through **12.4.17 (Dec 10, 2026)** focused on stability: fixing AU plug-in initialization bugs (12.4.17), resolving Windows Defender false positives (12.4.16), and refining browser search and control-surface mappings (12.4.15).
- **Workflow, praise & complaints:** Live 12.4 also upgraded Delay's LFO (Hz, ms, or beat-synced; 7 waveforms + Morph) and added per-time-selection Stem Separation (Suite) plus a Learn View. Users praise Live's speed for live performance, looping, and now cable-free multi-device LAN collaboration via Link Audio; traditional timeline/mixing engineers still point to Cubase/Pro Tools/REAPER for deep linear tracking, comping, and surround/post mixing.

### MOTU Digital Performer 12 (DP12)
- **Sources:** Official MOTU Digital Performer 12 product page (https://motu.com/en-us/products/software/dp/), MOTU DP12 launch press release (Sept 15, 2026), and PCMag Digital Performer review (https://www.pcmag.com/reviews/motu-digital-performer).
- **Audio engine, latency & workflow:** Shipped **September 15, 2026**, DP12 adds a built-in real-time **Dolby Atmos** 128-channel spatial mixing/rendering engine with ADM file export and binaural headphone monitoring, AI-powered **Stem Separation** (drums, bass, vocals, guitar, strings, brass), a timeline **Arrangement Strip** for dragging/re-ordering song sections with all underlying track data, plus Track Presets, searchable tags, and custom keysets.
- **Praise & complaints:** Reviewers praise DP's deep MIDI, notation, film-scoring, Chunks/live-performance setlist capabilities, built-in Melodyne integration, and compact disk footprint (~2.6 GB on macOS). Recurring criticisms target its weaker bundled virtual instrument collection compared to Logic/Ableton/Cubase and a dense, steep learning curve.

## Trends — 2026-12-25 (dated sources opened today)
- **2026-12-17 — CLAP plug-in format reaches mainstream multi-brand bundles:** United Plugins updated its entire product range (including all 11 free plugins in the United Free Bundle) with native **CLAP** support alongside VST, VST3, AU, and AAX (KVR Audio: https://www.kvraudio.com/news/united-plugins-updates-its-entire-product-range-adding-clap-support-70662).
- **2026-12-08 — Native Windows on ARM64 + CLAP across full plug-in suites:** MeldaProduction Version 18 rolled out CLAP and native Windows on ARM64 builds across its entire catalog (recommending native ARM64 hosts like Bitwig Studio over ARM64EC x64 emulation), plus `MReverbDesigner` for real-time curve-drawn IR synthesis up to 60 seconds (MeldaProduction: https://www.meldaproduction.com/about/news/338).
- **2026-12-25 — Zero-oversampling audio-rate slew/bias tape emulation:** Airwindows released **TapeHack2** (CLAP/AU/VST3/LV2, free/open-source), combining a tape-like softclip transfer function with an audio-rate modulated filter to curb supersonic slew and aliasing without CPU-heavy oversampling (Airwindows: https://www.airwindows.com/tapehack2/).
- **2026-12-10 — Local-network DAW audio streaming matures:** Ableton's **Link Audio** (launched in Live 12.4 and maintained through 12.4.17 on Dec 10, 2026) signals a shift toward cable-free, multi-channel LAN audio sharing across desktop DAWs and standalone hardware (Ableton Release Notes: https://www.ableton.com/en/release-notes/live-12/).

## 2026-12-26 — Magix / Boris FX Samplitude (Pro X → Samplitude 2026) and Ardour 9.11 (first Samplitude entry; Ardour follow-up)

### Samplitude 2026 (Boris FX, formerly Magix) — first entry
- **Sources:** Boris FX documentation, *What's new in Samplitude 2026?* — https://cdn.borisfx.com/borisfx/Documentation/samplitude-suite-2026/en/Content/Was%20ist%20neu%20Sam.htm?TocPath=_____2 · Sam Inglis, *Magix Samplitude Pro X*, Sound On Sound (Apr 2012) — https://www.soundonsound.com/reviews/magix-samplitude-pro-x · Jamie Lendino, *Magix Samplitude Review*, PCMag (updated Sept 27, 2019) — https://www.pcmag.com/reviews/magix-samplitude
- **Audio engine and stability (2026 docs):** The "Economy" engine can now use more than 16 CPU cores; Boris FX says the old 16-core cap was a workaround for stability issues that are now resolved, with a new thread-to-core assignment method. Enables the VST3 "skip silence processing" feature, updates to VST3 SDK 3.8.0, restructures plug-in buffer settings with explanations, and adds an automatic output mute that triggers on dangerous levels (warning dialog, playback continues).
- **Workflow:** Built around "Objects" (clips) that can carry their own real-time insert effects, aux sends, level and pan, all automatable (SOS: it is "perfectly possible to mix an entire multitrack recording" at object level). 2026 adds bidirectional OSC remote control over Wi-Fi (browser-based custom surfaces on tablets/phones, with an OSC message monitor), an FX I/O matrix (Suite), a fader-cap-only drag option to prevent accidental fader moves, and a GPU video engine.
- **Praise:** SOS 2012: "the most heavily featured Windows DAW there is," the object approach "sets Samplitude apart," excellent bundled plug-ins. PCMag 2019 (4.0, "Excellent"): slick object editor, useful metering, support for 32-core processors, DDP master export; "ideal stepping stone on the path to pro-level mastering."
- **Complaints:** SOS: interface heavy on windows, menus and dialogues makes it a challenge for new users; key actions hide in right-click menus; inconsistent plug-in handling; OMF/AAF transfer "a bit of a lottery." PCMag: cluttered UI, "sluggish and a bit glitchy in our testing."

### Ardour 9.11 (Ardour community / Paul Davis) — follow-up entry
- **Sources:** Paul Davis, *Ardour 9.11 Released*, Ardour blog (Dec 3, 2026) — https://discourse.ardour.org/t/ardour-9-11-released/113861 · Marcus Nestor, 9to5Linux (Dec 3, 2026) — https://9to5linux.com/ardour-9-11-open-source-daw-adds-multi-touch-support-to-the-virtual-keyboard
- **Engine and stability:** Primarily a bugfix release for crashes with a variety of VST3 plug-ins (VST3 support refactored; fixes for automation in reverse playback, recursive plug-in latency callbacks, uncaught plug-in exceptions). One forum user reports a plug-in torture-test session that crashed in earlier 9.x builds; Paul Davis says a significant control-surface code redesign is already implemented for the next major version.
- **Workflow:** Source/target BPM for time stretching, multi-touch virtual keyboard, confirmation before one-click VCA removal, monitor-section controls excluded from mixer scenes, transport stops at the end marker but can roll past it, Mackie surface meter traffic reduced when meters are still.

## Trends — 2026-12-26 (dated sources opened today)
- **2026-12-03 — Open-source DAW hardening against plug-in crashes:** Ardour 9.11 ships as a mostly VST3 crash-fix release with a refactored VST3 host layer (https://discourse.ardour.org/t/ardour-9-11-released/113861).
- **2026-12-14 — Local AI stem separation without Python or GPU, bolted onto an open DAW:** a community proof of concept runs Demucs v4 through ONNX Runtime from an Ardour Lua action (about two minutes for a 3:50 song on a 12-core Ryzen, 3 GB RAM); the author notes unclear model-weight licensing and that Ardour doesn't accept LLM-written code (https://discourse.ardour.org/t/stem-separation-from-a-lua-action-no-python-a-working-proof-of-concept/113890).
- **2026 (Samplitude 2026 docs, page undated) — Network remote control and lifted core caps:** Samplitude adds bidirectional OSC control from any browser on a phone/tablet over Wi-Fi and removes its 16-core engine limit (https://cdn.borisfx.com/borisfx/Documentation/samplitude-suite-2026/en/Content/Was%20ist%20neu%20Sam.htm?TocPath=_____2).
- **2026-12-25 — Modular build-your-own-instrument environments and a vendor data incident:** Audio Plugin Guy's weekly roundup covers Baby Audio's BA-Connect modular environment for instruments and multitrack sequences, AudioThing's modular Patchyard, Valhalla Supermassive 6.0.1 (new Sól mode), and Native Instruments' reported customer data incident with advice to watch for suspicious account messages (https://www.audiopluginguy.com/apg-news-roundup-loot-audios-free-instrument-suite-valhalla-supermassive-6-0-1-and-native-instruments-data-incident-25-december-2026/).

## 2026-12-27 — Cakewalk Sonar 2026.12 (Cakewalk by BandLab) — first dedicated entry

### Cakewalk Sonar 2026.12
- **Sources:** Jonathan Sasor (Cakewalk staff), "[Current Release] Sonar 2026.12," Cakewalk Discuss (Dec 1, 2026) — https://discuss.cakewalk.com/topic/99233-current-release-sonar-202612/ ; "Sonar 2026.12 Feedback" thread, Cakewalk Discuss (Dec 2–8, 2026) — https://discuss.cakewalk.com/topic/99243-sonar-202612-feedback/
- **What's new:** opt-in AI Assist preview that works with local or cloud models and through an MCP connection for outside AI apps; it can run track, clip, MIDI, automation, plug-in, ProChannel, Arranger, tempo, routing and project commands and call the CakeScript scripting language. Local models need at least 16 GB of RAM. Also: integrated true-peak limiter (lookahead, inter-sample peak protection, adjustable dBTP ceiling) on tracks and buses, expanded loudness metering (momentary, short-term, integrated, loudness range, true peak, streaming presets) in a "Signal Probe," a Lyrics Track, and GPU-accelerated Now Time cursor rendering with a CPU fallback. The limiter, loudness metering and Lyrics Track require Membership.
- **Engine and stability:** fixes include a crash during audio processing from a mixed-rate timestamp conversion race condition, a potential deadlock when seeking the transport during playback or automation recording, plug-in DPI-context handling for VST2/VST3 and external ProChannel plug-ins, and improved plug-in delay compensation (PDC) reporting.
- **What users praise (feedback thread):** one user driving Sonar from an external AI assistant over the local MCP endpoint called the workflow "excellent" and said it "already changed how I work with the DAW"; another thanked the team for keeping Arranger clip links when sections are duplicated.
- **What users complain about (feedback thread):** AI Assist stopped at about 59.1K tokens with a model that supports far more context; with a local model it confidently gave wrong menu paths for changing the UI language (staff: that operation isn't exposed as a tool call yet); the MCP service only starts when the Assist panel is opened (staff said a fix is a light lift); one user lost keyboard shortcuts after updating.

## Trends — 2026-12-27 (dated sources opened today)
- **2026-12-01 — AI assistants driving the DAW through MCP:** Sonar 2026.12 exposes its commands to local/cloud models and to outside AI apps over MCP (https://discuss.cakewalk.com/topic/99233-current-release-sonar-202612/).
- **2026-12-23 — User-built DAW add-ons made with AI coding tools:** Universal Audio opened UA Universe in public beta; LUNA users describe a tool to Claude Code or Codex, which builds it with UA's LUNA Builder SDK as an Add On that can be shared with other LUNA users (reported by We Are The Music Makers news, https://wearethemusicmakers.co/news).
- **2026-12-24 — Loop-based DAW where everything follows project tempo and key:** MFKNE DAW for macOS adds song-section labelling, offline stem separation and a slicing workbench, EUR 69 until Jan 31, 2027, with a no-account 7-day trial (https://wearethemusicmakers.co/news).
- **2026-12-25 — Modular racks hosting third-party plug-ins, CLAP included:** AudioThing's Patchyard early access lists 100+ modules, a Host module for third-party plug-ins, and VST2, VST3, CLAP, AU, AAX and standalone versions (https://wearethemusicmakers.co/news).
- **2026-12-26 — Pushback on paywalled basic recording:** a Change.org petition asking BandLab to keep basic recording free showed 46,835 signatures on Dec 26, 2026 (https://wearethemusicmakers.co/news).

## 2026-12-28 — GCS Model 8 3.0.3 / 3.0.4 (Gulf Coast Synthesis) and REAPER v7.86 development builds (Cockos)

### GCS Model 8 3.0.3 & 3.0.4 (Gulf Coast Synthesis) — follow-up entry (tape-machine DAW)
- **Sources opened today:** official site https://gulfcoastsynthesis.com/ ; download page and changelog https://gulfcoastsynthesis.com/model8-download.html ; Bedroom Producers Blog, *Gulf Coast Synthesis releases GCS Model 8 v3.0* (Tomislav Zlatic, June 12, 2026, marked "Sponsored By: Gulf Coast Synthesis") https://bedroomproducersblog.com/2026/06/12/gcs-model-8-tape-daw/
- **Audio engine:** the site describes a proprietary real-time tape and transport physics engine (wow, flutter, head settling, oxide age, stiction/stick-slip, dynamic HF response), with each format from 1-inch to cassette as its own model, calculated live so "no two playbacks" are identical. BPB reports the tape modelling uses real-time RAM allocation rather than disk streaming, recommends a modern CPU, and offers a Low CPU mode for older systems.
- **3.0.3 (big update):** a "Unity Gain" mix-bus mode (new projects bounce at the same level they came in; older projects open in "Legacy (Pad)" mode and sound unchanged); a Tape Loop Bench (a second tape machine with the same physics for loops, sound-on-sound and delay, playable live at "essentially zero latency"); a Splice Bench for cutting, reversing and Sgt. Pepper-style scrambling that works globally across all tracks "exactly like reel tape splicing"; true tempo sync and "Reel Lock" (sequencers land on the tape's own bar 1); sampled Rhodes- and Wurlitzer-style pianos, two guitar-amp models, multi-output VST/AU and internal MIDI routing; a full-screen mixer.
- **3.0.4 (current):** named Locators (verse/chorus jump points) and a fix for "phantom VU meter movement."
- **Workflow (BPB):** intentionally destructive like tape (recording over audio erases it; a Snapshot feature protects risky takes); Sound-On-Sound mode disables the erase head; zero-latency punch-ins, VCA groups, fader automation, MIDI learn, 3-band console EQ that can be printed to tape; skeuomorphic console view or a Minimal UI.
- **Platforms / price:** macOS 10.13+ (Intel and Apple Silicon), Windows 10/11, iPadOS 15+, free 8-track iPhone app; perpetual licence on up to three devices; BPB listed $59.99 intro / $69.99 regular with a 10-day trial.
- **What users praise:** the site's featured review quote (truncated on the page) says "Can't think of one feature that has been left out"; Espen Kraft's video review is billed with "Takes me right back to better days" and compares the workflow to a TASCAM 388 console. (Both are quotes chosen by the developer, not independent ratings.)
- **What users complain about:** no independent complaint sources were opened today; the only documented issue is the VU-meter phantom-movement bug fixed in 3.0.4.

### REAPER v7.86+dev1226 (Cockos) — follow-up entry (development branch)
- **Source opened today:** dev build changelog mirrored on the REAPER Chinese community forum (Dec 26, 2026): https://club.reaget.com/t/topic/17285
- **Feature branches bundled in the build:** import project elements individually; actions that trigger render presets; timeline sequences (with a new $sequence wildcard); source/destination editing; fewer open file handles when rendering many files at once; freeze support for ARA plug-ins; adaptive ruler spacing; media-item text notes improvements; per-track text notes.
- **Engine-related fixes:** render now always opens and closes file access from the main thread even when post-processing runs in parallel; macOS AVFoundation encoder error handling fixed; VST3 preset cache rebuilt when needed; several project-import fixes (track routing, mute display, folder structure).

## Trends — 2026-12-28 (dated sources opened today)
- **2026-12-26 — Source/destination (three-point) editing and timeline sequences in REAPER dev builds:** classic film/broadcast editing ideas coming to a music DAW (https://club.reaget.com/t/topic/17285).
- **2026-12-26 — Freezing ARA plug-ins:** REAPER's dev branch adds freeze support for ARA plug-ins (e.g., pitch editors), lowering CPU load for ARA-heavy sessions (https://club.reaget.com/t/topic/17285).
- **2026 (3.0.3/3.0.4 changelog, current release) — Tape-machine DAWs adding second machines and splice tables:** GCS Model 8 adds a Tape Loop Bench and a global Splice Bench running the same tape physics as the main transport, plus a unity-gain mix bus (https://gulfcoastsynthesis.com/model8-download.html).

## 2026-12-29 — TAPE 16 0.9.580–0.9.582 (EMR Music Group) and FL Studio 2026.2 / 2026.2.3 (Image-Line)

### TAPE 16 (EMR Music Group) — follow-up entry (tape-style DAW)
- **Change notes** (https://emrmusicgroup.com/changenotes.html): 0.9.580 (Dec 2, 2026) added a bounce loudness meter with LUFS and true peak, improved plug-in crash safety and scan speed, and fixed a full-disk recording bug and an Erase Range hang. 0.9.581 (Dec 9) made plug-in crash protection run automatically (the "Run Safely" controls were removed), added gain-reduction meters on bus and master strips and Network MIDI ports on macOS 15+, and fixed connecting when an interface is locked at a mismatched sample rate. It also draws the tape pack in code so it turns as it plays, and lets custom machine "mods" carry their own theme. 0.9.582 (Dec 9) fixed dark Classic meters on custom machines and made the LED glow 30% softer.
- **What users say** (Tape Op Message Board thread, May 2–4, 2026, https://messageboard.tapeop.com/viewtopic.php?t=91630): The opening post describes one window, no waveforms, a fixed 16-track layout, commit-style recording with no undo, MIDI printed as audio, and wow/flutter/saturation/tape-age/damage controls, at $29. Praise: one member wrote "it's right up my street" (he already uses Reaper "like a cassette machine"), and another had been "looking for this 10 years ago." Complaints: it seems to need a fairly recent, powerful computer, "out of step with the simplicity"; one studio owner called it "a gimmick... The best thing about 16-track tape is TAPE" and said clients want what a modern DAW provides.

### FL Studio 2026.2 → 2026.2.3 (Image-Line)
- **UNIPHONIC, Dec 23, 2026** (https://uniphonic.com/fl-studio-26-2-1-update/): 2026.2 (Dec 1) added six-stem separation (All Plugins Edition only; Producer and above get an updated four-stem model that Image-Line says is faster and uses less memory), the Nebula preset map, custom shortcuts, and mixer tracks that grow from 10 to as many as 25 insert slots. Image-Line describes an experimental macOS audio-processing change that avoids efficiency cores, which the reviewer says shouldn't be read as a guaranteed gain on every Mac. 26.2.1 (Dec 8) fixed crashes and latency compensation when an effect sends to another mixer track. Image-Line's history lists 2026.2.3 (Dec 21) as current.

## Trends — 2026-12-29 (dated sources opened today)
- **2026-12-08 — Logic Pro 13.0.1** is current; Logic Pro 13 (Nov 5) brought a redesigned UI and a new browser, and its AI Assistant beta is limited to Creator Studio subscribers on Apple silicon with macOS 27 (https://logicpros.net/latest-version-of-logic-pro/, updated Dec 22; Synth Anatomy headline "AI not for everyone," https://synthanatomy.com/category/music-tech-news/software/daw).
- **2026.11 — Pro Tools Extensions:** a new plug-in format that works across multiple tracks or whole sessions, unlike AAX, plus a free on-device AI Stem Separator (six stems, included even in Pro Tools Intro) and MPE support (https://www.digitalmediaworld.tv/production/pro-tools-adds-workflow-extensions-audio-stem-separator-and-midi-expression).
- **December 2026 — on-device stem separation is now standard:** Pro Tools 2026.11, FL Studio 2026.2 and Bitwig 6.2 (Dec 8) all ship it built in (sources above; Synth Anatomy DAW archive).
- **2026-12-22 — Sonora 0.1.96** (free, open source) adds a Master View and "Mix Check," which suggests changes that you inspect rather than auto-applying them, plus a nine-stage reorderable mastering chain (https://www.audiartist.com/sonora-free-open-source-daw-0-1-96-mastering/).
- **2026-12-29 — dawm nightly 0.1.1975:** record and mix from a phone by scanning a code (phone and computer on the same tailnet), and devices that draw what they do to the sound (e.g., Beat Repeat shows the caught slice and its repeats) (https://dawm.studio/changelog).
- **2026-12-09 — TAPE 16 0.9.581:** automatic plug-in crash protection with no user toggle, and a code-drawn tape pack that turns during playback (https://emrmusicgroup.com/changenotes.html).
- **2026-12-01 — FL Studio 2026.2:** experimental macOS scheduling that keeps audio processing off efficiency cores (https://uniphonic.com/fl-studio-26-2-1-update/).
