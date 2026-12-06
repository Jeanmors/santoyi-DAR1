# Santoyi DAR — EE Study Lessons
_One short lesson per daily run, for a bright beginner. Frame: what I learned today / why it matters / what to dig into next. Original wording; sources linked, nothing copied._

## 2026-12-02 — Lesson 1: Bias and erase circuitry (with a first look at tape head physics)

**Here's what I learned today**
- Magnetic tape doesn't respond to small signals in a straight line. Very quiet parts of a wave aren't strong enough to flip the tape's magnetic particles, so a plain recording comes back with a "dead zone" around the zero line and squashed tops (Jay Kadis, Stanford CCRMA). Early machines tried a steady DC push (DC bias), which was noisy and slowly magnetized the heads.
- The fix that made hi-fi tape possible is **AC bias**: a very fast, inaudible sine wave mixed in with the music before it hits the record head. Kadis puts it at 5–10× the highest audio frequency; TEAC's 80-8 uses 100 kHz, and the Studer A800 service notes list a crystal-controlled master oscillator at 240 kHz for bias and 80 kHz for erase. The bias tone itself doesn't play back: its waves are shorter than the playback gap, so they cancel out inside the gap (TEAC 80-8 manual).
- **Erase** uses the same kind of high-frequency signal, at higher power, through a wide-gap erase head that scrubs the tape just before the record head. On the TEAC 80-8, one bias amplifier per track feeds both the erase head and the record head, so the erase and bias trims interact. **Bias traps** (tuned filters) keep that strong HF signal out of the record and playback amplifiers and the meters.
- **How much bias is a trade-off you dial in:** as you raise bias, the playback level of a 10 kHz tone climbs to a peak and then falls. Engineers go *past* the peak by a set amount ("overbias"). This trades a bit of top end for lower distortion and noise. 3M's bulletin gives tape-specific amounts (e.g., 3 dB at 15 ips for 3M 250, 0.5–1 dB for 808/809), and Otari's MX-5050 manual uses the same peak-then-back-off method. Tape Op adds that the exact amount depends on speed and gap.
- **Head physics:** the playback voltage follows how fast the flux changes, so output rises about 6 dB per octave and has to be equalized. A frequency whose wavelength equals the play gap cancels to zero (gap loss). Any space between tape and head kills highs fast: Kadis gives about 54.6 dB of loss per wavelength of spacing, which is why dirt causes dropouts. Low frequencies make ripples called "head bump."

**Why it matters for Santoyi DAR**
- Bias is the hidden knob behind a tape machine's character. The same tape sounds brighter and grittier underbiased and smoother and darker overbiased. To model "real tape," the Santoyi engine has to model the record process (hysteresis plus HF bias), not just a saturation curve.
- The default tape sound Luis chose (one Santoyi-original sound, Q8) needs a fixed bias point. Pro machines let you set it once on a master control (Studer A800 "Master Bias Setting"), so a set-and-forget design fits the minimal-options rule.
- Head bump, gap loss, and spacing loss are physical effects a degrade mode could vary honestly: more spacing from a worn or dirty head means fewer highs.

**What to dig into next**
- How plugins model hysteresis with bias. Chow Tape (open source, based on a 2019 DAFx paper, "Real-time Physical Modelling for Analog Tape Machines") exposes drive, saturation and bias; see research-tape-degradation.md.
- Record and playback equalization standards (NAB vs CCIR/IEC). Studer switches both from one master switch.
- The erase head: why its gap is wide and why erase is set "deeper" than you can hear (TEAC asks for about −65 dB at 1 kHz).

