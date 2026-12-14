# Santoyi sound card

One page. Written 2026-12-03 from the notes already marked leading. A blank is a hole. This page does not copy a schematic and does not pick a new part.

## What it is

One Santoyi sound. The old machines are the study notes. The user does not pick a brand of tape. The only thing that varies is tape-head wear, when degradation mode is on.

## The path, in the order a recorder uses

This order is the tape-machine order already written in the knowledge base.

1. **Record amplifier, with record EQ.** Record EQ lifts the highs on the way to the tape. Tape is weak on highs, so the machine boosts them first and puts them back on the way out.

2. **Bias.** A very high, quiet tone is mixed with the music. Tape bends the truth near silence. The tone straightens that, so quiet sounds stay clean. Too little bias is brighter and rougher. Too much bias is cleaner and duller. The study method is to record a 10 kHz tone, find the peak, then back off by the tape maker's amount. Santoyi's backoff is set once: 1 dB past that peak, at 15 ips. That sits in the light overbias published for 808 and 809, which is 0.5 to 1 dB. It is not the heavier 3 dB published for 3M 250 at the same speed. 30 ips is not numbered yet. Answered 2026-12-06.

3. **Erase head, then record head.** The erase head wipes the tape just before the record head writes. The study machine for this stage is the Studer A800. A crystal oscillator makes 240 kHz bias and 80 kHz erase. Each track has a trim. One master bias control covers each speed, and it is set once. That fits one tape sound.

4. **The tape.** The character we study is Ampex 456, the +6 class, the rock-and-roll studio tape. The sound we ship is our own. The small change from the head blueprints is that we keep the narrow gaps and the light bias. We do not use the wider gaps on the ATR Master Tape test sheet, record 0.5 mil and play 0.12 mil, and we do not use the heavier 3 dB backoff. These numbers are Santoyi's, set once. They are not an ATR, Studer, or Ampex specification. Answered 2026-12-06. The fat format in the study notes is 2 inch, 16 tracks, 0.070 inch per track. Cassette speed in the study notes is 3.75 inches per second. The pro speeds in the app are 15 and 30. The same loss changes with speed, because it depends on how long each wave is on the tape.

5. **Play head, a small preamp beside the head, then play EQ.** Play EQ sets the highs back down. In the study notes the play gap is about 2.5 µm (ATR-100) and the record gap is wider, about 4 to 13 µm. Santoyi's play gap is 2.5 µm. Santoyi's record gap is 4 µm, the narrow end of that range. A narrower gap keeps the highs. Answered 2026-12-06.

Head metal is already picked. Record and play heads are laminated permalloy or mu-metal. The erase head is ferrite.

6. **Line out and the meters.** Which output circuit is ours is blank. The A800 line stage is only a candidate.

## The SF-1A

The SF-1A is our one compressor, and it is a plug-in. Luis, 2026-12-06. It is not glued into the tape path. He puts it on a channel when he wants it. The tape still records with the plug-in off. Plug-ins run in their own room, so a crash does not stop the tape.

It has two jobs.

The fast job is studied from the dbx 165. A detector measures the real loudness and tells a voltage-controlled amplifier to turn down. That amplifier is a Blackmer cell. On the 165 the detector listens to the input, before the volume has been turned down. The dbx name for its soft knee is Over Easy. That name is theirs. Our knee, attack, and release numbers are blank. The face knobs are not drawn yet.

The slow job is studied from the LA-2A. A light shines on a sensor. The sensor comes back slowly, in two steps, and it remembers how hard it was just pushed. The manual puts the release at about 0.06 seconds to halfway, and 0.5 to 5 seconds to finish, depending on how far it had turned down. The attack time is not printed in that manual. It stays blank until a public-domain source gives the number.

How the fast job and the slow job share one box is blank. Which one hears the sound first is blank. Tube warmth is in the preamp research. Whether the SF-1A's own make-up gain is a tube is blank.

## Still blank

- Which preamp circuit. The character is decided: Neve 1073 style, warm and thick, class-A with transformers (Q12). The 1073 schematic is not copied. The app uses a mild even harmonic of our own on the input, plus a slow DC block. That amount is not a 1073 specification.
- Tube types in the Ampex 351, Pultec, and Altec notes.
- An RCA tube-preamp schematic, from a public-domain source.
- The Altec 436 and 438.
- The dbx 165A op-amp part numbers on the scan.
- The LA-2A attack time, from a primary document.
- How the SF-1A's two jobs combine inside the plug-in.
- Mixer summing circuit. The character is decided: Neve 80-series style, a gentle bend once the sum is loud (Q15). The desk circuit is not copied. The app eases a loud master sum once, after the faders. One moderate track is left alone. A direct out stays linear. Pan, sends, mute, and solo are not on the strip.
- What "low quality" does to the sound after about 15 recordings. In the study notes, wear shows up as dull highs first, because the tape sits farther off a worn head. The amount is blank. Stock mode does not wear.
- Added hiss. We do not invent tape hiss. Hiss belongs only to very low gain. That circuit is blank.

## What the app does today

The prototype stores the dry recording. Playback colors it on the way out. The wave on the sequence page is still that stored take. It reads at the record head. There is no delay between heads.

On the way out: a mild even harmonic and a slow DC block, then the record lift, a one-pole matched to the 4 µm record gap, a bend that stays straight below half scale, a one-pole matched to the 2.5 µm play gap, then the play EQ that puts the highs back. The lift is IEC, with no bass corner: 35 µs at 15 ips, and 17.5 µs at 30 ips, the same halving the notes already use from 7.5 ips to 15. Quiet tones stay nearly flat. Loud highs soften. A loud high at 30 ips comes back clearer than the same tone at 15. The low end stays flat. No head bump.

While recording, or while stopped and armed, he hears the input with that mild warmth only. The tape EQ is not in the record monitor.

The master bus eases a loud sum once, after the faders. One moderate track through MASTER is unchanged by that bus. A direct out stays linear.

Not in the motor: hiss, wear, wow, Dolby, a line-out circuit, a 30 ips bias number, and SF-1A audio. The EQ style is Massenburg parametric (Q18). There is no EQ screen, so that EQ is not in the sound. Render-ahead has nothing to run until a plug-in processes audio. The bias backoff and the gaps above are the study numbers. The motor does not mix a 240 kHz bias tone into the audio.

Sources: `knowledge-base.md` sections 1 and 4, the top picks and Q8 in `notes.md`, `research-sf-1a-compressor.md` sections 1 and 2 plus the open gaps, and the head findings in `research-tape-degradation.md`.
