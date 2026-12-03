# Findings: hand-coding Santoyi DAR without AI coding assistance

**Date:** 2026-12-03
**Subject:** What public sources say it would realistically take to build the Santoyi DAR desktop DAW entirely by hand, with no AI coding assistance.
**Product context:** 16-channel infinite-reel tape emulator; C++/JUCE audio engine; JACK/Core Audio; sandboxed plug-ins; hand-drawn UI. Current AI-assisted working estimate (from prior project planning, not re-derived here): about 34–40 sessions (~9–10 weeks at 4 sessions/week). Long poles in that plan: testing/fixes ~8 sessions, drawings ~6, plug-in sandbox ~4, pitch/degradation mode ~4, audio engine/transport ~4. Luis has hands-on tape experience (Fostex E16, Yamaha MT-8X, cassettes), has used Ableton, Logic, Reason, FL Studio, Reaper, and GarageBand, builds his own cables, and repairs gear (Leslie 122). He is not described as a professional C++ programmer.

This file is **findings only**. It lays out factual tradeoffs from sources opened for this research. It does **not** recommend whether to use or not use AI. Figures and quotes are taken only from those sources and are linked. Where a source is silent, that silence is noted rather than filled in. If a figure is someone's estimate, it is labeled as that person's estimate. Forum and interview comments are marked as such.

---

## 1. Scope and method

Opened on 2026-12-03: METR's 2025 RCT write-up and February 2026 update; the GitHub/Microsoft/MIT Copilot experiment (Peng et al., arXiv:2302.06590); Google's enterprise RCT (Paradis et al., arXiv:2410.12944) and its citation of Cui et al.; first-person histories of Ardour (Paul Davis), REAPER (Justin Frankel), Tracktion/JUCE (Julian Storer), Bitwig, and Zrythm; Jatin Chowdhury's DAFx-19 tape-modeling paper, CV, and AnalogTapeModel repo; Ross Bencina and Timur Doumler on real-time audio threads; Bitwig's plug-in hosting documentation; Joel Löf's VST-host write-up; the JUCE forum thread "Designing a DAW from Scratch with JUCE"; a KVR Audio thread on learning C++ to make a plugin; and selected Hacker News comments by Paul Davis.

No source was found that measures "a non-professional C++ programmer hand-coding a 16-channel tape DAW versus an AI-assisted 9–10 week plan." The time section therefore separates (a) published productivity experiments, (b) real historical DAW and plugin timelines, and (c) forum estimates, and does not collapse them into one invented multiplier.

---

## 2. Productivity studies (AI-assisted vs hand, among professional programmers)

These studies are of people who already program for a living, usually on bounded tasks. They are not studies of learning C++ or of building a DAW.

### 2.1 METR 2025 RCT — experienced open-source developers, 19% slower with early-2025 AI

METR ran a randomized controlled trial of 16 experienced open-source developers completing 246 real issues on mature repositories they already knew well (on average: 5 years on the repo, repos around 1 million lines of code and 22k+ stars). Each issue was randomly assigned to allow or disallow early-2025 AI tools. When AI was allowed, developers mainly used Cursor Pro with Claude 3.5/3.7 Sonnet. Before starting, developers forecast that AI would reduce completion time by 24%. After the study they still believed AI had reduced time by 20%. The measured result was the opposite: allowing AI **increased completion time by 19%** (METR later restates the confidence interval as between +2% and +39%).

METR is explicit about the setting: this is experienced developers on familiar, high-quality, mature codebases. In a FAQ they write that it "seems plausible or likely that AI tools are useful in many other contexts different from our setting, for example, for less experienced developers, or for developers working in an unfamiliar codebase." That caveat matters here: a greenfield DAW built by someone who is not a professional C++ programmer is not the METR setting.