Sources (opened 2026-12-02):
- Jay Kadis, "Analog Recorders" (Stanford CCRMA course notes, 2006–2012): https://ccrma.stanford.edu/~jay/subpages/SSR/Analog%20Recording.pdf
- TEAC/TASCAM 80-8 Operation/Maintenance manual (theory of operation, bias section): https://manuals.sterremuur.nl/Tapedecks/Tascam/TEAC%2080-8%20User%20Manual1.pdf
- 3M Technical Bulletin, "Tape Recorder Electrical Alignment in 5 Easy Steps" (Library of Congress copy): https://tile.loc.gov/storage-services/master/mbrs/recording_preservation/manuals/3M%20Technical%20Bulletin.pdf
- Otari MX-5050 MKIV-2/BIII-2 manual, Audio Alignment (digital edition): https://otarimx5050.com/library/manuals/mkiv-2-biii-2-manual/audio-alignment/
- Studer A800 service notes (Internet Archive text): https://archive.org/stream/Studer_A800_service_notes/Studer_A800_service_notes_djvu.txt
- Tape Op #20, intro to analog tape deck calibration: https://tapeop.com/interviews/20/intro-analog-tape-deck-calibration-fun (search-result excerpt only, not opened in full)

## 2026-12-03 — Lesson 2: Preamp topology (how a mic signal gets made big)

**Here's what I learned today**
- A mic puts out a tiny signal. The preamp has to lift it by anywhere from almost nothing (a loud guitar amp) to 70 dB or more (a whisper) — a range of over 3,000 to one (AudioTechnology, Rob Squire). How a design gets all that gain without adding noise or running out of headroom is its "topology."
- **Old broadcast way:** one fixed-gain amp, with pads in front to turn it down. Simple, but the noise floor never moves, so quiet sources suffer.
- **Neve 1073 way (stacked class-A stages):** two transistor gain stages working together bring the mic up to about -15 dBu, then a transformer-coupled output amp lifts it to line level (AMS Neve history). The big red gain switch is a multi-pole switch that changes which stages are in the path and how hard each works, so each stage stays in its sweet spot, and at low gain whole stages drop out (Squire). Transformers on the way in and out were there for isolation from hum and interference; Neve says the warm saturation they add was a happy accident.
- **API 312 way (one op-amp with feedback):** an input transformer gives about 7× voltage gain for free, then a single 2520 discrete op-amp does all the variable gain by feeding some of its output back to its own input (more feedback, less gain and less noise), then a special four-winding output transformer (SOS, Hugh Robjohns). SOS measured second harmonics at low levels shifting toward third as the level rises, which the reviewer describes as fast and dynamic with "a hint of low-level grit."
- **Transformer vs no transformer:** a transformer balances the input (cancels hum and radio junk before any amplifier sees it) and adds distortion that is stronger in the lows than in the highs, and it rolls off the ultra-highs. Transformerless designs can reach 100 kHz and be very quiet, but need well-balanced cables and mics to reject noise. Squire notes engineers tend to hear transformer pres as "warmer/thicker" and transformerless ones as "airy/open."

**Why it matters for Santoyi DAR**
- The preamp is the very first stage of the Santoyi sound card. Its character comes from three modelable things: how the gain is shared between stages (headroom), what the transformers do (low-frequency-heavy harmonics, top-end roll-off), and how distortion changes with level (2nd vs 3rd harmonic).
- Luis's Scarlett 18i8 already has clean transformerless preamps, so an emulated "Santoyi preamp" stage would add the transformer and stage behaviour on top of a clean capture — the same idea as the tape stage.
- Neve and API are the two big, different answers, which is why today's crossroads question is about them.

**What to dig into next**
- Tube preamp stages (Telefunken V72, UA 610) — the "tube stage design" lesson still to come.
- How transformer saturation is modelled in software (core hysteresis, like tape hysteresis).
- The Neve 1073 inductor EQ and the API 550 proportional-Q EQ (EQ circuits lesson).

Sources (opened 2026-12-03):
- AudioTechnology, "On The Bench: Microphone Preamps" (Rob Squire, 2008): https://www.audiotechnology.com/tutorials/on-the-bench-microphone-preamps
- AMS Neve, "The History of the 1073": https://www.ams-neve.com/consoles/history-of-1073/
- AMS Neve, "About Marinair": https://www.ams-neve.com/about-marinair/
- Sound On Sound, API 312 review (Hugh Robjohns, Nov 2020): https://www.soundonsound.com/reviews/api-312

## 2026-12-04 — Lesson 3: Tube stage design (how a tube makes a signal bigger, and why it sounds the way it does)

