# Tape / Reel Formats and Sonic Behavior — Reference

Santoyi DAR1 desktop DAW. Compiled 2026-12-02 (PT) from a voice request by Luis.
Note-taking only: this records what sources say. No bot opinions on the idea. Nothing here simplifies or reduces the design; Luis's logged position is that the complexity and nuance stay.
Not pushed to GitHub.

## Status of the open items

| Item | Status |
|---|---|
| Is the visible tape head gimmicky? | **OPEN — Luis's concern** (see section 2) |
| Is degradation mode gimmicky? | **OPEN — Luis's concern** |
| Do multiple reel sizes feel gimmicky? | **OPEN — Luis's concern** |
| When hiss should be present | **RESOLVED by Luis** (see section 3) |
| Complexity / nuance of the product | **Stays.** Luis does not want it reduced. |

Not verified by any source found: that Ariel Pink's early records used *low input levels*, and that *Oar* was recorded at very low input volume with lots of headroom. Those are Luis's characterizations. Sources found only confirm the machines and the sound described below.

---

## 1. Formats: specs, headroom, and low-gain behavior

### 1.1 Comparison table (figures as printed by the sources)

Caution: S/N figures use different reference levels, track widths, and weighting across manufacturers. They are not directly comparable unless the reference matches. The reference is noted per row.

| Format | Typical machines | Speed(s) | Track count / width | S/N without NR | S/N with NR | Source |
|---|---|---|---|---|---|---|
| 1/4" 2-track pro | Studer A810 | 15 ips | 2 tr, 2.0 mm | 70 dB (NAB, RMS, A-wtd) | — | [S2] |
| | | 30 / 7.5 / 3.75 ips | | 74 / 72 / 61 dB | | [S2] |
| 1/4" 2-track pro | Studer A820 | 15 ips | 2 tr, 2.0 mm | 72 dB (A-wtd) | — | [S1] |
| | | 30 / 7.5 / 3.75 ips | | 75 / 73 / 64 dB | | [S1] |
| 1/4" 2-track | Otari MKIV-2 (NAB) | 15 ips | 2 tr, 2 mm | 69 unwtd / 72 wtd | — | [S3] |
| | | 7.5 ips | | 71 unwtd / 73 wtd | | [S3] |
| | | 3.75 ips | | 64 unwtd / 67 wtd | | [S3] |
| 1/2" 2-track | Studer A820 | 15 ips | 2 tr, 5.0 mm | 75 dB (A-wtd) | — | [S1] |
| | | 30 ips | | 77 dB | | [S1] |
| 1/2" 8-track | Tascam 38 | 15 ips only (varispeed ±12%) | 8 tr, 0.8 mm | 60 unwtd / 68 A-wtd | 82 unwtd / 92 A-wtd (dbx) | [S4][S5] |
| 1/2" 8-track | Otari MKIV-8 (NAB) | 15 ips | 8 tr, 1 mm | 64 unwtd / 67 wtd | — | [S3] |
| | | 7.5 ips | | 66 unwtd / 68 wtd | | [S3] |
| | | 3.75 ips | | 59 unwtd / 62 wtd | | [S3] |
| 1/2" 3-track | (*Oar* session format) | not stated in sources | 3 tr | no spec found | — | [S12] |
| Cassette 4-track | Tascam 424 MkIII / MkII | 3 3/4 ips (9.5 cm/s) | 4 tr | 55 unwtd / 58 IHF-A | 90 / 95 (dbx II) | [S6][S7] |
| | | 1 7/8 ips (4.8 cm/s) | | 54 / 56 | 88 / 93 | [S6][S7] |
| Cassette 8-track | Yamaha MT8X | 9.5 cm/s (3 3/4 ips), pitch ±12% | 8 tr, 8 ch, one way | not specified | 80 dB IHF-A (dbx on, at 3% distortion) | [S8][S9] |
| Cassette 2-ch, Dolby | typical Dolby-B decks (1972 BBC note) | 4.75 cm/s | 4 tr on 1/8" | — | 46 unwtd / 55 wtd | [S10] |