Sources:
- [METR, 2025-07-10: Measuring the Impact of Early-2025 AI on Experienced Open-Source Developer Productivity](https://metr.org/blog/2025-07-10-early-2025-ai-experienced-os-dev-study/)
- [arXiv:2507.09089](https://arxiv.org/abs/2507.09089)
- [Ars Technica coverage](https://arstechnica.com/ai/2025/07/study-finds-ai-tools-made-open-source-software-developers-19-percent-slower/)

### 2.2 METR February 2026 update — they treat the 19% figure as outdated, but the new experiment as unreliable

On 2026-02-24 METR wrote that the early-2025 results "no longer reflect the current impact of AI models on open-source developer productivity" and that, based on conversations with participants, "it is likely that developers are more sped up from AI tools now — in early 2026 — compared to our estimates from early 2025." They also say the new experiment is an unreliable signal because of selection effects: more developers now refuse to work without AI, and 30–50% of surveyed developers were not submitting tasks they did not want to do without AI. Raw follow-up numbers they do report (with wide intervals that include no effect): for the subset of original developers, an estimated 18% speedup (CI −38% to +9%); for newly recruited developers, 4% speedup (CI −15% to +9%). METR warns that the true speedup could be higher among people and tasks selected out of the experiment, and that self-reported speedups can be unreliable (as their 2025 study showed).

Source: [METR, 2026-02-24: We are Changing our Developer Productivity Experiment Design](https://metr.org/blog/2026-02-24-uplift-update/)

### 2.3 GitHub / Peng, Kalliamvakou et al. — 55.8% faster on one JavaScript HTTP-server task

A controlled experiment (15 May–20 June 2022) recruited 95 freelance developers on Upwork and asked them to implement an HTTP server in JavaScript. The Copilot group, conditioning on those who finished, averaged 71.17 minutes; the no-Copilot group averaged 160.89 minutes, a **55.8% reduction** in completion time (p = 0.0017; 95% CI for the improvement 21%–89%). The paper itself notes this is a standardized short task, "instead of a task where developers collaborate on large projects in professional proprietary and/or open-source settings." Inverting 55.8% faster means the hand-coded version of *that specific task* took about 2.26× as long. It is not a DAW, not C++, and not real-time audio.

Sources:
- [arXiv:2302.06590, The Impact of AI on Developer Productivity: Evidence from GitHub Copilot](https://arxiv.org/abs/2302.06590)
- [GitHub Blog summary (states "55% faster")](https://github.blog/news-insights/research/the-economic-impact-of-the-ai-powered-developer-lifecycle-and-lessons-from-github-copilot/)

### 2.4 Google / Paradis et al. — about 21% faster on a complex enterprise task (adjusted estimate; large CI)

A randomized controlled trial with 96 full-time Google software engineers, using internal Google AI tooling in summer 2024, on a complex enterprise-grade task. On average, developers in the AI condition finished in 96 minutes (N=47, SE=9.3) versus 114 minutes (N=46, SE=8.1) without AI. A t-test on log time found the raw difference significant (p = .038). After controlling for other factors, the authors' best estimate is about a **21%** shortening of time on task (from Model 2; they also report 26% from Model 3). They state the confidence intervals are large and the adjusted estimate is not statistically significant at p < 0.05 (Model 2: 95% CI [−0.51, 0.03], p = 0.086). They describe this as smaller than Peng et al.'s 56% and aligned with Cui et al.'s 26% throughput result. They also warn that a lab effect size from internal Google tools in summer 2024 should not be assumed to apply more broadly or over time.

Source: [arXiv:2410.12944v3, How much does AI impact development speed? An enterprise-based randomized controlled trial](https://arxiv.org/abs/2410.12944)

### 2.5 Cui et al. — 26% more completed pull requests with Copilot (field experiments)

The Google paper cites a pooled analysis of three field experiments (n = 4,867) by Cui, Demirer, Jaffe, Musolff, Peng, and Salz, in which developers with access to GitHub Copilot showed a **26%** increase in throughput measured as completed pull requests. Microsoft Research's page for the paper reports a precision-weighted average increase of **26.08%** (SE 10.3%) in weekly completed pull requests across experiments at Microsoft, Accenture, and a Fortune 100 firm. This is a throughput metric (more PRs per week), not a stopwatch on one task, and again is professional developers in existing workplaces.

Sources:
- As cited in [Paradis et al.](https://arxiv.org/abs/2410.12944)
- [Microsoft Research publication page](https://www.microsoft.com/en-us/research/publication/the-effects-of-generative-ai-on-high-skilled-work-evidence-from-three-field-experiments-with-software-developers/)
- [MIT Economics draft PDF](https://economics.mit.edu/sites/default/files/inline-files/draft_copilot_experiments.pdf)

### 2.6 What these studies do and do not imply for a 34–40 session plan

If the Peng 55.8% or Google ~21% speedups were applied mechanically to a 34–40 session AI-assisted plan, a programmer *already fluent in the stack* might be looking at roughly 1.3× to 2.3× as long by hand — on the order of about 43–90 sessions, or about 11–23 weeks at 4 sessions/week. METR 2025 would point the other way (hand slightly faster) in its narrow setting of experts on familiar mature code. METR 2026 no longer stands behind that 19% slowdown as current, but also does not offer a reliable replacement number.

That arithmetic is **not** a realistic range for this project as a first C++ DAW. The study populations already knew how to program; the tasks were hours-long issues or a single lab exercise, not months of real-time DSP, tape physics, plug-in sandboxing, and a custom UI; and METR itself says its slowdown result should not be generalized to less experienced developers or unfamiliar codebases.

---

## 3. Real timelines of hand-built DAWs and closely related tools

These are more informative than the lab multipliers, with an important caveat: almost every example below was built by people who were already expert programmers, or by a small team of them.

### 3.1 Ardour — Paul Davis (already a longtime Unix/C++ programmer)

Paul Davis had been programming since the mid-1980s, was an early Amazon.com engineer, and had written device drivers before starting a DAW. In his definitive 20th-birthday account (2019-12-29) he dates the start to about 28 December 1999. He sat down to write a 24-track hard-disk recorder and playback application (initially HDR32/96). Quote: "It took me about 3-4 weeks to get this working (borrowing button images from the photographs of the relatively Mackie HDR24 which had just come out!)." It could record and play 24 channels. It could not edit.

A few months later he and other early testers decided a recorder alone was not enough. Mid-2000, Davis and Taybin Rutkin decided to write their own editor. Quote: "How hard can it be?" they said to themselves, and got started. Closing the same 2019 post: "In a few days, it will be 2020. The editor is still a work in progress."

LWN (2014), summarizing project history: Davis "had started the project in 2000, working full-time on Ardour for several years, buoyed by a windfall from his work for Amazon.com." The first stable 0.99 release was **September 2005** (the project skipped 1.0). That is roughly six years from the December 1999 start, with later contributors, and the program has continued for 25+ years.

In a 2009 Linux Journal interview, Davis said: "The driver took a few weeks, and a month or two later, I had a working recorder. It was only a few months later that I and other early users/testers recognized that a recorder by itself was useless and that we needed an editor. Had I known then what I know now about what is involved, I think I would have given up."

On Hacker News, 2025-02-13, commenting as PaulDavisThe1st: "I've been working on Ardour for 25 years now, and it took me 7-10 years to develop the right kind of skin for dealing with 'user feedback'."

Sources:
- [Ardour: 20th birthday, Paul Davis, 2019-12-29](https://discourse.ardour.org/t/ardour-20th-birthday/102333)
- [Linux Journal, Dave Phillips, June 2009: Paul Davis: an Ardour for the Challenge](https://www.linuxjournal.com/article/10295)
- [LWN, 2014-07-09: The future of Ardour](https://lwn.net/Articles/604718/)
- [Hacker News comment, 2025-02-13, item 43037404](https://news.ycombinator.com/item?id=43037404)

### 3.2 REAPER — Justin Frankel (already author of Winamp)

Frankel's own blog, 27 November 2005: "OK so I've been spending the last 9 days or so writing a new program, called REAPER... There's a lot to do, which I'm excited about, but it's already quite usable... The biggest obstacle I face is DirectX and VST plug-in support, since the APIs for hosting them seem to be a pain." He hoped for a v0.9-style beta by Christmas 2005. Forum memory and later write-ups date the start around 18 November 2005.

Sound on Sound (June 2007): the initial PC-only preview was December 2005; the official shareware release was **August 2006** (~9 months from the start). Tape Op interview: it was initially just Frankel; Christophe Thibault joined in 2006. Frankel is an unusually fast, already-famous C++ programmer; the 9-day build was a personal multi-track editor, not a finished host with plug-in sandboxing.

Sources:
- [Justin Frankel, 2005-11-27: a new project: multi-track audio editing](https://www.1014.org/?article=283)
- [Sound on Sound, June 2007: Cockos Reaper DAW](https://www.soundonsound.com/reviews/cockos-reaper-daw)
- [Tape Op #80: Behind The Gear with Justin Frankel and Christophe Thibault](https://tapeop.com/interviews/80/justin-frankel-and-christophe-thibault)
- [Cockos forum, "Happy 7th Birthday REAPER!!" (start dated around 18 Nov 2005)](https://forum.cockos.com/showthread.php?t=113611)

### 3.3 Tracktion / JUCE — Julian Storer (professional programmer, spare time)

In a Great Software People interview transcript, Storer said he wanted to record guitar on a PC, found early Cubase "clunky and barely worked," and thought, "How hard could it be to build a DAW?" He started in his spare time "and by 1999 or 2000, I had something functional." While building it he extracted a library for UI, file handling, and threading; that library became JUCE. In a 2015 MusicRadar interview he said: "I released Tracktion 1.0 somewhere around 2001, and Mackie took it over from me around 2003." He already had a computer-science background and professional experience at Lightworks (video editing) and in audio post.

Sources:
- [Headchannel / Great Software People E19 transcript, Julian Storer](https://headchannel.co.uk/blog/writing-the-future-of-digital-music-creation-with-cmajor-software-co-founder-julian-storer-19/)
- [MusicRadar, 2015-07-17: Meet the programmers: Tracktion Software Corporation](https://www.musicradar.com/news/tech/meet-the-programmers-tracktion-software-corporation-624725)

### 3.4 Bitwig — small team of former Ableton developers, 4–5 years

In a 2017 Soundrope interview, managing director Placidus Schelbert said Bitwig Studio was released in March 2014, that "ソフトの開発期間に4~5年を要しています" (development took 4–5 years), and that the company itself was then about eight years old. It started with three developers and one graphic designer; Schelbert joined in sales six months later. The three developers had spent about two to three years at Ableton. Sandboxing was part of the original architecture: separate programs for the project, the audio engine, and plug-ins, so a plug-in crash would not take down the session. A 2014 Berliner article used the looser phrase "almost eight years to develop," which may be counting company age rather than Schelbert's 4–5 year development figure; Schelbert's own interview is the primary figure used here.

Bitwig's later documentation (15 March 2019, around the 2.5 hosting overhaul) describes five hosting modes, from "Within Bitwig" (least memory, a plug-in can crash all audio) through "Together," "By manufacturer," "By plug-in," to "Individually" (safest, most memory-intensive). Default is Together.

Sources:
- [Soundrope interview with Placidus Schelbert and Falko Brocksieper, 2017-10-31](https://soundrope.com/blog/bitwig-interview/)
- [Bitwig: Plug-in Hosting & Crash Protection in Bitwig Studio, 2019-03-15](https://www.bitwig.com/learnings/plug-in-hosting-crash-protection-in-bitwig-studio-20/)
- [Speakhertz interview with Dominik Wilms, 2014-02-12](https://speakhertz.com/6799/interview-bitwig-technical-support-manager-dominik-wilms)
- Secondary press figure: [The Berliner, 2014-11-14](https://www.the-berliner.com/politics/homegrown-music-tech/)

### 3.5 Zrythm — primarily one person, about 6 years 4 months to v1.0.0

Alexandros Theodotou announced Zrythm v1.0.0 on 22 November 2024 as production-ready on GNU/Linux (Windows and Mac still beta). In that post he wrote: "Professional DAWs typically evolve over decades with large teams behind them. Zrythm is primarily a one-person project, and the progress we've made is substantial." Public project histories and directory entries date the start to July 2018, which is about 6 years and 4 months to the 1.0 announcement. (This research did not independently re-open the first git commit; July 2018 is the commonly stated start.)

Source: [Zrythm Forum, 2024-11-22: Release Announcement: Zrythm v1.0.0](https://forum.zrythm.org/t/release-announcement-zrythm-v1-0-0/201)

### 3.6 CHOW Tape — Jatin Chowdhury, a tape *plugin*, January–April 2019

This is not a DAW. It is included because tape-emulation math is a named long pole for DAR.

Chowdhury's CV lists "Analog Tape Modelling, Lead Researcher, January 2019 – April 2019," and "Developed an open-source audio plugin implementing the analog tape model as a real-time system." He already held a B.S. in Electrical Engineering (USC, with minors in Physics and Music Recording) and was in the Stanford CCRMA master's program, with guidance from Julius Smith acknowledged in the paper. The DAFx-19 paper, "Real-time Physical Modelling for Analog Tape Machines," models a Sony TC-260 from physical principles: Karlqvist record-head fields, Jiles–Atherton hysteresis (a nonlinear ODE for magnetization M as a function of field H), AC bias, play-head losses, and wow/flutter taken from pulse trains recorded through the real machine and applied as a modulating delay line. He notes that without oversampling, the hysteresis solver is unstable at Nyquist (trapezoid-rule derivative) and that oversampling is needed to mitigate aliasing from the nonlinear hysteresis.

Sources:
- [Chowdhury CV (CCRMA)](https://ccrma.stanford.edu/~jatin/about/cv.pdf)
- [DAFx-19 paper (PDF)](https://www.dafx.de/paper-archive/2019/DAFx2019_paper_3.pdf)
- Also posted at [CCRMA](https://ccrma.stanford.edu/~jatin/420/tape/TapeModel_DAFx.pdf)
- [GitHub: jatinchowdhury18/AnalogTapeModel](https://github.com/jatinchowdhury18/AnalogTapeModel)

---

## 4. Forum and interview estimates for building a DAW or learning C++/JUCE

These are labeled estimates by the people who made them, not measured project data.

### 4.1 JUCE forum, August 2021: "Designing a DAW from Scratch with JUCE"

The original poster asked how many hours it would take "for someone who knows what they are doing" to build a basic DAW (tracks view, VST inputs, piano roll, MIDI editor).

- **ImJimmi:** "A lot. Even a basic project will take hundreds of hours to do properly... Even a basic DAW will likely require thousands of hours. A full team of experienced developers would take several years to build a DAW."
- **masshacker** (had worked on commercial and hobby DAWs, with JUCE and with native APIs): "It's a lot of work." On a tracks view plus VST, piano roll, and MIDI editor: "This requires years of work, because all these things are just what the user is going to see. But these features are built on top of an engine." He described a pet-project JUCE DAW written from scratch (UI, drivers, plugin hosting) that he had been working on "on and off for the past eight years." He also flagged heavy custom drawing as something that requires knowing the library's bottlenecks, and said "the UI/UX side of things... can go wrong very fast, especially nowadays with large screens and a tremendous amount of pixels to handle."
- **daniel:** "for a MVP I would at least plan with 3-5 months full time. For a proper product I would not work with a freelancer but try to get somebody on board... And I agree with the previous posters, that this could easily (and most likely will) become a lifelong journey."
- **benvining** (his estimate): "If you're bankrolling this yourself, I'd guess you'll need at least $100,000+ to pay your team of developers for all the time it will take (and that is probably a low estimate). I also wouldn't expect to have even a working beta version for a year or two (again, a conservative estimate). This is an absolutely enormous undertaking, I cannot stress this enough."
- The original poster later wrote: "I appreciate your input, because as a user of many DAWs, it isn't obvious that building one would be that difficult."

Source: [JUCE forum, 2021-08-31: Designing a DAW from Scratch with JUCE](https://forum.juce.com/t/designing-a-daw-from-scratch-with-juce/47616)

### 4.2 KVR Audio, August 2020: a beginner asking how long to learn to code a good reverb *plugin*

The asker had "been a music technologist for over 20 years" and was "completely new to coding." This is a plugin, not a DAW.

- **Polomo123:** "Learn C++ 1-3 Years (if you fast) 5 Years (normal) 3h A day 6 Months to learn how to use Juce as a Framework So if you really good 1,5 Years More likely 3-6 Years."
- **syntonica:** "Learning basic code? Maybe 6 months. Learning to make a decent reverb? Maybe 6 years."
- Other replies stressed that a "good" algorithmic reverb is among the harder processors and that DSP research adds more years. Those later additions are about reverb craft specifically, not about a general DAW, and are noted only as context that audio DSP quality is often estimated in years even after the language is learned.

Source: [KVR Audio, 2020-08-18: How long will it take to learn code and make a good reverb plug in](https://www.kvraudio.com/forum/viewtopic.php?t=551071)

---

## 5. A realistic range for *this* project, hand-coded (synthesis of the sources, not a new measurement)

There is no published, measured multiplier for hand-coding Santoyi DAR without AI.

What can be said from the sources, without inventing a single year-count:

1. Short published multipliers for *already-employed programmers on bounded tasks* cluster between "no help / a slight slowdown in one 2025 expert-on-familiar-code setting" and "about 21–56% faster," which would turn a 9–10 week plan into something on the order of the same length up to roughly twice as long. Those figures do not include learning C++ or the specialized work below.
2. Historical full DAWs hand-built by *already expert* programmers or small expert teams took from about a year (Tracktion 1.0; REAPER to official shareware — both by unusually experienced, already-shipping programmers) to four to six-plus years (Bitwig's 4–5 years with three ex-Ableton developers plus a designer; Zrythm ~6 years 4 months, primarily one person; Ardour ~6 years to the first stable 0.99, then ongoing). Narrower first cuts by those same experts were much shorter: Davis's 3–4 week recorder with no editor; Frankel's ~9 day personal multi-track editor without VST/DirectX hosting.
3. Forum estimates for a *basic* DAW by someone who already knows JUCE: thousands of hours; 3–5 months full time for an MVP (daniel's figure); years for a proper product; a working beta in "a year or two" as benvining's conservative guess; one hobby from-scratch JUCE DAW described as eight years on and off.
4. Forum estimates for a *beginner* first learning C++, even for a single plugin rather than a DAW, are typically measured in years (Polomo123: 1.5 years if "really good," more likely 3–6 years at a few hours a day; syntonica: basic code maybe 6 months). A 16-channel host with sandboxing, a tape model, JACK/Core Audio, and a custom-drawn UI is larger than a plugin.

Taken together, the public record describes hand-coding a full desktop DAW of this scope, including learning C++ if starting from a non-professional-programmer baseline, as a **multi-year** effort, not a 9–10 week one. The short AI-vs-hand study multipliers do not, on the evidence, describe that situation. This is a reading of the sources, not a new timed estimate.

---

## 6. Hardest parts to hand-code

### 6.1 Real-time audio thread (lock-free, no allocation)

Ross Bencina's widely cited article "Real-time audio programming 101: time waits for nothing" collects the constraint from official APIs:

- JACK docs for `jack_set_process_callback()`: "The code in the supplied function must be suitable for real-time execution. That means that it cannot call functions that might block for a long time. This includes malloc, free, printf, pthread_mutex_lock, sleep, wait, poll, select, pthread_join, pthread_cond_wait, etc, etc."
- Jeff Moore, Apple, on the Core Audio mailing list, quoted by Bencina: "Your IOProc is making blocking calls to the HAL and it is calling NSLog which allocates memory and blocks in fun and unexpected ways. You absolutely cannot be making these calls from inside your IOProc. You also cannot be making calls to any ObjC or CF objects from inside your IOProc. Doing any of these will eventually cause glitching."
- Microsoft XAudio2 documentation, also quoted there, warns against disk access, thread synchronization, or other blocking work in the audio callback.

Bencina's framing: digital audio is a constant-rate stream; if the next buffer is not ready when the converter needs it, the audio glitches, and "you do not want your software's audio to glitch." These principles "apply equally" to JACK, ASIO, ALSA, Core Audio, WASAPI, and portable APIs.

Timur Doumler (2020): typically 1–10 ms between callbacks; a common default of 128 samples at 44,100 Hz is 2.9 ms. "If your process does not compute its audio output and write it into the provided buffer before this deadline, you will get an audible glitch, rendering your product worthless for professional use." "It is therefore commonly taught that you cannot do anything on the audio thread that might block the thread or otherwise take an unknown amount of time, such as allocating memory, performing any system call, or doing any I/O. This includes waiting on a mutex, which not only blocks the audio thread but also leads to priority inversion." His recommended tools for the simple cases are `std::atomic` for numeric parameters and a lock-free single-producer/single-consumer FIFO for streams; for larger graphs, immutable structures with a pointer swap so the audio thread never waits on a writer. He calls designing the engine so shared mutable structures "never occur" the correct approach, and treats locks on the audio thread as a fallback when a codebase is already stuck with that pattern.

This is a different discipline from ordinary application C++ (where heap allocation, mutexes, and logging are normal). It is repeatedly named as a place where "normal" code silently fails under load.

Sources:
- [Ross Bencina: Real-time audio programming 101: time waits for nothing](http://www.rossbencina.com/code/real-time-audio-programming-101-time-waits-for-nothing)
- [Timur Doumler, 2020-04-14: Using locks in real-time audio processing, safely](https://timur.audio/using-locks-in-real-time-audio-processing-safely)

### 6.2 Tape-emulation math (hysteresis / Jiles–Atherton, wow/flutter, saturation)

Chowdhury's DAFx-19 paper is a concrete map of the work: record-head field (Karlqvist approximation), tape magnetization via the **Jiles–Atherton** hysteresis model (a nonlinear differential equation with parameters for saturation magnetization, loop width, mean-field coupling, and reversible susceptibility), AC bias (for the Sony TC-260, 55 kHz at a gain of 5 relative to the input, recovered with a 24 kHz lowpass), play-head losses, and wow/flutter measured from 1,000-pulse recordings at 7.5 ips and 3.75 ips, then applied as a modulating delay line. Implementation notes include instability at Nyquist without oversampling and aliasing from the nonlinear hysteresis, which is why oversampling is required.

That body of work was a roughly three-to-four-month research-and-plugin project by someone already trained in electrical engineering and physical audio signal processing, with academic supervision, and it modeled one stereo tape machine as a plugin — not a 16-channel host, transport, sandbox, or custom UI. The paper also states that it "only considers processes that relate directly to tape magnetisation" and does not model the machine's electronic circuits.

Sources: as in §3.6.

### 6.3 Plug-in hosting and sandboxing (out-of-process)

Justin Frankel, nine days into REAPER, already named DirectX and VST hosting "the biggest obstacle." Bitwig treated crash isolation as a first-class, original architecture (separate processes for project, engine, and plug-ins) and later exposed five hosting modes. Luis's project notes already record a decided preference for Bitwig-style sandboxing so a plug-in crash never stops the tape.

Joel Löf, writing in 2026 about a VST3 host: "Building a VST plugin host may be one of the harder problems in audio software." A host "loads plugins, which are code that someone else wrote, into its own process, and calls them from the audio thread, which has to deliver each block of audio on time. When that code crashes, it takes the host down with it, unless the host is built for that." His out-of-process option runs each plugin in a child process, with audio over POSIX shared memory and control over Unix sockets, plus a GUI process that can be restarted while audio keeps playing. The host described there has 1,414 tests, including coverage of process isolation — a sign of how much correctness work hosting attracts even for an experienced audio developer.

Out-of-process hosting therefore adds, on top of in-process hosting (lifecycle, graph insertion, latency compensation, automation, state): process lifecycle, shared-memory audio paths that still cannot allocate or block, IPC protocol, and crash recovery. No source opened here timed "sandboxed hosting from scratch" in sessions; the AI-assisted plan currently budgets about 4 sessions for it, which the historical comments treat as a hard area rather than a short one.

Sources:
- [Frankel, 2005-11-27](https://www.1014.org/?article=283)
- [Bitwig plug-in hosting page](https://www.bitwig.com/learnings/plug-in-hosting-crash-protection-in-bitwig-studio-20/)
- [Joel Löf, 2026: A VST3 host in Rust that keeps running when a plugin crashes](https://joellof.com/blog/building-a-vst-host-in-rust/)

David Rowland's ADC23 talk "Why You Shouldn't Write a DAW" is often cited on the complexity of hosting, latency compensation, and graph routing. This research did not obtain a reliable transcript of that talk, so no quotes from it are used here. The talk itself is at [YouTube: Why You Shouldn't Write a DAW - David Rowland - ADC23](https://www.youtube.com/watch?v=GMlnh6_9aTc).

### 6.4 JACK and Core Audio drivers / callbacks

The real-time rules in §6.1 *are* the JACK and Core Audio rules: they are quoted from those APIs' own documentation and engineers. On top of the callback constraints, bringing up I/O at all has historically been real work. Davis spent "a few weeks" on an ALSA driver for the RME Hammerfall before writing the recorder, and later designed JACK, which became a cornerstone Linux audio server, out of the needs of that engine (histories place JACK's design and implementation around 2001–2002). JUCE wraps many of these APIs, which removes some boilerplate but does not lift the real-time rules or the need to handle device changes, sample-rate changes, xruns, and permission/device quirks correctly.

Sources: Bencina article above; [Linux Journal 2009 interview](https://www.linuxjournal.com/article/10295); JACK's process-callback contract as quoted by Bencina.

### 6.5 Custom drawn UI

Santoyi DAR's UI is required to be hand-drawn (blueprint-style; no finished visual assets borrowed from elsewhere). In the AI-assisted plan, drawings are already a long pole (~6 sessions), and that work is art as well as code.

On the code side, masshacker on the JUCE forum (2021) listed as a JUCE disadvantage: "If you want to do some heavy drawing, you need to know the ins and outs of the library to determine what bottlenecks you may encounter," and said UI/UX "can go wrong very fast" on large, high-pixel screens. JUCE is widely used exactly because it handles cross-platform windows, plugin formats, and a drawing stack; a fully custom, non-standard tape-machine surface is still custom painting, hit-testing, animation (reels), and high-DPI behavior, not a stock widget layout.

Source: [JUCE forum thread in §4.1](https://forum.juce.com/t/designing-a-daw-from-scratch-with-juce/47616)

---

## 7. What design and domain knowledge covers — and what it does not

Luis's logged background — hands-on time with a Fostex E16, Yamaha MT-8X, and cassettes; use of Ableton, Logic, Reason, FL Studio, Reaper, and GarageBand; building cables; repairing a Leslie 122 — is domain knowledge of how tape and DAWs *behave*, *sound*, and *feel*. The sources in this file treat that kind of knowledge as real and necessary: it is what lets someone specify a transport, hear whether saturation and degradation are believable, reject a gimmick, and test against lived experience. Chowdhury's paper similarly starts from a physical machine (a donated Sony TC-260) and measured pulse trains, not from a purely abstract filter. Davis started Ardour because he was trying to make music and found existing Linux tools wanting. Storer started Tracktion because he wanted to record guitar.

What the same sources do *not* show is domain knowledge substituting for the engineering in §6.

- The JUCE-forum original poster, a user of many DAWs, wrote that "as a user of many DAWs, it isn't obvious that building one would be that difficult" — a direct statement that user-level knowledge understates the build.
- Paul Davis already had on the order of ten-plus years of Unix/C++ (and device-driver experience) and still said that if he had known what the editor involved, he thought he would have given up. The 3–4 week recorder was the part that matched "I need to record 24 channels." The decades of work were the rest.
- Julian Storer was already a professional programmer when he asked "How hard could it be to build a DAW?" and then also had to invent the library (JUCE) that a lot of later audio software sits on.
- Chowdhury's three-to-four-month tape plugin sat on an EE degree, recording-studio work, and a CCRMA master's, with Julius Smith as advisor — domain plus formal signal-processing training, and still a plugin, not a host.

So: design and listening knowledge carries what the product should be, whether the tape path is convincing, and how a musician will actually use it. The published record does not treat it as covering lock-free audio-thread programming, numerical hysteresis, out-of-process plugin IPC, or driver/callback edge cases.

---

## 8. Developers' takes (quotes with links)

Quoted in context above; collected here for reference.

> "The driver took a few weeks, and a month or two later, I had a working recorder. It was only a few months later that I and other early users/testers recognized that a recorder by itself was useless and that we needed an editor. Had I known then what I know now about what is involved, I think I would have given up."
> — Paul Davis, [Linux Journal, June 2009](https://www.linuxjournal.com/article/10295)

> "It took me about 3-4 weeks to get this working... So, somewhere in the middle of 2000, Taybin and I decided that we would just write our own editor for Ardour. 'How hard can it be?' we said to ourselves, and got started. ... In a few days, it will be 2020. The editor is still a work in progress."
> — Paul Davis, [Ardour 20th birthday, 2019-12-29](https://discourse.ardour.org/t/ardour-20th-birthday/102333)

> "I've been working on Ardour for 25 years now, and it took me 7-10 years to develop the right kind of skin for dealing with 'user feedback'."
> — Paul Davis, [Hacker News, 2025-02-13](https://news.ycombinator.com/item?id=43037404)

> "OK so I've been spending the last 9 days or so writing a new program, called REAPER... it's already quite usable... The biggest obstacle I face is DirectX and VST plug-in support, since the APIs for hosting them seem to be a pain."
> — Justin Frankel, [2005-11-27](https://www.1014.org/?article=283)

> "I tried early versions of Cubase, but they were clunky and barely worked. So I thought, 'How hard could it be to build a DAW?' I started building it in my spare time, and by 1999 or 2000, I had something functional."
> — Julian Storer, [Great Software People E19 transcript](https://headchannel.co.uk/blog/writing-the-future-of-digital-music-creation-with-cmajor-software-co-founder-julian-storer-19/)

> "Even a basic DAW will likely require thousands of hours. A full team of experienced developers would take several years to build a DAW."
> — ImJimmi, [JUCE forum, 2021-08-31](https://forum.juce.com/t/designing-a-daw-from-scratch-with-juce/47616)

> "for a MVP I would at least plan with 3-5 months full time. ... this could easily (and most likely will) become a lifelong journey."
> — daniel, [same JUCE thread](https://forum.juce.com/t/designing-a-daw-from-scratch-with-juce/47616)

> "I also wouldn't expect to have even a working beta version for a year or two (again, a conservative estimate)."
> — benvining, [same JUCE thread](https://forum.juce.com/t/designing-a-daw-from-scratch-with-juce/47616) (labeled there as his estimate)

> "The code in the supplied function must be suitable for real-time execution. That means that it cannot call functions that might block for a long time. This includes malloc, free, printf, pthread_mutex_lock, sleep, wait, poll, select, pthread_join, pthread_cond_wait, etc, etc."
> — JACK API documentation, as quoted by [Ross Bencina](http://www.rossbencina.com/code/real-time-audio-programming-101-time-waits-for-nothing)

> "It is therefore commonly taught that you cannot do anything on the audio thread that might block the thread or otherwise take an unknown amount of time, such as allocating memory, performing any system call, or doing any I/O."
> — Timur Doumler, [2020-04-14](https://timur.audio/using-locks-in-real-time-audio-processing-safely)

> "Building a VST plugin host may be one of the harder problems in audio software."
> — Joel Löf, [2026](https://joellof.com/blog/building-a-vst-host-in-rust/)

> "Professional DAWs typically evolve over decades with large teams behind them. Zrythm is primarily a one-person project, and the progress we've made is substantial."
> — Alexandros Theodotou, [2024-11-22](https://forum.zrythm.org/t/release-announcement-zrythm-v1-0-0/201)

> "Learn C++ 1-3 Years (if you fast) 5 Years (normal) 3h A day 6 Months to learn how to use Juce as a Framework So if you really good 1,5 Years More likely 3-6 Years."
> — Polomo123, [KVR Audio, 2020-08-18](https://www.kvraudio.com/forum/viewtopic.php?t=551071), on a beginner making a reverb plugin, not a DAW

---

## 9. Sources list (opened 2026-12-03)

- https://metr.org/blog/2025-07-10-early-2025-ai-experienced-os-dev-study/
- https://arxiv.org/abs/2507.09089
- https://metr.org/blog/2026-02-24-uplift-update/
- https://arstechnica.com/ai/2025/07/study-finds-ai-tools-made-open-source-software-developers-19-percent-slower/
- https://arxiv.org/abs/2302.06590
- https://github.blog/news-insights/research/the-economic-impact-of-the-ai-powered-developer-lifecycle-and-lessons-from-github-copilot/
- https://arxiv.org/abs/2410.12944
- https://www.microsoft.com/en-us/research/publication/the-effects-of-generative-ai-on-high-skilled-work-evidence-from-three-field-experiments-with-software-developers/
- https://discourse.ardour.org/t/ardour-20th-birthday/102333
- https://www.linuxjournal.com/article/10295
- https://lwn.net/Articles/604718/
- https://news.ycombinator.com/item?id=43037404
- https://www.1014.org/?article=283
- https://www.soundonsound.com/reviews/cockos-reaper-daw
- https://tapeop.com/interviews/80/justin-frankel-and-christophe-thibault
- https://headchannel.co.uk/blog/writing-the-future-of-digital-music-creation-with-cmajor-software-co-founder-julian-storer-19/
- https://www.musicradar.com/news/tech/meet-the-programmers-tracktion-software-corporation-624725
- https://soundrope.com/blog/bitwig-interview/
- https://www.bitwig.com/learnings/plug-in-hosting-crash-protection-in-bitwig-studio-20/
- https://forum.zrythm.org/t/release-announcement-zrythm-v1-0-0/201
- https://ccrma.stanford.edu/~jatin/about/cv.pdf
- https://www.dafx.de/paper-archive/2019/DAFx2019_paper_3.pdf
- https://github.com/jatinchowdhury18/AnalogTapeModel
- http://www.rossbencina.com/code/real-time-audio-programming-101-time-waits-for-nothing
- https://timur.audio/using-locks-in-real-time-audio-processing-safely
- https://forum.juce.com/t/designing-a-daw-from-scratch-with-juce/47616
- https://www.kvraudio.com/forum/viewtopic.php?t=551071
- https://joellof.com/blog/building-a-vst-host-in-rust/
- https://speakhertz.com/6799/interview-bitwig-technical-support-manager-dominik-wilms
