# RESEARCH FINDINGS — Export audio formats, and phone export to Dropbox

**Date:** 2026-12-02  
**Subject:** Best-rated File > Export audio format (container, bit depth, sample rate, dither), plus how a phone mixer at santoyi.com/DAR1 can send that export to Dropbox.  
**Product context:** Santoyi DAR (Digital Audio Reel). Desktop app is the main recording surface; the website stores and manages data; the phone/web surface is mixing and review, and can also export audio. See `notes.md` sections “UI / FEATURES REQUIREMENTS,” “CORE ARCHITECTURE REQUIREMENT,” and “RESEARCH DECISION POLICY.”

Figures and requirements below are taken only from sources opened for this research and are dated and linked. Where sources disagree, both are kept. This file is findings plus the policy-required pick (or a queued close call). It is not product advice beyond that rule.

**Decision under the research policy**

- **Export audio format — AUTO-PICK:** 24-bit linear PCM WAV (format code `0x0001`, WAVE_FORMAT_PCM) at the project’s **native sample rate**, with dither applied when reducing from 32-bit float processing to 24-bit fixed. Do not upsample or bit-pad. Additional formats to offer: a dithered 16-bit / 44.1 kHz WAV (CD and CD Baby), and a FLAC at the same bit depth and sample rate (smaller lossless upload). Optional further-processing format: 32-bit float WAV (not for stores). One-line reason is in `notes.md` Top Picks Log.
- **Phone export to Dropbox — NO AUTO-PICK:** close call between Dropbox Saver and a server-side Dropbox API upload. Queued as crossroads Q4 (ask after open Q3). Findings in §9.

---

## 1. Containers: WAV vs AIFF vs FLAC vs others

All three of WAV, AIFF, and FLAC can carry lossless PCM. They are not interchangeable at the upload counter.

### WAV (Waveform Audio File Format)

