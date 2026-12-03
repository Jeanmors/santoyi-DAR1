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
