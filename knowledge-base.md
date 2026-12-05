# Santoyi DAR — Knowledge Base (original synthesis, inspiration only)
_Consolidated reference toward the IMMACULATE SANTOYI SOUND CARD and a tape-machine-grade transport. Written in my own words from the sources in lessons.md, research-*.md and the Research Log in notes.md. Nothing here is copied, and no schematics or images are reproduced. Started 2026-12-02; grows every daily run._

## 1. Signal path of a classic multitrack tape machine (synthesis as of 2026-12-02)
Line input → record amplifier (with record EQ/pre-emphasis) → **bias added** (HF sine, ~100–240 kHz) → record head → tape → playback (repro) head → head preamp → playback EQ (NAB or CCIR/IEC de-emphasis) → line amplifier → output / meters.
Side paths:
- **Erase:** an HF oscillator (sometimes at a different frequency than bias; Studer A800: 80 kHz erase vs 240 kHz bias) drives a wide-gap erase head just ahead of the record head.
- **Sync (Sel-Sync / Sel-Rep):** the record head is used as a playback head for tracks already on tape, so overdubs line up in time. The trade-off is weaker highs, because record gaps are wider (Kadis: 4–13 µm record gaps vs ~2.5 µm repro on the ATR-100).
- **Bias traps:** tuned filters that keep the strong HF out of record and playback electronics and meters.
- **Monitoring switch:** INPUT / SYNC / REPRODUCE per channel. Studer's "auto input" flips a channel from SYNC to INPUT when it goes into record; TEAC 80-8 uses INPUT / NORM / MONITOR selectors.

## 2. Physics the engine must respect
- **Hysteresis + bias:** tape is non-linear near zero. HF bias linearizes it (anhysteretic recording). Underbias: brighter, more distortion. Overbias: lower distortion and noise, fewer highs. Studios set bias by peaking a 10 kHz tone and backing off a tape-specific amount (3M, Otari, TEAC all document this).
- **Playback losses:** output rises ~6 dB/octave (needs EQ); gap null at wavelength = gap; spacing loss ~54.6 dB per wavelength of separation (dirt or wear means losing highs first); head bump (LF ripple) stacks up over generations.
- **Speed dependence:** every loss is about wavelength, so 30 ips vs 15 vs 7.5 changes the response. Studer switches EQ time constants for 7.5/15/30 ips.
- (Earlier filed: head materials, tape formulations, wear and degradation in research-tape-degradation.md; compressor topologies in research-sf-1a-compressor.md.)

## 3. Design language and operating philosophy (from manuals)
- **Do the recorder's job only.** TEAC 80-8 (design philosophy page) removed features a mixer already provides, such as mic inputs and headphone amps, and spent the savings on recorder quality. This parallels the DAR1 rule of minimal options and one great compressor.
- **Everything readable at eye level.** Studer A800 puts the electronics under the deck so large IEC-standard VU meters and all per-channel controls (SAFE/READY with green/red LEDs, INPUT/REPRO/SYNC) sit above the transport, with big transport buttons in a row up front.
- **Set-and-forget calibration.** A800 "Master Bias Setting": per-track trims are aligned once, then one master control per speed moves all channels together, so changing tape brands is quick. Fits Luis's single default tape sound.
- **Click-free punch-in.** A800 timing compensates the physical distance between erase and record heads (Delay Unit) for gap-free drop-ins. This is a DAR1 requirement for punch in/out without artifacts.
- **Tape care built into the machine.** Microprocessor-controlled spooling and tension sensing (A800) protect the tape. TEAC lifts tape off the heads in fast wind, with a cue lever to defeat that.

## 4. SANTOYI SOUND CARD — candidate-design map (leading historic designs per stage, with evidence)
_Status key: LEADING = strongest evidence so far; CANDIDATE = documented, needs more research; OPEN = not researched yet. Evidence = where it's filed. The map is for emulation research only; final choices follow the Top Picks / Crossroads rules in notes.md._