WAV is a RIFF container, originally specified by Microsoft, almost always holding uncompressed linear PCM. Apple’s current Music Audio Source Profile lists PCM in a `WAV` (`.wav`) container as an accepted uncompressed format. ([Apple Video and Audio Asset Guide](https://help.apple.com/itc/videoaudioassetguide/en.lproj/static.html), Version 5.3.19, 2026-09-08.) Pro Tools documents “WAV (Broadcast .WAV Format)” as “supported on Windows and Mac” and states that files in this format “do not have to be converted to be used in Pro Tools.” ([Avid: Bounce Options](https://apps.avid.com/ProToolsHelp/versioncurrent/enu/Content/Pro%20Tools%20Reference%20Guide/Part9_Mixing/Bounce_Options.htm).)

Spotify, if given a WAV, requires format code **`0x0001` (WAVE_FORMAT_PCM)**, not `0xFFFE` (WAVE_FORMAT_EXTENSIBLE); valid `fmt` and `data` chunks; and “only audio data after the start of the data subchunk.” ([Spotify: Audio file formats](https://support.spotify.com/us/artists/article/audio-file-formats/).) A 32-bit float WAV is typically tagged as IEEE float (`0x0003`), not PCM `0x0001`, and is rejected by several delivery pipelines (see §2).

A standard RIFF/WAV file uses 32-bit size fields, so it cannot address more than 4 GiB. The EBU’s Broadcast Wave Format (BWF) is “based on the Microsoft WAVE audio file format” and therefore inherits that limit; RF64 is the EBU extension that lifts it. ([EBU Tech 3285, BWF Version 2.0, May 2011](https://tech.ebu.ch/docs/tech/tech3285.pdf); [EBU Tech 3306, RF64](https://tech.ebu.ch/files/live/sites/tech/files/shared/tech/tech3306v1_0.pdf).) For a stereo 24-bit / 48 kHz mix this ceiling is about four hours, so it is not a practical issue for a song-length bounce. Some delivery teams ask for a “clean” WAV without Broadcast Wave metadata (one aggregator’s portal rejects extra header data). ([digi-distro / MassiveMusic Knowledge Base](https://support.digi-distro.com/kb/a36/audio-file-specifications-loudness-and-apple-digital-masters.aspx).)

### AIFF (Audio Interchange File Format)

AIFF is Apple’s older uncompressed PCM container (typically big-endian integer PCM). It is lossless in the same sense as WAV. Bandcamp accepts AIFF alongside WAV and FLAC. ([Bandcamp: How do I upload music?](https://get.bandcamp.help/en/articles/15263088-how-do-i-upload-music), updated 2026-05-26.) DistroKid lists AIFF among accepted types. ([DistroKid Help](https://support.distrokid.com/hc/en-us/articles/360013647753-What-Audio-File-Formats-Can-I-Upload).) CD Baby’s **manufacturing** help lists “AIFF, WAV, FLAC (all preferred) or MP3,” all at 44.1 kHz stereo, 16-bit for the lossless types. ([CD Baby Manufacturing](https://support.duplication.cdbaby.com/hc/en-us/articles/206170577-What-file-format-should-I-use-when-I-upload-my-songs).)

AIFF is **missing** from several current store-facing delivery lists:

- Apple’s Music Audio Source Profile accepted uncompressed formats are PCM in **WAV**, ALAC in M4A/CAF, and **FLAC**. AIFF is not listed; “All other audio formats will be rejected.” ([Apple Video and Audio Asset Guide](https://help.apple.com/itc/videoaudioassetguide/en.lproj/static.html), 5.3.19.)
- CD Baby’s current **distribution** upload page accepts only “WAV or FLAC.” ([CD Baby: How do I upload my audio?](https://support.cdbaby.com/hc/en-us/articles/204498645-How-do-I-upload-my-audio), updated 2026-12-02.)
- TuneCore’s upload help recommends and accepts **WAV** only in the published spec. ([TuneCore: Uploading Audio Files](https://support.tunecore.com/hc/en-us/articles/115006499327-Uploading-Audio-Files).)

Windows Media Player 12 does play AIFF (`.aif`, `.aifc`, `.aiff`). ([Microsoft Support: File types supported by Windows Media Player](https://support.microsoft.com/en-us/windows/apps/windowsmediaplayer/file-types-supported-by-windows-media-player).) macOS Core Audio has first-class AIFF support (documented back to OS X 10.5). ([Apple: Supported Audio File and Data Formats in OS X](https://developer.apple.com/library/archive/documentation/MusicAudio/Conceptual/CoreAudioOverview/SupportedAudioFormatsMacOSX/SupportedAudioFormatsMacOSX.html).)

### FLAC (Free Lossless Audio Codec)

Xiph.Org describes FLAC as “an audio format similar to MP3, but lossless, meaning that audio is compressed in FLAC without any loss in quality,” and “the fastest and most widely supported lossless audio codec” that is also non-proprietary and unencumbered by patents. ([xiph.org/flac](https://xiph.org/flac/).) Bandcamp tells artists FLAC “sounds exactly the same as WAV and AIFF but creates files that are about half the size and therefore take half the time to upload.” ([Bandcamp: How and why should I upload lossless files?](https://get.bandcamp.help/en/articles/15263231-how-and-why-should-i-upload-lossless-files), 2026-05-26.)

Spotify: “We strongly prefer the Free Lossless Audio Codec (FLAC) for audio delivery. WAV is also accepted if it meets the same technical requirements.” If you deliver WAV, “we losslessly convert them to FLAC before playback.” ([Spotify: Audio file formats](https://support.spotify.com/us/artists/article/audio-file-formats/); [Spotify: Lossless audio](https://support.spotify.com/us/artists/article/lossless-audio/).)

DistroKid accepts FLAC, recommends lossless WAV or FLAC, caps uploads at **1 GB**, and says: “If you have a track that’s larger than that, consider converting it to FLAC… FLAC is a beautiful, lossless format (same audio quality as WAV), but the files are relatively small.” ([DistroKid Help](https://support.distrokid.com/hc/en-us/articles/360013647753-What-Audio-File-Formats-Can-I-Upload).)

Apple accepts FLAC as a source container for Music Audio and, in best practices for Apple Digital Masters, notes “ALAC or FLAC lossless compression is acceptable.” The stated deliverable for the program is still “the original 24 bit PCM file.” ([Apple Video and Audio Asset Guide](https://help.apple.com/itc/videoaudioassetguide/en.lproj/static.html); [Apple Digital Masters PDF, April 2021](https://www.apple.com/apple-music/apple-digital-masters/docs/apple-digital-masters.pdf).)

Apple’s Music app on Mac documents conversion **to** AAC, and names uncompressed song formats as “AIFF or WAV”; the official “Convert music file formats” page does not name FLAC as a Music-app encoder. ([Apple Support: Convert music file formats in Music on Mac](https://support.apple.com/guide/music/convert-music-file-formats-musfb0cea9fa/mac).) Windows Media Player 12 lists `.flac`. ([Microsoft Support](https://support.microsoft.com/en-us/windows/apps/windowsmediaplayer/file-types-supported-by-windows-media-player).)

### Other formats (not suitable as the default lossless export)

- **MP3, AAC/M4A, WMA, Ogg:** lossy. DistroKid will accept several of these, but every source that discusses quality tells artists to start from a lossless original. Bandcamp: “Do not upsample from MP3s.” Apple: do not bit-pad or upsample a 16-bit file. Spotify: deliver the native master, don’t reduce quality first.
- **ALAC (Apple Lossless):** accepted by Apple (M4A/CAF) and, up to 48 kHz, by Bandcamp. It is Apple-specific compared with WAV/FLAC.
- **CAF:** an Apple container used in Apple’s own encoding tools; the ADM deliverable is the original 24-bit PCM file, not the intermediate CAF. ([Apple Digital Masters PDF](https://www.apple.com/apple-music/apple-digital-masters/docs/apple-digital-masters.pdf).)

**Container finding:** WAV is the only lossless container that appears on every store and distributor list opened for this research (Apple, Spotify, DistroKid, TuneCore, CD Baby distribution, Bandcamp, Pro Tools). AIFF is equally lossless but is absent from Apple’s current music source list, CD Baby distribution, and TuneCore. FLAC is equally lossless, often smaller, and is Spotify’s stated preference, but is a compressed codec rather than the “plain PCM file” mastering houses and Apple’s ADM brief treat as the deliverable, and it is not TuneCore’s published upload format.

---

## 2. Bit depth: 16, 24, and 32-bit float

Approximate dynamic range of a fixed-point word is about 6 dB per bit (16-bit ≈ 96 dB; 24-bit ≈ 144 dB). 32-bit float uses an 8-bit exponent and a 24-bit mantissa, and is used inside DAWs so that processing and gain changes do not clip or lose low-level detail as readily.

### 24-bit fixed PCM — the delivery standard

- **Apple Digital Masters:** “Audio must be delivered at 24-bit resolution in an approved format.” Best practices: “use only 24-bit sources and send us the highest-resolution master file possible, appropriate to the medium and the project. Don’t upsample… Similarly, don’t ‘bit-pad’ or recapture 16-bit files in 24-bit.” The droplet note: “The deliverable for Apple Digital Masters is the original 24 bit PCM file.” ([Apple Video and Audio Asset Guide](https://help.apple.com/itc/videoaudioassetguide/en.lproj/static.html); [Apple Digital Masters PDF, April 2021](https://www.apple.com/apple-music/apple-digital-masters/docs/apple-digital-masters.pdf).) Ordinary (non-ADM) Apple music audio also accepts 16-bit or 24-bit.
- **Spotify:** “24-bit if this is the native master; 16-bit only if no higher bit depth master exists.” “Don’t create a 16-bit version from a 24-bit master for delivery.” Tracks delivered above 24-bit “will be reduced internally to a maximum of 44.1 kHz / 24-bit FLAC.” ([Spotify: Audio file formats](https://support.spotify.com/us/artists/article/audio-file-formats/).)
- **Hugh Robjohns, *Sound on Sound* Technical Editor (December 2016):** 32-bit float formats “aren't intended, appropriate or efficient for use as a delivery medium.” “If you’re sending straightforward stereo mixes to the mastering house they will be expecting standard 24-bit WAV files.” Bounce “mixes out for auditioning or for sending to a mastering house as fixed-point 24-bit WAV files — simply because you can guarantee they will always work with all standard external audio-file players, DAWs, and mastering systems.” Leave a few decibels of headroom (he suggests 3–6 dB); don’t normalize to 0 dBFS. ([SOS: Should I bounce to 32-bit floating point or 24-bit fixed point audio files?](https://www.soundonsound.com/sound-advice/q-32-bit-floating-point-or-24-bit-fixed-point-audio-files).)
- **Bandcamp:** accepts 16-bit and 24-bit; “32-bit files are not supported at this time.” ([Bandcamp: Can I upload higher resolution audio?](https://get.bandcamp.help/en/articles/15263308-can-i-upload-higher-resolution-audio), 2026-06-05.)
- **FUGA** (a major label distributor): “Floating-point WAV files (only fixed-point WAV files are accepted).” ([FUGA Knowledge Base](https://support.fuga.com/hc/en-us/articles/39292365789460-Audio-File-Requirements-for-Your-Product), updated 2025-08-01.)
- One aggregator explicitly: “32-bit files (fixed or floating point) are not accepted. We recommend 24-bit.” ([digi-distro](https://support.digi-distro.com/kb/a36/audio-file-specifications-loudness-and-apple-digital-masters.aspx).)

### 16-bit fixed — still required in some places

16-bit / 44.1 kHz is “Red Book” CD audio. Apple’s ADM brief reminds readers that the CD standard is 16-bit / 44.1 kHz. ([Apple Digital Masters PDF](https://www.apple.com/apple-music/apple-digital-masters/docs/apple-digital-masters.pdf).)

**CD Baby distribution** currently requires stereo WAV or FLAC at **44.1 kHz, 16-bit**. Their troubleshooting page calls a “24-bit / 2,304 Kbps at 48.000 kHz” file a mismatch that “needs to be converted down to 16-bit / 1,411 Kbps at 44.100 kHz.” ([CD Baby: How do I upload my audio?](https://support.cdbaby.com/hc/en-us/articles/204498645-How-do-I-upload-my-audio), 2026-12-02.) CD Baby’s 2026 distribution playbook: “Submit your music in the following format: 16-BIT WAV OR FLAC, 44.1KHZ SAMPLE RATE STEREO.” ([The CD Baby Music Distribution Playbook 2026](https://cdbaby.com/wp-content/uploads/2026/01/The-CD-Baby-Music-Distribution-Playbook-2026.pdf).)

CD Baby **manufacturing** will allow a 24-bit upload but “24-bit files are converted down to 16-bit when we make a DDP for manufacturing… if the files are ‘dithered’ properly down to 16-bit they should sound fine… an Audio CD is only capable of reproducing 16 bit Audio.” ([CD Baby Manufacturing](https://support.duplication.cdbaby.com/hc/en-us/articles/206170577-What-file-format-should-I-use-when-I-upload-my-songs).)

DistroKid: “If you’re sending a WAV, 16-bit, 44.1 kHz WAV is typical, but pretty much any specification works.” ([DistroKid Help](https://support.distrokid.com/hc/en-us/articles/360013647753-What-Audio-File-Formats-Can-I-Upload).)

### 32-bit float — internal / further processing, not delivery

Bob Katz (Digital Domain) has told engineers to work in 32-bit float and, in one 2017 letter, to “Send the 3248 file to the mastering studio. All further wordlength or sample rate reductions… should be made directly from that 3248 final mix.” ([Digido: Choosing the Proper Recording Resolution](https://www.digido.com/ufaqs/choosing-the-proper-recording-resolution/), 2017-03-30.) That is a **mix-to-mastering** recommendation, not a store-delivery recommendation. The same letter says to reduce to fixed 24- or 16-bit only at the final wordlength reduction, with dither.

Robjohns (SOS, 2016) is explicit that 32-bit float is for “the internal signal processing of a DAW during mixing,” that Serato and “any other conventional playout system” often cannot load it, and that “there are many different and incompatible 32-bit floating-point formats employed by different DAWs.”

**Bit-depth finding:** 24-bit fixed PCM is the agreed delivery wordlength for a finished stereo export. 16-bit / 44.1 kHz remains mandatory for CD Baby distribution and for CD manufacturing. 32-bit float is valued for in-the-box work and, by some mastering engineers, as a mix handoff — and is rejected by Apple-style ADM delivery, Spotify’s “maximum 24-bit” processing, Bandcamp, and FUGA.

---

## 3. Sample rate: 44.1, 48, 88.2, 96, 192 kHz

(Luis said “44,000”; the standard rate is **44,100 Hz / 44.1 kHz**.)

### What the stores and distributors publish

| Destination | Published sample rates | “Don’t convert it yourself” notes |
|---|---|---|
| Apple Music / ADM | 44.1, 48, 88.2, 96, 176.4, 192 kHz. ADM requires 24-bit at one of those rates. **Hi-Res Lossless** badge requires 24-bit at **88.2, 96, 176.4, or 192 kHz** (44.1 and 48 “don’t qualify as Hi-Res Lossless”). | “Native resolution of project should be used — do not down-sample.” “Don’t upsample files to a higher resolution than their original format. Upsampling won’t recover or add information.” ([Apple Asset Guide](https://help.apple.com/itc/videoaudioassetguide/en.lproj/static.html); [Apple Digital Masters PDF](https://www.apple.com/apple-music/apple-digital-masters/docs/apple-digital-masters.pdf).) |
| Spotify | 44.1 kHz or higher. | “Don’t downsample, reduce bit depth, or apply any processing that changes quality before delivery. We handle all format conversions.” “If the track was mastered in sample rates higher than 44.1 kHz don't apply downsampling.” ([Spotify](https://support.spotify.com/us/artists/article/audio-file-formats/).) |
| DistroKid | “16-bit, 44.1 kHz WAV is typical, but pretty much any specification works.” 1 GB cap. | — |
| TuneCore | **Recommends 24-bit / 192 kHz WAV**; also accepts 16-bit / 44.1 kHz WAV. | The same help article walks users through converting *in iTunes* to 192 kHz / 24-bit. That is an upsample if the project was not already 192 kHz, which conflicts with Apple’s and Spotify’s “do not upsample” rule. ([TuneCore](https://support.tunecore.com/hc/en-us/articles/115006499327-Uploading-Audio-Files).) |
| CD Baby distribution | **44.1 kHz only** (with 16-bit). | A 48 kHz file is a stated mismatch. |
| Bandcamp | At least 44.1 kHz; high-res allowed. ALAC capped at 48 kHz. | “Do not upsample from MP3s.” Leave at least 0.5 dB headroom on higher sample rates “to avoid clipping during transcoding.” |

### What engineers say about high rates

- **Dan Lavry** (Lavry Engineering, converter designer), *The Optimal Sample Rate for Quality Audio* (2012): “high quality audio converters operating at sample rates no higher than 96 KHz offer results that are very close to the desired theoretical limits.” Operating *above* the optimal rate “compromises the accuracy of audio.” He argues 60 kHz would be closer to ideal; “given the existing standards, **88.2 KHz and 96 KHz are closest to the optimal sample rate**.” At 44.1 kHz, combined anti-alias filters can pull down the top of the audible band; at ~60–96 kHz that problem recedes. 192 kHz is on the wrong side of his “hill.” ([Lavry white paper](https://lavryengineering.com/pdfs/lavry-white-paper-the_optimal_sample_rate_for_quality_audio.pdf).)
- **Hugh Robjohns, SOS (April 2014):** “I don't hear any benefit [to 192 kHz], and there are good engineering arguments why such rates are actually detrimental.” “Forget 192kHz altogether unless you need to do specialist sound-design work.” 96 kHz “can prove useful” (anti-alias filter artifacts when close-miking bright sources; some plugins upsample internally; slightly lower latency). “For normal applications… the 44.1kHz sample rate is entirely fit for purpose — as is 48kHz, for working with video.” If you do record at 96 kHz, you “don’t need to stick with that sample rate for mixing,” but SRC quality varies (he points to [src.infinitewave.ca](http://src.infinitewave.ca)). ([SOS: Should I use high sample rates?](https://www.soundonsound.com/sound-advice/q-should-use-high-sample-rates).)
- **Bob Katz (2017):** recommends a *minimum source* rate of **48 kHz** in 32-bit float, and to “experiment with the higher sample rates” because some processes produce lower distortion there. He treats 48 kHz as “a good and practical sample rate.” Sample-rate conversion and dither are different operations: convert rate in float first, then dither to a fixed wordlength. ([Digido](https://www.digido.com/ufaqs/choosing-the-proper-recording-resolution/).)
- **Apple:** “The highest frequency audible to humans is around 20kHz; therefore a sampling rate of over 40kHz is required… Compact discs’ 44.1kHz rate is adequate for this need. Even so, many experts feel that using higher sample rates during production provides better-quality audio…” They still ask for the **highest native** rate, not an upsampled one. ([Apple Digital Masters PDF](https://www.apple.com/apple-music/apple-digital-masters/docs/apple-digital-masters.pdf).)

**Sample-rate finding:** The widely agreed export rule is **keep the project’s native rate; do not upsample** (Apple, Spotify, ADM best practices, Bandcamp, Katz, Lavry). 44.1 kHz and 48 kHz are both fully acceptable for music delivery. 88.2 / 96 kHz is the practical “high-res” band (Apple Hi-Res Lossless starts at 88.2 kHz; Lavry’s optimum sits there). 192 kHz is recommended by TuneCore’s help page and discouraged as a *working or upsampled* rate by Lavry and Robjohns. Because the correct export rate is “whatever the project already is,” this research does not pick 44.1 versus 48 versus 96 as a forced export conversion.

---

## 4. Dither, when reducing bit depth

Dither is low-level noise added when shortening the wordlength (for example 32-bit float → 24-bit, or 24-bit → 16-bit) so that quantization error becomes uncorrelated noise instead of harmonic distortion. Truncation without dither can produce that distortion. Apple’s ADM brief: “Dithering (or adding dither) is a technique used when reducing a file’s bit depth… The distortion is reduced at the cost of added noise. (Another bit depth reduction option is called ‘truncating,’ where the additional bits are simply removed. This can cause quantization distortion.)” Apple’s own AAC path converts through a 32-bit float intermediate “eliminating the need for adding dither” *inside Apple’s encoder* — that does not mean a 24-bit master should be truncated. ([Apple Digital Masters PDF](https://www.apple.com/apple-music/apple-digital-masters/docs/apple-digital-masters.pdf).)

**Bob Katz (Digido):**

- Wordlength grows with any multiplication (EQ, gain, SRC). SRC output is typically 32- or 64-bit float. “If possible, leave it at 32 bit float till you are done with ALL the operations… until the final wordlength reduction.”
- “Dither should be the last stage, even after SRC.”
- Truncation to 24-bit is “audiophile-level audible,” typically a slight loss of depth or soundstage; distortion is cumulative. Properly dithered 24-bit as an intermediate (then dithering that to 16-bit) is “not sonically costly… dither noise at -141 dBFS is inconsequential.”
- “Dithering always sounds better than truncation without dither.” Avoid *cumulative* (many repeated) dithers; “redithering to 24- or 16-bit is the one-time, final process in your project.” ([Digido: Dither and Sample Rate Conversion](https://www.digido.com/ufaqs/dither-and-sample-rate-conversion/), 2024-09-05; [Digido: Dither](https://www.digido.com/portfolio-item/dither/), 2017-04-06.)

**Ian Shepherd** (mastering engineer, Production Advice, 2012): “Always use dither when saving out to 16 or 24-bit files.” “The only time you don’t need it is if you’re saving at 32-bit floating point.” He agrees you should only apply it once *inside a single DAW pass* (on the main output, not on every channel), but you do need it each time you write a 16- or 24-bit file. Paul Frindle (SSL / Sony Oxford) is quoted there: “Triangular dither is just fine — it’s enough to remove ALL distortion.” (Triangular / TPDF dither is the common default.) Noise-shaped dithers trade peak energy for less audible noise; Frindle called more complex shapes “a waste of time.” ([Production Advice: When should you use dither?](https://productionadvice.co.uk/when-to-dither/).)

**Finding:** When the export wordlength is 16- or 24-bit fixed, apply dither once as the last step (after any sample-rate conversion). TPDF / triangular dither is the type Frindle and many DAW defaults use. Do not dither when writing 32-bit float. Do not skip dither on a 24-bit bounce “because 24-bit is enough.”

---

## 5. Distributor and store requirements (opened 2026-12-02)

| Destination | Container | Bit depth | Sample rate | Notes |
|---|---|---|---|---|
| Apple Music (general) | WAV, ALAC, FLAC | 16 or 24 | 44.1–192 (listed set) | No AIFF. Stereo required if it exists. |
| Apple Digital Masters | 24-bit PCM (WAV; ALAC/FLAC acceptable) | **24** | Native; listed set | No upsample, no bit-pad. Hi-Res Lossless: 24-bit at ≥88.2 kHz. |
| Spotify | **FLAC preferred**; WAV accepted as PCM `0x0001` | 24 if native; 16 only if that’s the master | ≥44.1 kHz, keep native | Don’t downsample or make a 16-bit copy of a 24-bit master. Max internal lossless: 44.1 kHz / 24-bit FLAC. |
| DistroKid | WAV, FLAC, AIFF, M4A, MP3, WMA (lossless recommended) | 16/44.1 “typical”; most specs accepted | most specs | 1 GB cap; use FLAC if WAV is larger. Track < 5 hours. |
| TuneCore | WAV | Recommends 24; accepts 16 | Recommends **192 kHz**; accepts 44.1 | Conflicts with “don’t upsample.” Avoid embedded metadata. |
| CD Baby distribution | WAV or FLAC | **16-bit** | **44.1 kHz**, stereo | 24/48 will not upload as-is. |
| CD Baby manufacturing | AIFF, WAV, FLAC preferred; MP3 accepted | 16-bit (24 converted down, dither) | 44.1 kHz stereo | CD is 16/44.1. |
| Bandcamp | WAV, AIFF, or FLAC (lossless required) | 16 or 24; **no 32-bit** | ≥44.1 kHz | Don’t upsample from MP3. 0.5 dB headroom on high rates. |

---

## 6. Mastering engineers and tape-savvy / Albini-style practice

- **Finished stereo delivery:** 24-bit WAV at native rate is what Robjohns says mastering houses and playout systems expect. Apple’s ADM deliverable is “the original 24 bit PCM file.”
- **Mix handoff to a mastering engineer:** Katz has asked for 32-bit float at 48 kHz (or higher) so that *the mastering house* does SRC and the final dither. Robjohns still prefers a 24-bit WAV for a straightforward stereo mix, and warns that 32-bit float formats are not all compatible. Both agree: do not upsample, leave headroom, dither when you do reduce wordlength.
- **Steve Albini / Electrical Audio:** Albini recorded to analog tape and argued for archival permanence: “Analog masters are good for 100 years or so… digital masters are beholden to a bunch of proprietary software and hardware.” ([Chicago Sun-Times, 2021-09-05](https://chicago.suntimes.com/columnists/2021/9/5/22627932/steve-albini-recording-engineer-electrical-audio-studio-music-digital-analog-avondale-steinberg).) Electrical Audio’s public transfer page does **not** publish a house WAV bit-depth or sample-rate for analog-tape transfers. It does list the *native* rates of the digital tape formats they transfer: DTRS 16- or 24-bit at 44.1 or 48 kHz; ADAT 16- or 20-bit at 44.1 or 48 kHz; DAT 16-bit at 44.1 or 48 kHz. ([Electrical Audio: EA Tape Transfers](https://www.electricalaudio.com/transfers).) There is therefore no Albini “house WAV spec” to copy. The documented posture is: durable, non-proprietary, at the rate the source actually had — not an inflated 192 kHz file.

---

## 7. Compatibility on macOS and Windows

- **WAV:** Core Audio on macOS supports WAV linear PCM including 16-, 24-, and 32-bit integer and 32/64-bit float (little-endian). ([Apple Core Audio formats, OS X 10.5 appendix](https://developer.apple.com/library/archive/documentation/MusicAudio/Conceptual/CoreAudioOverview/SupportedAudioFormatsMacOSX/SupportedAudioFormatsMacOSX.html).) Windows Media Player lists “Audio for Windows (.wav).” Pro Tools treats Broadcast WAV as native on both platforms. This is the only container that is first-class on both operating systems *and* on every delivery list in §5.
- **AIFF:** Native on macOS; listed in Windows Media Player 12. Weaker at the distributor/store counter (§1).
- **FLAC:** Listed in Windows Media Player 12. Official Apple Music-app conversion docs name AIFF and WAV as the uncompressed targets, not FLAC. Apple *does* accept FLAC as a delivery ingest format.
- **32-bit float WAV:** technically representable in both Core Audio and Windows WAV (IEEE float), but widely rejected by stores, some DJ apps, and some upload pipelines (§2).

---

## 8. Policy pick: default export, plus additional formats

Under the decision rule (auto-pick only if the most commonly praised option is also clearly the best):

**Default File > Export audio:** **24-bit linear PCM WAV**, format code `WAVE_FORMAT_PCM` (`0x0001`), **at the project’s native sample rate**, stereo for a stereo mix. Apply **dither** (TPDF/triangular is the type cited as sufficient) as the last step when coming down from 32-bit float (or from any longer word) to 24-bit. Do not upsample. Do not bit-pad a 16-bit source into 24-bit.

This is the format Apple Digital Masters calls the deliverable, the format SOS says mastering houses expect, the format DistroKid / TuneCore / Bandcamp / CD Baby manufacturing all accept in some form, and the only container that also satisfies Spotify’s WAV rules if the user doesn’t choose FLAC. It is also the most compatible choice on macOS and Windows.

**Additional formats** (the brief allows a default plus extras; several destinations need them):

1. **16-bit / 44.1 kHz WAV, dithered once as the last step** — required as-is by CD Baby distribution and by Compact Disc / DDP manufacturing.
2. **FLAC at the same bit depth and sample rate as the default** — same audio as the WAV, typically smaller (Bandcamp: “about half the size”); Spotify’s stated preference; DistroKid’s suggestion when a WAV would exceed 1 GB.
3. **Optional 32-bit float WAV** — only as a “for further mixing / a mastering engineer who asked for float,” not as a store file (Bandcamp, FUGA, and several aggregators reject 32-bit; Spotify will reduce anything above 24-bit).

Headroom notes gathered along the way (not format picks): Robjohns 3–6 dB below 0 dBFS for a mix heading to mastering; Bandcamp ≥0.5 dB on high sample rates; Apple asks that ADM encodes be auditioned so the AAC path does not clip (inter-sample / true-peak awareness).

A 192 kHz default was **not** picked: TuneCore recommends it, but Apple, Spotify, Lavry, and Robjohns all treat upsampling — or routinely working at 192 kHz — as equal or worse, not better.

---

## 9. Phone export to Dropbox (separate topic)

**Context (Luis, 2026-12-02):** users can mix the cloud copy on a phone through the website and **export audio from the phone**. Linking that export to **Dropbox** is an option to research. Projects already live in two places (local drive and the website/cloud), so a phone export does not have to *build* the WAV inside the phone’s browser; the mix can be rendered from the cloud copy on santoyi.com.

### 9.1 How big a WAV is, versus a phone browser

Uncompressed stereo PCM size is essentially:

`sample rate × (bit depth / 8) × 2 channels × seconds`  (plus a ~44-byte WAV header, negligible here).

| Format (stereo) | Per minute | 4-minute song | 6-minute song | 10-minute song |
|---|---:|---:|---:|---:|
| 16-bit / 44.1 kHz | 10.58 MB | 42.3 MB | 63.5 MB | 105.8 MB |
| **24-bit / 44.1 kHz** (default) | **15.88 MB** | **63.5 MB** | **95.3 MB** | **158.8 MB** |
| **24-bit / 48 kHz** (default if that’s the project rate) | **17.28 MB** | **69.1 MB** | **103.7 MB** | **172.8 MB** |
| 24-bit / 96 kHz | 34.56 MB | 138.2 MB | 207.4 MB | 345.6 MB |
| 24-bit / 192 kHz | 69.12 MB | 276.5 MB | 414.7 MB | 691.2 MB |

(MB = 1,000,000 bytes. Computed from the PCM formula above.)

There is **no official Apple-published “Safari will download at most N megabytes” figure** found in this research. Third-party measurements and engineering reports:

- **MEGA’s help centre** (updated 2026-09-28) states their own observed mobile-browser limits for encrypted downloads: “Safari on iOS uses RAM and has a limit of approximately **100 MB**.” “Chrome on Android… can write data directly to your device storage (provided you have sufficient free space)” via the File System Access API. “Both Chrome and Firefox on iOS are highly limited, and can only download files up to **1 MB** (because these browsers run as apps in Apple’s sandbox).” MEGA recommends leaving the mobile browser in the foreground until a download finishes. ([MEGA: What are the file size limitations when downloading using my browser?](https://help.mega.io/files-folders/transfers/browser-download-limitations).) These are MEGA’s figures, not Apple’s or Google’s.
- **WebKit / iOS memory:** building a large `Blob` in RAM and then triggering a download can pressure the tab until iOS kills it. A Navidrome maintainer, discussing iOS PWA downloads, noted that a base64 `data:` URL “would load a complete base64 encoded version of the file in memory” and could “completely freeze the PWA (or even the phone)”; they cited that Safari does not disk-back large Blobs. Fixed in ordinary Safari downloads on iOS 16 for their case; the memory concern for *in-page generated* files remains. ([navidrome#1264](https://github.com/navidrome/navidrome/issues/1264).)

Under MEGA’s ~100 MB Safari-iOS observation, a default **24-bit / 44.1 or 48 kHz** stereo export of a typical 3–5 minute song (about 48–86 MB) may fit; a 6-minute 24/48 file (~104 MB), a long jam, or anything at 96 kHz / 192 kHz is in the danger zone if the phone browser is asked to hold the whole WAV in memory. FLAC, at “about half the size” (Bandcamp), would ease that, but the safer pattern for Dropbox is: **don’t put the file through the phone at all**.

### 9.2 Dropbox Chooser (drop-in) — the wrong direction for export

The **Chooser** is “the fastest way to get files **from** Dropbox into your web app.” It opens a Dropbox file picker and returns a link. It is an import/open tool, not a save/export tool. It uses the same `dropins.js` script and a developer app key; it opens in a pop-up and should be called from a click. Browser support is not listed as a table; Dropbox says to call `Dropbox.isBrowserSupported()`. ([Dropbox: Chooser](https://docs.dropboxapi.com/dropbox-api/docs/pre-built-components/chooser); [Overview](https://docs.dropboxapi.com/dropbox-api/docs/pre-built-components/overview).) Official docs still describe Chooser as available for “web, Android, or iOS app”; a third-party history notes that the **native** iOS and Android Chooser SDKs were later deprecated, leaving the web component. ([Dropbox Watchdog](https://dropboxwatchdog.com/issues/drop-ins-chooser-saver-platform-decline) — not an official Dropbox page.)

Chooser does not put an exported mix *into* the user’s Dropbox. It is not a candidate for this feature, except if a later “open a file from Dropbox” path is added.

### 9.3 Dropbox Saver (drop-in) — official “easiest” save-to-Dropbox

Dropbox’s own words: “The Saver is the easiest way to add files to your users’ Dropboxes. With two clicks, a user can download files of **any size** into their Dropbox… The Saver is a Drop-in component that works on **web and mobile web**—all with just a few lines of code.” No production approval is required. ([Dropbox: Saver](https://docs.dropboxapi.com/dropbox-api/docs/pre-built-components/saver).)

**How it works:** the site does not upload the bytes through the phone. The page gives Dropbox a **URL**. “Dropbox will connect to the supplied URL directly to retrieve the data, without sending the data through the user’s browser.” The transfer **must complete within 15 minutes**, or it times out. If the destination name exists, Dropbox renames (`myfile (1).txt`). Up to 100 files per call. A `success` callback fires when files have been added on Dropbox’s side (they “may not have synced to the user’s devices yet”). An `error` callback covers missing files, Dropbox errors, and over-quota. Optional `contentHash` can validate the copy.

**Requirements:** a Dropbox app key; the site’s domain registered; HTTPS URL that Dropbox’s servers can fetch (so the export must already live on, or be rendered to, santoyi.com — which matches the cloud-copy architecture). The Saver opens in a **pop-up**, so it must be called from a tap/click or the browser will block it. `Dropbox.isBrowserSupported()` should be checked; unsupported browsers get a grayed-out button. Dropbox does not publish the supported-browser list in this document.

**Mobile browser history:** a developer reported the Saver “doesn’t work on iOS chrome.” A Dropbox staff reply (Greg-DB) confirmed at the time that Saver “isn’t supported in Chrome for iOS,” suggested the API as the alternative, and later updated the same thread: **“the Dropbox Saver should now work in Chrome on iOS.”** ([Dropbox Community thread](https://community.dropbox.com/en/discussion/365157/easiest-way-to-allow-users-to-download-single-file-from-any-mobile-web-browser).) Official docs still say only “web and mobile web” plus `isBrowserSupported()`.

**Praise / limits:** officially promoted as the easiest path; file never enters phone RAM; “any size,” but bounded by the **15-minute fetch**. A 10-minute 24/96 stereo WAV is ~346 MB; a 10-minute 24/192 file is ~691 MB — usually fine on a decent connection in 15 minutes, but a slow mobile uplink *from the Santoyi server to Dropbox* (not the phone) could theoretically time out on very large or hi-res files. Popup blockers and incomplete browser support are the other documented risks. The web Saver is still in current official docs (fetched 2026-12-02); this research did not find an official deprecation notice for the web Saver (only third-party commentary that Drop-ins have had little recent investment, and that *native* mobile Choosers were deprecated).

### 9.4 Dropbox API upload from the Santoyi server

This is the full API, not a drop-in. The user authorizes the Santoyi app once with **OAuth 2.0** (authorization code + PKCE for public clients; `token_access_type=offline` and a refresh token if the connection should last). Scope: `files.content.write`. The **server** then writes the already-rendered export into the user’s Dropbox. The phone only starts the action; the WAV does not travel through the phone browser.

**Two upload styles:**

- **`POST https://content.dropboxapi.com/2/files/upload`** — “Do not use this to upload a file larger than **150 MiB**.” ([Dropbox: Upload](https://docs.dropboxapi.com/dropbox-api/api-reference/user-endpoints/files/upload); [Performance](https://docs.dropboxapi.com/dropbox-api/docs/performance).) 150 MiB is 157,286,400 bytes. A 10-minute 24-bit / 44.1 kHz stereo WAV is ~158.8 MB (decimal), which is essentially at or over that cap; 24/48 at 10 minutes is 172.8 MB, over the cap. Short songs at 24/44.1 or 24/48 fit; long or hi-res files often do not.
- **Upload sessions** (`/2/files/upload_session/start`, `append` / `append_v2`, `finish`) — for files over 150 MiB. “A single request should not upload more than 150 MiB.” Maximum file size through a session is 2^41 − 2^22 bytes (about 2 TB). A session is valid up to **7 days**. Chunks in multiples of 4 MB are suggested. ([Upload Session Start](https://docs.dropboxapi.com/dropbox-api/api-reference/user-endpoints/files/upload-session-start); [Performance](https://docs.dropboxapi.com/dropbox-api/docs/performance).)

**`/2/files/save_url`:** Dropbox’s servers fetch a URL into the user’s Dropbox, same idea as Saver but via the API (user must already have authorized the app). Official docs: the transfer **must complete within 15 minutes** or the job fails. ([Save Url](https://docs.dropboxapi.com/dropbox-api/api-reference/user-endpoints/files/save-url).) This has the same timeout as Saver; for large files, `upload_session` from the Santoyi server is the path without that 15-minute fetch clock.

**Praise / limits:** this is the officially documented path for production apps that need reliability and large files. It works on any phone browser that can complete an OAuth consent screen (no Saver pop-up, no `isBrowserSupported` gap). It needs more engineering: app registration, token storage, refresh, and error handling (quota, revoke, 429). The user grants Santoyi ongoing permission to write to their Dropbox, which is a heavier first-time step than Saver’s two-click sign-in.

### 9.5 Phone share sheet — Web Share API

`navigator.share()` opens the **OS share sheet** (the same sheet native apps use). It requires HTTPS and a user tap. On a phone the targets can include Files, Mail, Messages, AirDrop (iOS), and any installed app that declares itself a share target — **including the Dropbox app, if it is installed**. It is not a Dropbox-specific integration; the user chooses the destination. ([MDN: Navigator.share()](https://developer.mozilla.org/en-US/docs/Web/API/Navigator/share); [web.dev: Web Share](https://web.dev/articles/web-share).)

**File sharing:** pass a `File` (for example a WAV Blob). Always test `navigator.canShare({ files })` first. MDN’s “usually shareable” list includes **`.wav` — `audio/wav`** and **`.flac` — `audio/flac`**. ([MDN: Shareable file types](https://developer.mozilla.org/en-US/docs/Web/API/Navigator/share).)

**Browser support for sharing files** (Can I Use / MDN, checked 2026-12-02):

- **Safari on iOS:** file shares supported from **iOS Safari 14** onward.
- **Chrome for Android:** file shares supported from **Chrome 89** onward (current Chrome for Android: supported).
- **Desktop Chrome:** files from Chrome 89.
- Not a Baseline feature; some desktop browsers still lack it. ([Can I Use: canShare data.files](https://caniuse.com/mdn-api_navigator_canshare_data_files_parameter).)

**Limits:** the file has to exist as a `File`/`Blob` in the page (or be fetched into one) before the sheet opens, so **the phone-memory problem in §9.1 applies**. Sharing a URL instead of a file would hand the destination a *link*, not necessarily store the audio file in Dropbox. Dropbox appears in the sheet only if the user has the Dropbox app and that app accepts audio files. The promise can reject with `AbortError` if the user cancels, and with `DataError` if the target fails.

**Praise / role:** this is the standard, well-documented way for a website to use the phone’s own Share button. It is praised as the native-feeling path, and it covers more than Dropbox (save to Files, send to Mail, AirDrop to a laptop). It is not, by itself, a reliable “always lands in Dropbox” button, and it is a poor vehicle for large WAVs on iOS Safari if the file is materialized in the tab.

### 9.6 Side-by-side, and why this is a close call

| Path | What the user does | Does the WAV go through the phone? | iOS Safari | Android Chrome | Large files | How official / commonly cited |
|---|---|---|---|---|---|---|
| **Chooser** | Pick a file *from* Dropbox | n/a (import) | Check `isBrowserSupported()` | Same | n/a | Official drop-in; wrong direction for export |
| **Saver** | Tap Save, sign in, pick a folder | No — Dropbox fetches a URL from santoyi.com | Officially “mobile web”; historically broken in Chrome on iOS, later said to work; pop-up can be blocked | Officially “mobile web” | “Any size,” but **15-minute** fetch timeout | Dropbox’s own “easiest way”; still in current docs |
| **Server API upload** (`/files/upload` or upload session) | One-time “Connect Dropbox,” then Export | No — Santoyi server writes to Dropbox | Any browser that can finish OAuth | Same | Sessions up to ~2 TB; simple upload cap **150 MiB** | Official API; more moving parts; ongoing permission |
| **API `save_url`** | After OAuth, server asks Dropbox to fetch a URL | No | Same as API | Same | Same **15-minute** timeout as Saver | Official; similar limits to Saver once connected |
| **Web Share sheet** | Tap Share, pick Dropbox (or Files, Mail, …) | **Yes**, if sharing a file | Files from iOS 14+ | Files from Chrome 89+ | Bounded by phone RAM / MEGA’s ~100 MB Safari observation | Best general “share this file”; not Dropbox-specific |

Because projects already sync to the website, **Saver and the server API are the two paths that actually implement “export to Dropbox” without asking the phone to hold a 60–300+ MB WAV.** The share sheet remains a useful *additional* control for “save or send this file somewhere,” especially for shorter 16- or 24-bit songs.

**No auto-pick (policy):** Saver is the most commonly promoted, least-setup option (Dropbox: “the easiest way,” two clicks, no long-lived app permission). The server-side **upload session** is the more reliable option for large or hi-res WAVs and for browsers that block pop-ups or don’t pass `isBrowserSupported()`, and it does not have the 15-minute fetch clock — but it is less commonly used for a simple website button and asks the user to grant Santoyi write access to Dropbox. That is a close call (and a case of “possibly superior, less simple”), so it is queued as a crossroads question rather than picked. The share sheet is not in that A/B because it is a general share path, not a Dropbox guarantee; it can be offered alongside either choice.

---

## 10. Sources opened for this research

**Stores and distributors**

- [Apple Video and Audio Asset Guide, v5.3.19 (2026-09-08)](https://help.apple.com/itc/videoaudioassetguide/en.lproj/static.html)
- [Apple Digital Masters PDF (April 2021)](https://www.apple.com/apple-music/apple-digital-masters/docs/apple-digital-masters.pdf)
- [Spotify: Audio file formats](https://support.spotify.com/us/artists/article/audio-file-formats/)
- [Spotify: Lossless audio](https://support.spotify.com/us/artists/article/lossless-audio/)
- [DistroKid: What Audio File Formats Can I Upload?](https://support.distrokid.com/hc/en-us/articles/360013647753-What-Audio-File-Formats-Can-I-Upload)
- [TuneCore: Uploading Audio Files](https://support.tunecore.com/hc/en-us/articles/115006499327-Uploading-Audio-Files)
- [CD Baby: How do I upload my audio? (updated 2026-12-02)](https://support.cdbaby.com/hc/en-us/articles/204498645-How-do-I-upload-my-audio)
- [CD Baby Manufacturing: What file format should I use…?](https://support.duplication.cdbaby.com/hc/en-us/articles/206170577-What-file-format-should-I-use-when-I-upload-my-songs)
- [The CD Baby Music Distribution Playbook 2026](https://cdbaby.com/wp-content/uploads/2026/01/The-CD-Baby-Music-Distribution-Playbook-2026.pdf)
- [Bandcamp: How do I upload music? (2026-05-26)](https://get.bandcamp.help/en/articles/15263088-how-do-i-upload-music)
- [Bandcamp: How and why should I upload lossless files? (2026-05-26)](https://get.bandcamp.help/en/articles/15263231-how-and-why-should-i-upload-lossless-files)
- [Bandcamp: Can I upload higher resolution audio? (2026-06-05)](https://get.bandcamp.help/en/articles/15263308-can-i-upload-higher-resolution-audio)
- [FUGA: Audio File Requirements (2025-08-01)](https://support.fuga.com/hc/en-us/articles/39292365789460-Audio-File-Requirements-for-Your-Product)
- [digi-distro: Audio File Specifications, Loudness and Apple Digital Masters](https://support.digi-distro.com/kb/a36/audio-file-specifications-loudness-and-apple-digital-masters.aspx)

**Engineers, formats, OS**

- [Hugh Robjohns, SOS: 32-bit float vs 24-bit (December 2016)](https://www.soundonsound.com/sound-advice/q-32-bit-floating-point-or-24-bit-fixed-point-audio-files)
- [Hugh Robjohns, SOS: Should I use high sample rates? (April 2014)](https://www.soundonsound.com/sound-advice/q-should-use-high-sample-rates)
- [Bob Katz, Digido: Choosing the Proper Recording Resolution (2017-03-30)](https://www.digido.com/ufaqs/choosing-the-proper-recording-resolution/)
- [Bob Katz, Digido: Dither and Sample Rate Conversion (2024-09-05)](https://www.digido.com/ufaqs/dither-and-sample-rate-conversion/)
- [Bob Katz, Digido: Dither (2017-04-06)](https://www.digido.com/portfolio-item/dither/)
- [Ian Shepherd, Production Advice: When should you use dither? (2012-09-13)](https://productionadvice.co.uk/when-to-dither/)
- [Dan Lavry, The Optimal Sample Rate for Quality Audio (2012-05-03)](https://lavryengineering.com/pdfs/lavry-white-paper-the_optimal_sample_rate_for_quality_audio.pdf)
- [Electrical Audio: EA Tape Transfers](https://www.electricalaudio.com/transfers)
- [Chicago Sun-Times: Digital or analog? Steve Albini (2021-09-05)](https://chicago.suntimes.com/columnists/2021/9/5/22627932/steve-albini-recording-engineer-electrical-audio-studio-music-digital-analog-avondale-steinberg)
- [Xiph: What is FLAC?](https://xiph.org/flac/)
- [EBU Tech 3285: Broadcast Wave Format v2.0 (May 2011)](https://tech.ebu.ch/docs/tech/tech3285.pdf)
- [EBU Tech 3306: RF64](https://tech.ebu.ch/files/live/sites/tech/files/shared/tech/tech3306v1_0.pdf)
- [Avid Pro Tools: Bounce Options](https://apps.avid.com/ProToolsHelp/versioncurrent/enu/Content/Pro%20Tools%20Reference%20Guide/Part9_Mixing/Bounce_Options.htm)
- [Microsoft Support: File types supported by Windows Media Player](https://support.microsoft.com/en-us/windows/apps/windowsmediaplayer/file-types-supported-by-windows-media-player)
- [Apple: Supported Audio File and Data Formats in OS X](https://developer.apple.com/library/archive/documentation/MusicAudio/Conceptual/CoreAudioOverview/SupportedAudioFormatsMacOSX/SupportedAudioFormatsMacOSX.html)
- [Apple Support: Convert music file formats in Music on Mac](https://support.apple.com/guide/music/convert-music-file-formats-musfb0cea9fa/mac)

**Dropbox, Web Share, phone limits**

- [Dropbox: Pre-built components overview](https://docs.dropboxapi.com/dropbox-api/docs/pre-built-components/overview)
- [Dropbox: Saver](https://docs.dropboxapi.com/dropbox-api/docs/pre-built-components/saver)
- [Dropbox: Chooser](https://docs.dropboxapi.com/dropbox-api/docs/pre-built-components/chooser)
- [Dropbox API: files/upload](https://docs.dropboxapi.com/dropbox-api/api-reference/user-endpoints/files/upload)
- [Dropbox API: upload_session/start](https://docs.dropboxapi.com/dropbox-api/api-reference/user-endpoints/files/upload-session-start)
- [Dropbox API: files/save_url](https://docs.dropboxapi.com/dropbox-api/api-reference/user-endpoints/files/save-url)
- [Dropbox: Performance (150 MB / sessions)](https://docs.dropboxapi.com/dropbox-api/docs/performance)
- [Dropbox Community: Saver and Chrome on iOS](https://community.dropbox.com/en/discussion/365157/easiest-way-to-allow-users-to-download-single-file-from-any-mobile-web-browser)
- [MDN: Navigator.share()](https://developer.mozilla.org/en-US/docs/Web/API/Navigator/share)
- [web.dev: Web Share](https://web.dev/articles/web-share)
- [Can I Use: canShare data.files](https://caniuse.com/mdn-api_navigator_canshare_data_files_parameter)
- [MEGA: browser download limitations (2026-09-28)](https://help.mega.io/files-folders/transfers/browser-download-limitations)
- [navidrome#1264: iOS/iPadOS PWA downloads](https://github.com/navidrome/navidrome/issues/1264)
