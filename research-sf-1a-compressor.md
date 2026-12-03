# SF-1A Research: Compressor/Limiter and Tube Preamp Blueprints, Schematics and Manuals

Compiled 2026-12-02, 1:24 to 1:45 PM PST, for Luis Santoyo (Santoyi DAR). This file is NOTE-TAKING ONLY: facts and links, with no advice or opinions on the SF-1A design idea.

Format (per Luis, 1:26 PM): a LISTED format of the blueprints, schematics and manuals found, with links and short factual notes. Nothing here is drawn, generated or redrawn. All documents stay at their source, and we only link to them (no manuals copied).

**Link status key** (checked from the box with curl on 2026-12-02):
- **[200]** The link loaded.
- **[blocked]** The site refuses automated fetches (403 or a bot check). The page exists in the search index; open it in a browser.
- **[DROPPED]** A 404. Not listed here.

**Source type key:**
- **OFFICIAL**: the manufacturer, or the current rights holder.
- **ARCHIVE**: a scan or copy of an original document, hosted by a third party.
- **DIY/CLONE**: a hobbyist redraw, clone or kit.
- **PAPER**: academic literature.

Anything marked **(uncertain)** wasn't confirmed in a primary document.

---

## 1. dbx 165 / 165A (VCA compressor/limiter, solid state, no tubes)

### Documents found