| Stage | Leading / candidate designs | Evidence so far | Status (2026-12-02) |
|---|---|---|---|
| Input / preamp | Neve 1073 (two stacked class-A stages, Marinair-spec transformers) vs API 312 (input transformer + 2520 op-amp + quad-filar output transformer); Telefunken V72 and UA 610 (tube) still candidates | Lesson 2 (2026-12-03): AMS Neve 1073 history and Marinair pages, SOS API 312 measurements, AudioTechnology preamp topology; research-sf-1a-compressor.md §4 | LEADING: Neve 1073 style (Q12 decided A by Luis, 2026-12-03 6:55 PM); API 312 kept on file as the documented alternative |
| Tape heads and bias | Studer A800 bias/erase architecture (crystal master oscillator, 240 kHz bias / 80 kHz erase, master bias per speed, per-track HF driver); playback head preamp mounted next to the head with no step-up transformer; narrow repro gap (~2.5 µm, ATR-100) for extended highs; permalloy/mu-metal record and play heads, ferrite erase | Studer A800 service notes; Kadis (CCRMA); research-tape-degradation.md (head materials) | LEADING for architecture (A800). Head-material pick already in Top Picks; transport/alignment reference added 2026-12-03: Studer A820 (computer-aided alignment, two calibration sets per speed; Electrical Audio) |
| Tape saturation | Ampex 456 (+6) classic formula character; hysteresis modelled with bias (Chow Tape-style physics as an open-source modelling reference) | research-tape-degradation.md; Top Picks (Ampex 456); Q8 decided: one Santoyi-original default sound | LEADING (456 character as reference) |
| Compression | LA-2A (T4 optical cell + tube make-up) hybrid with dbx 165 (VCA, RMS) = Santoyi SF-1A | research-sf-1a-compressor.md §1–2; Luis's SF-1A definition | LEADING (Luis's own direction) |
| Tube stages | UA 610, Telefunken V72/V76, Ampex 351 tube record/repro electronics | research-sf-1a-compressor.md §4 (2-610 manual; Ampex 351 1959 manual with record/bias/repro schematics) | CANDIDATE: Ampex 351 is the most tape-specific; tube types still a gap. 2026-12-04: common-cathode triode behaviour documented (Lesson 3: gain set by cathode bypass and next-stage load, Miller HF roll-off, level-dependent distortion); Ampex 351 bias oscillator tube (12AU7A, 12BH7 upgrade) noted |
| Mixer / summing | Soundcraft-style 16-channel layout (Luis); Neve / API console summing not yet researched | Luis's Mixer & UI notes only | OPEN |
| Output | Studer A800 line stage: phase-corrected record treble / repro bass EQ, balanced output with or without transformers, 0 VU selectable (0/+4/+6/+8 dBm) | Studer A800 service notes | CANDIDATE; mixdown reference added 2026-12-03: Ampex ATR-102 at 30 ips (flat ~20 Hz–30 kHz with Flux heads; Albini) |

**Map changes today (2026-12-02):** first version of the map. Added the Studer A800 bias/erase and head-preamp architecture as LEADING for "tape heads and bias," and the A800 line stage as CANDIDATE for "output." Carried forward the preamp, compression, tube and saturation candidates from earlier research. Mixer/summing is marked OPEN.

**Map changes 2026-12-03:** Input/preamp narrowed to Neve 1073 vs API 312 (crossroads Q12, tube pres still candidates). Studer A820 added as transport/alignment reference under tape heads and bias; Ampex ATR-102 added as mixdown reference under output.

**Map changes 2026-12-04:** Input/preamp moved to LEADING: Neve 1073 style, after Luis's Q12 answer (A). Tube stages remain CANDIDATE, now with Lesson 3's triode-stage physics and the Ampex 351 oscillator-tube evidence. Transport reference added below (§10): Fostex B-16 closed-loop capstan and reel-tension servos.

## 5. Modern DAW engine lessons (from research-modern-daws.md)
- Bit-exact "neutral" paths matter. Ableton documents which operations change audio and which don't. DAR1 Prototype 0.1 already does bit-exact playback at 48 kHz.
- Latency has two parts: the interface buffer and plug-in delay compensation. Both leading DAWs compensate automatically.
- Stability architecture differs: Bitwig separates the app, engine and plug-ins (sandboxed, reloadable). This is queued as crossroads Q10.
- Reviewers' main complaint about both leaders is growing complexity, which supports Luis's simpler-and-more-efficient bar.

## 6. Research completion check (criteria in notes.md)
- 2026-12-02 (day 1 of daily runs): Criterion 1: day 1 of 7, can't be met before 2026-12-09. Criterion 2: 1 of 9 lesson topics covered (bias and erase circuitry, with a first look at head physics). Criterion 3: service-manual-level sources so far: TEAC (80-8 operation/maintenance manual), Studer (A800 service notes), Otari (MX-5050 manual alignment), so the 'two of Studer/Ampex/MCI/Otari' part is met. Still needed: Fostex, plus a TASCAM-branded service manual to make TASCAM unambiguous (the 80-8 is TEAC-branded). Criterion 4: knowledge base started. **NOT COMPLETE.**
- 2026-12-03 (day 2 of daily runs): Criterion 1: day 2 of 7 (earliest 2026-12-09). Criterion 2: 2 of 9 lesson topics (bias/erase; preamp topology). Criterion 3: Fostex now covered by the E-16/E-8 owner's manual with alignment procedure, but the separate E-8/E-16 service manual (schematics) was located, not opened, so Fostex service-level is still pending; a TASCAM-branded service manual is still needed. Criterion 4: knowledge base growing (sections 7–8 added). **NOT COMPLETE.**
- 2026-12-04 (day 3 of daily runs): Criterion 1: day 3 of 7 (earliest 2026-12-09). Criterion 2: 3 of 9 lesson topics (bias/erase, preamp topology, tube stage design). Criterion 3: Fostex service level is now met (Fostex Model B-16 service manual with theory of operation, alignment and schematics index, opened 2026-12-04), and Ampex is added (351 bias service bulletin). Still missing: a TASCAM-branded service manual. The TASCAM MS-16 "complete with schematics" manual was located, but only behind a password-protected download, and was not opened; only the MS-16 spec sheet was opened. Criterion 4: knowledge base growing (§9–10 added). **NOT COMPLETE.**


