# Santoyi DAR — prototype 0.1

First coded prototype of **Santoyi DAR (Digital Audio Reel)**: a 2-inch, 16-track
reel-to-reel tape machine written in C++ on JUCE. The full spec and its binding rules are in
`../notes.md`.

**What you see is scaffolding.** Everything is drawn in code with `juce::Graphics`:
ink lines on plain paper, rectangles and circles only. No images, no generated art,
no gradients, and only the system monospaced font. Luis's hand-drawn artwork
replaces all of it later.

## Build

You need CMake 3.22 or newer, a C++17 compiler, and git. JUCE 8.0.15 is fetched at
configure time with FetchContent. To build offline, pass
`-DFETCHCONTENT_SOURCE_DIR_JUCE=/path/to/JUCE`.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release -j8
ctest --test-dir build -C Release          # core model tests
```

- **macOS:** Xcode command-line tools. Add `-G Xcode` if you want an Xcode project.
  The app is built at `build/SantoyiDAR_artefacts/Release/Santoyi DAR.app`.
- **Windows:** Visual Studio 2022 with the C++ workload. Run the commands from a
  Developer prompt. The app is built at `build\SantoyiDAR_artefacts\Release\Santoyi DAR.exe`.
  WASAPI and DirectSound work as is. ASIO needs Steinberg's ASIO SDK, which isn't enabled yet.
- **Linux (Debian/Ubuntu):**
  ```sh
  sudo apt install cmake g++ pkg-config libasound2-dev libjack-jackd2-dev libfreetype-dev \
    libfontconfig1-dev libx11-dev libxcomposite-dev libxcursor-dev libxext-dev \
    libxinerama-dev libxrandr-dev libxrender-dev libgl1-mesa-dev
  ```
  The app is built at `build/SantoyiDAR_artefacts/Release/Santoyi DAR`.

## Run

```sh
"build/SantoyiDAR_artefacts/Release/Santoyi DAR"                     # desktop app
"…/Santoyi DAR" --snapshot snapshots/01-at-rest.png                   # render window to PNG, exit
"…/Santoyi DAR" --snapshot snapshots/02-mid-play.png --demo-play      # scripted session, snapshot mid-play
"…/Santoyi DAR" --snapshot snapshots/03-mid-record.png --demo-record  # scripted session, snapshot mid-record
#  add --reel-10in for a 10.5 in / 2500 ft reel instead of 14 in / 5000 ft
```

On a headless Linux machine, prefix the command with `xvfb-run -a`.

The `--demo-*` session drives the real engine code (`processBlock`) with a synthetic
16-channel input in place of an audio interface. It goes like this:

1. Try RECORD with nothing armed. It's rejected.
2. Fast-forward to about 1500 ft.
3. Arm tracks 1–10 and record 10 s.
4. Disarm tracks 7–10.
5. Rewind, then play.

It also checks that track 1 plays back sample-for-sample the same as what was fed in.
The output is in `logs/demo-session.log`.

## Implemented

- **Transport state machine** (`Source/core/TapeTransport.*`): STOP, PLAY, RECORD, REW and F FWD.
  - RECORD is rejected with no armed track, and also during REW or F FWD.
  - RECORD from PLAY is a punch-in. PLAY or disarming the last track is a punch-out.
  - Speed (15 or 30 ips) can only change while stopped.
  - The tape stops itself at the head or the tail.
  - REW and F FWD ramp up to 300 ips at 200 ips/s.
- **Tape position in real units:** inches along the tape. The counter shows elapsed time
  at the selected speed, plus feet used and time remaining.
- **Reel physics** (`Source/core/ReelPhysics.h`): pack radius is `r = sqrt(r_hub² + L·t/π)`
  and each reel turns at `ω = v / r`. The supply pack shrinks and the take-up pack grows.
  The reel angles are integrated over time, which is what drives the drawn rotation.
  - Defaults are a 14 in reel with 5000 ft of tape, or a 10.5 in reel with 2500 ft.
  - Tape is 2.000 in wide and 1.93 mil thick, on a 4.5 in hub. These are assumptions,
    explained in the header.
- **16-track in-memory tape** (`Source/core/TapeStore.*`):
  - The tape is addressed by position along the tape (3200 cells per inch), not by sample
    index. A take recorded at 30 ips and played at 15 comes back at half speed.
  - Memory is only used for stretches that have been recorded. Chunks come from a
    lock-free pool, so nothing is allocated in the audio callback.
  - Recording overwrites what was there. There is no undo and no editing.
- **Audio engine** (`Source/engine/TapeMachineEngine.*`): uses `juce::AudioDeviceManager`
  with up to 16 inputs and 16 outputs.
  - Armed tracks record from input `n mod inputs`. Every track goes out on line output
    `n mod outputs`.
  - Armed tracks monitor their input while stopped or recording. Everything else plays
    from tape.
  - There is no gain stage, no mixing, and no added noise or hiss. At 48 kHz, playback
    is a bit-exact copy of the recorded input.
- **Meters:** the 16 meters show real per-track peak levels from the engine, with
  instant attack and a 20 dB/s fall.
- **Audio setup panel:** the AUDIO SETUP key opens JUCE's device selector. Any interface
  the OS exposes shows up there, including class-compliant USB interfaces such as the
  Scarlett 18i8 (3rd Gen).
- **Deck drawing** (`Source/ui/MachineView.*`), drawn to scale in inches:
  - supply and take-up reels: flange, tape pack, hub and rotating spokes;
  - tape path, computed as real tangent lines between the pack, tension rollers and guides;
  - head block with erase, record/sync and repro heads, which light up when active;
  - capstan, with a pinch roller that engages on PLAY and RECORD;
  - an end view of the 16 tracks across the 2-inch head stack, plus an engineering readout.
- **Tests:** `tests/CoreTests.cpp` (run with ctest). Its output is in `logs/core-tests.log`.

## Stubs and TODO hooks (not in this prototype)

`Source/hooks/FutureModules.h` holds interfaces only:

- tape-splicing edit mode, the only editing allowed (the waveform is only visible there);
- the LA-2A compressor model, the single compressor;
- tube and preamp stage models;
- the 16-channel mixer;
- VST3/VST2 hosting;
- the repro-head offset (playback currently reads at the sync head position).

Also not done yet:

- saving or loading reels to disk;
- ASIO;
- macOS and Windows builds. They are configured but not yet built or tested.

## Limits of this build

- Built and run on Linux only. This box has no sound card, so live audio-device I/O,
  including the Scarlett 18i8, has not been tested. The engine path was tested by
  calling the same `processBlock` with synthetic input.
- Sample rates other than 48 kHz work, but tape cells are interpolated linearly, so
  playback isn't bit-exact there.
