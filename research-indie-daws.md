# Findings: how common it is for individuals to build a DAW from scratch

**Date:** 2026-12-03
**Subject:** How common it is for individuals or very small teams to build their own digital audio workstation from scratch: known projects, attempt-versus-completion evidence from forums and Show HN, communities, and whether AI-assisted DAW building is an emerging trend.
**Product context:** Santoyi DAR. Lookup only. This file does **not** advise on the project idea or on whether to use AI.

Figures and quotes come only from sources opened or counted for this research and are linked. Where a count is a sample, a page total, or an API total that disagrees with a topic page, that is labeled. Reddit search JSON returned HTTP 403 on both www.reddit.com and old.reddit.com this turn; Reddit gaps are noted rather than filled from memory except for URLs already documented in earlier project research.

---

## 1. Scope and method

Opened or counted on 2026-12-03: Wikipedia "Comparison of digital audio editors" (wikitext via the MediaWiki API) and the DAW nav template; GitHub topic pages/API for `daw` and related tags; project histories and official or first-person pages for Tracktion/Waveform, Bitwig, REAPER, Ardour, Zrythm, Renoise, SunVox, LMMS, Qtractor, Rosegarden, MusE (secondary), Non DAW, Radium, Harrison Mixbus, Helio, OpenDAW, Audiotool, BandLab, Mixxx, GridSound, DawDreamer, OpenMPT, Furnace, Schism, Nota, Synkopa, MAGDA, Meadowlark; JUCE forum threads found by web search; KVR Developer Challenge pages; Hacker News Algolia Show HN searches; Ableton Extensions SDK blog; The Audio Programmer and ADC community pages; Non's history wiki and a Libre Music Production interview with Rui Nuno Capela.

No published census exists of "how many people attempt a from-scratch DAW" or of a completion rate. Section 3 therefore reports samples, not a universe count.

---

## 2. List and directory counts (these undercount hobby projects)

### 2.1 Wikipedia

