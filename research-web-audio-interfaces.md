# RESEARCH FINDINGS ONLY — not decisions. Luis decides.

**Date:** 2026-12-02  
**Subject:** How a browser-based DAW can read audio from, and send audio to, external USB audio interfaces on macOS and Windows.  
**Product context:** Santoyi DAR (Digital Audio Reel), web version at santoyi.com/DAR1. Reference interface: Focusrite Scarlett 18i8 (3rd Gen), 18-in / 8-out. See also `notes.md` section “Audio Interface Compatibility for BOTH Delivery Formats.”

This file is a log of what published specifications, browser documentation, vendor manuals, bug trackers, and published measurements say. It does not recommend a stack, a browser, or an architecture. Figures are taken only from sources opened for this research and are dated and linked. Where sources disagree or are old, both are kept.

---

## 1. Native desktop baseline (short)

A downloadable macOS/Windows application talks to an interface through the operating system’s audio layer, not through a web API.

### macOS — Core Audio, class-compliant USB

Apple’s USB audio driver enumerates devices that conform to the USB-IF Audio Device Class and exposes them to applications through Core Audio. Apple Technote TN3190 states that such devices connect to Mac (and iPad/iPhone) over USB when they follow the USB Audio Device Class specification, and it describes Apple’s built-in USB audio driver as the component that talks to those devices. ([TN3190: USB audio device design considerations](https://developer.apple.com/documentation/technotes/tn3190-usb-audio-device-design-considerations), first published 2025-10-07.)

Focusrite’s Scarlett 18i8 3rd Gen user guide states: “Third Generation Scarlett interfaces are class compliant on macOS: this means they are plug-and-play, so no need to install a driver if you are a Mac user.” The same guide says Focusrite Control 2 has a Mac installer as well, used for routing, monitor mixes, and hardware settings. It also states that Focusrite Control 2 can route input signals internally to the unit’s outputs so the user can “monitor the audio signals with ultra-low latency — before they arrive at your DAW.” ([Scarlett 18i8 3rd Gen overview](https://userguides.focusrite.com/hc/en-gb/articles/23031334942354-Scarlett-18i8-3rd-Gen-overview).)

### Windows — WASAPI, class driver, and ASIO

Microsoft documents the **Windows Audio Session API (WASAPI)** as the API that “enables client applications to manage the flow of audio data between the application and an audio endpoint device.” In the shared path, “the audio engine mixes the streams from the various applications.” ([About WASAPI](https://learn.microsoft.com/en-us/windows/win32/coreaudio/wasapi).)

Starting with Windows 10 version 1703, Microsoft ships a USB Audio 2.0 class driver (`usbaudio2.sys`). “When a compatible device is attached to the system, the driver is enabled. If a partner driver exists on the system or Windows Update, that driver is installed and overrides the class driver.” ([USB Audio 2.0 Drivers](https://learn.microsoft.com/en-us/windows-hardware/drivers/audio/usb-2-0-audio-drivers).)

Focusrite’s 18i8 3rd Gen guide states that the Windows installer for Focusrite Control 2 “contains the driver, so in either case, you only need to install Focusrite Control 2 to get up and running.” ([Scarlett 18i8 3rd Gen overview](https://userguides.focusrite.com/hc/en-gb/articles/23031334942354-Scarlett-18i8-3rd-Gen-overview).)

**ASIO** (Audio Stream Input/Output) is a Steinberg native audio interface for Windows applications. Steinberg describes it as fulfilling “the requirements of professional audio recording and playback by supporting variable bit depths and sample rates, multi-channel operation, and synchronization,” and distributes it as an SDK that native applications implement. ([About ASIO (Open Source license variant)](https://www.steinberg.net/developers/asiosdk-open/).)

### Why ASIO is not reachable from a browser

No Web standard loads an ASIO driver. Chromium’s Windows capture path, as published in the current `audio_low_latency_input_win.cc` source, is a WASAPI client: it includes `audioclient.h`, initializes “the audio stream between the client and the device using **shared mode**,” and talks to `IAudioClient` / `IAudioClient2`. ([Chromium `audio_low_latency_input_win.cc`, main branch as fetched 2026-12-02](https://chromium.googlesource.com/chromium/src/media/+/refs/heads/main/audio/win/audio_low_latency_input_win.cc).)

A web page therefore sees whatever device the browser has opened through the OS shared audio layer (Core Audio on macOS, WASAPI on Windows). It does not host a Steinberg ASIO driver, does not set that driver’s buffer size, and does not get the exclusive multi-client behavior a native DAW gets when it selects “Focusrite USB ASIO.”

---

## 2. Web Audio API and Media Capture: how a page opens an interface

A browser page does not open USB audio class endpoints itself. It asks the browser for a microphone-like input stream and, separately, for an output device.

### 2.1 Secure context

`MediaDevices.getUserMedia()` and `MediaDevices.enumerateDevices()` are available only in a **secure context**: HTTPS, or localhost. MDN: “This feature is available only in secure contexts (HTTPS), in some or all supporting browsers.” If the page is not secure, `getUserMedia` is rejected with `NotAllowedError` (“This will happen if the browsing context is insecure (that is, the page was loaded using HTTP rather than HTTPS)”). ([MDN: getUserMedia()](https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/getUserMedia); [MDN: enumerateDevices()](https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/enumerateDevices).)

### 2.2 `getUserMedia` and audio constraints

`navigator.mediaDevices.getUserMedia(constraints)` prompts for permission and, if granted, returns a `MediaStream` with audio (and/or video) tracks. For audio, the constraints object is a `MediaTrackConstraints` dictionary. Relevant members documented by MDN and the Media Capture specification:

- `deviceId` — request a specific device previously listed by `enumerateDevices()`. A bare value is a preference; `{ exact: id }` fails if that device is unavailable (`OverconstrainedError` / device not found).
- `echoCancellation`, `noiseSuppression`, `autoGainControl` — boolean (or more detailed) constraints that turn OS/browser voice-processing on or off.
- `channelCount` — requested channel count (“1 for monaural sound, 2 for stereo, and so forth”). Support is limited; see §3. MDN marks `channelCount` as “Limited availability.”
- Other constraints sometimes used: `sampleRate`, `latency`. Support varies by browser. audio.js.org notes that (as of their lab text) Firefox 153 “knows no `sampleRate`,” so an exact sample-rate constraint can be ignored there; they instruct checking `getSupportedConstraints()` and reading back `track.getSettings()`.

([MDN: getUserMedia()](https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/getUserMedia); [MDN: MediaTrackConstraints.channelCount](https://developer.mozilla.org/en-US/docs/Web/API/MediaTrackConstraints/channelCount); [MDN: Constraints](https://developer.mozilla.org/en-US/docs/Web/API/Media_Capture_and_Streams_API/Constraints); [audio.js.org lab: Recording audio in the browser](https://audio.js.org/lab/recording/).)

audio.js.org states that **Chrome turns `echoCancellation`, `noiseSuppression`, and `autoGainControl` on unless asked otherwise**, and that “`echoCancellation: false` alone turns the other two off with it; name all three.” Those processors are described as helping a voice on a call, and as changing the recorded sound (noise suppression lowers the floor between words; automatic gain brings a whisper and a shout closer together). ([audio.js.org lab](https://audio.js.org/lab/recording/).)

A typical music-oriented constraint object seen in published examples is of the form:

```js
navigator.mediaDevices.getUserMedia({
  audio: {
    deviceId: { exact: idFromEnumerateDevices },
    echoCancellation: false,
    noiseSuppression: false,
    autoGainControl: false,
    channelCount: 2  // a request; the browser may not honor a higher value — see §3
  }
})
```

The resulting `MediaStream` is usually connected into a Web Audio graph with `audioContext.createMediaStreamSource(stream)` (a `MediaStreamAudioSourceNode`).

### 2.3 `enumerateDevices`, labels, and permissions

`enumerateDevices()` returns `MediaDeviceInfo` objects (`kind` is `audioinput`, `audiooutput`, or `videoinput`) with `deviceId`, `label`, and `groupId`. MDN:

- “The returned list will omit any devices that are blocked by the document Permission Policy: `microphone`, `camera`, `speaker-selection` (for output devices), and so on.”
- “Other than default devices, only devices for which permission has been granted are ‘available’.”
- Device labels are empty until permission has been granted (MDN’s example shows blank labels until “one or more MediaStreams are active or persistent permissions are granted”).

Chrome’s `AudioContext.setSinkId` blog post states the same practical rule: “The list of media devices is exhaustive when the `"microphone"` permission is granted by the user. The list consists of default devices only when this permission is not granted.” ([MDN: enumerateDevices()](https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/enumerateDevices); [Chrome Developers: AudioContext.setSinkId()](https://developer.chrome.com/blog/audiocontext-setsinkid).)

An input and an output on the same hardware interface commonly share a `groupId`. audio.js.org notes this, and the Audio Output Devices API (below) uses “same group” as a way permission for output can be implied after input permission. ([audio.js.org lab](https://audio.js.org/lab/recording/); [MDN: Audio Output Devices API](https://developer.mozilla.org/en-US/docs/Web/API/Audio_Output_Devices_API).)

### 2.4 Output device selection: `AudioContext.setSinkId` and `HTMLMediaElement.setSinkId`

Historically, a Web Audio `AudioContext` played to the **system default output**. Hongchan Choi (Chrome Web Audio tech lead, W3C Audio WG co-chair) said in November 2021: “For web audio, you have to use getUserMedia for microphone input and the output simply goes to the system default audio device.” He described work then underway on an API to select the output device for an AudioContext. ([W3C/SMPTE workshop talk, 2021](https://www.w3.org/2021/03/media-production-workshop/talks/hongchan-choi-building-audio-apps.html).)

That API shipped as `AudioContext.setSinkId()` (and a `sinkId` constructor option). Chrome documents it as available **from Chrome 110**. It is a secure-context method. The page typically needs microphone permission (via `getUserMedia`) before non-default outputs appear in `enumerateDevices()`. The method can also take `{ type: "none" }` to process the graph without playing to any device. It may be blocked by a `speaker-selection` Permissions Policy. ([Chrome Developers: AudioContext.setSinkId()](https://developer.chrome.com/blog/audiocontext-setsinkid); [MDN: AudioContext.setSinkId()](https://developer.mozilla.org/en-US/docs/Web/API/AudioContext/setSinkId).)

**Browser support for `AudioContext.setSinkId`, per Can I Use (fetched 2026-12-02):**

| Engine | Status (Can I Use) |
|---|---|
| Chrome | Supported from 110 (listed through 161) |
| Edge | Supported from 110 (listed through 158) |
| Opera | Supported from 96 |
| Firefox | **Not supported** (listed through 164) |
| Safari (macOS and iOS) | **Not supported** (listed through 27.3; TP unknown) |

Source: [Can I Use: AudioContext.setSinkId](https://caniuse.com/mdn-api_audiocontext_setsinkid).

`HTMLMediaElement.setSinkId()` (for `<audio>` / `<video>`, not the Web Audio graph) has broader support:

| Engine | Status (Can I Use) |
|---|---|
| Chrome | Supported from 49 |
| Edge | Supported from 17 |
| Firefox | Supported from 116 |
| Safari | Supported from 18.4 (including current 27.x and iOS 18.4+) |

Source: [Can I Use: HTMLMediaElement.setSinkId](https://caniuse.com/mdn-api_htmlmediaelement_setsinkid). Choi’s 2021 talk noted that routing Web Audio through an audio element in order to use `HTMLMediaElement.setSinkId` involved extra buffering and was “not good for latency.”

`MediaDevices.selectAudioOutput()` is a separate method that shows a picker and grants permission for a chosen output. Can I Use (fetched 2026-12-02) lists it as **supported in Firefox 116+** and **not supported in Chrome, Edge, or Safari**. ([Can I Use: selectAudioOutput](https://caniuse.com/mdn-api_mediadevices_selectaudiooutput); [MDN: Audio Output Devices API](https://developer.mozilla.org/en-US/docs/Web/API/Audio_Output_Devices_API).)

### 2.5 `latencyHint`, `baseLatency`, `outputLatency`

`new AudioContext({ latencyHint })` accepts `"balanced"`, `"interactive"` (the default), `"playback"`, or a floating-point value in **seconds**. MDN: “The user agent may or may not choose to meet this request; check the value of `AudioContext.baseLatency` to determine the true latency after creating the context.” A numeric hint of `0` is used in several published low-latency experiments (see §7). There is also a newer `renderSizeHint` option (default render quantum 128 frames; can request `"hardware"` or a specific frame count). `sampleRate` can be requested in a range MDN states as 3000–768000 Hz; if omitted, “the new context's output device's preferred sample rate is used.” ([MDN: AudioContext() constructor / latencyHint](https://developer.mozilla.org/en-US/docs/Web/API/AudioContextOptions/latencyHint).)

`AudioContext.baseLatency` is the seconds of processing latency “incurred by the AudioContext passing an audio buffer from the AudioDestinationNode … into the host system's audio subsystem ready for playing.” MDN marks it Baseline widely available (since April 2021). ([MDN: baseLatency](https://developer.mozilla.org/en-US/docs/Web/API/AudioContext/baseLatency).)

`AudioContext.outputLatency` is “an estimation of the output latency of the current audio context”: seconds between the browser passing a buffer to the host audio subsystem and the first sample being “actually processed by the audio output device.” “It varies depending on the platform and the available hardware.” MDN marks it **Baseline 2025, newly available since March 2025**. ([MDN: outputLatency](https://developer.mozilla.org/en-US/docs/Web/API/AudioContext/outputLatency).)

These properties are **output-side estimates**. They are not a complete measured round-trip (input + processing + output). Ulf Hammarqvist (Soundtrap/Spotify, 2021) argued that input-path latency, extra buffering inside `MediaStreamAudioSourceNode`, and the exact meaning of `outputLatency` were not clearly the “full path” a DAW needs for compensation. ([W3C/SMPTE talk](https://www.w3.org/2021/03/media-production-workshop/talks/ulf-hammarqvist-audio-latency.html).)

---

## 3. Multichannel input and output

**No source opened for this research measured a browser successfully capturing all 18 inputs of a Scarlett 18i8.** The findings below are what specs, bugs, and browser source say about channel counts in general.

### 3.1 What the spec allows

The Media Capture specification’s `channelCount` constraint is not limited to 2. MDN: “The channel count is 1 for monaural sound, 2 for stereo, and so forth.” A caller can request `channelCount: { exact: 8 }` (or 18). Whether the request succeeds is an **implementation** question. ([MDN: channelCount](https://developer.mozilla.org/en-US/docs/Web/API/MediaTrackConstraints/channelCount).)

### 3.2 Chrome / Chromium — input

On 2024-11-22, a developer reported that `getUserMedia` with `channelCount: { exact: 8 }` on an 8-channel Windows virtual device raised `OverconstrainedError`, while values “less than or equal to 2” worked. Brad Isbell replied that this was not a spec issue: “At least under Chrome, the maximum channel count has been hardcoded to `2`. This artificial limitation has been preventing multichannel audio capture since `getUserMedia()` was first implemented,” and linked Chromium issue [40403559](https://issues.chromium.org/u/1/issues/40403559) and a then-current source line in `audio_low_latency_input_win.cc`. ([w3c/mediacapture-main#1021](https://github.com/w3c/mediacapture-main/issues/1021).) The Chromium issue tracker page itself required a sign-in when fetched on 2026-12-02, so its current ticket status was not independently read.

The Chromium Windows capture file fetched on 2026-12-02 (**current main branch**) still contains, in the `WASAPIAudioInputStream` constructor:

```text
DCHECK_LE(params.channels(), 2);
DCHECK(params.channel_layout() == CHANNEL_LAYOUT_MONO ||
       params.channel_layout() == CHANNEL_LAYOUT_STEREO ||
       params.channel_layout() == CHANNEL_LAYOUT_DISCRETE);
```

A nearby comment says “Chrome only supports a maximum number of input channels given by `media::kMaxConcurrentChannels`.” A later comment says raw WASAPI capture (`AUDCLNT_STREAMOPTIONS_RAW`) is “intentionally capped at 8” channels (`kMaxRawCaptureChannels = 8`), “while we support >8 channels for general audio processing,” with a note that higher counts were “not fully integrated.” Chromium `media/base/limits.h` (HEAD, fetched 2026-12-02) defines `kMaxChannels = 32` as “the limit for audio processing” and `kAbsoluteMaxChannels = 1024` as a hard upper bound for unusual devices. Those processing limits are not the same thing as what `getUserMedia` will actually open. ([Chromium `audio_low_latency_input_win.cc`](https://chromium.googlesource.com/chromium/src/media/+/refs/heads/main/audio/win/audio_low_latency_input_win.cc); [Chromium `limits.h`](https://chromium.googlesource.com/chromium/src/+/HEAD/media/base/limits.h).)

`DCHECK_*` assertions fire in debug builds; this research did not run a live Chrome test on an 18-channel interface. Combined with the 2024 report of `OverconstrainedError` at 8 channels, the documented picture is: **Chrome’s getUserMedia path has long treated 2 channels as the practical capture cap, and a 2-channel DCHECK remains in the Windows WASAPI input constructor on main as of this fetch.**

### 3.3 Firefox — input

Mozilla bug [1393401](https://bugzilla.mozilla.org/show_bug.cgi?id=1393401) (“Support audio capture with more than 2 channels in getUserMedia”) is **RESOLVED WORKSFORME**. Paul Adenot commented that multichannel capture “has been implemented a while back, but it depends on the OS. Please file a new bug if it doesn't work for you. I just tested and it works well here on macOS.” This research did not find a published test of an 18-input Focusrite through Firefox.

### 3.4 Safari / WebKit — input

WebKit bug [210231](https://bugs.webkit.org/show_bug.cgi?id=210231) (“No support for stereo audio streams with getUserMedia. No `channelCount` constraint”) was filed 2020-04-08 and was still **NEW** when fetched. The original report said that if a stereo source is selected, “the media request defaults to 1 channel and only takes the Left channel.” A comment dated **2026-09-17** (Luke Iannini) stated the issue was “still an open issue in late 2026 — limiting getUserMedia to 1 channel / monophonic audio.” That is a recent first-party-tracker comment, not a Safari release note.

### 3.5 Multichannel output

Web Audio output channel count is a different API from `getUserMedia`. `AudioDestinationNode.maxChannelCount` is “the maximum amount of channels that the physical device can handle.” `destination.channelCount` can be set between 0 and that value. MDN marks `maxChannelCount` as Baseline widely available (since April 2021). ([MDN: maxChannelCount](https://developer.mozilla.org/en-US/docs/Web/API/AudioDestinationNode/maxChannelCount).)

Whether a given interface’s 8 outputs actually appear in that number depends on the browser, OS channel labels, and (in Chrome 110+) whether `setSinkId` has selected that device rather than the default stereo speakers.

Chromium issue [561637136](https://issuetracker.google.com/issues/561637136) (filed 2026-09-15, later **Fixed / Verified**, build `153.0.8010.37`) is directly about this. A reporter using a **Focusrite Scarlett 4i4 4th Gen** (and a 6-channel macOS aggregate device) found that after `AudioContext.setSinkId` to the Scarlett, `destination.maxChannelCount` was **2**, even though macOS `system_profiler` reported 6 output channels. The channels were labelled `kAudioChannelLabel_Unknown`. After the reporter relabelled them to `kAudioChannelLabel_Discrete_0` through `Discrete_5`, `maxChannelCount` became 6 and `destination.channelCount = 4` succeeded. The issue was closed as fixed, with a note that the fix would take time to reach Stable. This is about **output** channel count on macOS when Core Audio channel labels are “Unknown,” not about capturing 18 inputs.

### 3.6 What this means for an 18i8, factually

- The hardware, to the OS, is an 18-in / 8-out USB interface (product and Focusrite documentation).
- On macOS it is class-compliant and appears to Core Audio without a vendor driver. On Windows, Focusrite’s installer supplies a vendor driver (used by native ASIO hosts).
- A browser does not use that ASIO driver. It asks `getUserMedia` for an `audioinput` device and plays back through the Web Audio destination (optionally `setSinkId` in Chromium).
- Published implementation evidence does not show a browser delivering all 18 inputs of an 18i8 to a web page. Chrome has a long-standing 2-channel capture limitation documented in 2024 and still reflected in a Windows DCHECK. Safari’s open WebKit bug (commented as still open in September 2026) describes capture as monophonic. Firefox engineering states multichannel capture exists and works on macOS, OS-dependent, without an 18i8 test in the sources opened here.
- Output of more than two channels is possible in the Web Audio graph when `maxChannelCount` reports it; a 2026 Chrome bug showed a Focusrite interface on macOS reporting only 2 until a channel-label issue was fixed in Chrome 153.

---

## 4. AudioWorklet, SharedArrayBuffer, cross-origin isolation, WebAssembly

`AudioWorklet` runs custom audio code on the Web Audio rendering thread (a dedicated audio thread, not the page’s main thread). The page loads a module with `audioContext.audioWorklet.addModule(...)` and then creates an `AudioWorkletNode`. MDN: it is used “to supply custom audio processing scripts that execute in a separate thread to provide very low latency audio processing,” and “your processor may benefit greatly from being built using WebAssembly.” Secure context required. ([MDN: AudioWorklet](https://developer.mozilla.org/en-US/docs/Web/API/AudioWorklet); [MDN: Using AudioWorklet](https://developer.mozilla.org/en-US/docs/Web/API/Web_Audio_API/Using_AudioWorklet).)

**Browser support for AudioWorklet, per Can I Use (fetched 2026-12-02):** Chrome 66+, Edge 79+, Firefox 76+, Safari 14.1+ (iOS Safari 14.5+). ([Can I Use: AudioWorklet](https://caniuse.com/mdn-api_audioworklet).)

Hongchan Choi (2021) described the same architecture: the graph renderer “is run by a dedicated high priority thread which is usually a real-time thread,” while AudioNodes on the main thread are garbage-collected objects; heavy main-thread allocation can still pressure the renderer. ([Choi talk](https://www.w3.org/2021/03/media-production-workshop/talks/hongchan-choi-building-audio-apps.html).)

**SharedArrayBuffer** and shared WebAssembly memory are how a page can share audio buffers between the main thread, Workers, and (in some designs) an AudioWorklet without copying. After Spectre, browsers gate this on **cross-origin isolation**. MDN: “To use shared memory your document must be in a secure context and cross-origin isolated.” The usual headers are:

```text
Cross-Origin-Opener-Policy: same-origin
Cross-Origin-Embedder-Policy: require-corp
```

The page can check `self.crossOriginIsolated`. Subresources then need CORP or CORS. Chrome desktop has required cross-origin isolation for SharedArrayBuffer since Chrome 92. AudioWorklet DSP can run WebAssembly *without* SharedArrayBuffer; the isolation headers are required when memory is *shared across threads*. ([MDN: SharedArrayBuffer](https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/SharedArrayBuffer); [web.dev: COOP and COEP](https://web.dev/articles/coop-coep).)

Emscripten documents a “Wasm Audio Worklets” integration so C/C++ compiled to WebAssembly can implement an AudioWorklet processor, with a runtime aimed at avoiding JavaScript garbage in the audio callback. ([Emscripten: Wasm Audio Worklets API](https://emscripten.org/docs/api_reference/wasm_audio_worklets.html).)

AudioWorklet does **not** by itself add extra hardware channels. It processes whatever channels the graph already has.

---

## 5. Browser permission model

Facts from MDN and Chrome documentation:

- `getUserMedia` and device enumeration require a **secure context** (HTTPS or localhost).
- The first audio capture call shows a **microphone permission prompt**. The user can ignore it; MDN notes the promise may never settle.
- Denial yields `NotAllowedError`. No matching device yields `NotFoundError`. An exact constraint the device cannot meet yields `OverconstrainedError`.
- Until permission is granted, `enumerateDevices()` generally hides labels and non-default devices (§2.3).
- Permissions can also be blocked by a Permissions-Policy header (`microphone`, `camera`, `speaker-selection`).
- Output-device APIs may require the `speaker-selection` policy and, for `selectAudioOutput()`, **transient user activation** (a click). Permission for a non-default output can also be implied if the user already granted `getUserMedia` for an input in the same `groupId`. ([MDN: Audio Output Devices API](https://developer.mozilla.org/en-US/docs/Web/API/Audio_Output_Devices_API).)

**Persistence differs by browser.** Chrome’s documentation of one-time permissions (rolled out from Chrome 116 on desktop for geolocation, camera, and microphone) describes four prompt choices: “Allow this time” (temporary), “Allow on every visit” (persistent), “Don't allow” (persistent block), or dismiss. A one-time grant expires when the page is closed/navigated away, after **16 hours**, if the user revokes it, or if the page is in the background for **at least 5 minutes** — except that camera/microphone may keep running in a background tab (Chrome shows a tab-strip indicator) and the 5-minute timer starts only after the site stops using the capability. The Permissions API reports both one-time and persistent grants as `granted`; after expiry the status returns to `prompt`. ([Chrome Developers: One-time permissions](https://developer.chrome.com/blog/one-time-permissions).)

The same Chrome article states that **Firefox** (example: Firefox 115 desktop) treats camera and microphone as one-time by default, with a checkbox to remember; and that **Safari 16** desktop (described there for geolocation) is one-time by default with an optional persist checkbox. Exact Safari microphone wording was not re-verified from an Apple page in this research.

Chrome also “removes permissions from sites users haven't recently visited,” independently of one-time permissions. ([Chrome Developers: One-time permissions](https://developer.chrome.com/blog/one-time-permissions).)

---

## 6. Emerging and adjacent standards — what each can and cannot do for audio streams

### Web MIDI API

Connects to MIDI input and output ports and sends/receives MIDI messages (`navigator.requestMIDIAccess()`). Secure context; user permission; optional `sysex`. It is **not an audio stream API**. It does not read analog inputs or drive analog outputs of a Scarlett. The 18i8’s MIDI DIN jacks, if used from a web page, would be this API (or a native MIDI stack in a desktop app), not Web Audio.

**Can I Use (fetched 2026-12-02):** Chrome 43+, Edge 79+, Firefox 108+, Opera 30+. **Safari: not supported** through 27.3 and TP (Can I Use notes a third-party macOS Safari extension, “Web MIDI for Safari,” as userland support, not WebKit). Amped Studio’s public blog likewise states “Safari is not fully supported because it lacks the Web MIDI API.” ([MDN: Web MIDI API](https://developer.mozilla.org/en-US/docs/Web/API/Web_MIDI_API); [Can I Use: Web MIDI](https://caniuse.com/midi); [Amped Studio: Online DAW vs Desktop DAW](https://ampedstudio.com/blog/online-daw-vs-desktop-daw/).)

### WebUSB

Lets a page talk to **non-class** USB devices after a user picker (`navigator.usb.requestDevice`). MDN: “USB devices … typically grouped into … device classes … are supported using the operating system's class driver”; WebUSB is aimed at devices that “don't fit into any class.” ([MDN: WebUSB API](https://developer.mozilla.org/en-US/docs/Web/API/WebUSB_API).)

The WebUSB protected-interface list, as quoted on the specification issue tracker, includes **`bInterfaceClass` 0x01 — Audio**, plus HID (0x03), Mass Storage (0x08), Video (0x0E), Audio/Video (0x10), and others. Claiming a protected interface is rejected (Chromium surfaces this as a SecurityError: “The requested interface implements a protected class”). **WebUSB therefore cannot take over a USB Audio Class interface** on an 18i8 in an ordinary website, and cannot be used as a back door around `getUserMedia`. ([WICG/webusb#201](https://github.com/WICG/webusb/issues/201), citing [the protected interface classes list](https://wicg.github.io/webusb/#protected-interface-classes).)

MDN marks WebUSB as experimental / limited availability (Chromium-family in practice; this research did not re-fetch a full Can I Use table).

### WebHID

Talks to Human Interface Devices (HID class, or HID over Bluetooth): buttons, knobs, some control surfaces. It is **not** an audio streaming API and does not open USB Audio Class endpoints. ([MDN: WebHID API](https://developer.mozilla.org/en-US/docs/Web/API/WebHID_API).)

### WebCodecs

Provides `AudioEncoder` / `AudioDecoder` and `AudioData` for efficient encode/decode of audio buffers. MDN: “There is no direct integration with the Web Audio API; however, the extracted `Float32Array` samples can be copied directly into an `AudioBuffer` for playback.” It does **not** open, enumerate, or bind live audio interface streams. Hammarqvist (Soundtrap, 2021) noted WebCodecs was useful but still left packetization/containerization to the application. ([MDN: WebCodecs API](https://developer.mozilla.org/en-US/docs/Web/API/WebCodecs_API); [Hammarqvist talk](https://www.w3.org/2021/03/media-production-workshop/talks/ulf-hammarqvist-audio-latency.html).)

### Audio Output Devices API

Covers `selectAudioOutput()`, `HTMLMediaElement.setSinkId()`, and (in the Web Audio spec) `AudioContext.setSinkId()`. It selects **which output device** plays audio. It does not add channels or reduce latency by itself. Support is uneven (§2.4): `AudioContext.setSinkId` is Chromium-only as of the Can I Use table fetched today; `selectAudioOutput` is Firefox-only on that same table; `HTMLMediaElement.setSinkId` is the most widely implemented of the three.

### Other proposals and platform notes (as stated by sources)

- Choi (2021) described fingerprinting concerns as the reason browsers do not freely expose channel count, sample rate, and buffer size, and mentioned a possible future “input device selection” API analogous to output-device selection. `getUserMedia`’s `deviceId` constraint is the input-selection mechanism that exists today. ([Choi talk](https://www.w3.org/2021/03/media-production-workshop/talks/hongchan-choi-building-audio-apps.html).)
- `AudioContext` `renderSizeHint` (documented on MDN’s AudioContext constructor page) is a newer way to request a render quantum other than 128 frames.
- `outputLatency` becoming Baseline in March 2025 is a partial response to the 2021 “we cannot see the real output delay” complaint; it is still an estimate, not a measured round trip.

---

## 7. Latency realities — measured figures from sources

Round-trip latency here means: sound leaves the browser’s output, comes back in through an input (loopback cable or microphone), and the delay is measured. It includes the browser, the OS, the driver, and the hardware. Figures are tied to the exact setup and date. They are not a promise of what an 18i8 will measure on a given machine in 2026.

### 7.1 WAC 2025 / weblatencytest (100-run MLS tests)

Gil Panal, Gaël Richard, and Aurélien David, *A Maximum Length Sequence–Based Method for Robust Round-Trip Latency Estimation in online Digital Audio Workstations*, Web Audio Conference 2025, [doi:10.5281/zenodo.17642262](https://doi.org/10.5281/zenodo.17642262); data also in the [weblatencytest README](https://github.com/gilpanal/weblatencytest/). Method: MLS playback/record and cross-correlation; 100 consecutive tests; mean / std / min / max in milliseconds.

| System / browser | Mean (ms) | Std. dev. (ms) | Min (ms) | Max (ms) |
|---|---:|---:|---:|---:|
| **Lenovo, Windows 10 — Edge** | 60.82 | 6.06 | 55.23 | 96.00 |
| **Lenovo, Windows 10 — Chrome** | 62.84 | 2.44 | 61.42 | 73.42 |
| **Lenovo, Windows 10 — Firefox** | 104.65 | 0.00 | 104.65 | 104.65 |
| **MacBook Pro 2021 — Safari** | 100.02 | 0.00 | 100.02 | 100.02 |
| **MacBook Pro 2021 — Chrome** | 52.33 | 1.14 | 49.98 | 52.88 |
| **MacBook Pro 2021 — Firefox** | 38.89 | 0.00 | 38.89 | 38.89 |
| HP Ubuntu 22.04 — Chrome | 64.50 | 7.94 | 49.37 | 85.17 |
| HP Ubuntu 22.04 — Firefox | 65.69 | 0.00 | 65.69 | 65.69 |

The authors note Firefox’s standard deviation was often zero (stable from run to run), while Chromium-based browsers showed more variability (about 8 ms std on some Ubuntu/Windows setups). They also note a ~40 ms swing on Windows Edge (55–96 ms) as a problem for one-shot latency compensation. These tests used the browsers’ audio path as configured by the test app; the README does not claim an 18i8 was the device under test.

The same paper compared **compensation accuracy inside several online DAWs on Firefox** (MLS before compensation, the DAW’s own estimate, MLS after compensation; target after compensation is 0 ms). Selected rows:

| Device / DAW | MLS no comp. (ms) | DAW’s estimate (ms) | MLS after comp. (ms) |
|---|---:|---:|---:|
| Windows 10 — Amped Studio | 55.77 | 146 | −7.96 |
| Windows 10 — BandLab | 131.42 | 147 | −14.56 |
| Windows 10 — Soundtrap | −90.79 | 314 | −179.08 |
| MacBook Pro 2021 — BandLab | 38.71 | 38 | 0.73 |
| MacBook Pro 2021 — Soundtrap | −184 | 232 | −194.24 |
| Ubuntu — Amped Studio | 38.05 | 69 | −11.38 |
| Ubuntu — BandLab | 65.12 | 139 | −73.85 |

Footnotes in the source: Soundtrap applies a default compensation before its latency test; Amped Studio’s Settings default compensation was 20 ms on Ubuntu/macOS and 80 ms on Windows; “Recording from mic not working for Firefox in macOS” for Amped Studio in that test (so no Mac/Amped row). Negative “no comp.” values for Soundtrap reflect that default compensation already being on.

### 7.2 Earlier Mac measurements (Jeff Tk, 2020; LessWrong write-up)

On a 2017 MacBook Pro (10.14.6), with an AudioWorklet echo and a phone recording of a tap, Jeff Tk first measured Reaper 15 ms, Firefox 62 ms, Chrome 124 ms, with Chrome’s delay **not stable** (later stretches from 78 ms up to 163 ms). After setting `AudioContext({ latencyHint: 0 })` and `getUserMedia` constraints `echoCancellation: false`, `noiseSuppression: false`, `autoGainControl: false`, and `latency: 0`: **Reaper 11 ms, Firefox 14 ms, Chrome as low as 19 ms and as high as 41 ms** (still inconsistent). ([AudioWorklet Latency: Firefox vs Chrome](https://www.jefftk.com/p/audioworklet-latency-firefox-vs-chrome), 2020-05-06, update 2020-05-07.)

A related LessWrong post (same author, 2016 15" MacBook, OS X 11.1) measured default `getUserMedia({audio:true})` + default `AudioContext` at **~67 ms Chrome and ~55 ms Firefox**, and the low-latency constraints above at **~19 ms Chrome and ~14 ms Firefox**. The same post noted that `MediaTrackSettings.latency` (Chrome) always returned `0.01` (10 ms) in his testing, and `AudioContext.outputLatency` (then Firefox-only) returned “implausibly low numbers, less than half of the end-to-end latency.” ([Browser audio latency](https://www.lesswrong.com/posts/ooXEzrX7Y9Go6D7st/browser-audio-latency).)

### 7.3 Focusrite Gen 3, Mac, Chrome and Firefox (micbuffa)

The WAlatencyCompensation README reports a hardware-recorder measurement (one mic on a guitar body, one in front of the speakers) “On a Mac OS + Focusrite gen3 audio card, we measured **19–23 ms on both chrome and FF**, using a 128 sample audio buffer.” It also states that `baseLatency` in Chrome reflected the buffer (`128/44100` ≈ 3 ms) while “FF returns 0.” The exact Scarlett model (e.g. whether it was an 18i8) is not named. ([micbuffa/WAlatencyCompensation](https://github.com/micbuffa/WAlatencyCompensation).)

### 7.4 Industry statements (not lab tables)

Ulf Hammarqvist, Soundtrap/Spotify, November 2021: “we can see something like **30 ms best case round-trip latency**, which is passable for monitoring purposes, but not great. … **10 ms is a good target**, that really is decent.” He distinguished live monitoring latency from *recording latency compensation* (aligning later takes), which needs a known, stable round trip and a known arrival time for recorded samples. ([Hammarqvist talk](https://www.w3.org/2021/03/media-production-workshop/talks/ulf-hammarqvist-audio-latency.html).)

Choi (Chrome, 2021) said Chrome was “not particularly doing well in [the] audio latency department,” that the browser must support many platforms (so “spreading thin”), and that Web Audio shares infrastructure with WebRTC and media playback, which prefer more buffering for resilience. ([Choi talk](https://www.w3.org/2021/03/media-production-workshop/talks/hongchan-choi-building-audio-apps.html).)

Soundtrap’s current help article (updated 2026-08-05) states that “real-time monitoring latency cannot be completely eliminated,” that “Mac OS tends to experience less latency compared to … Windows or Chromebook,” and that “Your browser may introduce delay while monitoring audio.” ([How to Fix Latency Issues in Soundtrap](https://support.soundtrap.com/hc/en-us/articles/26663690434066-How-to-Fix-Latency-Issues-in-Soundtrap); [What Browsers Does Soundtrap Support?](https://support.soundtrap.com/hc/en-us/articles/205664381-What-Browsers-Does-Soundtrap-Support).)

### 7.5 Reading the spread

Published best-case Mac figures with processing off and a small buffer sit around the mid-teens to low-twenties of milliseconds (Jeff Tk 2020; micbuffa Focusrite Gen 3). A 2025 100-run MLS suite on a MacBook Pro 2021 reported higher means (Firefox 39 ms, Chrome 52 ms, Safari 100 ms) under that test’s conditions. Windows means in that 2025 suite were about 61–63 ms for Edge/Chrome and 105 ms for Firefox, with more run-to-run variation in Chromium. Turning off echo cancellation / noise suppression / auto gain, and passing `latencyHint: 0`, is repeatedly described as the difference between “default call-style” latency and the lower figures.

---

## 8. What professional web DAWs state they do

All of the products below run in a browser (sometimes with an optional native helper). None of the official pages opened for this research claim ASIO hosting inside the browser tab itself.

### Amped Studio

- Browser-based DAW; official comparison page recommends **Chrome, Edge, or Opera** on Windows or Mac. “Safari is not fully supported because it lacks the Web MIDI API.” ([Online DAW vs Desktop DAW](https://ampedstudio.com/blog/online-daw-vs-desktop-daw/), published 2026-10-05.)
- Settings include **Buffer Size** (lower values “reduce latency but increase CPU load”; resulting latency shown in milliseconds), **Input for Audio Recording** (“microphone or audio interface”), and **Recording Latency Compensation** with a **Calibrate** button and a manual slider. ([Amped Studio Manual: Settings](https://ampedstudio.com/manual/settings/).)
- **VST Remote** is a native host application for Windows or Mac that “allows you to load and play your locally installed desktop VST plugins directly within the browser-based Amped Studio.” The user installs and leaves it running; the browser tab reconnects after reload. The manual states “you can currently only use one VST plugin per project.” This helper is documented as a **plugin** bridge, not as an ASIO/Core Audio replacement for the browser’s own I/O. ([Amped Studio Manual: VST Remote](https://ampedstudio.com/manual/vst-remote/).)
- The WAC 2025 test could not record from the mic in Amped Studio on Firefox/macOS (authors’ footnote).

### Soundtrap (Spotify)

- “Soundtrap works with any audio interfaces that are properly connected and recognized by your computer or device.” “Any audio interface that supports ASIO or WASAPI (Windows) and Core Audio (MacOS) can be used in the Soundtrap studio.” A “2-channel plug-and-play (PnP) USB audio interface should work across most (if not all) devices.” USB mics can be used without a separate interface. ([What Audio Interface Should I Use with Soundtrap?](https://support.soundtrap.com/hc/en-us/articles/205504062-What-Audio-Interface-Should-I-Use-with-Soundtrap), updated 2026-07-24.)  
  The wording is that the *interface* should support those OS APIs (i.e., be recognized by the computer). It is not a claim that the Soundtrap *browser tab* loads an ASIO driver.
- Browser support table (updated 2026-07-28): monitoring, audio input, and MIDI marked for Mac+Chrome, Windows+Chrome, Windows+Edge; Mac+Safari has monitoring and audio input, with MIDI via “the jazz plugin”; Chrome is “recommended.” Note: “Recording may have higher latency. Your browser may introduce delay while monitoring audio.” ([What Browsers Does Soundtrap Support?](https://support.soundtrap.com/hc/en-us/articles/205664381-What-Browsers-Does-Soundtrap-Support).)
- Latency help (updated 2026-08-05): enable **Low Latency Mode** (temporarily disables latency-inducing effects); **Calibrate** on a Voice & Mic track; on Windows, “Reduce buffer size in your audio interface settings … between 64 and 128 samples,” use the interface for both input and output; on Mac, “Use an audio interface that supports Core Audio.” There is a **Soundtrap Desktop App**, offered “To reduce browser-based latency,” downloadable from the account’s Download tab / `www.soundtrap.com/home/creator/apps`. The help page does not describe that app’s I/O stack (ASIO vs. the same Chromium path). ([How to Fix Latency Issues in Soundtrap](https://support.soundtrap.com/hc/en-us/articles/26663690434066-How-to-Fix-Latency-Issues-in-Soundtrap).)
- Hammarqvist (2021) said Soundtrap implements “multi-track with … recording and editing … software instruments … audio effects” using “Web Audio, Web MIDI, MediaRecorder, MediaStream.”
- WAC 2025 found Soundtrap’s built-in compensation already applied before their test, and large residual errors after (see table in §7.1).

### BandLab

- “You'll need a USB mic or use an audio interface.” **“Studio Web only supports up to 2 channels per track (Channel 1, Channel 2, Channel 1 + 2).”** The user picks Input Device and Input Channel on a Voice/Audio, Guitar, or Bass track. ([Connecting Instruments and Microphones](https://help.bandlab.com/hc/en-us/articles/115002960114-Connecting-Instruments-and-Microphones), page date November 27, 2026 in the fetch.)
- Latency help describes an in-Studio **Latency Test** (Tools → Latency Test; unplug headphones, play through speakers, mic close to the speaker) and a manual millisecond field. Bluetooth is called out as adding “an impractical amount of latency.” The Android-app section (not the web section) says results “within the 0 to 30ms range” are “a much more manageable latency that you can monitor via headphones.” ([Fixing Latency](https://help.bandlab.com/hc/en-us/articles/115002959414-Fixing-Latency), updated 2026-10-12.)
- WAC 2025: after compensation, residual was 0.73 ms on the MacBook Pro 2021 test and −14.56 ms on Windows 10 / Firefox.

### Soundation

- Record flow: add an Audio channel, “If you have multiple microphones or interfaces, set the desired input source in the bottom panel,” then record. “When recording audio in Chrome you have to allow recording in any pop-up from Chrome asking for permission to use your mic or audio interface.” The marketing page says recording is “Compatible with all Chrome computers.” A first-time recording “guide to calibrate the studio for minimum latency” is mentioned; no published channel-count ceiling was found on the page opened. ([Record audio online](https://soundation.com/studio-tools/record-audio).)

### Audiotool

- Add an Audio Track, arm it, “Click More → Select Audio Input to choose your preferred input device and channel,” then **Latency Correction** (More → Latency Correction). “Redo the latency correction if any part of your audio setup changes, such as switching to a different audio interface … or modifying audio buffer settings.” Real-time monitoring is listed as a feature. ([Record Audio – Audiotool Help](https://www.audiotool.com/help/get-started/record-audio).)
- **VST Bridge** is a native companion app (Windows, macOS, Linux AppImage) that “connects the web-based DAW to VST3 plugins on your computer” and “carries audio and plugin processing on your machine.” One bridge instance connects to one DAW session. Troubleshooting: “You can potentially reduce general recording- and input latency by choosing the correct settings in the `Host`, `Device` and `Blocksize` dropdowns. … The lowest and best latency is achieved with a block size of 128. Audio recording latency can be worse with the VST Bridge than without, even with ideal block size and input latency correction.” Linux: “requires Jack, ALSA, or PulseAudio”; “The best latency is achieved with Jack.” ([VST Bridge – Audiotool Help](https://www.audiotool.com/help/vst-bridge).) This is a documented case of a **native helper that also exposes Host / Device / Blocksize**, i.e., a path around the browser’s own device layer for the plugin/hosted audio, with its own latency caveats.

### Pattern across these products

Public help pages describe: pick an input that the **computer already recognizes**, allow the browser microphone prompt, offer a **calibrate / latency test** because reported latency is incomplete or wrong, suggest wired (not Bluetooth) connections, and — in several cases — ship a **native companion** (VST hosting, or a “desktop app” to reduce browser latency). BandLab’s web studio documents a **2-channel-per-track** cap. No official page opened here claimed capture of 18 simultaneous hardware inputs in the browser tab.

---

## 9. Workarounds seen in the wild (neutral descriptions)

These are approaches published products and projects use. This section does not rank them.

1. **Stay in the browser, use the Media / Web Audio path.** `getUserMedia` + `AudioWorklet` + (where supported) `AudioContext.setSinkId`. Voice processing turned off. `latencyHint` / small render quantum. A built-in loopback calibrator to shift recorded regions. This is what Soundtrap, BandLab, Soundation, Amped (without VST Remote), and Audiotool (without VST Bridge) document for basic recording.

2. **Hardware direct monitoring.** Focusrite Control 2 can route 18i8 inputs to outputs “before they arrive at your DAW.” The player hears the input with the interface’s own latency; the DAW still records through whatever delay the computer path has, and compensation (if any) is applied after the fact. Several web DAWs tell users to use the interface for both input and output and to avoid monitoring through Bluetooth.

3. **Native companion / helper process.** A locally installed app hosts VSTs and/or talks to the OS audio API, and the browser connects to it (examples: Amped VST Remote; Audiotool VST Bridge, which documents Host/Device/Blocksize and a local connection; Soundtrap Desktop App, documented only as reducing “browser-based latency”). Transports used in the wild for this pattern include a local socket the page connects to on startup (Audiotool: the DAW “will try to connect to the VST Bridge on startup”). Public pages for these products do not all spell out WebSocket vs. other IPC.

4. **Desktop wrapper around a Chromium view (Electron and similar).** The UI can be a web app, but unless the wrapper adds a native audio module, I/O is still Chromium’s WASAPI/Core Audio path (the same limits as Chrome). ASIO would require a separate native host talking to the Steinberg SDK, not `getUserMedia`. This research did not fetch a primary Electron issue thread; the architectural fact follows from Chromium being the audio engine inside such a wrapper.

5. **Tauri / system webview wrappers.** Same split: the webview provides `getUserMedia`; any ASIO or exclusive-mode path would be native code beside the webview. No Tauri-vendor page was opened that claimed extra audio-interface privileges for the webview itself.

6. **Progressive Web App (installable website).** An installed PWA is still a website. The sources opened for this research do not describe additional audio-device APIs for PWAs beyond ordinary `getUserMedia` / Web Audio. Permission and secure-context rules still apply.

7. **Virtual devices / aggregate devices.** Developers have used virtual cables and macOS aggregate devices in tests (see Chromium issue 561637136 and the 8-channel Virtual Audio Cable report in mediacapture-main#1021). Those are OS-level routing tricks; they do not lift a browser’s own channel cap if the browser still opens a 2-channel stream.

---

## 10. Short glossary

**Class-compliant (USB audio)** — The interface speaks the standard USB Audio Device Class, so the operating system’s built-in driver can run it. Focusrite documents 3rd Gen Scarletts as class-compliant on macOS. Windows may still use a vendor driver when one is installed.

**Core Audio** — macOS’s system audio framework. Native apps, and Apple’s USB audio driver, show up here. Browsers on Mac also go through it.

**WASAPI** — Windows Audio Session API. The usual way Windows apps (including Chrome) send and receive audio. In shared mode, Windows mixes several apps together.

**ASIO** — Steinberg’s native Windows audio interface for applications that load an ASIO driver (for example “Focusrite USB ASIO”). Low latency and many channels in desktop DAWs. Not a web API; not used by Chromium’s published Windows capture code.

**Web Audio API** — The browser’s graph of audio nodes (gain, filters, worklets, destination). An `AudioContext` is one such graph.

**getUserMedia** — The browser call that asks permission and returns a live `MediaStream` from a microphone or interface input. This is how a web page receives analog/USB input.

**enumerateDevices** — Lists the computer’s audio/video devices. Names are typically hidden until the user has allowed the microphone.

**AudioWorklet** — Custom audio code that runs on the browser’s audio thread, in small blocks (often 128 samples). Can run JavaScript or WebAssembly.

**SharedArrayBuffer / cross-origin isolation** — A way for threads to share the same memory. Browsers allow it only if the site sends COOP/COEP headers (`crossOriginIsolated === true`), a defense against Spectre-style attacks.

**baseLatency / outputLatency** — Numbers, in seconds, that the AudioContext reports about its own output path. They are estimates, not a full measured round trip through the interface.

**Round-trip latency** — Time from a sound leaving the output to the same sound being recorded at the input. This is what calibration tests measure.

**Echo cancellation / noise suppression / auto gain** — Voice-call processors the browser or OS may insert on the input. They add delay and change the sound. Music-oriented examples turn them off.

**Secure context** — A page on HTTPS (or localhost). Microphone access and several other APIs are refused on plain HTTP.

**setSinkId** — A method to choose which output device plays sound (`AudioContext.setSinkId` or the older `HTMLMediaElement.setSinkId`). Support is not the same in every browser.

**Channel count** — How many separate audio paths (e.g. 18 inputs on an 18i8). The USB device may have many; the browser may still deliver only one or two to the page.

**Direct / hardware monitoring** — Hearing yourself from the interface’s own mixer, not through the computer. Lower delay; the DAW still records through the computer path.

**Companion / helper app** — A small program installed on the computer that a website talks to, often to run VSTs or to use native audio I/O the browser does not expose.

**WebUSB / WebHID / Web MIDI / WebCodecs** — Other web APIs. MIDI is for musical-instrument control messages, not audio. WebUSB is blocked from USB Audio class interfaces. WebHID is for buttons and similar controls. WebCodecs compresses or decompresses audio buffers; it does not open the interface.

---

## Sources opened for this research (2026-12-02)

Specifications and documentation:

- [MDN: MediaDevices.getUserMedia()](https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/getUserMedia)
- [MDN: MediaDevices.enumerateDevices()](https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/enumerateDevices)
- [MDN: MediaTrackConstraints.channelCount](https://developer.mozilla.org/en-US/docs/Web/API/MediaTrackConstraints/channelCount)
- [MDN: Capabilities, constraints, and settings](https://developer.mozilla.org/en-US/docs/Web/API/Media_Capture_and_Streams_API/Constraints)
- [MDN: AudioContext.setSinkId()](https://developer.mozilla.org/en-US/docs/Web/API/AudioContext/setSinkId)
- [MDN: AudioContext() / latencyHint](https://developer.mozilla.org/en-US/docs/Web/API/AudioContextOptions/latencyHint)
- [MDN: AudioContext.baseLatency](https://developer.mozilla.org/en-US/docs/Web/API/AudioContext/baseLatency)
- [MDN: AudioContext.outputLatency](https://developer.mozilla.org/en-US/docs/Web/API/AudioContext/outputLatency)
- [MDN: AudioDestinationNode.maxChannelCount](https://developer.mozilla.org/en-US/docs/Web/API/AudioDestinationNode/maxChannelCount)
- [MDN: Audio Output Devices API](https://developer.mozilla.org/en-US/docs/Web/API/Audio_Output_Devices_API)
- [MDN: HTMLMediaElement.setSinkId()](https://developer.mozilla.org/en-US/docs/Web/API/HTMLMediaElement/setSinkId)
- [MDN: AudioWorklet](https://developer.mozilla.org/en-US/docs/Web/API/AudioWorklet)
- [MDN: Using AudioWorklet](https://developer.mozilla.org/en-US/docs/Web/API/Web_Audio_API/Using_AudioWorklet)
- [MDN: SharedArrayBuffer](https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/SharedArrayBuffer)
- [MDN: Web MIDI API](https://developer.mozilla.org/en-US/docs/Web/API/Web_MIDI_API)
- [MDN: WebUSB API](https://developer.mozilla.org/en-US/docs/Web/API/WebUSB_API)
- [MDN: WebHID API](https://developer.mozilla.org/en-US/docs/Web/API/WebHID_API)
- [MDN: WebCodecs API](https://developer.mozilla.org/en-US/docs/Web/API/WebCodecs_API)
- [Chrome Developers: AudioContext.setSinkId()](https://developer.chrome.com/blog/audiocontext-setsinkid)
- [Chrome Developers: One-time permissions](https://developer.chrome.com/blog/one-time-permissions)
- [web.dev: Making your website "cross-origin isolated" using COOP and COEP](https://web.dev/articles/coop-coep)
- [Can I Use: AudioContext.setSinkId](https://caniuse.com/mdn-api_audiocontext_setsinkid)
- [Can I Use: HTMLMediaElement.setSinkId](https://caniuse.com/mdn-api_htmlmediaelement_setsinkid)
- [Can I Use: MediaDevices.selectAudioOutput](https://caniuse.com/mdn-api_mediadevices_selectaudiooutput)
- [Can I Use: AudioWorklet](https://caniuse.com/mdn-api_audioworklet)
- [Can I Use: Web MIDI](https://caniuse.com/midi)
- [Apple TN3190: USB audio device design considerations](https://developer.apple.com/documentation/technotes/tn3190-usb-audio-device-design-considerations)
- [Microsoft: About WASAPI](https://learn.microsoft.com/en-us/windows/win32/coreaudio/wasapi)
- [Microsoft: USB Audio 2.0 Drivers](https://learn.microsoft.com/en-us/windows-hardware/drivers/audio/usb-2-0-audio-drivers)
- [Steinberg: About ASIO](https://www.steinberg.net/developers/asiosdk-open/)
- [Emscripten: Wasm Audio Worklets API](https://emscripten.org/docs/api_reference/wasm_audio_worklets.html)

Browser engine source and bugs:

- [Chromium media/audio/win/audio_low_latency_input_win.cc (main, fetched 2026-12-02)](https://chromium.googlesource.com/chromium/src/media/+/refs/heads/main/audio/win/audio_low_latency_input_win.cc)
- [Chromium media/base/limits.h (HEAD)](https://chromium.googlesource.com/chromium/src/+/HEAD/media/base/limits.h)
- [w3c/mediacapture-main#1021 (channelCount > 2, Nov 2024)](https://github.com/w3c/mediacapture-main/issues/1021)
- [Chromium issue 561637136 (macOS maxChannelCount / Focusrite, 2026)](https://issuetracker.google.com/issues/561637136)
- [Mozilla bug 1393401 (multichannel getUserMedia)](https://bugzilla.mozilla.org/show_bug.cgi?id=1393401)
- [WebKit bug 210231 (Safari getUserMedia channelCount / mono)](https://bugs.webkit.org/show_bug.cgi?id=210231)
- [WICG/webusb#201 (protected interface classes, including Audio 0x01)](https://github.com/WICG/webusb/issues/201)

Vendor and product pages:

- [Focusrite: Scarlett 18i8 3rd Gen overview](https://userguides.focusrite.com/hc/en-gb/articles/23031334942354-Scarlett-18i8-3rd-Gen-overview)
- [Amped Studio Manual: Settings](https://ampedstudio.com/manual/settings/)
- [Amped Studio Manual: VST Remote](https://ampedstudio.com/manual/vst-remote/)
- [Amped Studio: Online DAW vs Desktop DAW](https://ampedstudio.com/blog/online-daw-vs-desktop-daw/)
- [Soundtrap: What Audio Interface Should I Use](https://support.soundtrap.com/hc/en-us/articles/205504062-What-Audio-Interface-Should-I-Use-with-Soundtrap)
- [Soundtrap: How to Fix Latency Issues](https://support.soundtrap.com/hc/en-us/articles/26663690434066-How-to-Fix-Latency-Issues-in-Soundtrap)
- [Soundtrap: What Browsers Does Soundtrap Support](https://support.soundtrap.com/hc/en-us/articles/205664381-What-Browsers-Does-Soundtrap-Support)
- [BandLab: Connecting Instruments and Microphones](https://help.bandlab.com/hc/en-us/articles/115002960114-Connecting-Instruments-and-Microphones)
- [BandLab: Fixing Latency](https://help.bandlab.com/hc/en-us/articles/115002959414-Fixing-Latency)
- [Soundation: Record audio online](https://soundation.com/studio-tools/record-audio)
- [Audiotool: Record Audio](https://www.audiotool.com/help/get-started/record-audio)
- [Audiotool: VST Bridge](https://www.audiotool.com/help/vst-bridge)

Measurements and workshops:

- [weblatencytest README / WAC 2025 table](https://github.com/gilpanal/weblatencytest/) and [doi:10.5281/zenodo.17642262](https://doi.org/10.5281/zenodo.17642262)
- [Jeff Tk: AudioWorklet Latency, Firefox vs Chrome (2020)](https://www.jefftk.com/p/audioworklet-latency-firefox-vs-chrome)
- [LessWrong: Browser audio latency](https://www.lesswrong.com/posts/ooXEzrX7Y9Go6D7st/browser-audio-latency)
- [micbuffa/WAlatencyCompensation README](https://github.com/micbuffa/WAlatencyCompensation)
- [Ulf Hammarqvist, Soundtrap/Spotify, W3C/SMPTE workshop 2021](https://www.w3.org/2021/03/media-production-workshop/talks/ulf-hammarqvist-audio-latency.html)
- [Hongchan Choi, Google, W3C/SMPTE workshop 2021](https://www.w3.org/2021/03/media-production-workshop/talks/hongchan-choi-building-audio-apps.html)
- [audio.js.org lab: Recording audio in the browser](https://audio.js.org/lab/recording/)


---

# Multichannel workaround research (post-decision 2026-12-02)

**Context.** Luis decided (crossroads Q1, 2026-12-02) that the web version at santoyi.com/DAR1 must go after a multichannel workaround and must not accept the browser's 2-channel (Chrome) / mono (Safari) input limit. Target: all 18 inputs of a Focusrite Scarlett 18i8 3rd Gen, on macOS and Windows.
**Rules applied (Luis, 2026-12-02):** pick the most commonly praised or best-rated option; BUT if a clearly better option exists on latency, channel count, or fidelity and is less commonly adopted, do not auto-pick the popular one. Write a crossroads question contrasting them instead. Auto-pick only when the most praised option is also the best.
**What this section is:** findings from pages opened on 2026-12-02 (box time, Pacific). Nothing below was measured on real hardware: the box has no sound card and no browser. Where a source was only a search-result snippet and the page itself was not opened, that is stated. Short attributed facts only; nothing copied at length.

## A. Two facts that frame every option

1. **Windows: even a native non-ASIO app does not see 18 inputs by default.** Focusrite's support page (updated 2026-04-10) says that on Windows, with the latest USB driver, “a single Playback device and a single Recording device will appear in non-ASIO applications,” and extra channels must be exposed by hand through Focusrite Notifier → “Expose/Hide Windows Channels.” Apps with ASIO support get “all input and output channels … by default.” Focusrite's ASIO/WDM article (updated 2026-11-30) groups WASAPI with the non-ASIO “WDM” types and calls ASIO the preferred type for “high channel counts.” So on Windows, any path that goes through WASAPI (which is what Chromium uses) is the wrong layer for “all 18 inputs”; ASIO is the layer that exposes all of them. ([Expose/Hide Windows Channels](https://support.focusrite.com/hc/en-gb/articles/360010711620-Expose-Hide-Windows-Channels-for-non-ASIO-Windows-apps); [ASIO vs WDM](https://support.focusrite.com/hc/en-gb/articles/360013509640-What-do-the-terms-ASIO-and-WDM-mean).)
2. **macOS: the 18i8 3rd Gen is class compliant** (see §1 above), so Core Audio sees it without a vendor driver. A native app can open its channels through Core Audio. This research did not find a source that tests all 18 inputs through Core Audio on a Mac, so that is stated by Focusrite's guide, not independently confirmed.

## B. Option-by-option findings

### B1. `getUserMedia` with `channelCount` above 2 (browser only)

- **Chrome/Chromium — does not work today.** Chromium `AudioManagerBase::MakeAudioInputStream` (main branch, fetched 2026-12-02) defines `constexpr int kMaxInputChannels = 3;` and returns no stream when `params.channels() > kMaxInputChannels`. That check sits in the cross-platform base class, so it applies on macOS and Windows alike. The Windows WASAPI capture file on main still has `DCHECK_LE(params.channels(), 2)`. A 2024 report (w3c/mediacapture-main#1021) saw `OverconstrainedError` at `channelCount: {exact: 8}`, and a commenter wrote that the cap “has been hardcoded to 2” since `getUserMedia` was first implemented. A separate 2024 report on node-web-audio-api (#74) says an 18-input device reported 2 and `18`, `{exact: 18}`, `{ideal: 18}` were all ignored. Newer Chromium comments about up to `kMaxChannels = 32` and raw capture “capped at 8” describe processing limits, not what `getUserMedia` opens (no source opened shows a live 8+ channel capture succeeding). The Chromium issue 40403559 page needs a sign-in, so its current status was not read. Chromium's own old issue 453876 (2015) said the same: multichannel devices deliver a summed stereo.
- **Firefox — maybe, OS-dependent, untested on an 18i8.** Mozilla bug 1393401 closed WORKSFORME; Paul Adenot: implemented “a while back, but it depends on the OS,” tested on macOS. No source opened tests Windows or an 18-input device. Firefox has a pref `media.getusermedia.channels` (via a 2018 StackOverflow answer quoting docs; page snippet only).
- **Safari — does not work.** WebKit bug 210231 still NEW; a comment dated 2026-09-17 says capture is still limited to 1 channel (§3.4 above). Addpipe (2026-05-28) also states Safari supports only 1-channel audio.
- **Windows caveat:** even if a browser lifted its cap, Chromium's path is WASAPI, and Focusrite exposes a single recording device in non-ASIO apps (fact A1).
- **Latency:** n/a (not a path to 18 inputs). **Install friction:** none. **License:** n/a.
- **Verdict:** ruled out for 18 inputs. Matches what Soundtrap's own support page says: “If your audio interface has more than two input channels, the additional channels will not be accessible due to a browser limitation.”

### B2. WebUSB

- The WebUSB spec source (WICG/webusb `index.bs`, fetched 2026-12-02) has a table “Protected interface classes” starting `0x01 Audio`, `0x03 HID`, `0x08 Mass Storage`, `0x09 Hub`, `0x0B Smart Card` (and more). An interface with a protected class cannot be claimed by a page. Chromium surfaces it as “The requested interface implements a protected class” (WICG/webusb#201, already cited above).
- Support (Can I Use, fetched 2026-12-02): Chrome 61+, Edge 79+, Opera 48+; **Safari and Firefox: not supported** (Mozilla position: “Harmful”).
- A Scarlett 18i8 is a USB Audio Class device, so its audio interface is in the protected list. The OS also already holds it with its own driver.
- **Works today:** no. **Latency/install/license:** n/a. **Verdict:** ruled out.

### B3. WebHID

- Talks to HID-class devices (buttons, knobs, control surfaces); not an audio-stream API and does not open USB Audio Class endpoints (MDN, cited above). Can I Use (2026-12-02): Chrome/Edge 89+, Opera 76+; **Safari and Firefox: not supported.**
- **Works today:** no for audio. **Verdict:** ruled out. (No source opened says any 18i8 control is exposed over HID, so it was not assumed to be a back door.)

### B4. WebCodecs

- `AudioEncoder`/`AudioDecoder`/`AudioData` encode and decode buffers; they do not capture from or enumerate devices (MDN, cited above). Can I Use (2026-12-02): Chrome/Edge 94+, Firefox 130+, Safari 26.0+ (partial 16.4–18.7).
- Useful only as a compression stage after audio is already in the page (for example, to ship multichannel frames over a network). **Works today for capture:** no. **Verdict:** ruled out as a capture path.

### B5. Virtual or aggregate audio devices

- The 8-channel Windows Virtual Audio Cable in mediacapture-main#1021 still hit `OverconstrainedError` in Chrome. The 2026 Chromium bug 561637136 (Scarlett 4i4 4th Gen, 6-channel macOS aggregate) is about **output** `maxChannelCount` reading 2 until channel labels were changed; fixed in Chrome 153 per the tracker.
- A virtual device only reroutes channels at the OS. The browser's input cap (B1) is unchanged, so 18 inputs cannot go into one browser stream through it. Splitting 18 inputs into nine 2-channel virtual devices would need nine `getUserMedia` streams that the browser does not sample-lock; no source opened tests that, so no claim is made.
- **Works today for 18 inputs:** no source shows it. **Latency/friction:** extra driver install (macOS: Audio MIDI Setup; Windows: third-party virtual cable). **License:** varies. **Verdict:** ruled out as a multichannel fix.

### B6. Native companion helper streaming to the page (localhost WebSocket, WebTransport, or WebRTC)

- **How it works:** a small installed app opens the interface through the OS audio layer (ASIO on Windows, Core Audio on macOS), reads all channels, and sends them to the web page, where an AudioWorklet plays or records them. This is the pattern Amped Studio's VST Remote and Audiotool's VST Bridge use (for plugins); both are documented as native apps the user installs and leaves running.
- **Works today:** yes for the plumbing; no source opened shows a published 18-channel-into-a-web-page demo.
- **Browser support for the localhost link:**
  - WebSocket: universal API. Chrome 142 and later gate loopback connections behind a “loopback-network” permission prompt; Chrome's developer guide (fetched 2026-12-02) says `ws://127.0.0.1` from an HTTPS page is exempt from mixed-content blocking and prompts instead. The Chrome blog (2025-06-09) had said WebSocket gating was “not yet” implemented, so behavior has been changing.
  - Safari: WebKit bug 279249 (macOS 15 blocked `http://127.0.0.1` from HTTPS pages) was fixed in commit 291988@main on 2025-03-11 (“Allow some access to localhost as mixed content”). WebKit bug 171934 (full loopback-not-mixed-content) is still open; a 2026-08-19 comment says all vendors except Safari ship Local Network Access. A later comment on 279249 notes the change made it easier for web content to reach local apps (security concern). Which Safari release first shipped the fix was not read.
  - Firefox: ships the same permission model per the 171934 comment; not independently tested.
  - WebTransport: Can I Use (2026-12-02) shows Chrome 97+, Edge 98+, Firefox 114+, **Safari 26.4+**. Needs HTTPS/QUIC (local use needs `serverCertificateHashes` per Chrome's guide).
  - WebRTC: supports sending multichannel Opus in principle (Janus has a “multiopus” demo; node-webrtc issue 603 discusses it), but the pages were only seen as search snippets, not opened, so no claim is made beyond that they exist.
- **Latency:** no source opened measures a localhost-bridge round trip. Audiotool's own help page says “Audio recording latency can be worse with the VST Bridge than without, even with ideal block size and input latency correction” and recommends block size 128. For reference, MusicTech (2019 review, reviewer says “not exactly scientific”) measured “the Scarlett” at 6.8 ms round trip at 48 kHz / 32 samples in a native setup; the browser-only numbers for the same family are in §7 above.
- **Install friction (non-technical users):** download, install, launch and keep running (Amped: “Install and launch the host application … leaving it running in the background”; Audiotool: tab connects only on startup, one bridge to one session). Chrome shows a permission prompt the first time.
- **License:** the pieces are open source where Luis writes them: cpal (Apache-2.0; README lists WASAPI, ASIO, CoreAudio, JACK), RtAudio (MIT-like; ASIO, WASAPI, CoreAudio), miniaudio (public domain/MIT-0 choice), PortAudio (ASIO, WASAPI, CoreAudio hosts). The **ASIO SDK is dual licensed**: Steinberg proprietary or **GPLv3** (SDK 2.3.4 open-source variant; Steinberg's page says the GPLv3 route requires source disclosure of the product). JUCE is AGPLv3 or commercial.
- **Praise/ratings found:** none quantified. Audiotool's beta thread (2026-04 to 2026-05) has user comments such as “honestly, one of the biggest things that was missing from AT” and, from a different user, “I think vocal recording should be better”; one user reports a crash on load until the VST3 folder was moved. Amped's manual limits VST Remote to one plugin per project.

### B7. Desktop-wrapped web app (Electron or Tauri) as a hybrid

- **Electron:** MIT; embeds Chromium, so its `getUserMedia` has Chromium's input cap (B1). Multichannel only works if a native audio module sits beside the web UI.
- **Tauri:** MIT or Apache-2.0; per its README it renders with the system webview: WKWebView on macOS, WebView2 on Windows. macOS therefore inherits Safari/WebKit's mono `getUserMedia` (B1); Windows inherits a Chromium-based webview (not independently confirmed here for channel behavior). Multichannel also needs native audio code (for example cpal in Rust) and the UI talks to it over Tauri's own channel. Tauri does not serve content from a localhost server by default (README), so no browser permission prompt.
- **Works today:** yes in principle (native engine does all I/O); no source opened shows a finished Electron/Tauri DAW with 18 inputs. The closest real product is B8.
- **Latency:** set by the native engine (ASIO/Core Audio), not by the web view. **Install friction:** download an app (the product is no longer “just a link”). **License:** Electron MIT; Tauri MIT/Apache-2.0; audio library choices as in B6.

### B8. Real products that already do this or part of this

| Product | What it is | Multichannel in the browser tab? | Source |
|---|---|---|---|
| **Soundtrap web** | Browser DAW | No. “Additional channels will not be accessible due to a browser limitation”; choices are 1, 2, or “1+2 mono mix.” | [Soundtrap: Change input channel](https://support.soundtrap.com/hc/en-us/articles/360010330033-How-to-Change-Your-Audio-Input-Channel-in-Soundtrap) (updated 2026-07-30) |
| **Soundtrap Desktop App** (Windows, announced on r/soundtrap; Mac app also exists) | Web UI with “a brand new audio engine behind the scenes” that “adds ASIO support,” lower latency, real-time monitoring | Documented as ASIO + lower latency; **none of the opened pages state how many input channels it accepts**, so >2 is unconfirmed | [Soundtrap Windows app page](https://support.soundtrap.com/hc/en-us/articles/36832868861714-How-to-Download-and-Use-the-Soundtrap-Desktop-App-for-Windows); [r/soundtrap announcement](https://www.reddit.com/r/soundtrap/comments/1ttoiqg/desktop_app_release_announcement/) |
| **Amped Studio VST Remote** | Native host app that loads local VST plugins into the browser DAW | Plugin bridge, one plugin per project; not documented as an audio-interface bridge | [Amped manual](https://ampedstudio.com/manual/vst-remote/) |
| **Audiotool VST Bridge** | Native app; the tab connects to it. Has Host / Device / Blocksize dropdowns | “Carries audio and plugin processing on your machine.” Not documented as multichannel input; latency can be worse than without it | [Audiotool VST Bridge](https://www.audiotool.com/help/vst-bridge) |
| **BandLab Studio Web** | Browser DAW | No. “Only supports up to 2 channels per track” (§8 above) | see §8 |
| **Source-Connect 4** (Source Elements) | Native app + AAX/AU/VST3 plugin for remote sessions; not a browser product | Up to 128 discrete channels (their page); the company says browser tools are “constrained by internet browser limitations, variable sample rate conversion, and aggressive browser audio processing.” Its former browser product, Source-Connect Now, was discontinued 2024-02-21 | [Source-Connect](https://source-elements.com/products/source-connect/); [Now migration](https://www.source-elements.com/now/) |
| **Audiomovers LISTENTO** | DAW plugin/app streams audio to a listener's browser | Plans stream/receive 16 / 128 / 128 channels; listeners can join “from their browser, with no software installation required.” This is **sending a mix to a browser**, not capturing an interface into a web DAW | [LISTENTO](https://www.audiomovers.com/products/listento) |
| **Cleanfeed** | Browser WebRTC tool for voice sessions | Opus (compressed), speech-oriented; Source-Connect is described as the uncompressed one | [Tone of Choice comparison](https://toneofchoice.se/en/insights/remote-voice-over-recording-source-connect-cleanfeed) |

Praise found for Source-Connect: “Industry standard in international broadcast and advertising” and “used daily by thousands of studios worldwide” (a Stockholm voice-over studio's page, so it is one engineer's statement, not a survey). No source opened ranks Soundtrap Desktop, Amped VST Remote, or Audiotool VST Bridge against one another.

## C. Viability summary

| Option | Delivers 18 inputs on mac + Win? | Browsers | Latency | Install friction | License |
|---|---|---|---|---|---|
| getUserMedia channelCount > 2 | No (Chrome cap 3 / DCHECK 2; Safari mono; Firefox untested; Windows WASAPI shows one device) | Firefox only maybe | n/a | none | n/a |
| WebUSB | No (Audio class is protected) | Chromium only | n/a | n/a | n/a |
| WebHID | No (not an audio API) | Chromium only | n/a | n/a | n/a |
| WebCodecs | No (codecs only) | all current | n/a | none | n/a |
| Virtual / aggregate device | No (browser cap unchanged) | n/a | adds a hop | extra driver | varies |
| Native companion helper + localhost link | Yes in principle (ASIO + Core Audio) | Chrome (permission prompt), Firefox, Safari (fix landed 2025-03) | Unmeasured; Audiotool admits it can be worse than no bridge | Download, launch, keep running | cpal/RtAudio/miniaudio open; ASIO SDK GPLv3 or proprietary |
| Electron / Tauri hybrid with native engine | Yes in principle (engine does the I/O) | none needed | Native-engine latency | Download an app | MIT / Apache-2.0 + audio library |
| Soundtrap-style desktop shell with native engine | Documented ASIO + lower latency; channel count not stated | none needed | Stated lower than web | Download an app | proprietary (Soundtrap) |

## D. Applying Luis's rule

- **Eliminated (cannot reach 18 inputs):** getUserMedia, WebUSB, WebHID, WebCodecs, virtual/aggregate devices.
- **Two options remain and both do work in principle:** (1) the **companion helper bridging into the web page** (the pattern used by Amped Studio and Audiotool; the page stays in the browser at santoyi.com/DAR1), and (2) a **desktop shell around the web UI with a native audio engine** (the pattern Soundtrap shipped on Windows in 2026; Electron or Tauri could be the shell).
- **No source ranks them,** so “most commonly praised” cannot separate them. They also differ on the rule's tiebreak: option (2) puts all audio I/O inside the native engine (Soundtrap states lower latency and ASIO; Audiotool states the bridge can be worse than no bridge), while option (1) is the more commonly used pattern among web DAWs and keeps the product a web page.
- **Result:** no auto-pick. The rule says to write a crossroads question when a less common option looks superior on latency. Written as Crossroads Question Queue item 2 in notes.md.

## E. Sources opened for this section (2026-12-02)

Chromium and bug trackers:
- [Chromium `audio_manager_base.cc` (kMaxInputChannels = 3)](https://chromium.googlesource.com/chromium/src/+/refs/heads/main/media/audio/audio_manager_base.cc)
- [Chromium `audio_low_latency_input_win.cc`](https://chromium.googlesource.com/chromium/src/media/+/refs/heads/main/audio/win/audio_low_latency_input_win.cc) and [`limits.h`](https://chromium.googlesource.com/chromium/src/+/HEAD/media/base/limits.h)
- [w3c/mediacapture-main#1021](https://github.com/w3c/mediacapture-main/issues/1021) and [#775](https://github.com/w3c/mediacapture-main/issues/775)
- [Chromium issue 453876 (2015, mailing-list copy)](https://groups.google.com/a/chromium.org/g/chromium-bugs/c/OUWw8OtkcGc)
- [ircam-ismm/node-web-audio-api#74](https://github.com/ircam-ismm/node-web-audio-api/issues/74)
- [Mozilla bug 1393401](https://bugzilla.mozilla.org/show_bug.cgi?id=1393401)
- [Addpipe: Recording true stereo audio using getUserMedia (2026-05-28)](https://blog.addpipe.com/recording-true-stereo-audio-using-getusermedia/)
- [Chromium issue 561637136](https://issuetracker.google.com/issues/561637136)

Specs and support tables:
- [WICG WebUSB spec source (protected interface classes)](https://raw.githubusercontent.com/WICG/webusb/main/index.bs)
- Can I Use: [WebUSB](https://caniuse.com/webusb), [WebHID](https://caniuse.com/webhid), [WebCodecs](https://caniuse.com/webcodecs), [WebTransport](https://caniuse.com/webtransport)
- [Chrome: Local Network Access guide](https://developer.chrome.com/docs/modern-web-guidance/guides/security/local-network-access) and [blog (2025-06-09)](https://developer.chrome.com/blog/local-network-access)
- [WebKit bug 279249](https://bugs.webkit.org/show_bug.cgi?id=279249) and [bug 171934](https://bugs.webkit.org/show_bug.cgi?id=171934)

Hardware and drivers:
- [Focusrite: Expose/Hide Windows Channels](https://support.focusrite.com/hc/en-gb/articles/360010711620-Expose-Hide-Windows-Channels-for-non-ASIO-Windows-apps)
- [Focusrite: ASIO vs WDM](https://support.focusrite.com/hc/en-gb/articles/360013509640-What-do-the-terms-ASIO-and-WDM-mean)
- [MusicTech: Scarlett 3rd Gen review (2019)](https://musictech.com/reviews/studio-recording-gear/focusrite-scarlett-3rd-gen/)
- [Steinberg: ASIO open-source (GPLv3) variant](https://www.steinberg.net/developers/asiosdk-open/)

Products:
- [Amped Studio manual: VST Remote](https://ampedstudio.com/manual/vst-remote/)
- [Audiotool: VST Bridge](https://www.audiotool.com/help/vst-bridge) and [beta board thread](https://www.audiotool.com/board/news/beta_update_vst_bridge-gxhl3w99s)
- [Soundtrap: Change input channel](https://support.soundtrap.com/hc/en-us/articles/360010330033-How-to-Change-Your-Audio-Input-Channel-in-Soundtrap); [Soundtrap Windows desktop app](https://support.soundtrap.com/hc/en-us/articles/36832868861714-How-to-Download-and-Use-the-Soundtrap-Desktop-App-for-Windows); [r/soundtrap announcement](https://www.reddit.com/r/soundtrap/comments/1ttoiqg/desktop_app_release_announcement/)
- [Source-Connect](https://source-elements.com/products/source-connect/) and [Now migration notice](https://www.source-elements.com/now/)
- [Audiomovers LISTENTO](https://www.audiomovers.com/products/listento)
- [Tone of Choice: Source-Connect vs Cleanfeed](https://toneofchoice.se/en/insights/remote-voice-over-recording-source-connect-cleanfeed)

Open-source licenses (READMEs/LICENSE files on GitHub): [cpal](https://github.com/RustAudio/cpal), [RtAudio](https://github.com/thestk/rtaudio), [miniaudio](https://github.com/mackron/miniaudio), [PortAudio](https://github.com/PortAudio/portaudio), [Tauri](https://github.com/tauri-apps/tauri), [Electron](https://github.com/electron/electron), [JUCE](https://github.com/juce-framework/JUCE).

Seen only as search-result snippets, page not opened (not relied on): Janus multiopus demo, node-webrtc issue 603, StackOverflow 51123229 (Firefox pref), Synchain Bridge, FlowState bridge.
