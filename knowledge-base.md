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
| Input / preamp | Neve 1073 (named by Luis); Telefunken V72 (EF804S pentode, fixed 34 dB, mu-metal-shielded transformers); UA 610 (transformer-coupled class-A triode stages, harmonic distortion rises with gain) | research-sf-1a-compressor.md §4 (Wagner notes, UA 2-610 manual); Luis's notes (Hardware Emulation) | CANDIDATE: no head-to-head research yet |
| Tape heads and bias | Studer A800 bias/erase architecture (crystal master oscillator, 240 kHz bias / 80 kHz erase, master bias per speed, per-track HF driver); playback head preamp mounted next to the head with no step-up transformer; narrow repro gap (~2.5 µm, ATR-100) for extended highs; permalloy/mu-metal record and play heads, ferrite erase | Studer A800 service notes; Kadis (CCRMA); research-tape-degradation.md (head materials) | LEADING for architecture (A800). Head-material pick already in Top Picks |
| Tape saturation | Ampex 456 (+6) classic formula character; hysteresis modelled with bias (Chow Tape-style physics as an open-source modelling reference) | research-tape-degradation.md; Top Picks (Ampex 456); Q8 decided: one Santoyi-original default sound | LEADING (456 character as reference) |
| Compression | LA-2A (T4 optical cell + tube make-up) hybrid with dbx 165 (VCA, RMS) = Santoyi SF-1A | research-sf-1a-compressor.md §1–2; Luis's SF-1A definition | LEADING (Luis's own direction) |
| Tube stages | UA 610, Telefunken V72/V76, Ampex 351 tube record/repro electronics | research-sf-1a-compressor.md §4 (2-610 manual; Ampex 351 1959 manual with record/bias/repro schematics) | CANDIDATE: Ampex 351 is the most tape-specific; tube types still a gap |
| Mixer / summing | Soundcraft-style 16-channel layout (Luis); Neve / API console summing not yet researched | Luis's Mixer & UI notes only | OPEN |
| Output | Studer A800 line stage: phase-corrected record treble / repro bass EQ, balanced output with or without transformers, 0 VU selectable (0/+4/+6/+8 dBm) | Studer A800 service notes | CANDIDATE |

**Map changes today (2026-12-02):** first version of the map. Added the Studer A800 bias/erase and head-preamp architecture as LEADING for "tape heads and bias," and the A800 line stage as CANDIDATE for "output." Carried forward the preamp, compression, tube and saturation candidates from earlier research. Mixer/summing is marked OPEN.

## 5. Modern DAW engine lessons (from research-modern-daws.md)
- Bit-exact "neutral" paths matter. Ableton documents which operations change audio and which don't. DAR1 Prototype 0.1 already does bit-exact playback at 48 kHz.
- Latency has two parts: the interface buffer and plug-in delay compensation. Both leading DAWs compensate automatically.
- Stability architecture differs: Bitwig separates the app, engine and plug-ins (sandboxed, reloadable). This is queued as crossroads Q10.
- Reviewers' main complaint about both leaders is growing complexity, which supports Luis's simpler-and-more-efficient bar.

## 6. Research completion check (criteria in notes.md)
- 2026-12-02 (day 1 of daily runs): Criterion 1: day 1 of 7, can't be met before 2026-12-09. Criterion 2: 1 of 9 lesson topics covered (bias and erase circuitry, with a first look at head physics). Criterion 3: service-manual-level sources so far: TEAC (80-8 operation/maintenance manual), Studer (A800 service notes), Otari (MX-5050 manual alignment), so the 'two of Studer/Ampex/MCI/Otari' part is met. Still needed: Fostex, plus a TASCAM-branded service manual to make TASCAM unambiguous (the 80-8 is TEAC-branded). Criterion 4: knowledge base started. **NOT COMPLETE.**