| Document | Link | Type | Status |
|---|---|---|---|
| 165A Compressor/Limiter manual (165 manual plus the 165A PeakStop memo, with block diagram and schematic pages) | [schematicsforfree: 165A manual](https://schematicsforfree.com/files/Audio/Products/Professional%20Audio/D/dbx/dbx%20165A%20Compressor%20Limiter%20Manual.pdf) | ARCHIVE of an official dbx doc | [200] |
| 165A Service Manual (18 pp, scanned images, no text layer) | [schematicsforfree: 165A service manual](https://schematicsforfree.com/files/Audio/Products/Professional%20Audio/D/dbx/dbx%20165A%20Service%20Manual.pdf) | ARCHIVE | [200] |
| 165A Schematic (standalone) | [schematicsforfree: 165A schematic](https://schematicsforfree.com/files/Audio/Products/Professional%20Audio/D/dbx/dbx%20165A%20Schematic.pdf) and [audiocircuit.dk dbx index](https://audiocircuit.dk/dbx/) | ARCHIVE | [200] |
| dbx archive index (163/164, 160 family, etc.) | [schematicsforfree dbx folder](https://schematicsforfree.com/files/Audio/Products/Professional%20Audio/D/dbx/) | ARCHIVE | [200] |
| dbx official schematic downloads (lists 160, 160XT, 162, 163, 164, 166A, etc.; no 165 entry seen) | [dbxpro.com schematics](https://dbxpro.com/en-US/downloads/en/schematic) | OFFICIAL (dbx/HARMAN) | [200] |
| dbx 202 "Black Can" VCA data sheet | [gyraf.dk: dbx 202 data](https://www.gyraf.dk/schematics/Dbx202.pdf) | ARCHIVE | [200] |
| THAT Corp. Design Note 127 (history of the Blackmer VCA: 202 Black Can, 202C Gold Can, 2150, 2180) | [THAT DN127](https://thatcorp.com/datashts/dn127.pdf) | OFFICIAL (THAT Corp., the dbx IC spin-off) | [200] |
| Repair thread (sidechain IC roles, 202 control constant) | [PRW forum thread](https://www.tapatalk.com/groups/prorecordingworkshop/dbx-165a-questions-and-help-t3994230.html) | Forum | not curl-checked; found in search |
| Model history and spec summary | [Vintage Digital: dbx 165](https://www.vintagedigital.com.au/dbx-165-compressor-limiter/) | Secondary | found in search |

### Topology and signal path (from the dbx manual)
- Balanced differential input feeds the VCA, then the output amp (±20 dB output gain). The output is single-ended, with the cold leg grounded.
- **Feed-forward:** a true-RMS level detector drives a wide-range VCA in a feed-forward circuit (manual, p.5).
- The detector input is separately accessible on the barrier strip. You can insert an EQ, filter or delay into the detector path only, for de-essing, frequency-weighted compression, or "zero or negative attack" with a delay line in the audio path.
- **165A only:** "PeakStop," a voltage-controlled soft clipper placed after all the compression and output-gain circuitry. It is adjustable from about −2 to +24 dBm. Vintage Digital describes it as diode-based.

### Gain-control element and key parts
- **VCA:** the dbx 202 "Black Can," an eight-transistor Blackmer log/antilog gain cell (Vintage Digital; DN127). Its control constant is −6 mV/dB, with 0 V giving unity gain (DN127; PRW thread).
- **Detector:** an 8-pin DIP RMS detector IC (Vintage Digital).
- **Sidechain:** op-amp stages labeled OA9 to OA14 (PRW thread). The exact op-amp part numbers weren't extracted from the scanned schematic **(uncertain)**.

### Attack/release, ratio/knee and specs (dbx 165A manual, specifications page)

| Parameter | Published value |
|---|---|
| Knee | "Over Easy" soft knee: the ratio rises gradually from 1:1 to the set ratio through the threshold region |
| Ratio | 1:1 to ∞:1, continuously variable (10:1 and up counts as limiting) |
| Threshold | −40 dB (7.8 mV) to +10 dB (2.46 V). Threshold = the point of 6 dB gain reduction at ∞:1 |
| Attack, manual mode | 400 dB/ms to 1 dB/ms |
| Attack, auto mode | 15 ms for a 10 dB change, 5 ms for 20 dB, 3 ms for 30 dB (63% of the level change) |
| Release, manual mode | 4,000 dB/s to 10 dB/s |
| Release, auto mode | 120 dB/s |
| THD | 2nd harmonic 0.05%; 3rd harmonic 0.2% (∞:1, 1 kHz, 0 dBm, auto mode or with the controls centered) |
| Noise | Equivalent input noise below −90 dBm, 20 Hz to 20 kHz |
| Frequency response | 0/−1 dB, 20 Hz to 20 kHz |
| Input impedance | 22 kΩ balanced (signal); 600 kΩ balanced (detector) |
| Maximum input | +24 dB (12.3 V) |
| Maximum output | +23 dBm (11 V) into 600 Ω or higher; source impedance under 47 Ω |
| Metering | 30 dB range (input, output or gain change); 0 VU = +4 dB |

The manual adds that the 2nd harmonic is "relatively unaffected" by ratio and time constants, while the 3rd harmonic falls with slower time constants, higher frequency and lower ratio.

### IP notes (facts only)
- The Blackmer multiplier/VCA patent is **US 3,714,462** (D. Blackmer, granted 1973), listed on [Google Patents](https://patents.google.com/patent/US3714462A). The box got a 503 from that page, but the search index confirms it. A 1973 US utility patent is long past its term.
- The manual marks "Over Easy" and "dbx" as dbx trademarks.
- The manuals and schematics themselves are copyrighted documents. Link to them; don't copy them.

---

## 2. Teletronix / UREI LA-2A (optical T4 cell, tube make-up gain)

### Documents found

| Document | Link | Type | Status |
|---|---|---|---|
| Original Teletronix LA-2A instruction manual (Babcock Electronics, rev. 3-66) | [Library of Congress PDF](https://tile.loc.gov/storage-services/master/mbrs/recording_preservation/manuals/Teletronix%20Model%20LA-2A%20Leveling%20Amplifier.pdf) | ARCHIVE (Library of Congress recording-preservation collection) | [200] |
| UA reissue LA-2A manual, rev 1.3 (theory of operation, partial schematics of the input/GR, sidechain, output and meter sections) | [UA LA-2A manual](https://media.uaudio.com/assetlibrary/l/a/la-2a_manual.pdf) | OFFICIAL (Universal Audio) | [200] |
| UA analog hardware manuals index | [UA support](https://help.uaudio.com/hc/en-us/articles/12264250115476-Analog-Hardware-Manuals) | OFFICIAL | [blocked] |
| DIY LA-2A page ('68 schematic, layout, heater layout, parts list) | [RecPro DIY LA-2A](https://www.recproaudio.com/diy_pro_audio/teletronix_la2a.htm) | DIY/CLONE | [200] over https (http gave a 500) |
| Gearspace thread on LA-2A schematic versions | [Gearspace thread](https://gearspace.com/board/so-much-gear-so-little-time/959746-teletronix-la2a-schematic.html) | Forum | found in search |
| Optocoupler (T4-type) DSP modelling paper | [Eichas et al., HSU Hamburg](https://www.hsu-hh.de/ant/wp-content/uploads/sites/699/2017/10/Eichas-Modeling-of-an-optocoupler-based-audio-dynamic-range-control-circuit-99480W.pdf) | PAPER | [200] |

### Topology and signal path (UA manual, theory of operation)
- Input transformer, then the signal splits two ways:
  - **Gain-reduction path:** the T4 photocell attenuator.
  - **Sidechain path:** a voltage amp, then a pre-emphasis filter (the R37 HF-sensitivity trim), then a driver stage that lights the electroluminescent panel.
- After the T4: the Gain (output) control, a two-stage output amp, and the output transformer.
- Whether the detection is feedback or feed-forward: UA's block-diagram text says the sidechain is fed from the signal after the input transformer. The LA-2A is widely described as a feedback design. **(Uncertain. Check against the schematic.)**

### Gain-control element and key parts
- **T4 cell:** an electroluminescent panel shining on a cadmium-sulfide photocell. The T4 does both level sensing and gain control (UA manual).
- **Tubes:** 2× 12AX7A, 1× 12BH7A, 1× 6AQ5 (UA spec).
- **Transformers:** 600 Ω balanced transformers at the input and output.

### Attack/release, ratio/knee and specs (UA reissue manual)

| Parameter | Published value |
|---|---|
| Attack | "Very fast attack time." No number is printed in UA's LA-2A spec. The ~10 ms figure often quoted online is **(uncertain / not in this doc)** |
| Release | About 0.06 s for 50% release; 0.5 to 5 s for full release, depending on prior gain reduction (two-stage, program-dependent CdS behavior) |
| Ratio/knee | Limit/Compress switch only. Compress = a gentler curve with a low ratio; Limit = a higher ratio. No numeric ratio is printed in the spec |
| Gain reduction | Up to 40 dB |
| THD | Under 0.35% at +10 dBm; under 0.75% at +16 dBm |
| Frequency response | ±0.1 dB, 30 Hz to 15 kHz |
| Noise | 75 dB below +10 dBm |
| Gain | 40 ±1 dB |
| Levels | Output +10 dBm nominal, +16 dBm peak; input +16 dBm max |
| Impedance | 600 Ω balanced in and out |

### IP notes (facts only)
- UA's manual states that UREI's founder bought the product rights and the Teletronix name from Babcock in 1967, and that UA's unit is a reproduction.
- Per trademark-aggregator search results, Universal Audio holds US registrations for **LA-2A** (Reg. 3,116,324) and **TELETRONIX MODEL LA-2A**, both in Class 9. These are **not verified directly on USPTO**, and the aggregator pages refused the box's fetch.
- The UA manual is © 2000 Universal Audio. The LOC scan is an archival copy of the 1966 manual.

---

## 3. Other compressor/limiter blueprints and manuals found

### UREI / UA 1176LN (FET, feedback)
**Documents:**
- [UA 1176LN manual](https://media.uaudio.com/assetlibrary/1/1/1176ln_manual.pdf). OFFICIAL [200]. Includes a block diagram and circuit-detail chapter.
- [Sowter-hosted UREI 1176 manual and revision log](https://www.sowter.co.uk/schematics/1176manual.pdf). ARCHIVE [200]. Covers Rev A to K and their serial ranges.
- [AXT Systems redrawn 1176LN circuit, PCB and BOM](https://axtsystems.com/axtsystems/proj_1176_circuits.php). DIY/CLONE [200].
- [Mason Audio DIY 1176 (Rev F)](https://www.masonaudio.org/diy/comp1176). DIY/CLONE [200].
- [GroupDIY "Urei" thread](https://groupdiy.com/threads/urei.45449/page-2), with Rev G and all-revision PDFs attached. Forum [blocked].

**Topology:** input pad and transformer (an op-amp input from Rev G on), then the FET voltage divider, then a preamp, the Output control, a Class A line amp, and an output transformer with feedback windings. The control voltage comes from a level sensor watching the **output**, so it is a feedback design.

**Gain element:** a FET used as a voltage-controlled resistor, forming the bottom of a divider.

**Specs (UA):**

| Parameter | Published value |
|---|---|
| Attack | 20 to 800 µs |
| Release | 50 ms to 1.1 s |
| Ratios | 4, 8, 12 and 20:1, plus the "all-button" mode |
| Frequency response | 20 Hz to 20 kHz ±1 dB |
| Gain | 45 dB |
| THD | Printed as "> 0.5% T.H.D." with limiting. The ">" may be a typo for "<" **(uncertain)**. +22 dBm output at no more than 0.5% THD |
| S/N | Over 81 dB |

**IP:** per a trademark-aggregator search result, "1176" is a UA US registration (Reg. 7,922,716). **Not verified on USPTO.**

### UREI LA-3A (opto, solid state)
**Documents:**
- [UA LA-3A manual](https://media.uaudio.com/assetlibrary/l/a/la-3a-manual.pdf). OFFICIAL [200].
- [audiocircuit.dk UREI index (LA-3A schematic)](https://audiocircuit.dk/urei/). ARCHIVE [200].
- waltzingbear.com's UREI page did not load from the box (500, then a timeout), so it is not linked.

**Facts (UA manual):**
- Designed by Brad Plunkett as a solid-state successor to the LA-2A.
- Uses the same T4 elements as the LA-2A, with a CdS two-stage release.

**Specs (UA manual):**

| Parameter | Published value |
|---|---|
| Attack | 1.5 ms or less, program-dependent |
| Release | 60 ms to 50%; 0.5 to 5 s full |
| THD | Under 0.35% at +24 dBm |
| Noise | −80 dB at the limiting threshold |
| Frequency response | 20 Hz to 20 kHz ±0.5 dB |

### Fairchild 660/670 (variable-mu tube)
**Documents:**
- [Fairchild 670 instruction manual](https://fairchildusa.com/wp-content/uploads/2023/12/Fairchild-Model-670-Manual.pdf). OFFICIAL (Fairchild Recording Equipment LLC, current rights holder). The fetch provider read it, but the box's curl got a Cloudflare check page.
- [History of Recording: 670 manual, schematic and the 660/670 technical bulletin](https://www.historyofrecording.com/fairchild670.html). ARCHIVE [200].
- [Radiomuseum 670 page](https://www.radiomuseum.org/r/fairchild_stereo_limiter_670.html), offering a free schematic on request. ARCHIVE [blocked].

**Facts (manual):**
- Each channel uses a single push-pull automatic gain-controlled stage driven by a very high control voltage.
- Has a Lateral/Vertical matrix mode for disc cutting.
- Release is 0.3 to 25 s over six positions, two of them program-dependent (auto). Attack is "extremely fast," with no number captured.
- Frequency response 40 Hz to 15 kHz ±1 dB; noise 70 dB; 600 Ω in and out.

**Tubes (Radiomuseum list):** 6386 remote-cutoff triodes (the variable-mu element), 12AX7, 12BH7, 6973, EL34, 6064, GZ34 and 5651. The exact count per stage is **(uncertain)**.

### dbx 160 family (VCA, RMS)
- [dbx 160 product page](https://dbxpro.com/en-US/products/160), with the owner's manual and calibration procedure. OFFICIAL [200].
- [160 schematic](https://schematicsforfree.com/files/Audio/Products/Professional%20Audio/D/dbx/dbx%20160%20Schematic.pdf) and [160/161 owner's manual](https://schematicsforfree.com/files/Audio/Products/Professional%20Audio/D/dbx/dbx%20160-161%20Owners%20Manual.pdf). ARCHIVE [200].
- The 165 manual names the 160/161/162/163/164 as the earlier dbx auto attack/release designs.

### SSL G-series bus compressor (VCA, feedback)
**Documents:**
- [Gyraf SSL clone construction page](https://www.gyraf.dk/gy_pd/ssl/ssl.htm) and [Gyraf "The SSL Mixbus Compressor Clone" PDF](https://gyraf.dk/wp-content/uploads/2018/05/The-SSL-Mixbus-Compressor-Clone.pdf). DIY/CLONE [200].
- [DIYRE G Bus kit](https://www.diyrecordingequipment.com/products/g-bus-compressor-kit), with 4× THAT 2181C VCAs. DIY kit [blocked].

**Facts (Gyraf):**
- NE5534 input stages drive the VCAs in current mode.
- The sidechain is taken **after** the VCA (feedback). It is full-wave rectified by TL074 stages.
- The attack switch charges a tantalum capacitor, and the release switch selects a discharge resistor. "Auto" combines two release times.
- The original design used the dbx 202XT/2150. The clone substitutes the THAT 2180/2181 with one resistor change, 100k to 127k.

### Neve 2254 and 33609 (diode-bridge)
**Documents:**
- [Neve 2254 limiter schematic](https://funkwerkes.com/web/wp-content/techdocs/MixedProAudio/Neve-2254-Limiter-Schematic.pdf). ARCHIVE [200].
- [AMS Neve 2254/R user manual, Iss 2.4](https://www.ams-neve.com/wp-content/uploads/2023/01/2254R_User_Manual_Iss2_4-1.pdf). OFFICIAL [200].
- [AMS Neve 33609/N user manual, Iss 2.1](https://www.ams-neve.com/wp-content/uploads/2026/09/33609N1-User-Manual-Issue-2.1.pdf) and the [33609 product page](https://www.ams-neve.com/outboard/limiter-compressors/33609-stereo-compressor/). OFFICIAL [200].
- [GroupDIY Neve thread](https://groupdiy.com/threads/neve.44877/), with the BA192 diode-bridge card. Forum [blocked].

**2254 facts (manual):**
- A single control element gives about 50 dB of gain change. It is driven by two closed-loop sidechains: the compressor senses before the line amp, and the limiter senses the line-amp output.
- Ratios: 1.5, 2, 3, 4 and 6:1. The true ratio is reached 5 to 10 dB above threshold, so the knee is soft.
- Fast-attack mode is 100 µs to 2 ms; otherwise attack is 5 ms.

**33609/N specs (manual):**

| Parameter | Published value |
|---|---|
| Compress ratio | 1.5 to 6:1; true ratio reached more than 5 dB above threshold |
| Compress attack | Fast 3 ms ±1, slow 6 ms ±1 |
| Compress recovery | 100 to 1500 ms, plus auto modes a1 (100/2000 ms) and a2 (50/5000 ms) |
| Limit attack | 2 ms or 4 ms |
| Limit recovery | 50 to 800 ms |
| THD | Under 0.075% in bypass; under 0.2% compressing at 6:1 |
| Noise | −75 dBu in bypass |
| Frequency response | ±0.5 dB, 20 Hz to 20 kHz |

### Gates Sta-Level (variable-mu tube, broadcast)
**Documents:**
- [Gates Sta-Level M5167 instructions](https://www.realoldiesradio.com/docs/StaLevel/Sta-Level_Manual.pdf). ARCHIVE [200].
- [Gates Sta-Leveler schematic](https://schematicsforfree.com/files/Audio/Products/Professional%20Audio/G/Gates/Gates%20Sta%20Leveler.pdf). ARCHIVE [200].
- [Telos Alliance history article](https://blogs.telosalliance.com/the-sta-level-turns-60). Secondary [200].

**Facts (manual):**
- A 6386 variable-mu tube is the gain element. Rectified signal raises its bias to reduce gain.
- Ratio about 3.3:1 as wired (up to 6:1 by modification).
- THD 1% or less at 0 to 30 dB of compression; response ±1 dB, 30 Hz to 15 kHz; noise 65 dB.
- Tubes: 2× 6V6, 6386, 12AT7, 6AL5, OB2, 5Y3GT.

### Pultec-era (EQ, included for its tube make-up stage)
- [Pultec EQP-1A manual with schematics](https://www.thehistoryofrecording.com/Manuals/Pultec/Pultec_EQP-1A_Manual.pdf). ARCHIVE [200]. It is a scan, so no text was extracted.
- [Pultec EQP-1 passive EQ circuit](https://www.benmook.com/tech/documents/Schematics%202/Schematics%201/Pultec%20EQP-1%20EQ%20vers%202.pdf). ARCHIVE [200].
- A passive LC EQ is followed by a tube make-up amp. The tube types weren't read from the scan **(uncertain)**.

### Altec
- [audiocircuit.dk Altec Lansing index](https://audiocircuit.dk/alteclansing/), which includes the 1567A tube mixer schematic. ARCHIVE [200].
- [ManualsLib 1567A operating instructions](https://www.manualslib.com/manual/1332592/Altec-1567A.html). [blocked]
- The Altec 436/438 tube compressors were not checked in this pass.

---

## 4. Tube preamp design references

### Telefunken V72 and V76
**Documents:**
- [Wagner Microphones V72 notes](https://wagner-microphones.com/v72.htm) and [V76 notes](https://wagner-microphones.com/v76.htm). Secondary [200].
- [GroupDIY Telefunken schematics thread](https://groupdiy.com/threads/telefunken-schematics.45156/), with a "V72 Schem + Notes" PDF. Forum [blocked].
- [V76 schematic (ELV PDF)](https://media.elv.com/file/151486_v76_schaltplan.pdf). ARCHIVE [200].
- [Radiomuseum V76 page](https://www.radiomuseum.org/r/tonographi_mikrofonverstaerker_v76.html). [blocked]

**Facts:**
- **V72:** EF804S pentodes; fixed 34 dB gain; mu-metal-shielded input and output transformers (Wagner).
- **V76:** EF804S and E83F tubes; a 12-step gain selector, +3 to +76 dB (Wagner, as described for the V76 family).

### Universal Audio 610 / 2-610
**Documents:**
- [UA 2-610 manual](https://media.uaudio.com/assetlibrary/2/-/2-610-manual.pdf). OFFICIAL [200].
- [Universal Audio 610 notes (Hinson redraw of an original 1960s 610)](https://funkwerkes.com/web/wp-content/techdocs/MixedProAudio/Universal-Audio-610-Notes.pdf). DIY/ARCHIVE [200].
- [GroupDIY UA 610 help thread](https://groupdiy.com/threads/ua-610-microphone-preamplifier-help-thread.72736/). Forum [blocked].

**2-610 facts (manual):**
- Two gain stages per channel, each a dual triode in class A single-ended. Tubes are one 12AX7 and one 12AT7 per channel.
- Variable negative feedback controls gain, distortion and frequency response. Inputs and outputs are transformer-coupled.
- Frequency response 20 Hz to 20 kHz +1 dB; S/N over 82 dB.
- The manual says the input tube's harmonic distortion rises with gain and is "a major contribution to the warm sound."

### Ampex 351 (record and reproduce electronics)
- [Ampex 351 manual, 1959](https://www.worldradiohistory.com/Archive-Catalogs/Ampex/Ampex-351-Manual-1959.pdf). ARCHIVE [200]. It contains the 30960 electronics schematics: record amp, bias/erase oscillator, reproduce amp and power supply.
- [Tapeheads "home built Ampex 351" thread](https://www.tapeheads.net/threads/my-home-built-ampex-351.22617/). Forum [200].
- Tube types weren't extracted in this pass **(uncertain)**.

### RCA / Altec tube pre
- The Altec 1567A schematic is in the [audiocircuit.dk Altec index](https://audiocircuit.dk/alteclansing/).
- No specific RCA tube-preamp schematic was verified in this pass (open item).

### DIY clone and design references
- [Valve Wizard (Merlin Blencowe)](https://www.valvewizard.co.uk/), including the [Common Gain Stage PDF](https://www.valvewizard.co.uk/Common_Gain_Stage.pdf), which covers triode operating point, load line, bias and bypass. Secondary [200].
- [Norman Koren's SPICE triode model article](https://www.normankoren.com/Audio/Tubemodspice_article.html). Secondary [200].

---

## 5. Core electrical engineering (facts and sources)

### Gain-control element types

| Type | How it works | Examples |
|---|---|---|
| **VCA** | Blackmer log/antilog transistor cell, current in and current out, exponential dB-linear control. The 202 runs at −6 mV/dB; later parts at −50 mV/dB ([DN127](https://thatcorp.com/datashts/dn127.pdf); [THAT 2180 datasheet](https://www.thatcorp.com/datashts/THAT_2180-Series_Datasheet.pdf); [THAT 2181 datasheet](https://www.thatcorp.com/datashts/THAT_2181-Series_Datasheet.pdf)). DN127 notes that the symmetry trim minimizes even-order distortion | dbx 160/165, SSL G |
| **Opto** | An EL panel or LED lights a CdS photocell. The cell's slow, memory-dependent resistance recovery gives program-dependent two-stage release (UA LA-2A and LA-3A manuals) | LA-2A, LA-3A |
| **FET** | A JFET used as a voltage-variable resistor in a divider (UA 1176 manual) | 1176 |
| **Variable-mu** | A remote-cutoff tube (6386) whose transconductance falls as the grid bias rises. The ratio isn't linear with bias (Gates manual) | Fairchild 660/670, Gates Sta-Level |
| **Diode-bridge** | Diode bridge in the signal path (Neve BA192 card) | Neve 2254, 33609 |

### Detection and sidechain
- **RMS vs peak:** the dbx 165 uses true-RMS detection (manual). See the [THAT 2252 RMS detector datasheet](https://thatcorp.com/datashts/THAT_2252_Datasheet.pdf); it outputs a log DC proportional to true RMS, and the part is now obsolete. The Gyraf SSL uses full-wave peak-type rectification.
- **Feed-forward vs feedback:**
  - Feed-forward: dbx 165 (manual).
  - Feedback: 1176 (output-sensed, UA), SSL G (post-VCA, Gyraf), Neve 2254 (closed loop, manual), Sta-Level (rectified output signal, per search summary of the manual).
  - The tutorial [Giannoulis, Massberg & Reiss, JAES 2012](https://joshreiss.github.io/documents/2012/GiannoulisMassbergReiss-dynamicrangecompression-JAES2012.pdf) [200] compares both topologies, peak vs RMS detection, log- vs linear-domain smoothing, and knee formulas.

### What the cited sources say makes tube gear "warm"
- [Hamm, "Tubes vs Transistors," JAES 1973](https://ia800504.us.archive.org/18/items/TubesVersusTransistors-IsThereAnAudibleDifference/TubeVsTransistor_text.pdf) (archive.org text [200]; [AES page](https://aes.org/publications/elibrary/elibrary-page/?id=1980) [blocked]): under overload, transistors emphasized the 3rd harmonic, while tubes gave a broader spectrum with strong low-order (2nd) content and softer overload.
- UA 2-610 manual: input-tube harmonic distortion rising with gain, plus transformer coupling and class A single-ended triode stages.
- Valve Wizard Common Gain Stage: bias point and load line set the asymmetry, and asymmetry creates even harmonics.

### DSP modeling literature

| Reference | Link | Status |
|---|---|---|
| Yeh, Abel & Smith, DAFx-07, diode clipper by ODE solution | [CCRMA PDF](https://ccrma.stanford.edu/~dtyeh/papers/yeh07_dafx_clipode.pdf) | [200] |
| Yeh & Smith, DAFx-08, includes a triode amplifier formulation | [CCRMA PDF](https://ccrma.stanford.edu/~dtyeh/papers/yeh08_dafx_sim.pdf) | [200] |
| Yeh, PhD thesis 2009, "Digital Implementation of Musical Distortion Circuits" | [CCRMA PDF](https://ccrma.stanford.edu/~dtyeh/papers/DavidYehThesissinglesided.pdf); [Yeh publication list](https://ccrma.stanford.edu/~dtyeh/papers/pubs.html) | [200] |
| Julius O. Smith's online books (filters, physical modeling) | [CCRMA ~jos](https://ccrma.stanford.edu/~jos/) | [200] |
| Zölzer (ed.), *DAFX: Digital Audio Effects*, 2nd ed., Wiley. A book, not free | [Wiley](https://www.wiley.com/en-us/DAFX%3A+Digital+Audio+Effects%2C+2nd+Edition-p-9780470665992) | [200] |
| Eichas et al., optocoupler compressor model (level detector, measured gain curve, attack/release filters) | [HSU PDF](https://www.hsu-hh.de/ant/wp-content/uploads/sites/699/2017/10/Eichas-Modeling-of-an-optocoupler-based-audio-dynamic-range-control-circuit-99480W.pdf) | [200] |
| DAFx20in22, grey-box modelling of dynamic range compression | [DAFx PDF](https://www.dafx.de/paper-archive/2022/papers/DAFx20in22_paper_35.pdf) | [200] |
| DAFx23, low-latency black-box modeling of analog compression | [DAFx PDF](https://www.dafx.de/paper-archive/2023/DAFx23_paper_10.pdf) | [200] |
| Optical compressors with selective state-space models | [arXiv 2408.12549](https://arxiv.org/abs/2408.12549) | [200] |
| DAFx paper archive (all years) | [dafx.de archive](https://www.dafx.de/paper-archive/) | [200] |
| Pakarinen & Yeh, "A Review of Digital Techniques for Modeling Vacuum-Tube Guitar Amplifiers," *Computer Music Journal* 33(2), 2009 | [MIT Press](https://direct.mit.edu/comj/article/33/2/85/94265/A-Review-of-Digital-Techniques-for-Modeling-Vacuum) | [blocked] |
| KVR DSP and Plugin Development forum | [KVR forum](https://www.kvraudio.com/forum/viewforum.php?f=33) | [blocked] |

---

## 6. Licensing and IP facts relevant to Luis's open concern (facts only, NOT resolved)
- **Trademarks:** "LA-2A," "TELETRONIX MODEL LA-2A" and "1176" are reported as Universal Audio registrations, and "Over Easy" and "dbx" are dbx marks (from the manual). Fairchild Recording Equipment LLC currently publishes the 670 manual. Trademarks protect names and branding, not circuits. The UA registrations are not verified on USPTO.
- **Patents:** the Blackmer VCA patent US 3,714,462 dates from 1973. The circuit patents on these 1950s to 1970s designs would be long expired. No patent search was done for each unit **(uncertain)**.
- **Copyright:** the manuals, schematics drawings and redraws are copyrighted documents (for example, UA manual © 2000/2009). This file links to them only.
- **Licensed vs. unlicensed:** UA's own reissues and plugins come from the trademark holder. Whether any given third-party emulation is licensed was not researched.
- **Open concern (logged in notes.md, unresolved):** is replicating a real manufacturer's compressor character as a preset plagiarism? This file takes no position.

## Dropped or unusable links
- archive.org "RCA_Receiving_Tube_Manual_RC-30": 404, dropped.
- dafx.de "PakarinenYeh_DAFx10.pdf": 404, dropped.
- waltzingbear.com UREI and Gates pages: 500, then a timeout; not linked.
- tech.volkermeitz.de V72 article: 500, then a timeout; not linked.
- THAT DN100 is a noise-gate note, not relevant; omitted.

## Open research gaps
- Exact op-amp and detector part numbers in the dbx 165A (the schematic is a scan).
- The LA-2A attack-time figure in a primary document.
- Pultec, Altec and Ampex 351 tube types (from the scans).
- An RCA tube pre schematic.
- Altec 436/438.
- Direct USPTO verification of the trademarks.