## 7. Preamp topology (added 2026-12-03, from Lesson 2)
- Three families: (1) fixed-gain amp plus input pads (old broadcast; constant noise floor); (2) Neve-style stacked class-A stages switched by a multi-pole gain switch so each stage stays in its sweet spot and whole stages drop out at low gain; (3) single op-amp with variable negative feedback (API 2520, Quad Eight AM10), where noise falls with gain.
- Neve 1073: two class-A transistor stages to about -15 dBu, then a transformer-coupled output amp to line level; Marinair-spec 10468 mic / 31267 line input transformers and the LO1166 gapped output transformer. Colouration was a by-product of isolation-driven design.
- API 312: ~1:7 input transformer, one nine-transistor 2520 op-amp, quad-filar 2503 output transformer (1:3 or 1:1). Measured by SOS: EIN -127.5 dB, 0.03% THD+N, -3 dB at 35 kHz; 2nd harmonic dominant at low level, 3rd at high level.
- Transformers: balance the input before any amplifier, add distortion heavier in the lows than the highs, and roll off ultrasonics; transformerless inputs can reach ~100 kHz but rely on well-balanced sources for hum rejection.
- Modelling implication (synthesis): an authentic preamp stage = gain-staging/headroom model + transformer core non-linearity (frequency-dependent) + level-dependent 2nd/3rd harmonic balance, applied after a clean interface capture.

## 8. Transport and machine references from the field (added 2026-12-03)
- Fostex E-16 (Luis's machine): 1/2-inch 16-track, one speed (15 ips), two heads only (erase + combined record/play, so there is no separate repro head and no sync/repro switching), IEC EQ, 320 nWb/m reference, built-in Dolby C, ±15% pitch, -10 dBV unbalanced. Alignment order: clean, demagnetize (every 8 h), playback from reference tape, then record level, record EQ, bias, erase. EQ and Dolby only align correctly with pitch centred.
- Fostex record-status language: per-track READY LEDs blink, go solid in record; master RECORD LED green when record-ready, red when actually recording; auto tape-to-input switching only on armed tracks; one global INPUT MONITOR override; LOCATE 0/1, AUTO PLAY, AUTO RTN loop.
- Studer A820 (Electrical Audio): computer-aided alignment with two stored calibration sets per speed; bar-graph meters used to show transients; gentle transport. Ampex ATR-102: stable azimuth and amplifiers, flat 20 Hz–30 kHz at 30 ips with Flux heads; Albini standardises on 30 ips for clarity and bass.

## 9. Tube stage design (added 2026-12-04, from Lesson 3)
- Common-cathode triode stage: gain = µ·Rtot / (rp + Rtot + Rk(µ+1)), where Rtot = plate resistor ∥ next-stage load. An unbypassed cathode resistor gives local feedback (in Elliott's 12AX7 example, 24x unbypassed vs about 53x bypassed). Output impedance ≈ rp ∥ Rp (about 44k), so the next stage or a cable loads it. A cathode follower is the classic buffer.
- Linearity depends on headroom, not on tubes being magic: signal swing is small compared with a ~250 V supply. Where the bias point sits on the load line sets the asymmetry, and asymmetry sets the even-harmonic content (Valve Wizard, filed in research-sf-1a-compressor.md).
- Miller effect: grid-plate capacitance × gain sets a gain-dependent HF corner (12AX7: 1.7 pF → about 90 pF at gain 53 → about 36 kHz with a ~49k source).
- Modelling implication (synthesis): a tube stage model = load-dependent gain + bias-point asymmetry (level-dependent 2nd harmonic) + gain-linked HF roll-off + an output-impedance interaction with the next stage. Stages should be modelled as a chain, not as isolated curves.
- Tube tape electronics: Ampex 350/351 erase/bias oscillators ran at about 100 kHz. The 351's cost-reduced air-core transformer and 12AU7A limit bias current for later tape formulations (12BH7 retrofit). The machine's bias capability and the tape formulation have to match.

## 10. Transport servo references (added 2026-12-04)
- Fostex B-16 (1/2-inch 16-track, 15 ips ±15%, 320 nWb/m, IEC, Dolby C, 0.06% peak-weighted W&F): the capstan servo compares a ~2.4 kHz tach signal, turned into a sawtooth, against a reference to drive the motor. The reel servo reads a tension arm with a photo-interrupter: more tension means less torque, giving constant tension in PLAY/EDIT and constant speed in fast wind and zero-return.
- Shared 100 kHz ±0.5 kHz erase/bias master oscillator, with two bias traps per channel (repro first stage and record output). Bias leakage is checked by recording the neighbouring track.
- Safety and operator language: a tape-presence sensor stops the transport when the tape runs out or breaks; a per-channel REC toggle with a blinking INPUT MON LED; a manual head shield gate.
- TASCAM MS-16 (1989, 1-inch 16-track): three heads (record/sync, playback, erase), three motors, 10.5-inch reels, 15 ips, 0.04% W&F, 40 Hz–22 kHz, separate amplifier unit. Compare with the Fostex E-16's two-head, half-inch design.
