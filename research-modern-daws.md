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