**Here's what I learned today**
- A triode tube has three parts: a heated cathode that gives off electrons, a wire grid, and a plate that collects them. A small voltage wiggle on the grid controls a much bigger current to the plate. A resistor on the plate side turns that current change back into a bigger voltage wiggle. That's the "common-cathode gain stage," which the Valve Wizard calls the basic building block of every tube amp.
- How much gain you get isn't just the tube. Rod Elliott (ESP) works it out for a 12AX7 (amplification factor about 100, internal resistance about 80k) with a 100k plate resistor feeding a 1M next stage: about 53x with the cathode resistor bypassed by a capacitor, but only about 24x when that resistor is left unbypassed, because it feeds some signal back against itself. And the next stage counts too: a tube's output is high-impedance (about 44k in his example), so whatever follows it pulls the gain down.
- The myth that tubes are naturally clean is wrong (Elliott). They *sound* clean at normal levels because the signal is tiny next to the ~250 V supply (5 V is 1/50 of it). Early transistor gear ran on ~20 V, where 5 V is a quarter of the supply, so it ran closer to the edge.
- Tubes roll off their own highs. A 12AX7 has 1.7 pF between grid and plate, but gain multiplies that (the "Miller effect"): at a gain of 53 it acts like 90 pF, and with the previous stage driving it, the top end is down 3 dB at about 36 kHz (Elliott). So more gain means less top end, unless you add feedback or use a different tube.
- Tubes ran tape machines too. The Ampex 351 (1958) used a 12AU7A tube as its ~100 kHz erase/bias oscillator. To save money, Ampex swapped the 350's efficient toroidal transformer for an air-core one, and the 351 often can't push enough bias for later, hotter tapes. The known fix swaps in a 12BH7 (Fulltrack Productions bulletin, 2021).

**Why it matters for Santoyi DAR**
- A real-sounding tube stage in the Santoyi sound card is more than a "warmth" curve. It needs gain that depends on what comes after it, distortion that grows with level, and highs that drop as the gain goes up.
- The Ampex 351 story shows that a machine and its tape go together: an oscillator built for 1958 tape struggles with later tape. That matters when building one default Santoyi tape sound (Q8): the modelled bias stage has to fit the tape it drives.
- The SF-1A's LA-2A side is all tubes (12AX7, 12BH7, 6AQ5 per research-sf-1a-compressor.md), so this lesson is groundwork for it.

**What to dig into next**
- The cathode follower and transformer output stages (how tube gear drives long cables), using the UA 610 or Telefunken V72 as the example.
- Transport mechanics: the capstan and reel servos in today's Fostex B-16 service manual (closed-loop tension control).
- Wow and flutter: what the Fostex B-16's 0.06% and the TASCAM MS-16's 0.04% figures actually measure.

Sources (opened 2026-12-04):
- Rod Elliott (ESP), "Valves (Vacuum Tubes) - Biasing and Gain": https://sound-au.com/valves/bias-gain.html
- The Valve Wizard, "The Common-Cathode, Triode Gain Stage": https://valvewizard.co.uk/gainstage.html
- Fulltrack Productions, "Ampex 351 bias upgrade" service bulletin (rev 2, Jan 12, 2021): https://www.fulltrackproductions.com/service%20bulletins/REV%202%20Ampex%20351%20bias%20upgrade.pdf

## 2026-12-05 — Lesson 4: LA-2A / optical compression (how a light bulb and a light sensor turn a voice down)

