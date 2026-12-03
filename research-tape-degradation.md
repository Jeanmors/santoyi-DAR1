# FINDINGS ONLY — no recommendations

**Date:** 2026-12-02  
**Subject:** Tape manufacturers and formulations; tape-head construction and wear; how heads and tape degrade; cassette warping, wow and flutter, and lo-fi modeling; varispeed / pitch control.  
**Product context:** Santoyi DAR (Digital Audio Reel). Luis logged a TAPE DEGRADATION & LO-FI MODE section: a Degrade Mode toggle (stock mode has no degrading); a demagnetizer tool with free head replacement; on-screen reels that wear with the head; tape-size choice (cassette, 1/8", 1/4", 1/2", 1", 2") with 16 files per tape; a Lo-fi Warp mode with user-adjustable intensity, inspired by Luis's Yamaha MT-8X worn-cassette experience; and pitch control on tape. Research is findings only. Inspiration only; nothing here is to be copied as UI, sound, code, or assets.

This file contains **no product advice** beyond the research-decision policy already in `notes.md`: a most-praised pick per area with a one-line reason aimed at older tape-savvy engineers, and close calls or clearly relevant less-popular options flagged as crossroads (queued as [OPEN], not asked). Figures and behaviors below are taken only from sources opened for this research and are dated and linked. Where a source is silent, that silence is noted rather than filled in. Forum posts and dealer blogs are marked unofficial.

---

## 1. Scope and method

Official manufacturer data sheets and product pages, conservation literature (CLIR, Library of Congress project pages cited where opened), specialist restoration notes (Richard L. Hess; JRF Magnetic Sciences), first-party machine specifications (Otari; Yamaha MT-8X as reviewed in *Sound on Sound*), and official plugin manuals were opened first. Magazine reviews were used for firsthand observations and to locate official numbers. Engineer forum commentary is used only as labeled opinion about "sound character," never as a specification.

"Most praised" is judged by documented historical adoption (what studios actually used for decades), continued manufacture, and published praise from sources opened this turn — not by a ranking invented here.

---

## 2. Real tape manufacturers, past and present

### 2.1 How engineers talk about "plus" grades

Professional open-reel tape is commonly grouped by operating level relative to a historical reference (often Scotch 111). A dealer grade guide opened for this research puts Scotch 250, Ampex 406, and Agfa 468 in a **+3 dB** "high output" class; Ampex 456, BASF 911, and ATR Master Tape in a **+6 dB** "high output master" class; and Ampex 499 / GP9, 3M 996, and BASF/EMTEC/RTM 900 in a **+9 dB** "super high output" class. Higher operating level means more output before saturation, so the same recorded level sounds cleaner; driving a lower-output tape hotter saturates earlier. ([Reel to Reel Warehouse: Tape Grades and Performance Levels](https://reeltoreelwarehouse.com/reel-to-reel-tape-grades-performance-levels/))

UAD's Studer A800 manual, describing four modeled 2" formulas, puts the same idea in product language: "As tape formulas advanced, their output level increased, thus lowering relative noise floor. +3, +6 and +9 dB output formulas were available in the 2" format." Recommended calibrations in that plugin are associated with 250, 456, 900, and GP9. ([UAD Studer A800 Multichannel Tape Recorder Manual](https://help.uaudio.com/hc/en-us/articles/4419513099156-Studer-A800-Multichannel-Tape-Recorder-Manual), updated 2025-04-02)

### 2.2 Ampex / Quantegy

Ampex was the dominant U.S. professional recording-media company for much of the analog-studio era. Its recording-media division was divested and became **Quantegy** in 1995; in 1996 Quantegy acquired 3M's magnetic-tape properties. ([Plastics News, 1996-08-26: Quantegy Inc. acquires 3M tape properties](https://www.plasticsnews.com/article/19960826/NEWS/308269966/quantegy-inc-acquires-3m-tape-properties/))

Formulations engineers still name first:

- **456 / 457** — the long-running **+6 dB** "Grand Master" studio tape, introduced in the mid-1970s (dealer histories place 456 around 1974). It became the default 2" rock-and-roll tracking tape in many rooms for two decades. Official data sheets from the period were not opened this turn; later conservation literature repeatedly studies **Ampex 456** and **Ampex 406** as polyester-urethane tapes associated with sticky-shed (see §5.1). Unofficial engineer commentary consistently describes 456 as warmer and more saturating than later +9 tapes — "rock-and-roll," "gooey" — versus GP9 as cleaner and "harder." That character language is **forum opinion**, not a manufacturer claim. ([Reel to Reel Warehouse grades page](https://reeltoreelwarehouse.com/reel-to-reel-tape-grades-performance-levels/); unofficial: Gearspace formulation threads)
- **406 / 407** — earlier professional formula, +3 class in the grade guide above; also widely cited in sticky-shed literature.
- **499** — later higher-output Ampex formula, often placed between 456 and GP9 by users.
- **GP9** — Quantegy's late-1990s **+9 dB** tape. Unofficial technical recollection on a 2008 HomeRecording thread (from someone summarizing the Ampex/3M transition) is that GP9, introduced fall 1998, combined an improved 3M 996 with elements of 499. UAD models GP9 as one of the four "most popular" 2" formulas on the Studer A800 and ATR-102 plugins. ([HomeRecording.com, 2008-02-21, historical note](https://homerecording.com/bbs/threads/1-4-atr-mastertape-is-here.259411/page-2); [UAD Studer A800 manual](https://help.uaudio.com/hc/en-us/articles/4419513099156-Studer-A800-Multichannel-Tape-Recorder-Manual))

Quantegy's Opelika, Alabama plant shut down in early 2005 during a Chapter 11 restructuring; *Stereophile* reported hoarding of remaining stock and the arrival of ATR Magnetics and RMGI as replacement sources. ([Stereophile, Wes Phillips, 2005-02-28: Magnetic Tape: Not Dead Yet](https://www.stereophile.com/content/magnetic-tape-not-dead-yet))

**Finding:** For older tape-savvy engineers, "Ampex 456" is still the named classic. GP9 is the named late, clean, high-output Ampex/Quantegy tape. New 456 is not being made by Ampex or Quantegy today.

### 2.3 3M / Scotch

3M's Scotch professional line was the other American studio standard.

- **Scotch 111** is the historical low-noise reference many "+dB" ratings are measured against (grade guide, §2.1).
- **Scotch 250** (and related Classic) — **+3 dB** high-output tape of the mid-1970s, back-coated. In unofficial engineer talk, and in UAD's modeled set, 250 is the "earlier, dirtier when driven" formula: UAD includes 250 on both the A800 and the ATR-102. The UAD manuals do not themselves use words like "dirty"; they say each formula has its own "distortion onset" and "tape compression" characteristics. ([UAD Studer A800 manual](https://help.uaudio.com/hc/en-us/articles/4419513099156-Studer-A800-Multichannel-Tape-Recorder-Manual); [UAD Ampex ATR-102 Master Tape Recorder Manual](https://help.uaudio.com/hc/en-us/articles/28281608779540-Ampex-ATR-102-Master-Tape-Recorder-Manual), updated 2026-01-20)
- **996** — 3M's late **+9 dB** mastering tape. After 3M exited, unofficial histories say the 996 formula fed Quantegy GP9 ("996 cooked in a new kitchen"). 3M's audio/video tape business ended in the mid-1990s when those properties went to Quantegy (1996). ([Plastics News, 1996](https://www.plasticsnews.com/article/19960826/NEWS/308269966/quantegy-inc-acquires-3m-tape-properties/); [HomeRecording.com, 2008](https://homerecording.com/bbs/threads/1-4-atr-mastertape-is-here.259411/page-2))

3M also published classic technical bulletins on print-through (see §5.2).

### 2.4 Agfa, BASF, EMTEC, RMGI, Pyral, Recording The Masters

This is one European formulation family with several company names.

A 2019 on-site interview with RTM sales manager Théo Gardin (Mulann, Avranches, France) gives the succession as: **BASF** formulas, plus **AGFA** formulas after BASF bought Agfa's tape business in 1991; **EMTEC** acquired the BASF tape business (Gardin says 1997); **RMGI** bought the formulas from EMTEC in 2004; **Pyral** acquired/merged with RMGI around 2012; **Mulann** bought Pyral's assets in 2015 and launched the **Recording The Masters (RTM)** brand in 2016. Dates in a long-time North American distributor's 2018 account differ by a year or so on some steps, but the chain is the same. ([Speakhertz, 2019-06-06: Recording The Masters – Théo Gardin](https://speakhertz.com/11304/recording-the-masters-theo-gardin-sales-manager))

RTM's official product pages, opened this turn, still manufacture:

- **SM900** — "Premium high output studio tape," widths 1/4", 1/2", 1", 2"; operating level **up to +9 dB**; back-coated; "low print-through," "wide dynamic range."
- **SM911** — "High output studio and archive tape," same widths; operating level **up to +6 dB**.
- **LPR90** — long-play 1/4" version of SM900, operating level up to +3 dB, same formulation, thinner coat.
- **LPR35** — long-play 1/4" version of SM911, same relationship.

([RTM: Reel to Reel](https://www.recordingthemasters.com/audiotapes); [RTM FAQs](https://www.recordingthemasters.com/faqs-1); [RTM US: LPR 35](https://us.recordingthemasters.com/products/lpr35))

RTM states it "owns the original formulas created by AGFA & BASF" and publishes an operating-level compatibility chart against historic BASF, EMTEC, RMGI, Ampex, and Quantegy grades (the chart itself is on the FAQ page; individual cell-by-cell values were not copied here). Gardin, speaking as sales manager rather than as a published lab report, said many people use **SM900** for classical music because it is "quite uncolored," and **SM911** more for jazz "when you want more color." He also noted **SM468** (the BASF 468 lineage, originally associated with Nagra in that interview) is used mainly for audio archiving. ([Speakhertz, 2019](https://speakhertz.com/11304/recording-the-masters-theo-gardin-sales-manager); [RTM FAQs](https://www.recordingthemasters.com/faqs-1))

**BASF 911** is the historic +6 name still compared with Ampex 456 in unofficial engineer talk: same operating-level class, often described as saturating in a similar "old tape" direction. SM911 is the current production descendant.

*Stereophile* (February 2005) reported RMGI acquiring EMTEC/BASF production and formulation patents after the 2004 Munich BASF/AGFA plant closure, in the same month ATR was ramping up. ([Stereophile, 2005-02-28](https://www.stereophile.com/content/magnetic-tape-not-dead-yet))

### 2.5 ATR Magnetics

ATR Magnetics is a U.S. manufacturer created as a division of ATR Services (known for refurbishing Ampex machines). *Stereophile* reported it was planned after the 2004 BASF/AGFA Munich closure and accelerated when Quantegy shut down in 2005, with production in York, Pennsylvania. ([Stereophile, 2005-02-28](https://www.stereophile.com/content/magnetic-tape-not-dead-yet))

Official pages opened this turn:

- **ATR Master Tape** — **+6 class**, 1.5 mil base film. ATR's own wording: "high-output, low-noise recording with an industry-standard bias compatibility." Widths 1/4", 1/2", 1", 2". A standard technical data sheet lists coercivity 330 Oe, retentivity 1400 Gs; output level at 3% THD **+12 dB**; modulation noise −68 dB; **print-through −56 dB** (1 kHz at reference level, 70°F / 21°C, 24 hours); measured at 15 ips, IEC 35 µs, 320 nWb/m. Record-head gap in that test setup: 0.5 mils; reproduce-head gap: 0.12 mils; track width 75 mils. ([ATR Magnetics: Technical Info](https://www.atrtape.com/technical-info); [ATR Master Tape Technical Data Sheet (Standard) PDF](https://www.duplication.com/atr_magnetics/ATR-Master-Tape-Technical-Data-Sheet-Standard.pdf))
- **MDS-36** — long-play version on 1.0 mil film, also +6 class, named for founder Michael D. Spitz; "bias compatible with ATR Master Tape." ([ATR Technical Info](https://www.atrtape.com/technical-info))

ATR does not, on the pages opened, claim to be a copy of 456 or of GP9. Unofficial engineer opinion about whether it "sounds like" GP9 or sits between GP9 and SM900 is mixed and is not treated as a finding.

### 2.6 TDK, Maxell, Sony — cassette Type I / II / IV

Compact-cassette IEC types, as summarized by a current manufacturer and by conservation/popular technical writing:

- **Type I** — ferric oxide, normal bias (the everyday cassette). National Audio Company says Type I still accounts for roughly 95% of cassette tape used globally. ([NAC blog: How Is Cassette Tape Made?](https://www.nationalaudiocompany.com/blog/how-is-cassette-tape-made/); [NAC: Choosing A Cassette Tape Type](https://www.nationalaudiocompany.com/cassette-duplication/choosing-tape-type/))
- **Type II** — high bias, historically chromium dioxide ("chrome") or cobalt-doped ferric. Brighter highs and more headroom than Type I in the conventional hierarchy. NAC states that **chrome tape is no longer being made** and that its remaining chrome stock is gone. ([NAC: Choosing A Cassette Tape Type](https://www.nationalaudiocompany.com/cassette-duplication/choosing-tape-type/))
- **Type III** — short-lived ferric/chrome ferro-chrome hybrid; NAC describes it as expensive and quickly gone.
- **Type IV** — metal-particle ("metal") tape, very high output and extended highs, widely described as **abrasive to heads**. NAC's Steve Stepp, in the same blog: it "would have worn grooves and ruts in your heads." ([NAC blog](https://www.nationalaudiocompany.com/blog/how-is-cassette-tape-made/))

Classic consumer names engineers still praise (product history, not lab rankings opened this turn): **TDK SA** and **Maxell XLII** (Type II), **Sony** and **Maxell MX / TDK MA** metal (Type IV). Comparative measurement blogs exist; they were not treated as official character claims here.

Yamaha's MT-8X, Luis's named machine, was set up for **Type II / chrome-bias** cassettes (see §6.2).

### 2.7 National Audio Company (present-day cassette)

National Audio Company (Springfield, Missouri) has assembled cassettes since 1969 and now coats tape in-house. Official product pages opened this turn list:

- **FerroMaster C256** — classic Type I ferric, "no custom biasing is necessary" for consumer decks.
- **FerroMaster C456** — high-performance Type I for high-speed duplication; "professional bias adjustment is necessary for the best results"; NAC's marketing claims deep bass, warm midrange, and clear highs when biased correctly.
- **FerroMaster C756** — cobalt-oxide **Type II** high-bias, "up to 4 dB more output than earlier Type II tapes" in NAC's wording; Studio Master 799 packaged cassettes use the same cobalt tape.

All three are described as using NAC's "MAGNE-SHEEN" calendering process. ([NAC: Cassette Manufacturing](https://www.nationalaudiocompany.com/cassette-manufacturing/); [NAC: Choosing A Cassette Tape Type](https://www.nationalaudiocompany.com/cassette-duplication/choosing-tape-type/))

NAC is a primary current source of new cassette tape. It does not, on the pages opened, manufacture Type IV metal.

---

## 3. Tape heads

### 3.1 Construction: permalloy, mu-metal, ferrite, sendust, amorphous

John R. French of **JRF Magnetic Sciences**, writing with Bruce Borgerson in *RE/P* (February 1992), is a primary practitioner source on studio multitrack heads:

- Record and playback heads on professional multitracks are "virtually certain to be made of some type of laminated, high permeability metal." The most common metals named: **MuMetal, Permalloy**, and (by 1992) **amorphous** metals. Softness varies, but they "wear pretty much the same way, although not necessarily at the same rate."
- **Erase heads** are "likely to be made of **ferrite**" and wear differently (see §4).

([JRF: Taking a Head Trip, reprinted from RE/P, February 1992](https://www.jrfmagnetics.com/headtrip.html))

Otari's official MTR-15 specifications match that split in hardware: erase heads are **ferrite**; record and reproduce heads are **hard permalloy**. The head block allows independent adjustment of azimuth, zenith, and wrap. ([Otari: MTR-15 specifications](https://www.otari.com/support/vintage/mtr15/spec.html))

*Sound on Sound*'s 1994 Yamaha MT-8X review, from firsthand use, notes a **Permalloy** record/playback head on that cassette portastudio, "which suggests that a usefully long head life can be expected," built in staggered sections to reduce interaction between adjacent tracks. ([Sound on Sound, Paul White, February 1994: Yamaha MT8X](https://www.soundonsound.com/reviews/yamaha-mt8x))

**Sendust** (an iron-aluminum-silicon alloy) appears in the wider magnetic-head literature as a harder metal than permalloy, used where wear resistance closer to ferrite is wanted without ferrite's lower saturation. A full comparative data sheet was not opened this turn; JRF's 1992 article does not treat sendust as the common studio-multitrack record/play material.

**Finding:** The classic professional record/play head is laminated permalloy or mu-metal. The classic erase head is ferrite. That is what older engineers' machines were built with, and what Otari still documents on the MTR-15.

### 3.2 Record, playback, and erase heads

A typical professional three-head open-reel deck has a separate **erase** head, **record** head, and **reproduce** (playback) head. "Sync" playback (overdub monitoring) is taken from the record head, which is why sync frequency response is poorer than repro — official Otari MTR-15 figures, for example, show sel-rep (sync) response much narrower than rec/rep, especially at lower speeds. ([Otari MTR-15 specifications](https://www.otari.com/support/vintage/mtr15/spec.html))

UAD's Studer A800 plugin, authenticated by Studer and modeled with Jay McKnight, exposes the same paths: **Input** (electronics only, no tape), **Sync** (record head plus electronics), **Repro** (record then playback head plus electronics). ([UAD Studer A800 manual](https://help.uaudio.com/hc/en-us/articles/4419513099156-Studer-A800-Multichannel-Tape-Recorder-Manual))

Cassette portastudios are typically **two-head**: a combined record/playback head plus an erase head. The Yamaha MT-8X manual's table of contents, and SOS 1994, describe that arrangement; SOS adds that Yamaha relies on the cassette's own **pressure pad** for tape-to-head contact, unlike Tascam's "arguably more advanced transport." ([SOS, February 1994](https://www.soundonsound.com/reviews/yamaha-mt8x))

Gaps are not the same on record and play heads. ATR's Master Tape data sheet, describing its own test setup, uses a record gap of **0.5 mils** and a reproduce gap of **0.12 mils**. A wider reproduce gap reduces short-wavelength (high-frequency) output. JRF notes erase heads have **long** gap lengths ("0.005" × 2 gaps minimum"), which is why a worn ferrite erase head can still meet erase specifications even with serious gap-edge deterioration. ([ATR Master Tape Technical Data Sheet](https://www.duplication.com/atr_magnetics/ATR-Master-Tape-Technical-Data-Sheet-Standard.pdf); [JRF: Taking a Head Trip](https://www.jrfmagnetics.com/headtrip.html))

### 3.3 Track widths by format

All figures below are from sources opened this turn. "16 files per tape" in Santoyi DAR is Luis's product rule; historic machines did **not** put 16 audio tracks on every width.

**Compact cassette (0.150" / 3.81 mm tape):** this is the narrowest audio tape in common use (Hess). Standard consumer cassettes are four-track (two stereo pairs, one per direction) under IEC 60094-7; Hess notes 4-track and 8-track "Porta-Studio-type" cassettes on the same width, typically running at **3.75 ips** (twice consumer 1-7/8 ips). ([Richard Hess: 0.15" cassettes](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/015-cassettes/))

*Sound on Sound* (March 1991), reviewing the Tascam 488, states that after subtracting safety margins, eight-track cassette leaves "little more than **0.25 mm per track**." SOS (February 1994) says eight narrower tracks imply about **3 dB** more hiss than a four-track cassette, all else equal. ([muzines reprint of SOS, March 1991: Tascam 488](https://www.muzines.co.uk/articles/tascam-488/7389); [SOS, February 1994: Yamaha MT8X](https://www.soundonsound.com/reviews/yamaha-mt8x))

**A note on "1/8 inch":** Hess is explicit that cassette tape is **0.150"**, "closer to 1/7" than 1/8"," and that calling it 1/8" is confusing. The same 0.150" width was also used on Nagra SN open reels and some other small formats. True 1/8" (0.125") is not the compact-cassette standard. Luis's list names cassette and 1/8" separately; historically, "1/8-inch tape" in casual speech usually means this 0.150" cassette-width family, not a distinct professional open-reel format. ([Hess: 0.15" cassettes](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/015-cassettes/))

**1/4" (6.3 mm):** the original and still most common open-reel width (full-track, 2-track, 4-track). Tascam and Fostex also put **8 tracks on 1/4"**; Hess gives those "super dense" Tascam/Fostex formats (8-track on 1/4", 16-track on 1/2") a track width of about **17 mils** (0.017"). ([Hess: Track Configurations](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/track-configurations/); [PSAP: Audiotape](https://psap.library.illinois.edu/collection-id-guide/audiotape))

**1/2":** 2-track mastering heads measured or specified by Hess / JRF / IEC around **192–210 mils** track width depending on manufacturer (Flux, Studer, Otari, Woelke, Ampex ATR-100, "IEC" 197 mils). 4-track 1/2" uses the same **0.070"** track width as 16-track 2". 8-track on 1/2" (the dense Tascam/Fostex layout) is the ~17 mil format above; Hess also notes "8T 1/2" & 16T 1" have track widths of about **30 mils**" for a different dense layout. ([Hess: Track Configurations](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/track-configurations/); [Hess: 2.00" reel tape](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/200-reel-tape/))

**1":** 8-track 1" uses the same **0.070"** track width as 16-track 2", with center-to-center spacing **0.130"** versus **0.127"** for 16-track 2" (so they are close, not identical). 16-track on 1" is the denser ~30 mil layout. ([Hess: 2.00" reel tape](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/200-reel-tape/))

**2":** 16-track was the first 2" audio format, then 24-track became the long-lived standard. **16-track 2" track width is 0.070".** 24-track tracks are narrower (Hess publishes a drawing of why a 16-track tape is not perfectly recovered on a 24-track head; this research did not open a sourced mil-width for 24-track, so that number is not stated here). 4-track 1/2" and 8-track 1" share the 16-track 2" track *width* but not exactly the same spacing. ([Hess: 2.00" reel tape](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/200-reel-tape/))

**Finding:** For a 16-track "fat" studio sound, the historic format is **2-inch 16-track at 0.070" per track** — the same width as 1-inch 8-track and 1/2-inch 4-track. Putting 16 tracks on cassette, 1/4", or 1/2" means historically much narrower tracks (down to ~17 mils or, on cassette 8-track, ~0.25 mm), which is more hiss and more "portastudio" character.

### 3.4 Head gaps versus tape speed

Short wavelengths (high frequencies, or the same frequency at a slower speed) are more vulnerable to gap width, spacing, and azimuth error. Chow Tape's published physical model (inspiration only) exposes spacing, thickness, and gap as "loss" filters whose response depends on tape speed, with standard speeds 3.75, 7.5, 15, and 30 ips. That is a plugin model's teaching, consistent with classic recording theory, not a machine manual. ([ChowTape User Manual](https://chowdsp.com/manuals/ChowTapeManual.pdf); DAFx 2019 paper named in that manual)

---

## 4. How heads degrade

### 4.1 Wear

JRF (1992): magnetic tape is "mildly abrasive." In one hour at 30 ips, about **1.7 miles** of tape pass the heads. Wear rate depends on total hours, tape speed (together = tape passage), tension, cleanliness, and (less decisively) tape abrasiveness and climate.

On 16- or 24-track **2-inch** heads, JRF's experience was "considerable degradation of performance" at **1,800 to 3,000 hours**, or around 18 to 24 months in a busy studio. Edge-relief slots on newer heads delay edge-track instability. First audible/measurable trouble on a multitrack is usually **edge-track level bounce** (top and bottom tracks), moving inward. Most of JRF's customers wanted work done when heads had worn **2.5 to 3 thousandths of an inch**. At extreme or abnormal wear: dropouts, loss of high-frequency response, a midrange bump, increased distortion and noise, unstable tape path, tracking error, oxide buildup, or insufficient erasure.

Ferrite erase heads "show no obvious wear pattern or change in contour." Under magnification: longitudinal scratching, pitting, a dull tape-contact area, and microscopic chipping at edges. Because of their long gaps they often still erase to spec, but "erase heads suffering surface breakdown are often a major source of oxide shedding problems."

Heads are usually reconditioned (relapped) long before they are replaced; unacceptable performance occurs "well before 50% of total tip depth has been worn away." ([JRF: Taking a Head Trip](https://www.jrfmagnetics.com/headtrip.html))

Type IV metal cassette tape is a special abrasion case (see §2.6).

### 4.2 Gap widening and contour change

JRF describes wear as a change in **contour geometry**, not only as "the gap getting wider" in a simple sense. Up to a point, electronic alignment can compensate; past that point, "maintaining optimum performance on all tracks becomes impossible." Abnormal wear from a misaligned tape path removes more material when the head is later relapped and shortens remaining life. A worn or chipped gap edge on an erase head is specifically called "gap deterioration." ([JRF: Taking a Head Trip](https://www.jrfmagnetics.com/headtrip.html))

A wider effective playback gap, or poorer gap definition, reduces high-frequency (short-wavelength) output — the same physical reason playback gaps start much shorter than record gaps (ATR data sheet, §3.2).

### 4.3 Magnetization buildup and demagnetizing practice

Residual magnetization on heads, guides, or other metal in the tape path can partially erase or add noise to tape that passes over it.

**Why it is done.** Richard Hess: "If any part that touches the tape is magnetized beyond a certain level it will begin degrading the tapes played on it." He adds that late-model machines "rarely become magnetized," and points to Jay McKnight / Magnetic Reference Laboratory as the technical source. Hess uses an Annis Han-D-Mag, and sometimes a bulk eraser on head assemblies. ([Hess: Demagnetizing recorders and heads, 2006-03-24, updated 2018-03-02](https://richardhess.com/notes/2006/03/24/demagnetizing-recorders-and-heads/))

Paul White in *Sound on Sound* (March 1994), a practice article: after long use, metal parts can become charged; if the charge is too high, "new recordings will be compromised and existing tapes may actually become permanently degraded." Because buildup is slow, he treats demagnetizing as routine (he suggests monthly in that article). ([SOS, March 1994: Tape Machine Care](https://www.soundonsound.com/techniques/tape-machine-care))

**How it is done (real practice, summarized, not a how-to for copying as UI copy):** SOS's usual open-reel technique is: machine **off**; switch the demagnetizer **on a few feet away**; bring it **slowly** toward the heads; pass it slowly over heads and guides **as close as possible without touching**; move it **slowly away**; only then switch it off. Never switch the demagnetizer on or off near the heads — that can leave a stronger charge. Cassette decks were often treated with automatic cassette-shell demagnetizers. White warns that a demagnetizer near a powered machine looks, to the electronics, like an enormous low-frequency signal.

Yamaha's MT-8X official manual includes a maintenance section titled **Demagnetizing the Heads** (page 42 in the manual's contents), alongside cleaning heads, capstan, and pinch rollers. The procedure text itself was not reliably extractable from the third-party manual host opened this turn; the existence of a first-party demagnetizing step on Luis's machine is the finding. ([Yamaha MT8X user manual contents, via easymanua.ls](https://www.easymanua.ls/yamaha/mt8x/manual))

3M's 1994 print-through bulletin also warns that magnetized heads and guides increase print-through (see §5.2).

### 4.4 Azimuth drift

Azimuth is the angle of the head gap relative to the tape path. Record and play azimuth must match. Hess, on cassettes: because the tape sits in a molded plastic shell, "critical alignment is a major issue"; some restorers use Nakamichi Dragons, which adjust play-head azimuth automatically to the recording. ([Hess: 0.15" cassettes](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/015-cassettes/))

JRF lists optical alignment of azimuth and zenith (within ±0.0005") as part of professional head-block reconditioning, and says a freshly relapped stack usually needs only "minor tweaking of azimuth for optimum phase response" plus electronic calibration. ([JRF: Taking a Head Trip](https://www.jrfmagnetics.com/headtrip.html))

Otari MTR-15: plug-in head blocks with independent azimuth, zenith, and wrap adjustment. ([Otari MTR-15 specifications](https://www.otari.com/support/vintage/mtr15/spec.html))

**Audible effect:** azimuth error is a high-frequency, short-wavelength loss, worse on wider tracks and at lower tape speeds (more degrees of gap "tilt" across a longer recorded wavelength). Chow Tape's manual describes a stereo azimuth control as a time misalignment between tracks that can "widen" the image — a plugin description of the same geometry. Wavesfactory Cassette also exposes an azimuth control. ([ChowTape User Manual](https://chowdsp.com/manuals/ChowTapeManual.pdf); [Wavesfactory Cassette User Manual](https://www.wavesfactory.com/audio-plugins/manuals/Cassette-User-Manual.pdf))

### 4.5 Audible effects of a worn or magnetized head

From the sources above, the effects older engineers report and JRF lists are: dullness (high-frequency loss), unstable edge-track levels, dropouts, a midrange bump, more distortion and noise, worse erasure, and oxide shedding from a pitted ferrite erase head. SOS (1994) attributes dullness and occasional dropouts also to **oxide buildup** that prevents good tape-to-head contact — a spacing loss, cleaned with isopropyl alcohol on metal parts (pinch rollers cleaned separately). ([SOS, March 1994: Tape Machine Care](https://www.soundonsound.com/techniques/tape-machine-care); [JRF: Taking a Head Trip](https://www.jrfmagnetics.com/headtrip.html))

---

## 5. How tape itself degrades

### 5.1 Sticky-shed, binder hydrolysis, and baking

CLIR's standard conservation chapter (based on work with Ampex and others): the binder that holds oxide on the backing is subject to **hydrolysis** — long polymer molecules broken by reaction with water into shorter ones that no longer hold the coating together. The result is a soft, gummy surface, high friction, "sticky shed" on heads and guides, head clogs, stick-slip squeal, and in extremes a tape that seizes in the transport. The problem is especially associated with **polyester-urethane binders** used from the 1970s onward. ([CLIR: What Can Go Wrong with Magnetic Media?](https://www.clir.org/pubs/reports/pub54/2what_wrong/))

The Library of Congress Preservation Research and Testing Division likewise focuses on sticky-shed in polyester-urethane analog audio and video tapes from the 1970s on, and has studied the common **baking** treatment. ([LOC: Magnetic Tape “Sticky Shed” Research](https://www.loc.gov/preservation/scientists/projects/sticky_shed.html) — project page; full experimental write-up was not fully retrieved this turn)

**Baking, as documented by CLIR (not a universal fix):** "The Ampex Recording Media Corporation reports that treating a sticky tape at **122°F (50°C) for three days** will sufficiently firm up the binder coating so that the tape can be played. The effect of the treatment is temporary, and it is recommended that the information on the treated tape be transcribed to new tape within one to two weeks." CLIR warns baking was developed for specific hydrolysis on specific reel-to-reel audio and computer tapes; on other tapes it may cause more damage. ([CLIR: What Can Go Wrong](https://www.clir.org/pubs/reports/pub54/2what_wrong/))

Ampex 406 and Ampex 456 appear repeatedly in later scientific and archival literature as sticky-shed examples. 3M / Scotch formulations are often discussed as a different binder family; this research did not open a first-party 3M statement that 250 or 996 are immune, so that contrast is not stated as a fact here.

**Finding:** Sticky-shed is a chemical failure of the binder, not "the tape getting old" in a musical sense. Baking is a temporary recovery so a tape can be copied, not a permanent cure.

### 5.2 Print-through

Print-through is the low-level magnetic transfer from one wrap of tape to the adjacent wraps, heard as a pre-echo (preprint) or post-echo (postprint). 3M's 1994 technical bulletin (Audio and Video Products Division, Technical Bulletin A011194), archived by the AES, is a primary manufacturer source:

- Every analog recording tape has some print-through.
- Signal-to-print is a property of the tape, a function of recorded **wavelength** and tape **thickness**. For a typical 2 mil mastering tape, 3M says the worst wavelength is about 12.6 mils — at 15 ips, about **1200 Hz**.
- Store tape **tails out** so the stronger print is **post-echo**, which is masked by the signal, rather than pre-echo before a downbeat.
- Rewinding just before playback can cut accumulated print-through (3M says by as much as 6 dB), because much of the printed signal builds in the first minutes of storage and decays once layers are separated.
- Higher storage temperature and stray magnetic fields (including magnetized heads) increase print-through.
- There is a classic trade-off: tapes with better signal-to-noise can make print-through *more* audible, because noise no longer masks it. 3M's then-new 900 series was marketed as improving signal-to-print by 3 to 8 dB.

([AES-hosted 3M Technical Bulletin A011194: Analog Audio Mastering Tape Print-Through, © 3M 1994](https://aes.org/wp-content/uploads/2025/02/printthrough.pdf))

ATR's current Master Tape data sheet specifies print-through at **−56 dB** under the conditions in §2.5. RTM advertises SM900 and SM911 as "low print-through."

### 5.3 Dropouts and oxide shedding

A dropout is a brief loss or dip in level. CLIR: binder debris and head clogs produce dropouts; over-lubricating a recovered tape can itself cause spacing loss and dropouts. SOS (1994): oxide left on the heads prevents good contact, causing loss of brightness and occasional dropouts. JRF: dropouts appear among the symptoms of extreme head wear; a deteriorated ferrite erase surface can *cause* oxide shedding. ([CLIR: What Can Go Wrong](https://www.clir.org/pubs/reports/pub54/2what_wrong/); [SOS, March 1994](https://www.soundonsound.com/techniques/tape-machine-care); [JRF](https://www.jrfmagnetics.com/headtrip.html))

### 5.4 Stretching, pack stress, and older backings

From the early 1960s, most audio tape uses a **polyester (PET)** backing, which CLIR describes as chemically stable; the binder usually fails first. Polyester can still be **permanently distorted** by pack stresses, poor winds, and swings of temperature and humidity. For longitudinal audio (as opposed to helical video), tracks stay parallel to the edge, so mistracking is less of a video-style problem, but mechanical stretch still changes timing and can sound like speed error. ([CLIR: What Can Go Wrong](https://www.clir.org/pubs/reports/pub54/2what_wrong/))

Hugh Robjohns in *Sound on Sound* (March 2013) distinguishes **wow and flutter** (cyclical speed variation that averages out) from **speed drift** and from **physical tape stretch**, which changes average speed between record and playback. ([SOS, March 2013: Q. Are wow and flutter key to that analogue tape sound?](https://www.soundonsound.com/sound-advice/q-are-wow-and-flutter-key-analogue-tape-sound))

Older **cellulose acetate** backings (1940s–50s) hydrolyze and can show "vinegar syndrome," becoming brittle, shrinking, and breaking. Those are a different failure mode from sticky-shed. ([CLIR: What Can Go Wrong](https://www.clir.org/pubs/reports/pub54/2what_wrong/); [PSAP: Audiotape](https://psap.library.illinois.edu/collection-id-guide/audiotape))

CLIR also notes that frequent access itself wears both tape and housing, and that poor recorder alignment can tear or stretch tape. ([CLIR: How Can You Prevent Magnetic Tape from Degrading Prematurely?](https://www.clir.org/pubs/reports/pub54/5premature_degrade/))

---

## 6. Cassette warping, wow and flutter, the MT-8X, and plugin models (inspiration only)

### 6.1 Wow, flutter, scrape flutter, and cassette mechanics

Definitions from SOS Technical Editor Hugh Robjohns (March 2013), opened this turn:

- **Wow** — low-frequency cyclical speed variation.
- **Flutter** — a faster cyclical version of the same thing, "typically caused by a worn tape-machine **capstan** or a lumpy **pinch-roller**."
- **Scrape flutter** — still higher-frequency, "typically caused by the inherent 'stiction' or vibration of tape against the heads as it is dragged past."
- These cyclical effects usually do **not** change average speed (slow-down balances speed-up). **Drift** and **stretch** do.

Robjohns agrees that subtle speed instability is "an important subconscious factor in the tape sound," but finds ordinary wow and flutter "generally quite objectionable" on sustained tones, and suspects **scrape flutter**'s more complex harmonics matter more than slow cyclical wow. After decades of digital stability, ears have become "very good once again at spotting" wow and flutter. ([SOS, March 2013](https://www.soundonsound.com/sound-advice/q-are-wow-and-flutter-key-analogue-tape-sound))

Goodhertz's Wow Control manual (a plugin document, not a machine manual) gives the same mechanical picture: if a "reel, capstan, or pinch-roller doesn't spin smoothly (or isn't perfectly round) the tape will speed up and slow down under the repro head." ([Goodhertz Wow Control 3.15 manual](https://manuals.goodhertz.com/3.15/wow-ctrl/goodhertz-wow-ctrl-3.15-manual.pdf))

Cassette-specific aggravations, from Hess and from SOS's 488 review: the tape lives in a **molded plastic shell**, so a warped or poorly made shell, worn roller-guide pins, a failing pressure pad, or a stretched pack all add drag and periodic speed error. At eight tracks on 0.150" tape, "the construction of the cassette mechanism is of equal importance to the tape itself." Worn pinch rollers (glazed, cracked, out-of-round) and a dirty or worn capstan are the textbook flutter sources on both cassette and open-reel machines. SOS's care article: clean metal with isopropyl alcohol; clean rubber pinch rollers with a mild detergent solution, not alcohol. ([Hess: 0.15" cassettes](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/015-cassettes/); [SOS, March 1991: Tascam 488](https://www.muzines.co.uk/articles/tascam-488/7389); [SOS, March 1994: Tape Machine Care](https://www.soundonsound.com/techniques/tape-machine-care))

### 6.2 Yamaha MT-8X — Luis's named reference

*Sound on Sound*, February 1994, Paul White, firsthand review of the Yamaha MT8X (an 8-track cassette recorder competing with the Tascam 488):

- **Double** normal cassette speed (a C60 gives about **15 minutes**, one direction only). That is the standard 9.5 cm/s / **3.75 ips** portastudio speed Hess also names.
- Set up for **chrome bias (Type II)** cassettes.
- **Permalloy** combined record/playback head, staggered sections; useful response "up to 14 kHz or so," possibly slightly less with dbx in.
- **dbx** noise reduction (track 8 can be switched for timecode; SOS notes a Sync switch that bypasses NR and EQ on channel 8). Recording "in the red" makes dbx magnify tape compression and can dull drums; modest levels stay more linear.
- **Varispeed of ±12%.**
- Two-motor transport plus a motor that moves the head assembly to the tape; Yamaha relies on the cassette's **own pressure pad** (unlike Tascam).
- Compared with open-reel: more convenient, but open-reel is "noticeably better" in fidelity and bandwidth. Compared with 4-track cassette: eight narrower tracks, about 3 dB more hiss before NR.
- Subjective cons in that review: a long gap after punching out; "bright or percussive sounds tend to lose some of their crispness."

([SOS, February 1994: Yamaha MT8X](https://www.soundonsound.com/reviews/yamaha-mt8x); [Hess: 0.15" cassettes](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/015-cassettes/))

The official MT-8X manual's contents confirm pitch control, dbx, Type/tape precautions, cleaning of heads/capstan/pinch rollers, and a head-demagnetizing procedure. A third-party host's auto-extracted "specifications" table incorrectly labeled the machine as 4-track and is **not** used here. ([Yamaha MT8X user manual contents](https://www.easymanua.ls/yamaha/mt8x/manual))

**Worn-cassette MT-8X character, as a finding:** the lo-fi Luis is remembering sits at the intersection of (1) eight very narrow tracks on 0.150" Type II tape at 3.75 ips, (2) dbx interacting with tape compression, (3) a permalloy two-head path that already tops out around 14 kHz when healthy, (4) a pressure-pad cassette transport, and (5) whatever additional wow, flutter, pad wear, shell warp, stretch, oxide, and dulling come with a used cassette and a used head. Open-reel 2" 16-track wear (JRF's 1,800–3,000 hours) is a related but different mechanism.

### 6.3 How existing plugins model wear and lo-fi (inspiration only)

Nothing in this section is to be copied. It is a survey of how current tools factor the same physics.

**Chow Tape (open source).** Physical model originally based on a Sony TC-260, later generalized; based on a 2019 DAFx paper, "Real-time Physical Modelling for Analog Tape Machines." Official manual, opened this turn, exposes separately: Jiles-Atherton **hysteresis** (drive, saturation, bias); compression; pre/post **tone** (emphasis); playhead **loss** (spacing, thickness, gap, azimuth, speed at 3.75/7.5/15/30 ips); **Tape Degradation** ("old tape that has been used over and over": Depth, Amount, Variance, Envelope); **Chew** ("tape that has been chewed up by a broken tape machine"); **wow and flutter** (flutter characteristic "captured from an original Sony TC-260"; wow on a longer time scale, with Variance and Drift). Licensed GPL; source at the GitHub repository named in the manual. This is the only opened plugin that is both open-source and that already splits **degrade**, **chew**, **wow/flutter**, and **gap/azimuth loss** the way Santoyi DAR's feature list is split. ([ChowTape User Manual](https://chowdsp.com/manuals/ChowTapeManual.pdf); [GitHub: jatinchowdhury18/AnalogTapeModel](https://github.com/jatinchowdhury18/AnalogTapeModel))

**UAD Studer A800.** "Fully authenticated by Studer," modeled by UA with **Jay McKnight**, from Allen Sides' Ocean Way A800. Entire circuit path: Input / Sync / Repro; speeds 7.5 / 15 / 30 ips; formulas **250, 456, 900, GP9**; calibration +3 / +6 / +7.5 / +9 dB; NAB / CCIR / AES emphasis; bias; hiss and hum. Official manual pages opened this turn do **not** expose a "degrade," "wow," or "chew" control on the A800 write-up retrieved here. The praise case is authenticity of a healthy (or calibratable) multitrack machine, not worn-cassette lo-fi. ([UAD Studer A800 manual](https://help.uaudio.com/hc/en-us/articles/4419513099156-Studer-A800-Multichannel-Tape-Recorder-Manual))

**UAD Ampex ATR-102.** "Fully authenticated by the Ampex Corporation." Head widths 1/4", 1/2", 1"; speeds including 3.75 / 7.5 / 15 / 30 ips; formulas including **250, 456, 900, GP9**, plus 468, 35-90, and 111 in some speed/width combinations; crosstalk, wow and flutter, hiss and hum are named as features. The native UADx manual notes wow & flutter behavior can differ by plugin edition. This is a 2-track mastering-deck model, not a 16-track or a cassette portastudio. ([UAD Ampex ATR-102 Master Tape Recorder Manual](https://help.uaudio.com/hc/en-us/articles/28281608779540-Ampex-ATR-102-Master-Tape-Recorder-Manual))

**Wavesfactory Cassette.** Official manual: modeled from "exhaustive analysis" of Types **I, II, III, and IV** and of a **Tascam 414** ("Pro") and an Omega Reporter-20 ("Micro"), plus a combined "Home" deck. "This is not a high fidelity plug-in! Cassette is designed to be fun." Parameters include wow depth/rate, flutter depth/rate, stability randomness, **degradation** depth/rate, **dropouts** depth/rate, random snap, azimuth, crosstalk, erasures, saturation, compression, static and dynamic noise, frequency response, and "Re-Cassette." Closest opened commercial model to "worn cassette" as a cluster of controls. ([Wavesfactory Cassette User Manual](https://www.wavesfactory.com/audio-plugins/manuals/Cassette-User-Manual.pdf))

**XLN RC-20 Retro Color.** Six modules; two are directly relevant: **Wobble** (wow and flutter, with a Wow/Flutter balance) and **Magnetic** ("simulates all kinds of funny stuff that happens with volume when recording on magnetic tape"): **Wear** ("you played your tape too many times, the magnetic particles are starting to wear thin"), faster flutter "usually caused by the capstan pin," and **Dropouts** ("random sudden drops in volume"). A global Magnitude slider scales the whole effect. This is a stylized "retro color" tool, not a named-machine model. ([RC-20 Retro Color manual, 2016-11-24](https://assets.xlnaudio.com/documents/rc-20-retro-color_manual.pdf))

**Goodhertz Wow Control.** "Entirely focused on" wow, flutter, and tape-like modulation. The manual says it set out to capture three tape machines spanning three decades, and tells the reader "You can keep your trusty 424 around if you want" (Tascam 424, a 4-track cassette Portastudio). Used gently, "a little life or movement"; at extremes it "will bend and distort." ([Goodhertz Wow Control 3.15 manual](https://manuals.goodhertz.com/3.15/wow-ctrl/goodhertz-wow-ctrl-3.15-manual.pdf))

**AudioThing Wires.** Not magnetic tape: a modeled 1970s Soviet **wire recorder**, "a completely different texture to magnetic tape." Controls include wire wow/flutter, drops, clicks, hiss, motor noise. Included because it was named in the brief; it is a cousin of lo-fi speed error, not a cassette or reel model. ([AudioThing Wires user guide](https://www.audiothing.net/docs/AudioThing_Wires.pdf))

**Finding:** No official page opened showed one plugin that is both a McKnight-level Studer/Ampex machine model *and* a worn-cassette portastudio model. The surveyed tools split the job: UAD for authentic healthy-machine formulas and paths; Chow Tape for open-source physics plus explicit degrade/chew/wow; Wavesfactory Cassette / Goodhertz / RC-20 for cassette and lo-fi motion.

---

## 7. Varispeed / pitch control on real machines

Pitch control on a tape machine is **tape speed**, not a digital transpose. Raising speed raises pitch and shortens duration; lowering speed does the opposite. Frequency response and wow/flutter specs also change with speed (see Otari figures below).

Documented ranges opened this turn:

- **Yamaha MT-8X** — SOS, February 1994, firsthand: "**the usual Varispeed option of ±12%**." Official manual contents confirm a pitch-control function "compensates for pitch differences between instruments and recorded tracks" (overdub use). ([SOS, February 1994](https://www.soundonsound.com/reviews/yamaha-mt8x); [Yamaha MT8X manual contents](https://www.easymanua.ls/yamaha/mt8x/manual))
- **Otari MTR-15** (official specification): tape speeds 30, 15, 7.5, and 3.75 ips; **pitch control range ±50%** from nominal (0.01% steps). Separate, wider ranges exist for VEM and external sync. Wow & flutter (DIN 45507, peak weighted) is tighter at higher speeds, e.g. less than ±0.04% at 30 ips (76.2 cm/s) and less than ±0.10% at 3.75 ips (9.53 cm/s). ([Otari MTR-15 specifications](https://www.otari.com/support/vintage/mtr15/spec.html))

A commonly cited Studer A820 figure of about **±7 semitones** (with display in percent, semitones, or ips) appears in secondary machine-archive pages; an official Studer PDF was not successfully opened this turn, so that number is **not** treated as confirmed here.

**Finding:** Portastudio pitch is a modest window (MT-8X: ±12%). Professional 2-track machines can offer much wider varispeed (Otari MTR-15: ±50%). If one control serves every tape size in Santoyi DAR, those two traditions do not share a range.

---

## 8. Top picks and crossroads (research-decision policy)

Picks below are the most commonly praised or most historically adopted option in each area, with one line for older tape-savvy engineers. Close calls and clearly relevant less-popular options are queued as [OPEN], not decided and not asked.

**Top picks**

- **Classic studio tape formula — Ampex 456 (+6).** It was the default professional tape in countless 1970s–90s rooms, and it is still the first name older engineers use when they mean "that rock-and-roll tape sound."
- **16-track format — 2-inch 16-track at 0.070" track width.** That is the original 2" format, with the same "fat" track width as 1-inch 8-track and 1/2-inch 4-track; narrower 16-track layouts exist but are the exception, not the praised studio standard.
- **Record/play heads — laminated permalloy / mu-metal; erase — ferrite.** That is what classic professional machines (and the MT-8X's permalloy head) were built with; Otari still specifies hard permalloy plus ferrite erase on the MTR-15.
- **Cassette / lo-fi warp reference — Type II chrome-bias cassette at 3.75 ips, as on the Yamaha MT-8X.** It is Luis's named machine; SOS 1994 documents Type II, double speed, permalloy two-head path, dbx, pressure-pad transport, and ±12% pitch — the cluster that produces the worn-portastudio character.
- **Current-production open-reel tape (availability, not "the sound").** New professional tape is still made: RTM in France (SM900 / SM911 and long-play versions, AGFA/BASF lineage) and ATR Magnetics in the U.S. (Master Tape / MDS-36, +6 class). New cassette tape is still made by National Audio Company (Type I and cobalt Type II). Chrome Type II and Type IV metal are no longer in current NAC production.

**Crossroads (close calls — queued, not asked)**

1. **Default "stock" tape-formula character** when Degrade Mode is off (and as the starting flavor when it is on). Ampex 456 is the most-praised classic, but it is no longer made, and later +9 / current +6 tapes (GP9, SM900, ATR Master, SM911) are cleaner or differently colored. UAD's widely praised machine models let the engineer **choose** 250 / 456 / 900 / GP9 rather than locking one formula. This is a taste close call, not an auto-pick.
2. **Pitch-control range.** The MT-8X, Luis's machine, is ±12%. A professional deck such as the Otari MTR-15 officially offers ±50%. One knob for every tape size cannot follow both traditions at once unless the range itself is a user choice.

A related observation, not separately queued: for *modeling inspiration* (not copying), the most commercially praised authentic-machine plugins are UAD's Studer A800 and Ampex ATR-102, while the open-source Chow Tape model is the one that already separates degrade, chew, wow/flutter, and gap/azimuth loss — a clearly relevant, less-commercial option that matches Luis's feature split and his open-source intent. Wavesfactory Cassette is the closest surveyed commercial "worn cassette" control set.

---

## 9. Short pointer for notes

Findings only. Classic named studio tape is Ampex 456 (+6, warm, saturates earlier); late clean tapes are 3M 996 / Quantegy GP9 and BASF/RTM 900 (+9). Current makers: RTM (SM911 +6, SM900 +9, BASF/AGFA lineage, France) and ATR Magnetics (Master Tape, +6, U.S.); NAC still makes cassette Type I and cobalt Type II (chrome and metal are gone from current NAC production). Record/play heads are typically laminated permalloy/mu-metal; erase is ferrite. 16-track "fat" studio format is 2" at 0.070" per track; 8-track cassette is little more than 0.25 mm per track. "1/8 inch" in casual speech usually means 0.150" cassette-width tape, which is not exactly 1/8". Heads wear with tape passage (JRF: serious 2" wear at 1,800–3,000 hours); first trouble is edge-track instability and high-frequency loss; demagnetize with the wand on far from the machine, off only when far away again (SOS 1994; Hess / McKnight). Tape fails by binder hydrolysis (sticky-shed; baking is temporary), print-through (store tails out), dropouts, and stretch. MT-8X (SOS 1994): Type II, 3.75 ips, permalloy two-head, dbx, ±12% pitch, pressure-pad transport. Plugin inspiration only: Chow Tape (open source, degrade/chew/wow/gap); UAD Studer/Ampex (authenticated machine formulas); Wavesfactory Cassette, RC-20 Magnetic, Goodhertz Wow Control (lo-fi / worn cassette). Pitch: portastudio ±12% vs Otari MTR-15 ±50% is a close call. Full sources in the sections above.

---

## 10. Source list

- [Reel to Reel Warehouse: Tape Grades and Performance Levels](https://reeltoreelwarehouse.com/reel-to-reel-tape-grades-performance-levels/)
- [Plastics News, 1996-08-26: Quantegy Inc. acquires 3M tape properties](https://www.plasticsnews.com/article/19960826/NEWS/308269966/quantegy-inc-acquires-3m-tape-properties/)
- [Stereophile, 2005-02-28: Magnetic Tape: Not Dead Yet](https://www.stereophile.com/content/magnetic-tape-not-dead-yet)
- [HomeRecording.com, 2008: ATR MasterTape thread (historical note on GP9 / 996)](https://homerecording.com/bbs/threads/1-4-atr-mastertape-is-here.259411/page-2)
- [ATR Magnetics: Technical Info](https://www.atrtape.com/technical-info)
- [ATR Master Tape Technical Data Sheet (Standard) PDF](https://www.duplication.com/atr_magnetics/ATR-Master-Tape-Technical-Data-Sheet-Standard.pdf)
- [Recording The Masters: Reel to Reel](https://www.recordingthemasters.com/audiotapes)
- [Recording The Masters: FAQs](https://www.recordingthemasters.com/faqs-1)
- [Recording The Masters US: LPR 35](https://us.recordingthemasters.com/products/lpr35)
- [Speakhertz, 2019-06-06: Recording The Masters – Théo Gardin](https://speakhertz.com/11304/recording-the-masters-theo-gardin-sales-manager)
- [National Audio Company: Cassette Manufacturing](https://www.nationalaudiocompany.com/cassette-manufacturing/)
- [National Audio Company: Choosing A Cassette Tape Type](https://www.nationalaudiocompany.com/cassette-duplication/choosing-tape-type/)
- [National Audio Company: How Is Cassette Tape Made?](https://www.nationalaudiocompany.com/blog/how-is-cassette-tape-made/)
- [CLIR: What Can Go Wrong with Magnetic Media?](https://www.clir.org/pubs/reports/pub54/2what_wrong/)
- [CLIR: How Can You Prevent Magnetic Tape from Degrading Prematurely?](https://www.clir.org/pubs/reports/pub54/5premature_degrade/)
- [Library of Congress: Magnetic Tape “Sticky Shed” Research](https://www.loc.gov/preservation/scientists/projects/sticky_shed.html)
- [AES-hosted 3M Technical Bulletin A011194: Analog Audio Mastering Tape Print-Through (1994)](https://aes.org/wp-content/uploads/2025/02/printthrough.pdf)
- [PSAP: Audiotape](https://psap.library.illinois.edu/collection-id-guide/audiotape)
- [JRF Magnetic Sciences: Taking a Head Trip (RE/P, February 1992)](https://www.jrfmagnetics.com/headtrip.html)
- [Richard Hess: Track Configurations](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/track-configurations/)
- [Richard Hess: 2.00" reel tape](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/200-reel-tape/)
- [Richard Hess: 0.15" cassettes](https://richardhess.com/notes/formats/magnetic-media/magnetic-tapes/analog-audio/015-cassettes/)
- [Richard Hess: Demagnetizing recorders and heads](https://richardhess.com/notes/2006/03/24/demagnetizing-recorders-and-heads/)
- [Sound on Sound, March 1994: Tape Machine Care](https://www.soundonsound.com/techniques/tape-machine-care)
- [Sound on Sound, February 1994: Yamaha MT8X](https://www.soundonsound.com/reviews/yamaha-mt8x)
- [Sound on Sound, March 2013: Q. Are wow and flutter key to that analogue tape sound?](https://www.soundonsound.com/sound-advice/q-are-wow-and-flutter-key-analogue-tape-sound)
- [muzines reprint of Sound on Sound, March 1991: Tascam 488](https://www.muzines.co.uk/articles/tascam-488/7389)
- [Yamaha MT8X user manual (contents host)](https://www.easymanua.ls/yamaha/mt8x/manual)
- [Otari: MTR-15 Analog Audio Tape Recorder specifications](https://www.otari.com/support/vintage/mtr15/spec.html)
- [UAD Studer A800 Multichannel Tape Recorder Manual](https://help.uaudio.com/hc/en-us/articles/4419513099156-Studer-A800-Multichannel-Tape-Recorder-Manual)
- [UAD Ampex ATR-102 Master Tape Recorder Manual](https://help.uaudio.com/hc/en-us/articles/28281608779540-Ampex-ATR-102-Master-Tape-Recorder-Manual)
- [ChowTape User Manual](https://chowdsp.com/manuals/ChowTapeManual.pdf)
- [Chow Tape source repository](https://github.com/jatinchowdhury18/AnalogTapeModel)
- [Wavesfactory Cassette User Manual](https://www.wavesfactory.com/audio-plugins/manuals/Cassette-User-Manual.pdf)
- [XLN Audio: RC-20 Retro Color manual](https://assets.xlnaudio.com/documents/rc-20-retro-color_manual.pdf)
- [Goodhertz Wow Control 3.15 manual](https://manuals.goodhertz.com/3.15/wow-ctrl/goodhertz-wow-ctrl-3.15-manual.pdf)
- [AudioThing Wires user guide](https://www.audiothing.net/docs/AudioThing_Wires.pdf)
