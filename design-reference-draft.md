# DAR1 Design Reference

For the next visual pass. Findings only. Not pushed to GitHub.

## 1. Today's design decisions (from the notes)

**Look and build.** Luis hand-draws every screen, scans it, then polishes it in Affinity (Q11, B; https://www.affinity.studio/). Build with TypeScript, JavaScript, and HTML. No slop. 2D hand-drawn, not 3D rotatable. Notes also ban purple gradients, the Inter font, three-column layouts, and a sterile SaaS look. Asked on this call (not yet in the notes): next picture in dry blacks, grays, and white — no blue blueprint lighting.

**Site and words.** Menu: Home, DAR1 (dar1.santoyi.com), SF-1A (sf-1a.santoyi.com), About. Products tab is gone. Domain not bought yet.

About page and tagline, first sentence: "This is for the preservation of authentically created music for tape enthusiasts and anyone else."

Rest of About: "Santoyi LLC is actively creating new products, VSTs, and digital audio workstations. We are inspired and hoping to transcend the digital world and subsequently create physical, tangible products thereafter."

Success: Luis will finish this idea for sure. It does not have to make money or appeal to anyone.

**Decided behavior**
- Q6/Q7, C: recordings stay on each device; only mix settings sync. Phone and desktop share the same mix settings live.
- Save keeps the project where it is. Only New DAR Set starts fresh.
- Q8: one default tape sound. Only head (and reel) degradation changes it.
- Q9: pitch range depends on the reel (small ±12%, or big pro-deck ±50%).
- Q10, B: each plug-in runs in its own safe box, like Bitwig, so a crash never stops the tape.

**Main window (specified).** Two reels, tape head, tape sizes (cassette, 1/8", 1/4", 1/2", 1", 2"), 16 files per tape, pitch, lo-fi warp (intensity only). 16-channel mixer, hand-drawn by Luis (Soundcraft-style layout, original art). SF-1A: one compressor; face art is Luis's; color/texture reference only is the ProCo RAT's dry black metal with white lettering. Degrade on/off (File or Edit) plus an info button; Stock mode has no degrading.

Wi-Fi off wording: "Warning: data is saved on your computer. You are not logged into Wi-Fi. Do you want to log into your account and save this? Moving forward, everything you save can be on your website account at santoyi.com/DAR1."

**Quality bar.** On par with Ableton and Bitwig, but simpler and more efficient. Adding, not retracting. Bypass what makes Tape 16 and GCS Model 8 gimmicky, and appeal even to the Reddit skeptics. Reason 10 is a look reference, but Luis finds Reason overly convoluted. Less gimmick, more substance, tape-friendly UI.

**Still not decided:** transport buttons; mixer channel and master controls; SF-1A controls; other splice-kit layout, other File menu items, login fields, and demagnetizer response buttons. Luis still draws the reels and the SF-1A face.

## 2. DAW trends

`research-modern-daws.md` already covers Ableton Live 12 and Bitwig 5.x: audio quality, latency, Bitwig's plug-in safe boxes, CLAP in Bitwig, and reviews that say both DAWs keep getting more complex. There was no separate trends section, so these 2025–2026 pages were opened today:

- [CLAP format, Oct 27, 2026](https://sonore.dev/blog/plugin-formats-clap-vst3-au-aax-lv2/) — works in Bitwig, REAPER, FL Studio, and Studio One, but not Ableton, Logic, Cubase, or Pro Tools. About 1,230 CLAP plug-ins vs about 13,370 VST3.
- [Stillwell Audio, Sep 15, 2026](https://www.stillwellaudio.com/news/linux-and-clap-available/) — now ships CLAP on Windows, Mac, and Linux, next to VST3.
- [Bitwig plug-in safe boxes](https://www.bitwig.com/modern-foundations/) — app, sound engine, and plug-ins stay separate, so a plug-in crash does not stop playback (already in the daily file; this is Q10 B).
- [GPU Audio SDK, Mar 17, 2025](https://www.gpu.audio/newsroom/gpu-audio-sdk-released) — free toolkit that can move heavy audio work onto NVIDIA, AMD, and Apple Silicon graphics cards, down to about a 1 ms buffer.
- [DAWproject, Steinberg, as of Apr 2025](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/dawproject_c.html) — open file for moving a project between Bitwig, Studio One, Cubase 14/15, and Cubasis. Not used by every DAW yet.
- [BandLab, updated Oct 21, 2026](https://blog.bandlab.com/forking-and-collaboration-on-bandlab-explained/) — cloud DAW with invite-based collaboration (up to 50 people) and a Live Session for working at the same time in a browser.
- [Apple Logic Pro 11.2, May 28, 2025](https://www.apple.com/newsroom/2025/05/logic-pro-amplifies-beat-making-on-mac-and-ipad-with-advanced-new-capabilities/) — Stem Splitter can now pull guitar and piano out of a mix; Flashback Capture can recover a take you forgot to arm.
- [MusicRadar, Jul 3, 2025](https://www.musicradar.com/music-tech/plugins/the-biggest-driver-right-now-is-people-wanting-everything-fast-predicting-the-future-evolution-of-plugin-design) — designers say new plug-ins are moving off fake-hardware looks toward flatter, simpler screens, fewer knobs, and more AI in the workflow.

## 3. Generic UI patterns that get criticized

Findings only. No design advice.

**Tape 16 / GCS** ([r/audioengineering, May 4, 2026](https://www.reddit.com/r/audioengineering/comments/1t3cipa/what_do_people_here_think_of_tape_daws_like_tape/)): many comments call the idea a gimmick or nostalgia marketing, or say the same limits already exist in a regular DAW (u/curbthewire: "It's a gimmick. Nothing more."; u/Small_Dog_8699 prefers Luna "without being pointlessly gimmicky"). One hands-on comment: GCS rewind and fast-forward sounds are "distracting" (u/Resident-Captain-7). Bugs and plug-in issues were common; some later said updates fixed them. The thread was mostly about the idea and workflow, not the graphics.

**Plug-in and DAW UI pages opened today**
- Fake wood, fake cables, fake boxes, fake racks, and big unused pictures that leave almost no room for real controls — [KVR, Jan 29, 2025](https://www.kvraudio.com/forum/viewtopic.php?t=618081), u/paramita123, on BIAS FX / Amplitube and "synths with large wood panels." Same thread ([Feb 3, 2025](https://www.kvraudio.com/forum/viewtopic.php?start=45&t=618081)): fake screws and tiny, hard-to-read type; u/Stokely criticizes heavy 3D "old console" textures and tiny knobs you have to squint at, and prefers flatter vector screens.
- Screens packed with tiny dials, leftover lights, and extra pictures that waste space — [Sound On Sound, Simon Price, May 2004](https://www.soundonsound.com/people/hardware-design-paradigms-why-use-them). On Reason's rack cables, SOS says once many cables pile up, "you can't see where anything is going." A Reason user on [Reddit](https://www.reddit.com/r/reasoners/comments/u8fof9/reason_turns_into_a_mess_once_your_project_and/) called a big project "one big mess of wires, rack devices, mix channels" and "massive clutter."
- [MusicRadar, Jul 2025](https://www.musicradar.com/music-tech/plugins/the-biggest-driver-right-now-is-people-wanting-everything-fast-predicting-the-future-evolution-of-plugin-design): designers say many plug-in screens feel overwhelming, and the old 3D hardware look is fading as the default.

**What the earlier color mockups invented (not in the notes).** The first color mockup added transport buttons, version text, a slogan, a brushed-metal look, and wrong mixer channel numbers, plus a lo-fi warp effect Luis called sloppy. The second mockup stuck to the blueprint layout (transport still said "not decided yet," channels 1 through 16, no extra buttons).

## 4. What people mean by "AI slop"

The r/audioengineering tape-DAW thread does not use "AI slop" to talk about interfaces. The one use in that thread is about music, not look: u/Resident-Captain-7 thanked the Tape 16 developer for "something amazing, just in time to counter the AI slop—real music created by real humans." ([comment](https://www.reddit.com/r/audioengineering/comments/1t3cipa/what_do_people_here_think_of_tape_daws_like_tape/ol5y0h9/))

Similar discussions that do describe the look (pages and comment archives opened today):

- A generic, interchangeable "AI look": "a polished average of familiar patterns. Flashy, impressive, and interchangeable." — u/Shoggophant, [r/ClaudeAI, Oct 2026](https://www.reddit.com/r/ClaudeAI/comments/1x4za5g/how_do_you_minimize_ai_look_in_designs/).
- Defaults stacked together: "purple gradient, Inter, a centered hero with two buttons, three feature cards with icons, soft shadows on everything. Any one of them is fine, but all five at once reads as AI." — u/GhaisD, [same thread](https://www.reddit.com/r/ClaudeAI/comments/1x4za5g/how_do_you_minimize_ai_look_in_designs/pgi7lwi/).
- Obvious tells listed by a designer trying to avoid the look: purple gradients, one word in a different font in the hero, rounded corners, and elements that fade or rise on scroll — u/legable, [r/webdesign, Jun 28, 2026](https://www.reddit.com/r/webdesign/comments/1uhuovu/preventing_the_ai_slop_look/).
- Purple used "way too much," a "generic palette," and a screen that looks "prompted to 'make it look good and modern' without any kind of overarching design language," with pieces "cobbled together" like "a quilt" — [r/vibecoding, Apr 2026](https://www.reddit.com/r/vibecoding/comments/1s37qlp/what_are_the_signs_of_an_ai_slop_ui/), u/Repulsive-Machine706, u/RyanPGoldberg, and u/ganjorow.
- The default out-of-the-box component look: u/Agent007_MI9 said that with a real design reference, a coding tool "stops defaulting to the generic shadcn-out-of-the-box look," and that naming what not to do ("no gradient hero sections, no floating drop shadows") "cuts a lot of the generic AI slop before it even appears" — [r/cursor, Jun 22, 2026](https://www.reddit.com/r/cursor/comments/1uc5ani/how_do_you_get_cursor_to_build_premium_saas_ui/).
- In music software, a commenter called a bass plug-in screenshot "vibe coded… because of the AI slop user interface" — u/FreeRangeEngineer, [r/TechnoProduction, Oct 28, 2026](https://www.reddit.com/r/TechnoProduction/comments/1xhy8ki/base_face_vst/). On KVR, a plug-in developer also referred to "a lot of low-effort AI slop out there right now" ([Mar 4, 2026](https://www.kvraudio.com/forum/viewtopic.php?start=45&t=628382)).

**Honest check:** As logged, DAR1 is positioned against that umbrella (Luis hand-draws the art, scans it, polishes it in Affinity, builds in TypeScript/JavaScript/HTML, and the notes already ban purple gradients, Inter, three-column layouts, and generated finished art); the two color mockups posted on this call were themselves AI-generated images, for reference only, not product art.