**Here's what I learned today**
- **The big idea is a little light inside a can.** The LA-2A's heart is the T4 cell: an electroluminescent (EL) panel, basically a night-light, sealed next to cadmium-sulfide photocells. The louder the signal, the brighter the panel glows. A photocell's resistance drops as the light gets brighter. In the LA-2A, that photocell is the bottom half of a voltage divider in the audio path, so lower resistance means less signal gets through. A loud note literally dims itself. It can never go fully silent, because the cell's resistance never reaches zero (UA LA-2A manual, Theory of Operation).
- **It's a feedback compressor.** The signal that drives the light is taken *after* the gain reduction, so the box is always reacting to what it already turned down. The path: the Peak Reduction knob sets how hard the side-chain is driven (it's a fixed threshold, but side-chain gain moves where it kicks in). Then a 12AX7 tube boosts it, an optional pre-emphasis filter follows (a broadcast leftover, usually set flat for music), and a 6AQ5 tube drives the EL panel. The output stage is a 12AX7 voltage amp, then a 12BH7 cathode follower, then an output transformer. A second, hand-matched photocell lit by the same panel drives the gain-reduction meter (UA manual).
- **Why it sounds "loving": the timing is built into the physics, not set by knobs.** The EL panel lit faster than the neon or incandescent bulbs earlier optical units used, so attack is quick (UA's history page gives about 10 ms on average). Release happens in two stages: roughly half the recovery takes 40–80 ms, and the rest can take seconds. The cell also has a *memory*: the longer and harder it was lit, the slower it lets go (UA manual; UA's history page gives about 60 ms for the first half, then 1 to 15 seconds). That's why long heavy compression leaves the meter crawling back to zero.
- **Specs as printed in UA's reproduction manual:** 40 dB of gain, up to 40 dB of reduction, response ±0.1 dB from 30 Hz to 15 kHz, under 0.35% THD at +10 dBm, 600-ohm balanced in and out, a Limit/Compress switch that changes the curve (gentler, low ratio vs. a higher ratio), and two 12AX7A, one 12BH7A and one 6AQ5.
- **The hard part is the cell.** Jim Lawrence built the idea out of his JPL optical-sensor work and his radio frustration with riding gain by hand. When UA reissued it in 1999, getting the photocell right meant going back to the original maker and its 1960s production methods. UA's DSP team says its modelling research is what finally explained how the T4 worked (UA history page).
- **How engineers model an optical compressor (engineering paper):** Eichas and Zölzer (Helmut Schmidt University) measured an LED + photoresistor optocoupler (VTL5C2), took the circuit's static curve, and extracted attack and release times. They then built a digital model that multiplies the signal by a time-varying gain, adds a filter to match the frequency response, and tunes the parameters by iterative error minimization against the real device.

**Why it matters for the Santoyi sound card**
- The compression stage on the map is the SF-1A (Luis's LA-2A-rooted design). Today's facts say what an authentic emulation has to reproduce: a feedback loop, a light-driven gain element with two-stage release and memory, a tube make-up/output chain with a transformer, and a side-chain that can be voiced. None of it is a simple attack/release knob pair. That's exactly the "less gimmick, more substance" idea: two knobs, with the depth in the physics.
- The photocell's memory is a *state* the engine has to carry from moment to moment. That makes it like tape's bias and hysteresis: the sound depends on what happened just before.

**What you could dig into next**
- The 1176 (FET, solid state), the LA-2A's sibling from the same company, for the contrast between optical and FET timing (UA's manual appendix covers both).
- Measured T4 release curves at different reduction depths, as data for a model.
- Console summing and EQ circuits (still open on the sound-card map), and the remaining core topics: transport mechanics, wow and flutter, tape saturation curves, and the head-to-output signal chain.

**Sources (opened today)**
- Universal Audio, "A History of the Teletronix LA-2A Leveling Amplifier" (updated Aug 14, 2025): https://help.uaudio.com/hc/en-us/articles/215779663-A-History-of-the-Teletronix-LA-2A-Leveling-Amplifier
- Universal Audio, Model LA-2A Leveling Amplifier manual (reproduction unit; Theory of Operation, specifications): https://cdn.shopify.com/s/files/1/0024/2352/1341/files/Universal-Audio-LA-2A-Manual.pdf?v=1651847483
- F. Eichas and U. Zölzer, "Modeling of an Optocoupler-Based Audio Dynamic Range Control Circuit" (Helmut Schmidt University): https://www.hsu-hh.de/ant/wp-content/uploads/sites/699/2017/10/Eichas-Modeling-of-an-optocoupler-based-audio-dynamic-range-control-circuit-99480W.pdf