The page [Comparison of digital audio editors](https://en.wikipedia.org/wiki/Comparison_of_digital_audio_editors), "Digital Audio Workstations" table, parsed from wikitext on 2026-12-03, contains **37 named products** (excluding the repeated header row). The list mixes full DAWs with at least one dedicated editor (mp3DirectCut) and a discontinued companion product (Record). It includes Ardour, Bitwig, Harrison Mixbus, LMMS, MusE, Qtractor, REAPER, Renoise, Rosegarden, and Waveform (Tracktion), among larger commercial names. It does **not** include several indie or specialist tools discussed below (SunVox, Zrythm, Helio, OpenDAW, Non DAW, Radium, Furnace, OpenMPT, Nota).

[Template:Digital audio workstations](https://en.wikipedia.org/wiki/Template:Digital_audio_workstations) lists **6** titles under "Free and Open-Source" (Ardour, BespokeSynth, LMMS, MusE, Qtractor, Rosegarden) and a longer proprietary list. These directory pages are useful as a lower bound on *notable* DAWs, not as a count of attempts.

### 2.2 GitHub topic tags (2026-12-03)

These counts include tutorials, experiments, forks, and tools that are not complete DAWs.

| Topic | Count as opened | Source |
| --- | ---: | --- |
| [daw](https://github.com/topics/daw) | **1,725** public repositories on the topic *page* HTML ("1,725 public repositories") | GitHub topic page, fetched 2026-12-03 |
| topic:daw via [Search API](https://docs.github.com/en/rest/search) | **1,680** (`total_count`) | `https://api.github.com/search/repositories?q=topic:daw` the same day. The API and the topic page disagreed slightly; both are reported. |
| topic:digital-audio-workstation | **150** | same API |
| topic:juce | **1,616** | same API (mostly plugins and libraries, not DAWs) |
| topic:audio-plugin | **1,372** | same API |

The `daw` tag is therefore on the order of **1,700 public repos**, not 1,700 finished DAWs.

---

## 3. Known indie, personal, and small-team projects (founder count and timeline)

"From scratch" is used loosely: some began as a new codebase; some forked or continued earlier trackers; Mixbus sits on Ardour; Harrison is a company product.

### 3.1 Often-cited small-team or founder-led DAWs

- **Tracktion / Waveform — Julian "Jules" Storer, initially one professional programmer in spare time.** He has said he had something functional by 1999 or 2000 and released Tracktion 1.0 "somewhere around 2001"; Mackie took it over around 2003. JUCE was extracted from that work. Later revived as Tracktion Software / Waveform. Sources: [Great Software People interview](https://headchannel.co.uk/blog/writing-the-future-of-digital-music-creation-with-cmajor-software-co-founder-julian-storer-19/); [MusicRadar, 2015-07-17](https://www.musicradar.com/news/tech/meet-the-programmers-tracktion-software-corporation-624725).
- **REAPER — Justin Frankel, initially one person; Christophe Thibault joined in 2006.** Frankel's 27 November 2005 blog says he had spent "the last 9 days or so" writing it and that it was "already quite usable." Official shareware: August 2006 (~9 months). Sources: [Frankel, 2005-11-27](https://www.1014.org/?article=283); [Sound on Sound, June 2007](https://www.soundonsound.com/reviews/cockos-reaper-daw); [Tape Op #80](https://tapeop.com/interviews/80/justin-frankel-and-christophe-thibault).
- **Ardour — Paul Davis, already an experienced programmer; later a small ongoing team.** Started about 28 December 1999; a 24-channel recorder in about 3–4 weeks; editor begun mid-2000; first stable 0.99 in September 2005. Still developed 25+ years later. Sources: [Ardour 20th birthday](https://discourse.ardour.org/t/ardour-20th-birthday/102333); [LWN, 2014](https://lwn.net/Articles/604718/).
- **Bitwig Studio — three former Ableton developers plus one graphic designer at the start; sales joined later.** Development took 4–5 years before the March 2014 release, per managing director Placidus Schelbert. Source: [Soundrope interview, 2017](https://soundrope.com/blog/bitwig-interview/). This is a small professional team, not a hobby solo project.
- **Zrythm — "primarily a one-person project" (Alexandros Theodotou).** Public histories date the start to July 2018; v1.0.0 announced 22 November 2024 (~6 years 4 months). Source: [Zrythm v1.0.0 announcement](https://forum.zrythm.org/t/release-announcement-zrythm-v1-0-0/201).
- **Renoise — two founders, later a small named team.** Eduard Müller (Taktik) and Zvonko Tesic (Phazze) began in December 2000, initially from NoiseTrekker sources; version 1.0 in June 2002. Current "who we are" names additional developers. Sources: [Wikipedia: Renoise](https://en.wikipedia.org/wiki/Renoise); [Renoise: Who We Are](https://renoise.com/who-we-are); [Hugi interview with Phazze](https://www.hugi.scene.org/online/hugi26/hugi%2026%20-%20music%20corner%20makke%20renoise%20-%20the%20second%20coming%20for%20trackers.htm).
- **SunVox — Alexander Zolotov (NightRadio), one person.** In a 2015 interview he said the idea of his own tracker arose in the early 2000s, development took "about 8 years," and the first version came out 8 April 2008; making sound software then became his main occupation. Wikipedia lists an initial release of 5 April 2008 / 1.0b on 8 April 2008, and Zolotov as sole developer. Sources: [Zvuki.ru interview, 2015-10-26](https://www.zvuki.ru/R/P/72863/); [Wikipedia: SunVox](https://en.wikipedia.org/wiki/SunVox); [Tape Op review](https://tapeop.com/reviews/gear/110/sunvox-modular-music-studio).
- **LMMS — Tobias Doerffel started it alone; later a community.** Doerffel told *La Nación* he began in 2004 because he wanted a FruityLoops-like tool on Linux. Forum recollection: first public 0.0.1 on 22 September 2005. In that 2015 interview the project had 5 main developers and about 10–20 additional contributors. The GitHub maintainers wiki now lists many active and inactive maintainers; Doerffel is listed as founder (inactive as maintainer). Sources: [La Nación, 2015-05-02 / updated 2020](https://www.lanacion.com.ar/tecnologia/un-experimento-con-nuestro-musico-interior-nid1789066/); [LMMS forum, history thread](https://lmms.io/forum/viewtopic.php?t=31001); [Project Maintainers wiki](https://github.com/LMMS/lmms/wiki/Project-Maintainers).
- **Qtractor — Rui Nuno Capela, "the hobby project of one developer."** Development started in April 2005 (initially Qt3). Capela has described himself as an "old-school lone-wolf developer" and is also author of QjackCtl and related Linux audio tools. Still releasing in 2026 (1.7.0, 14 November 2026). Sources: [Wikipedia: Qtractor](https://en.wikipedia.org/wiki/Qtractor); [LMP Friday Interview #12](https://linuxaudio.github.io/libremusicproduction/html/articles/friday-interview-12-rui-nuno-capela.html).
- **Non DAW — Jonathan Moore Liles, one person.** After frustration with Ardour in 2007/2008, he "figured that it would take me half a decade or more to fix… Ardour, or half a year to write my own DAW from scratch." He wrote that in about six months he had "most of the functionality I needed." Non Sequencer began 2006/2007; Non Mixer 2008/2009, released early 2010. Source: [Non wiki: History](https://non.tuxfamily.org/wiki/History).
- **Helio Workstation — Peter Rudenko, founder-led open-source sequencer/DAW.** Rudenko's Patreon describes the project as beginning in 2014; a GitHub discussion uses "2014-ish." Repository: [helio-fm/helio-sequencer](https://github.com/helio-fm/helio-sequencer/) (also referred to as helio-workstation). Sources: [Patreon: Peter Rudenko](https://www.patreon.com/peterrudenko); [GitHub discussion #260](https://github.com/helio-fm/helio-sequencer/discussions/260).
- **OpenDAW — André Michelle, web DAW.** Public repo: [andremichelle/openDAW](https://github.com/andremichelle/openDAW). Michelle earlier created Audiotool (Hobnox Audiotool demo 24 February 2008; Wikipedia and speaker bios place his work on it in 2007–2008). This research did not independently confirm OpenDAW's first-commit date via the GitHub API (unauthenticated requests returned empty this turn). Sources: [openDAW repo](https://github.com/andremichelle/openDAW); [Wikipedia: Audiotool](https://en.wikipedia.org/wiki/Audiotool); [beyond tellerrand speaker intro](https://beyondtellerrand.com/blog/speaker-intro-andre-michelle-dus2026).
- **Radium — Kjetil Matheussen, primary author.** Development is described as starting in 1999, from ideas in 1997–1999 extending Octamed. Source opened this turn: [KVR thread](https://www.kvraudio.com/forum/viewtopic.php?t=358475); repo [kmatheussen/radium](https://github.com/kmatheussen/radium).
- **Harrison Mixbus — company product based on Ardour, not a from-scratch solo DAW.** First released in 2009. Sources: [Ardour forum announcement context](https://discourse.ardour.org/t/mixbus-ardour-harrison-dsp-for-os-x/78314); [KVR: Harrison releases Mixbus](https://www.kvraudio.com/news/harrison_releases_mixbus_12679).
- **Rosegarden — academic origin, later a community, not a one-person startup in the 2000s sense.** Started in 1993 at the University of Bath (Chris Cannam and Andy Green, with Richard Bown later joining for a Linux port — this timeline is widely repeated; a Linux.com / Linux Today history is cited in search results: [Linux.com "An open Studio to Go"](https://www.linux.com/news/open-studio-go/)). Official credits: [rosegardenmusic.com authors](https://rosegardenmusic.com/resources/authors/).
- **MusE — Werner Schweer, late 1990s / circa 2000, later a community.** Wikipedia and older Linux press describe Schweer starting a MIDI sequencer around 1999–2000. This research did not re-open a first-person start-date page; treat the exact month as less firmly sourced than Qtractor or Non. [Wikipedia: MusE](https://en.wikipedia.org/wiki/MusE); repo [muse-sequencer/muse](https://github.com/muse-sequencer/muse).
- **ossia score — Jean-Michaël Celerier associated; interactive/scoring environment more than a tape-style DAW.** ossia.io is described as formed in 2020 on professional bios; the underlying i-score work is older. Official: [ossia.io/project](https://ossia.io/project.html). Not counted here as a classic multitrack DAW without a stronger "from-scratch DAW" claim in the pages opened.
- **DawDreamer — David Braun (CCRMA), a Python DAW-like engine / rendering library, not a full GUI studio.** GitHub [DBraun/DawDreamer](https://github.com/DBraun/DawDreamer/); search results place the repo around August 2020. Useful as an adjacent research/engine project.
- **GridSound — browser DAW.** Creator talks (ADC) describe starting Web Audio experiments around 2015; repo [gridsound/daw](https://github.com/gridsound/daw/). Source: [ADC21 talk listing](https://adc21.sched.com/event/ppKl/replay-gridsound-a-web-audio-api-daw).
- **BandLab — company cloud DAW, not a solo from-scratch story in the same sense.** BandLab Technologies founded 2015; BandLab launched November 2015; later acquired Cakewalk assets (2018). Cakewalk itself dates to 1987 (Greg Hendershott). Sources: [Wikipedia: BandLab Technologies](https://en.wikipedia.org/wiki/BandLab_Technologies); [Cakewalk announcement FAQ](https://blog.bandlab.com/cakewalk-announcement-faq/).
- **Mixxx — DJ software started by Ken and Tue Haste Andersen in 2001; now a team.** Adjacent to DAWs, not a conventional linear DAW. [Mixxx contact/about](https://mixxx.org/contact/); [Wikipedia: Mixxx](https://en.wikipedia.org/wiki/Mixxx).

### 3.2 Tracker / grid family (often one person or a small scene team)

These are pattern/grid studios rather than tape-style DAWs, but they are the longest-running "one person built a music program" tradition.

- **OpenMPT** continues Olivier Lapicque's ModPlug Tracker (alphas late 1997). Open-source project on SourceForge from 24 January 2004 after Lapicque released sources. Source: [OpenMPT, "10 years of open-source"](https://openmpt.org/happy-birthday-10-years-of-open-source-development); [legacy software](https://openmpt.org/legacy_software).
- **Schism Tracker** — first release v0.031a July 2003, work beginning 2002 in accounts of Impulse Tracker study. Debian manpage / chiptune-wiki summaries; related to the ModPlug family in later history. [Debian manpage](https://manpages.debian.org/unstable/schism/schismtracker.1.en.html).
- **Furnace** — chiptune tracker by tildearrow; GitHub repo [tildearrow/furnace](https://github.com/tildearrow/furnace) (public sources place repo creation in May 2021).
- **SunVox** and **Renoise** also belong in this family (see above).

---

## 4. Attempts versus completions (samples only — no universe count)

There is no official tally of attempts or of a completion rate. What can be shown is that *starting* a DAW is a recurring forum and Show HN topic, while *shipping* a tool people actually use for years is a much shorter list (the projects in §3).

### 4.1 JUCE forum (sample of named threads, not a complete search-index count)

Web search for this research turned up, among others:

- [Designing a DAW from Scratch with JUCE](https://forum.juce.com/t/designing-a-daw-from-scratch-with-juce/47616) (31 August 2021). Replies: even a basic DAW "will likely require thousands of hours"; a full team would take years; one poster described a from-scratch JUCE DAW worked on "on and off for the past eight years."
- [Daw development question](https://forum.juce.com/t/daw-development-question/57801)
- [Creating DAW in JUCE vs Tracktion](https://forum.juce.com/t/creating-daw-in-juce-vs-tracktion/65625)
- [Could someone make a YouTube video tutorial on building a simple DAW?](https://forum.juce.com/t/could-someone-make-a-youtube-video-tutorial-on-building-a-simple-daw/69343)
- [Yet another sequencer](https://forum.juce.com/t/yet-another-sequencer/67202)
- [MAGDA - Open Source DAW with Integrated AI](https://forum.juce.com/t/magda-open-source-daw-with-integrated-ai-powered-by-tracktion-engine/68529)
- [JUCEを活用したDAWの開発のやり方](https://forum.juce.com/t/juce-daw-how-to-develop-a-daw-using-juce/61160/2)

This is **at least 7** distinct threads about building or announcing a DAW, found in one lookup, not the total number of such threads on the forum. The 2021 "from scratch" thread is evidence that would-be builders are regularly told the work is multi-year.

### 4.2 KVR

The [KVR Developer Challenge](https://www.kvraudio.com/kvr-developer-challenge/) (since 2006) is a recurring contest for *new free plugins, applications, or sound libraries*, judged by members. It is **not** a census of DAW projects. The DSP and "Hosts & Applications" forums are where tools like Radium get discussed ([example](https://www.kvraudio.com/forum/viewtopic.php?t=358475)). This research did not produce a complete count of "I'm building a DAW" threads on KVR.

### 4.3 Reddit (gap this turn)

Searches of `r/DAWs`, `r/audioprogramming`, and `r/WeAreTheMusicMakers` via `.json` on both www.reddit.com and old.reddit.com returned **HTTP 403** on 2026-12-03. No new Reddit-wide counts were obtained. A URL already documented in earlier project research remains: [r/DAWs: "My vibe coded DAW"](https://www.reddit.com/r/DAWs/comments/1vyvika/my_vibe_coded_daw/) (Nota). An earlier JUCE subreddit thread, ["how to approach making a DAW using JUCE?"](https://www.reddit.com/r/JUCE/comments/1mum20b/how_to_approach_making_a_daw_using_juce/), is also on the public web. Those are examples, not a sample size for the subreddits.

### 4.4 Show HN (Hacker News) — filtered sample

The Algolia query `tags=show_hn&query=DAW` reports a huge `nbHits` (tens of thousands) because many unrelated posts match. That raw number is **not** a DAW count.

A tighter `search_by_date` query for Show HN with the quoted string `"DAW"` reported **81** hits. From the first 50 of those results, plus a popularity-sorted page, titles were hand-filtered to posts that present a DAW or DAW-like studio (excluding libraries named "DAW," control-surface tools, "inside your DAW" plugins, and "Richard Dawkins").

**Posts in that filtered sample that present a DAW or DAW-like app** (date, points, title, URL):

- 2026-11-30, 206 pts — Device, open-source DAW — https://news.ycombinator.com/item?id=50704595 — https://devicedaw.github.io/
- 2026-11-29, 2 pts — "I built my own DAW so Friends, Agents and I can jam together" — https://ramigb.github.io/ramiwebdaw/
- 2026-11-16, 3 pts — a DAW where everyone edits the same song — https://daw.onlychan.xyz
- 2026-10-12, 84 pts — pattern-first DAW with MCP (blokkily) — https://github.com/andrewfader/blokkily
- 2026-10-11, 1 pt — Infinite, node-based DAW — https://github.com/n1m21n/Infinite
- 2026-10-01 / 2026-09-27, 3 pts — browser DAW with stock Web Audio nodes — https://seven.systems/xequence2/demo/demo-deploy/www/index.html
- 2026-09-29, 1 pt — Ismail, a DAW that AI agents operate through text — https://github.com/newsbubbles/ismail — https://news.ycombinator.com/item?id=49891000
- 2026-08-09, 21 pts — Vibez, open-source Rust DAW — https://alexanderwanyoike.github.io/vibez/
- 2026-03-19, 2 pts — "AI Digital Audio Workstation" — https://sonurastudio.com/
- 2026-02-27, 5 pts — "I vibe coded a DAW for the terminal" (imbolc) — https://github.com/mohsenil85/imbolc
- 2026-02-02, 4 pts — Claw-daw, terminal-first DAW — https://www.clawdaw.com
- 2026-01-21, 26 pts — macOS native DAW with Git branching (Scratch Track) — https://www.scratchtrackaudio.com
- 2026-01-05, 1 pt — composition agent and browser DAW (Cadenza) — https://www.usecadenza.studio/
- 2025-12-31, 2 pts — "I vibe-coded a DAW that lets you vibe-compose with Opus 4.5" — https://synthesizer-steel.vercel.app/
- 2025-10-23, 4 pts — web DAW for lyricists (fourtrack.fm) — https://fourtrack.fm
- 2025-01-30, 253 pts — Audiocube, 3D spatial DAW — https://www.audiocube.app — https://news.ycombinator.com/item?id=42877399
- 2024-10-11, 2 pts — generative ambient music DAW in the browser — https://atmoscapia.com
- 2022-07-20, 179 pts — "I'm building a browser-based DAW" — https://signalsandsorcery.org/sas/composer
- 2021-11-01, 20 pts — experimental DAW for composing with JavaScript (Harmonicon) — https://harmonicon.studio
- 2015-04-24, 1 pt — alpha HTML5/JS DAW — http://www.opho.com/gears/?loadXMPSongById=669
- 2014-06-17, 625 pts — Wavepot, "Digital audio workstation of the web" — http://wavepot.com

That is **21** title-filtered Show HN posts in the pages examined (2014–2026). Several 2025–2026 titles explicitly say "vibe coded" or "AI." Point counts are skewed: a few posts have 100–600 points; many of the 2025–2026 experiments have 1–5 points. This research did **not** follow each link to see whether the project later shipped a 1.0 or went dark, so these are public attempts/demos, not completions.

### 4.5 Incomplete or paused projects (documented, not a complete abandoned list)

- **Meadowlark** (Rust DAW), discussed on HN in 2021 ([item 29082142](https://news.ycombinator.com/item?id=29082142)). Founder Billy Messenger published ["Why I'm Taking a Break from Meadowlark"](https://billydm.github.io/blog/why-im-taking-a-break-from-meadowlark/) (April 2023 hiatus). The Codeberg project page still described it as "(currently incomplete)" in later listings. This is a documented pause/incompleteness, not a verified "abandoned on date X."
- Forum advice in the 2021 JUCE thread and in historical interviews (Paul Davis on the editor; Liles choosing six months instead of fixing Ardour) consistently treats a *finished, maintained* DAW as years of work. That is qualitative, not a success-rate statistic.

**Reading of the samples:** individuals do start DAWs, and a small number of founder-led tools have lasted for years (REAPER, Tracktion, SunVox, Qtractor, Renoise, LMMS-as-community, Non, Helio, Zrythm). Public "I'm building a DAW" posts are easier to find than new, widely adopted 1.0 releases. No percentage completion rate is claimed here.

---

## 5. Communities where this happens

- **KVR Audio** — plugin and host development, Developer Challenge, DSP and Hosts forums. https://www.kvraudio.com/ ; challenge: https://www.kvraudio.com/kvr-developer-challenge/
- **JUCE forum** — frequent "how do I build a DAW" threads; Tracktion Engine discussions. https://forum.juce.com/
- **The Audio Programmer** — community site and Discord aimed at audio software developers. https://www.theaudioprogrammer.com/community
- **Audio Developer Conference (ADC)** — annual conference (ADC 2026 listed for 9–11 November, Bristol and online). GridSound, Tracktion, and Live-engine talks have appeared in past years. https://conference.audio.dev/ ; https://audio.dev/
- **Reddit** — r/audioprogramming, r/DAWs, r/JUCE, r/WeAreTheMusicMakers. JSON search was blocked this turn; the communities exist, but this lookup could not count posts.
- **Handmade Network** — a community organized around hand-crafted software ([manifesto](https://handmade.network/manifesto)). This research did not count DAW projects hosted there.
- **Linux audio mailing lists and conferences** — linux-audio-dev / LAD (Liles discussed Non session management there in 2008, per the [Non history wiki](https://non.tuxfamily.org/wiki/History)); Linux Audio Conference, which Rui Nuno Capela has cited as a yearly community venue ([LMP interview](https://linuxaudio.github.io/libremusicproduction/html/articles/friday-interview-12-rui-nuno-capela.html)). Libre Music Production interviews are a related archive: https://linuxaudio.github.io/libremusicproduction/
- **Personal blogs and first-person posts** — e.g. Paul Davis, Justin Frankel, Billy Messenger, Alexander Zolotov interviews, André Michelle, Jan Wilczek's audio-programming essays.

---

## 6. AI-assisted DAW building — is it an emerging trend?

There is no industry census. What this lookup found is a **visible cluster of public examples in 2025–2026**, especially on Show HN and Reddit, plus one major vendor inviting AI help for *extensions* rather than a new DAW.

**Examples found (not a complete list):**

1. **Nota DAW** — [nota-daw/nota](https://github.com/nota-daw/nota); [r/DAWs thread "My vibe coded DAW"](https://www.reddit.com/r/DAWs/comments/1vyvika/my_vibe_coded_daw/). Secondary coverage (ReasonTalk / Stringers) attributes it to Egor Khindikaynen and reports a claim that about 99% of the code was written by AI agents, with the author having software and DSP experience. The Reddit thread itself could not be re-fetched this turn (403).
2. **Synkopa** — [miskibin/synkopa](https://github.com/miskibin/synkopa). README (documented in earlier research and still the public project): the author describes it as vibe-coded but says they know what the code is doing, with automated tests.
3. **MAGDA** — an open-source DAW with integrated AI (natural-language / agent features), announced on the [JUCE forum](https://forum.juce.com/t/magda-open-source-daw-with-integrated-ai-powered-by-tracktion-engine/68529); site [magda.land](https://magda.land/); repo [Conceptual-Machines/magda-core](https://github.com/Conceptual-Machines/magda-core). This is AI *in* the product, not necessarily "the DAW was vibe-coded."
4. **Show HN, vibe-coded or AI-operated (from the filtered sample in §4.4):** imbolc ("I vibe coded a DAW for the terminal," 2026-02-27); synthesizer-steel ("I vibe-coded a DAW… with Opus 4.5," 2025-12-31); Ismail (AI agents operate the DAW through text, 2026-09-29); Cadenza (composition agent + browser DAW, 2026-01-05); Sonura ("AI Digital Audio Workstation," 2026-03-19); Vibez (Rust DAW, 2026-08-09 — title does not say "vibe coded," included here only as a 2026 indie DAW Show HN, not as a confirmed AI-built project).
5. **Ableton Extensions SDK** (2 June 2026 official blog): "The SDK is built on standard web technologies that AI coding assistants handle well. If you can clearly describe your idea for an Extension, you may be able to build a working Extension with AI assistance, without any coding experience." This is about *add-ons inside Live*, not about building Live itself. Source: [Introducing Extensions SDK](https://www.ableton.com/en/blog/introducing-extensions-sdk/).

**Count of this sample:** 2 named shipped-or-public codebases widely discussed as AI-written (Nota, Synkopa) + 1 DAW product with integrated AI (MAGDA) + **5** Show HN titles in the filtered 2025–2026 sample that explicitly say vibe-coded, AI agent, or "AI DAW" (imbolc, synthesizer-steel, Ismail, Cadenza, Sonura) + Ableton's official AI-assistant-friendly Extensions SDK. That is **9 distinctly documented items** in this lookup, not "the number of AI DAWs in the world."

Several of those Show HN posts have very low scores (1–5 points), which is consistent with early experiments rather than a wave of widely adopted products. Device (206 points) and Audiocube (253) show that non-or-unspecified-AI indie DAW posts can still draw much more attention.

---

## 7. How the sources sit together (no recommendation)

Building a full DAW as an individual is **uncommon as a finished, long-lived product**, but it has a clear precedent: a modest set of one-person or tiny-team tools have reached real users and, in several cases, lasted a decade or more (early REAPER, Tracktion, SunVox, Qtractor, Renoise's small team, Non DAW, Helio, Zrythm). Wikipedia's comparable-DAW table has only 37 names, mostly established products. GitHub's `daw` tag is on the order of 1,700 public repos, most of which are not finished studios.

Starting a DAW is easier to observe than finishing one: recurring JUCE/KVR threads, and at least a couple of dozen Show HN posts in a filtered sample, many of them demos. No completion rate is published. AI-assisted and "vibe-coded" DAW *attempts* show up more often in 2025–2026 public posts than in the earlier Show HN years examined here; that is a trend in *visibility of experiments*, not a measured share of all DAW projects.

---

## 8. Sources opened or counted 2026-12-03

- https://en.wikipedia.org/wiki/Comparison_of_digital_audio_editors
- https://en.wikipedia.org/wiki/Template:Digital_audio_workstations
- https://github.com/topics/daw
- https://headchannel.co.uk/blog/writing-the-future-of-digital-music-creation-with-cmajor-software-co-founder-julian-storer-19/
- https://www.musicradar.com/news/tech/meet-the-programmers-tracktion-software-corporation-624725
- https://www.1014.org/?article=283
- https://discourse.ardour.org/t/ardour-20th-birthday/102333
- https://soundrope.com/blog/bitwig-interview/
- https://forum.zrythm.org/t/release-announcement-zrythm-v1-0-0/201
- https://renoise.com/who-we-are
- https://en.wikipedia.org/wiki/Renoise
- https://www.zvuki.ru/R/P/72863/
- https://en.wikipedia.org/wiki/SunVox
- https://www.lanacion.com.ar/tecnologia/un-experimento-con-nuestro-musico-interior-nid1789066/
- https://en.wikipedia.org/wiki/Qtractor
- https://linuxaudio.github.io/libremusicproduction/html/articles/friday-interview-12-rui-nuno-capela.html
- https://non.tuxfamily.org/wiki/History
- https://www.patreon.com/peterrudenko
- https://github.com/andremichelle/openDAW
- https://en.wikipedia.org/wiki/Audiotool
- https://www.kvraudio.com/kvr-developer-challenge/
- https://forum.juce.com/t/designing-a-daw-from-scratch-with-juce/47616
- https://hn.algolia.com/api/v1/search_by_date?tags=show_hn&query=%22DAW%22
- https://www.ableton.com/en/blog/introducing-extensions-sdk/
- https://www.theaudioprogrammer.com/community
- https://conference.audio.dev/
- https://github.com/nota-daw/nota
- https://www.reddit.com/r/DAWs/comments/1vyvika/my_vibe_coded_daw/
- https://github.com/miskibin/synkopa
- https://magda.land/
- https://billydm.github.io/blog/why-im-taking-a-break-from-meadowlark/
- https://openmpt.org/happy-birthday-10-years-of-open-source-development
- https://github.com/tildearrow/furnace
- https://github.com/gridsound/daw
- https://github.com/DBraun/DawDreamer/