Reference-level notes:
- Otari: measured relative to 1,040 nWb/m (15 and 7.5 ips) and 740 nWb/m (3.75 ips) [S3]. The sheet prints a higher S/N at 7.5 ips NAB than at 15 ips NAB for the same machine; that is how it is printed.
- Tascam 38: referenced to 3% THD at 1 kHz, 13 dB above 0 VU (1,116 nWb/m); 0 VU = 250 nWb/m [S4].
- Tascam 424: frequency response 40 Hz–16 kHz ±3 dB at 3 3/4 ips and 40 Hz–10 kHz at 1 7/8 ips; distortion 1.0% at 1 kHz [S7].
- MT8X: overall frequency response 50 Hz–14 kHz ±2 dB with dbx off; overall distortion 2% (400 Hz, −10 dB); channel separation 60 dB (adjacent, dbx on); wow and flutter 0.08% WRMS or less [S9].

### 1.2 Half-inch (multitrack, 8-track and similar)
- Tascam 38: 8 tracks on 1/2" at 15 ips only, 0.8 mm track width, 68 dB A-weighted S/N without dbx, 92 dB with the optional dbx unit [S4][S5]. 0.8% THD at 0 VU [S4].
- Otari MKIV-8 (1/2", 8 track, 1 mm): 64/67 dB unweighted/weighted at 15 ips NAB [S3].
- Wider track gives better S/N: Studer A820 1/2" 2-track at 5.0 mm is 75 dB at 15 ips vs 72 dB for 1/4" 2-track at 2.0 mm [S1].
- A forum poster (opinion, not a spec) estimates 1/4-track multitrack noise at 15 ips at about −55 dB relative to 0 dB reference, with each track contributing to the overall noise level on multitrack [S11].
- *Oar* (Skip Spence, 1968): all material printed to 1/2" 3-track tape in Columbia's Nashville editing room; the format "had long been rendered obsolete" and "would become part of the overall 'sound'". The 3 tracks meant instruments had to be isolated in the mix with EQ and compression [S12]. Analog Planet calls the result "sonically transparent technically, though communicating as ghostly and a bit veiled", with hard-panned sounds and gaping space [S13].

### 1.3 Quarter-inch
- Pro 2-track at 15 ips: 70–72 dB A-weighted (Studer A810/A820), 74–75 dB at 30 ips [S1][S2].
- Otari MKIV-2: 72 dB weighted at 15 ips NAB [S3].
- Speed trade-offs for the 1/4" Studers: 3.75 ips drops to 61–64 dB [S1][S2].
- Frequency response in Otari data: 15 ips 30 Hz–20 kHz ±2 dB; 7.5 ips 30 Hz–18 kHz; 3.75 ips 20 Hz–10 kHz [S3] (for the 2-track; 4/8-track 1/2" listed at 40 Hz–20 kHz +2/−3 dB at 15 ips) [S3].
- Waves Kramer Master Tape guide (1/4" tube machine model): low speed (7.5 ips) has better low-frequency response with some high-frequency loss; 15 ips more full-range with slightly less low end; noise at 15 ips sits an octave higher than at 7.5 ips; opinions differ on which noise signature people prefer [S14].

### 1.4 Cassette (multitrack)
- Tascam 424 high speed (3 3/4 ips) vs normal (1 7/8 ips): 55/58 dB vs 54/56 dB without dbx; 90/95 vs 88/93 with dbx; frequency response 40 Hz–16 kHz vs 40 Hz–10 kHz; a C-60 gives 15 min vs 30 min [S6][S7].
- Tascam manual: HIGH speed is the position for master recording; NORMAL gives compatibility with standard cassettes and "acceptable sound quality for less critical work" [S6].
- Yamaha MT8X runs 8 tracks at 9.5 cm/s on Type II (CrO2, High bias, 70 µs EQ) tape. It cannot play normal cassettes (4 tracks, 4.8 cm/s). Pitch control about ±12%. dbx on/off switch; dbx is disabled on track 8 in SYNC mode [S8][S9]. Manual recommends TDK SA and Maxell UDII [S8].
- MT8X mixer: rated mic/line input −10 dB to −50 dB; minimum input −66 dB (gain control, fader max); maximum input +10 dB (gain min, headroom margin) [S9].
- MT8X dbx behavior: the manual says tapes recorded with dbx on must be played with dbx on [S8].
- Cassette range: Type I about 50 dB dynamic range, Type II about 53 dB at medium frequencies (partly estimated, hobbyist source) [S15]. O'Kelly (3M, 1982): cassette "has far greater restrictions than open-reel tape, especially at high frequencies" [S16].

### 1.5 Noise reduction effects
- **Dolby B**: level-dependent; maximum boost 10 dB, so best-case hiss reduction is about 10 dB, in the treble. Poor alignment dulls the sound or mis-tracks [S17][S18].
- **Dolby A** (pro): 10 dB over 20 Hz–5 kHz, rising to 15 dB at 15 kHz [S10]. Dolby C figure (about 20 dB) not confirmed on a primary page this pass.
- **dbx**: wideband 2:1 compression on record, 1:2 expansion on playback with pre/de-emphasis. Tascam says about 30 dB net noise reduction and about 10 dB of net tape headroom gain, giving over 90 dB dynamic range [S6]. SOS: theoretically up to 30 dB; dbx Type II for cassettes, Type I for open reel [S17].
- dbx side effect: because it acts on the full band, "it is sometimes possible to hear hiss in the presence of low frequency sounds" (a "halo of noise" that rises and falls with a solo bass note) [S17].
- dbx needs record level near 0 VU; overdriving tape magnifies tracking errors [S17]. Calibration to the specific deck matters; tapes may not decode correctly on another deck (forum) [S19].
- Dolby cannot rescue a tape recorded too quietly (cassette-culture guide) [S18].

### 1.6 Headroom / MOL (maximum output level)
- MOL is the recorded level giving 3% third-harmonic distortion on playback. 8 dB between operating level and MOL is generally considered minimum headroom [S16 / S20].
- 3M table of maximum recommended operating levels: 3M 808/809 200 nWb/m (+1 dB over NAB 0); 806/807 250 nWb/m (+3 dB); 226/227 370 nWb/m (+6 dB); 250 370 nWb/m (+6 dB); 996 520 nWb/m (+9 dB). NAB 0 = 185 nWb/m [S20].
- Ampex 456: 370 nWb/m; Ampex 499: 520 nWb/m (maximum recommended operating levels at 15 ips) [S21].
- Cassette VU meters: 3% distortion usually 6–8 dB above the 0 reference, so average at 0 leaves 6–8 dB headroom. Type I premium tapes have excellent low-frequency headroom (3% not reached until +6 or more on peak meters); Type II has lower noise that offsets lower MOL; Type IV (metal) best MOL in theory [S16].
- Tape distortion rises gradually with level, not abruptly like digital clipping (tonmeister.ca text) [S22].

### 1.7 Low gain vs hot levels (what sources say about tape behavior)
- Low level: noise floor stays put, so S/N falls as signal drops. "If the recording level is too low, a steady hiss will be audible throughout the program" [S16]. Increasing signal raises S/N while distortion gradually increases [S22].
- Hot level: gradual saturation/compression; too hot produces "harsh and grating" sound with "spitting" on sudden changes and loss of high frequencies [S16].
- Rule of thumb from a forum thread: if noise is 20 dB below the quietest passage, the recording is subjectively quiet (opinion) [S11].
- Slower speeds and narrower tracks raise the noise floor and reduce top end (see table).
- Kramer guide on bias: nominal bias gave noise around 60 dB under peak signal with 2–3 dB high-frequency loss; over-bias reduced noise and distortion. Higher operating level = further from noise floor, closer to distortion [S14].

### 1.8 Tie to Luis's references
**Ariel Pink (early records, Yamaha MT8X)**
- Worn Copy and the early albums were recorded and mixed in his bedroom on an 8-track tape machine (MT8X cassette 8-track), a couple of effects processors, basic instruments, and his mouth; no drums, only mouth sounds [S23][S24].
- Mixes were bounced to a home stereo cassette deck, with follow-up mixes "sometimes as many as ten per song" [S24].
- Pink on the machine: "i write music that i believe was meant to be realized on this particular machine, namely my MT8X yamaha cassette 8 track recorder" [S23].
- He says he never saw himself as lo-fi; he was "a fetishist about things sounding like they were from another time", and the 8-track gave results that "could almost pass as being from a different era" [S25].
- Spec context: MT8X dbx on gives 80 dB IHF-A overall S/N [S9]. No source found saying he used low input levels.

**Skip Spence, *Oar* (1969)**
- Half-inch 3-track, obsolete format, Columbia Nashville editing room, Dec 1968; Spence played everything; mixed later in New York with EQ and compression [S12][S13].
- Sound described as ghostly, veiled, sparse, hushed vocals [S13][S26]. Opus review: "beautiful noise that comes from recording on a primitive tape machine" [S26].
- No source found on his input levels or headroom. That detail is Luis's.

---

## 2. What people say about tape plugins (visible heads/reels, wear, selectable formats)

Logged as: **Luis's open concern.** He is questioning whether the tape head, degradation mode, and multiple reel sizes feel gimmicky. This section records what reviewers and users say. It does not answer the concern.

### 2.1 Visible reels / hardware-style UI
- **UAD Studer A800** (SOS 2011): graphics display spinning reels, VU meter, backlit buttons; transport buttons replaced by Input / Sync / Repro path selectors; four tape formulations modeled (250, 456, 900, GP9). Verdict: "very faithfully reproduces every aspect of tape compression" [S27].
- **UAD Ampex ATR-102** (Tape Op): animated reels; an Open button swaps the reels for the channel/control-card pots; auto-calibrate plus built-in alignment tape and oscillator. Reviewer "giddy" at instant comparison of tape stocks, speeds, head widths, calibration [S28].
- **IK T-RackS Tape Machine Collection** (SOS, MusicRadar): photo-realistic graphics with rotating reels; machines: MCI JH24 (2"), Studer A80, Revox PR99 MkII, Ampex 440B; tape formulas 250/456/499/GP9. SOS: difference is small at normal VU levels, shows its colors when input is pushed [S29][S30].
- **Baby Audio TAIP** (MusicTech): two stylized reels turn on playback; "looks cool but adds unnecessary weight to your DAW's graphics workload"; reels are not purely decorative: left reel drags Drive, right reel sets output level [S31]. MusicRadar notes reel graphics animated during playback and no speed/tape type/bias options [S32].
- **Waves J37** (MusicRadar 2014): "needlessly bulky interface", "very taxing on the host CPU", "not the best tape emulation out there"; also "authentic tape hiss" and good tape compression [S33].
- **Arturia Tape J-37** (MusicRadar 2025): reel aesthetic "firmly into the centre of its UI", moving visualization of a real J37 puts the user "into the classic mindset straight away"; UI faithful to the original controls [S34].
- **Goodhertz Wow Control** (Tape Op): flat colors on a white background, "no knobs to 'turn' with a mouse – just simple slider controls"; reviewer finds it "remarkably analog-like" [S35].

### 2.2 "Gimmicky" language in forums/reviews
- KVR user on Waves J37: "deleted it because it's imo too gimmicky and less sound improving"; moved to ToneBoosters Reel, then u-he Satin [S36].
- Other KVR users: J37 is "dirtier sounding in a pleasant way... more of a cool saturation plug-in"; Satin "sounds much closer to my experience of working with real tape machines"; one found J37 "one note" [S36].
- A KVR poster: "Often times the fact that the tape emulation sounds like tape, any tape, is good enough... Over using this type of tech can be more damaging than not using any at all" [S36].
- Tape Op on ATR-102 vs a real ATR-104 in 14 mastering projects: result was a tie; with ATR Master Tape stock, the real tape won all five [S28].

### 2.3 Wear / degradation modes
- **Arturia Tape MELLO-FI**: Noise, Flutter, Wow, Wear, Mechanics, plus a tape-stop section. Reviewers: Wear "simulates the sound of an increasingly worn out tape... fidelity goes down... might even be some drop outs"; Mechanics "at it's highest settings sounds like a device that is ready to break at any minute" [S37][S38]. Databroth: Wear is "the one knob that justifies this entire review", but Mechanics he "often turn[s] off" [S38]. Does not do clean-tape side well, "not trying to" [S37].
- **TAIP Wear**: adds wow, flutter, loss of top end and detail to simulate worn heads; with Mix below 100% gives tape flanging [S31][S32].
- **Arturia Tape J-37 Color modes**: tape spec, dirt level, age, "wonkiness", from "Pristine" to "Dirtiest" [S34].
- **u-he Satin** (SOS 2014): "Satin's tapes don't age, wear or snap, and there's no variation of quality between reels — unless you specifically ask for it" [S39].
- **Waves Kramer Master Tape**: wow and flutter default 50 representing the machine's subtle wear [S14].
- **IK AmpliTube X-Time**: tape delay presets range from pristine to a "poorly maintained tape machine" with wide modulation, though a reviewer says it doesn't get dirty enough to emulate a really badly maintained machine [S40].
- No plugin found in this pass with a usage counter or reel-reload mechanic like Luis's degradation mode (15 recordings, reloadable tape). That is not in the reviews found.

### 2.4 Selectable tape formats / speeds
- **Softube Tape**: Types A/B/C (Swiss/transformer/British decks); five speeds 30, 15, 7.5, 3 3/4, 1 7/8 ips; as speed drops "the top end response rolls off, the distortion increases and the signal progressively deteriorates, from bright and smooth at 30ips to dark, lo-fi and fabulously crunchy at 1 7/8ips". MusicRadar: "sounds amazingly realistic" [S41].
- **Goodhertz Wow Control**: three tape modes — 15 ips, 7.5 ips, Cassette — each with its own EQ curve and saturation [S35].
- **Satin**: speed continuously variable 1.875–30 ips; very low speeds suit effects and "cassette nostalgia" [S39].
- **Waves J37**: three tapes (815, 811, 888) at 15 or 7.5 ips; differences "pretty subtle (especially on the cleaner 15ips mode...)" [S33].
- **T-RackS**: MusicRadar found tape formulation had "less impact than we expected"; slower 1/4" models sound most colored [S30].
- **Arturia J-37**: 7.5 ips described as "much more analogue simplicity and warmth"; 15 ips wider fidelity [S34].
- **TAIP**: no speed, tape type, or bias controls; Glue, Wear, Noise instead [S32].

### 2.5 Pattern across sources (summary of reports, not an assessment)
- Descriptions leaning "gimmicky": decorative reels with CPU/graphics cost, bulky UI, one-note character, mechanical noise loops that users switch off.
- Descriptions leaning "immersive": reels that double as controls (TAIP), UI that mirrors hardware controls (Arturia J-37, ATR-102 Open view), age/dirt presets (J-37 Color), a wear control reviewers single out (MELLO-FI), speed choices that audibly change fidelity (Softube).
- Not found: reviews of a plugin with a visible tape head tied to wear, or reel sizes as a selectable physical choice; formats are normally offered as "speed" and "tape type".

---

## 3. Hiss: real tape, plugins, and Luis's rule

### 3.1 Luis's rule — RESOLVED (logged separately in notes.md)
- Hiss should be natural, not emphasized.
- It appears only at very low gain/volume (Luis references Ableton's low-volume hiss).
- Source of the hiss: the physical audio interface at low gain OR the DAW's own UI gain staging. It is natural to both.
- It is **not a tape artifact to model or simulate.** No fabricated, artificial, or boosted hiss.
- The complexity and nuance of the product stay in full.
- Not researched this pass: Ableton's low-volume hiss behavior (no source gathered).

The rest of this section describes how real tape and plugins handle hiss, as reference only.

### 3.2 Real tape: always present, masked, or revealed
- Tape hiss is a "nominally constant level" that becomes obtrusive in quieter passages where the recording is not loud enough to mask it [S17].
- Always present physically: the noise floor "stays put" while the signal moves above it [S22].
- Masked at proper levels: "set the levels high enough so that the program masks the tape hiss" [S16]; average near 0 VU [S16][S17].
- Revealed at low gain: low record level leaves "a steady hiss audible throughout the program" [S16]. A cassette guide: Dolby can't rescue a tape recorded too quietly [S18].
- Frequency profile: mostly treble [S18]; noise sits an octave higher at 15 ips than 7.5 ips (Kramer guide) [S14]. Softube's noise increases in loudness and low-end emphasis as speed is reduced, and is "effectively imperceptible at high speeds" [S41].
- Noise reduction on: Dolby B cuts treble hiss up to about 10 dB [S17]; dbx about 30 dB, with a possible low-frequency "halo" hiss behind solo bass notes [S6][S17]. NR on without proper level/alignment: audible mistracking, dull sound, hiss rising and falling with the music [S17][S18].
- NR off: full hiss at the format's S/N (e.g., Tascam 424 55/58 dB at high speed without dbx vs 90/95 with) [S7].
- On multitrack, each track contributes to total noise [S11].

### 3.3 How plugins handle hiss (what the sources say)
| Plugin | Hiss handling | Source |
|---|---|---|
| u-he Satin | Hiss and Asperity knobs ("as much as you wish"); soft-gating can minimize both; with Makeup on, low input levels "dramatically boost the tape hiss"; five NR modes (Dolby A/B, dbx I/II) | [S39] |
| UAD ATR-102 | Hiss modeled; hiss, wow & flutter, and crosstalk each can be shut off; four mastering clients asked to get rid of the hiss that "just appeared" | [S28] |
| Waves Kramer Master Tape | Noise control, Off / −40 dB to 0; default Off; modeled noise = tape hiss plus tube thermal noise | [S14] |
| Waves J37 | Noise Level control; reviewers call the hiss authentic | [S33] |
| Softube Tape | Noise on/off; scales with speed | [S41] |
| Baby Audio TAIP | Noise parameter (controllable tape hiss) | [S31][S32] |
| Arturia MELLO-FI | Noise knob "to add authentic analog tape hiss" | [S37] |
| Arturia J-37 | Described as having genuine machine hiss and crosstalk | [S42] |
| Goodhertz Wow Control | Reviews found do not mention hiss | [S35] |

Pattern in those sources: hiss is an optional, user-set control in nearly all of them; Satin is the one where a gain interaction (Makeup) makes hiss rise at low input.

---

## Sources

- [S1] Studer A820 specs — https://www.theaudioarchive.com/TAA_Tape_Studer_A820.htm
- [S2] Studer A810 specs — https://www.theaudioarchive.com/TAA_Tape_Studer_A810.htm
- [S3] Otari MX-5050 Series Data Sheet (1991) — https://otarimx5050.com/library/manuals/series-data-sheet-1991/configurations-and-specifications/
- [S4] Tascam 38 specs (vintageaudio.pro) — https://vintageaudio.pro/catalog/reel-to-reel-tape-recorders/tascam-38.html
- [S5] Tascam 38 (Audio Gear Specs, from service manual) — https://audiogearspecs.com/gear/tascam-38/
- [S6] Tascam 424 MkIII owner's manual — https://www.tascam.eu/en/docs/424mkIII_manual.pdf
- [S7] Tascam 424 specs (HomeRecording.com) — https://homerecording.com/tas424specs.html
- [S8] Yamaha MT8X operation manual (ManualZilla) — https://manualzilla.com/doc/7348995/yamaha-mt8x-product-manual
- [S9] Yamaha MT8X specifications (Scribd copy of manual) — https://www.scribd.com/document/997055684/Yamaha-Mt8x (OCR text; figures as read; also https://www.manuallib.com/file/2596745/)
- [S10] BBC Technical Instruction GP.6, The Dolby System (1972) — https://www.bbceng.info/ti/non-eqpt/TI_GP6_The%20Dolby%20System.pdf
- [S11] Steve Hoffman forum, "DBX used with Reel-to-Reel" — https://forums.stevehoffman.tv/threads/dbx-used-with-reel-to-reel.1042827/
- [S12] Oar production notes — https://www.vcn.bc.ca/~htmlsig/oar.htm
- [S13] Analog Planet, "The Rear View Mirror: Skip Spence's Oar" — https://www.analogplanet.com/content/rear-view-mirror-alexander-%E2%80%9Cskip%E2%80%9D-spence%E2%80%99s-oar
- [S14] Waves Kramer Master Tape user guide — https://assets.wavescdn.com/pdf/plugins/kramer-master-tape.pdf
- [S15] "About the technology of cassette recorders / decks" (hobbyist site) — http://stephan.win31.de/tech_en.htm
- [S16] 3M/O'Kelly Technical Bulletin #2, "Meters and Measurements" (1982) — https://ant-audio.co.uk/Tape_Recording/Library/Meters.pdf
- [S17] Sound on Sound, "Tape Noise Reduction" (Paul White, 1996) — https://www.soundonsound.com/techniques/tape-noise-reduction
- [S18] jcard.studio, Dolby on cassettes — https://jcard.studio/notes/dolby-noise-reduction ; Tapeheads thread — https://www.tapeheads.net/threads/dolby-b-and-non-dolby-playback.55152/
- [S19] Reddit r/cassetteculture, Dolby B on Type II — https://www.reddit.com/r/cassetteculture/comments/ww9ww2/should_i_use_dolby_b_nr_when_recording_to_a_type/
- [S20] 3M Technical Bulletin, Tape Recorder Electrical Alignment (Library of Congress) — https://tile.loc.gov/storage-services/master/mbrs/recording_preservation/manuals/3M%20Technical%20Bulletin.pdf
- [S21] Ampex 456 / 499 data sheets — http://www.videobex.it/specifiche/Studio_Mastering_Tape_456.pdf ; http://www.videobex.it/specifiche/Studio_Mastering_Tape_499.pdf
- [S22] Intro to Sound Recording, ch. 10 (tonmeister.ca) — https://www.tonmeister.ca/main/textbook/intro_to_sound_recordingch11.html
- [S23] Tiny Mix Tapes, Ariel Pink interview — https://www.tinymixtapes.com/features/ariel-pink
- [S24] Identity Theory, Ariel Pink interview (2006) — https://www.identitytheory.com/interview-ariel-pink/
- [S25] Weirdo Music Forever, Ariel Pink on early recordings — https://www.weirdomusicforever.com/weird-news-and-interviews/ariel-pink-talks-ariel-archives
- [S26] Opus review of Oar — https://opus.ing/reviews/oar-skip-spence-1969-sundazed-music-inc
- [S27] SOS, UAD Studer A800 review (2011) — https://www.soundonsound.com/reviews/universal-audio-studer-a800
- [S28] Tape Op, UAD Ampex ATR-102 review (Garrett Haines) — https://tapeop.com/reviews/gear/90/ampex-atr-102-tape-recorder-plug-in
- [S29] SOS, IK T-RackS Tape Machine Collection — https://www.soundonsound.com/reviews/ik-multimedia-t-racks-tape-machine-collection
- [S30] MusicRadar, T-RackS Tape Machine Collection — https://www.musicradar.com/reviews/ik-multimedia-t-racks-tape-machine-collection
- [S31] MusicTech, Baby Audio TAIP review (2021) — https://musictech.com/reviews/plug-ins/baby-audio-taip-review/
- [S32] MusicRadar, Baby Audio TAIP review (2022) — https://www.musicradar.com/reviews/baby-audio-taip
- [S33] MusicRadar, Waves J37 Tape review (2014) — https://www.musicradar.com/reviews/tech/waves-j37-tape-595177
- [S34] MusicRadar, Arturia Tape J-37 review (2025) — https://www.musicradar.com/music-tech/fx/arturia-tape-j-37-review
- [S35] Tape Op, Goodhertz Wow Control review — https://tapeop.com/reviews/gear/137/wow-control-plug-in
- [S36] KVR forum, "j37 vs satin?" — https://www.kvraudio.com/forum/viewtopic.php?t=488567
- [S37] Arturia FAQ, Tape MELLO-FI — https://support.arturia.com/hc/en-us/articles/4414426565010-Tape-MELLO-FI-General-Questions ; StockMusicMusician review — https://www.stockmusicmusician.com/blog/arturia-tape-mello-fi-review-and-user-guide
- [S38] Databroth, Tape MELLO-FI review — https://www.databroth.com/blog/tape-mello-fi-review
- [S39] SOS, u-he Satin review (2014) — https://www.soundonsound.com/reviews/u-he-satin ; MusicRadar — https://www.musicradar.com/reviews/tech/u-he-satin-588775
- [S40] MusicTech, IK AmpliTube X-Time review — https://musictech.com/reviews/hardware-instruments/ik-multimedia-amplitube-x-time-review/
- [S41] MusicRadar, Softube Tape review (2017) — https://www.musicradar.com/reviews/softube-tape
- [S42] Analog Gold, MELLO-FI vs J-37 table — https://analoggold.com/page/tape-mello-fi-vs-tape-j-37

Known gaps: no S/N spec found for a 1/2" 3-track machine; no source on input levels used by Ariel Pink or Skip Spence; AmpliTube coverage found only for X-Time (tape delay pedal) and T-RackS Tape Machines (IK); Ableton low-volume hiss not researched; the Dolby C "about 20 dB" figure was not confirmed on a primary page in this pass.
