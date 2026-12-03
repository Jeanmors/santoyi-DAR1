# FINDINGS ONLY — no recommendations

**Date:** 2026-12-02  
**Subject:** How iOS DAW and audio-workstation apps handle export destinations and mobile workflows (GarageBand for iOS, AUM, Cubasis, Ferrite Recording Studio, BandLab, Logic Pro for iPad, n-Track, Auria/Auria Pro, MultiTrack DAW, Koala Sampler, BeatMaker), plus how AudioShare accepts files and what the Web Share API can hand off from a phone website.  
**Product context:** Santoyi DAR (Digital Audio Reel). Mobile (phone website or phone app) export, per UI item 12 as of 2026-12-02, offers a choice of Dropbox, AudioShare, or Google Drive, plus a stay-logged-in option for the chosen service. Desktop browser and downloadable desktop app export saves directly to the user's Santoyi DAR website account. See `notes.md` sections “UI / FEATURES REQUIREMENTS” (items 8–12a) and “CORE ARCHITECTURE REQUIREMENT.”

This file is **findings only**. It contains no recommendations, no picks, and no product advice. Research is for inspiration only; nothing here is to be copied as UI or assets. Figures and behaviors below are taken only from sources opened for this research and are dated and linked. Where a source is silent, that silence is noted rather than filled in.

---

## 1. Scope and method

Official manuals, Apple Support pages, vendor help centers, App Store feature lists written by the developer, and platform API docs were opened first. Forum posts and third-party tutorials were used only to locate official URLs or to flag a claim that could not be confirmed in official pages opened this turn; those unconfirmed claims are marked as such.

Apps covered in depth: GarageBand for iOS, AUM, Cubasis 3.8, Ferrite Recording Studio, BandLab (iOS vs web), Logic Pro for iPad, n-Track Studio for iOS, Auria / Auria Pro, MultiTrack DAW (Harmonic Dog), Koala Sampler, BeatMaker 3, and AudioShare. USB class-compliance, background audio, and AUv3 / Inter-App Audio / Audiobus interop are summarized in §14.

---

## 2. Conventions that show up across many of these apps

These are repeated patterns in the official docs opened for this research, not a ranking.

**A finished bounce usually goes through the system share sheet or the Files app.** After the app renders a stereo file (or a zip of stems), the next step is commonly “Share,” “Open in,” or “Save to Files.” Destinations such as Mail, Messages, AirDrop, iCloud Drive, On My iPhone/iPad, and — if the apps are installed — Dropbox, Google Drive, and other Files locations then appear because iOS provides them, not because every DAW built a private integration. Cubasis’s Share topic states this explicitly: the **More** button “opens the system’s default share dialog” and “offers a multitude of options such as sending the file to other apps that are installed on the device, to cloud drives such as Dropbox or Google Drive, to other devices via AirDrop … or saving it into a folder.” ([Steinberg: Share (Cubasis 3.8)](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/mediabay_share_r.html))

**Direct “Export to AudioShare” buttons exist in some apps, not all.** Cubasis documents an iOS-only **AudioShare** button that “Allows you to export audio files to the AudioShare app.” ([same Cubasis Share topic](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/mediabay_share_r.html)) AUM writes recordings “directly into the file space of AudioShare.” ([AUM Users Guide](http://kymatica.com/aum/help)) Auria Pro’s product page lists “DropBox, SoundCloud, AudioShare, and Audio Copy/Paste support.” ([Auria Pro](https://auriaapp.com/auria)) GarageBand and Logic for iPad official export pages describe Save to Files, AirDrop, Mail, Open in, and sharing extensions, and do not name AudioShare as a first-party destination.

**Editable project files and bounced audio files are treated differently.** Several vendors warn that a project is a bundle or package (a folder that looks like one file). Apple states that GarageBand for iOS projects cannot be saved to Dropbox, Google Drive, Box, or OneDrive because those services “do not support GarageBand projects or other third-party apps that generate iOS bundles.” Audio exports are ordinary files and can be saved via Files. ([Apple Support: GarageBand for iOS 2.3 and third-party cloud storage](https://support.apple.com/en-us/101861)) Logic for iPad official guidance is to compress a `.logicx` project before uploading it to a third-party cloud. ([Apple Support: How to share a Logic Pro for iPad project](https://support.apple.com/en-us/101762)) Cubasis shares projects as a `.zip` containing the `.cbp` file and its WAV audio, or as a `.dawproject` file. ([Cubasis Share](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/mediabay_share_r.html))

**Cloud sync of a live, editable project is usually the app’s own cloud, not Dropbox.** BandLab “saves your projects to the cloud.” ([BandLab Help: Downloading Mixdowns and Tracks](https://help.bandlab.com/hc/en-us/articles/115002959774-Downloading-Mixdowns-and-Tracks), updated 2026-10-15) GarageBand and Logic use iCloud Drive for project sync and collaboration. BeatMaker and Ferrite document Dropbox as a file transfer or share destination, not as the live project store.

**Stems and mixdowns are separate export modes** in Cubasis, Logic for iPad, MultiTrack DAW, Koala, BeatMaker, BandLab (web stems; iOS per-track export), and Ferrite Pro (stems as a zip of WAV files).

**USB class-compliant interfaces are the documented iOS hardware path.** Apple’s USB audio technote states that devices connecting to Mac, iPad, and iPhone over USB “must conform to the Universal Serial Bus Class Definition for Audio Devices.” ([Apple TN3190](https://developer.apple.com/documentation/technotes/tn3190-usb-audio-device-design-considerations), 2025-10-07) Cubasis: “compatible with class-compliant audio and MIDI hardware.” ([Cubasis 3.8: Plug-in and Hardware Support](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/plugin_and_hardware_support_c.html)) Logic for iPad: “Logic Pro supports Core Audio and Core MIDI devices.” ([Apple: Connect external devices with Logic Pro for iPad](https://support.apple.com/guide/logicpro-ipad/connect-external-devices-lpip26513101/ipados)) Auria: “a compatible USB Class 2 audio interface and Camera Connection Kit is recommended.” ([Auria Pro](https://auriaapp.com/auria)) Ferrite: “Any standard USB audio device should work,” with a power caveat; iPhone and iPad “only support a single USB/Lightning audio device at a time.” ([Ferrite Support](https://www.wooji-juice.com/products/ferrite/support))

**Inter-app audio on iOS** is documented as some combination of Audio Unit Extensions (AUv3), the older Inter-App Audio (IAA) protocol, Audiobus, and file handoff through AudioShare or the system pasteboard. AUM, Cubasis, Auria Pro, n-Track, and MultiTrack DAW all document AUv3 and IAA in official pages opened here.

---

## 3. AudioShare — how it accepts files

AudioShare is an iOS/iPadOS sound-and-MIDI file manager by Kymatica AB (the same developer as AUM). There is no full standalone user manual on kymatica.com comparable to the AUM Users Guide. The facts below are taken from the current App Store listing written by Kymatica, Kymatica’s apps page, the official AUM Users Guide (which describes the AudioShare relationship), and the published AudioShare SDK.

**Documented ways AudioShare takes a file in:**

- **“Open in” from other apps**, and “Open in” from AudioShare into other apps. ([App Store: AudioShare](https://apps.apple.com/us/app/audioshare/id543859300))
- **The standard iOS Files system** for import and export. ([same App Store listing](https://apps.apple.com/us/app/audioshare/id543859300))
- **An AudioShare File Provider extension**, which “allows direct access to your sound file library from within other apps.” The 2.7.7 App Store release notes say: “New File Provider extension for integration with the iOS 11 Files app. NOTE: You need to run the AudioShare app at least once for the files to show up in the Files app!” ([same listing, Version History](https://apps.apple.com/us/app/audioshare/id543859300)) In the Files app this appears as a location (users and older iPadOS notes refer to “AudioShare” and “AudioShare Files”; the developer’s own 2.7.7 note is the official wording).
- **A built-in Dropbox client.** ([App Store listing](https://apps.apple.com/us/app/audioshare/id543859300); [Kymatica apps page](http://kymatica.com/apps/): “Transfer between apps, to/from computer, email, dropbox, upload to soundcloud, and more.”)
- **Wi-Fi Drive:** transfer files from or to any computer on the local network. ([App Store listing](https://apps.apple.com/us/app/audioshare/id543859300))
- **iTunes / Finder File Sharing.** ([same](https://apps.apple.com/us/app/audioshare/id543859300))
- **General pasteboard Audio Copy/Paste**, and “Easy Import/Export from/to AudioShare-compatible apps.” ([same](https://apps.apple.com/us/app/audioshare/id543859300))
- **An official SDK** for apps that want a dedicated “Export to AudioShare” control: `addSoundFromPath:` / `addSoundFromData:`. The SDK “will check that a recent enough version of AudioShare is installed,” then open AudioShare and import the audio. ([AudioShareSDK on GitHub, by lijon / Jonatan Liljedahl](https://github.com/lijon/AudioShareSDK))

**Formats and utilities inside AudioShare (App Store listing):** plays and records at 96 k, 48 k, 44.1 k, 22 k, 11 k, and 8 k sample rates; plays and records 16-, 24-, and 32-bit files; conversion to M4A AAC or ALAC, WAV, AIFF, CAF, with options for bit rate or bit depth and sample rate; trim, normalize, zip/unzip; record from microphone, external interfaces, Inter-App Audio, or Audiobus-compatible apps; send sounds by email.

**Relationship with AUM:** AUM’s official guide states that recordings “are written directly into the file space of AudioShare.” From AUM’s Files menu, a recording can be played back or “export[ed] in various ways.” AudioShare can then share, edit, normalize, and convert those files. AUM’s File Player can browse “any file stored in AudioShare” or, via the folder button, “any file stored on your iOS device, including cloud services and external USB drives (iPadOS 13 required).” ([AUM Users Guide](http://kymatica.com/aum/help))

**Not independently verified in official AudioShare docs opened this turn:** whether the built-in Dropbox and SoundCloud clients still function on current iOS (the App Store feature list still names the Dropbox client; Kymatica’s apps page still names Dropbox and SoundCloud). No official page opened this turn documents a built-in Google Drive client; Google Drive would be reached through the Files app provider or the system share sheet if the Google Drive app is installed.

---

## 4. Web Share API — what a phone website or PWA can hand off

Santoyi DAR’s mobile surface includes a phone website. A site running in Safari (or a home-screen web app) does not have AudioShare’s SDK or Cubasis-style in-app buttons. The platform API that opens the same iOS share sheet from a web page is the **Web Share API**.

Documented facts ([MDN: `Navigator.share()`](https://developer.mozilla.org/en-US/docs/Web/API/Navigator/share); [web.dev: Web Share](https://web.dev/articles/web-share); [W3C Web Share API](https://www.w3.org/TR/web-share/)):

- The page must be served over **HTTPS**.
- `navigator.share()` must be called in response to a **user gesture** (for example a tap). It cannot be fired from `onload`.
- It can share a URL, text, a title, and/or an array of `File` objects.
- Shareable audio types listed by MDN include `.wav` (`audio/wav`), `.flac` (`audio/flac`), `.m4a` (`audio/x-m4a`), `.mp3` (`audio/mpeg`), and several others. MDN says to always test with `navigator.canShare({ files })` first; it returns false if the implementation will not share those files.
- The **available share targets depend on the device** and on which apps are installed. MDN: “The available share targets depend on the device, but might include the clipboard, contacts and email applications, websites, Bluetooth, etc.” The web page does not choose the destination; the system share sheet does.
- On failure or cancel, the promise rejects (`AbortError` if the user cancels or no targets are available; `NotAllowedError` if a file share is blocked for security reasons; `DataError` if starting the target or transmitting data fails).

**What this means in practice for AudioShare, Dropbox, and Google Drive, as documented:** a mobile browser can present a file to the iOS share sheet. If Dropbox, Google Drive, or Files is a registered share target or Files location, the user can pick it there. AudioShare’s documented Files Provider means a user can choose **Save to Files** and navigate to the AudioShare location, provided AudioShare has been launched at least once. Official pages opened this turn do not state that AudioShare, Dropbox, or Google Drive are guaranteed to appear as first-class icons in every Web Share sheet, or that a website can silently deposit a file into those apps without the sheet or a separate cloud API.

No official page opened this turn gives a numeric Safari file-size cap for Web Share of a WAV.

---

## 5. GarageBand for iOS (iPhone and iPad)

**Sources:** [Share songs with GarageBand for iPhone](https://support.apple.com/guide/garageband-iphone/share-songs-chs39284d66/ios); [Share GarageBand for iOS and Logic Pro for iPad songs to SoundCloud](https://support.apple.com/en-us/105033) (published 2023-12-14); [About GarageBand for iOS 2.3 and third-party cloud storage](https://support.apple.com/en-us/101861) (published 2023-10-11); [Back up your GarageBand for iOS songs](https://support.apple.com/en-us/101936); [Use iCloud with GarageBand for iPhone](https://support.apple.com/guide/garageband-iphone/use-icloud-with-garageband-chsdfe5c2c2/ios); [Build a song in GarageBand for iPhone](https://support.apple.com/guide/garageband-iphone/build-a-song-in-tracks-view-chsb34b9757/ios); [Open a GarageBand project in Logic Pro for iPad](https://support.apple.com/en-us/101622) (published 2026-07-06).

**Export destinations.** From My Songs, the user shares a song as **Song** (a stereo audio file), **Project** (an editable GarageBand project), or **Ringtone**. After choosing Song or Project, Apple documents:

- **Save to Files** (iCloud Drive or On My device). For a SoundCloud upload, Apple’s steps are: export as Song, pick quality, then Save to Files (not the default GarageBand for iOS folder), then open the SoundCloud app and upload from there. There is no in-app SoundCloud button in the current official steps.
- **Mail** and **Messages**.
- **AirDrop** to a nearby Apple device. On a Mac, a received song “is saved to the Downloads folder” (backup article).
- **Open in**, for apps that support the iPhone “Open in” feature (Apple’s example is Clips; iMovie is also named). “If there are no compatible apps on your iPhone, the list is empty.”
- **Sharing extensions** for “the social network or service,” after the user has installed apps that provide a sharing extension. The official guide does not name Dropbox, Google Drive, or AudioShare.
- Finder **File Sharing** over a USB cable: save into the GarageBand for iOS folder or the GarageBand File Transfer folder, then drag from Finder on a Mac. “You can’t open a GarageBand project on a Windows computer.”

**Formats.** Apple’s SoundCloud article: “Choose the audio quality for the audio file. For best results, choose Uncompressed (WAV) or Uncompressed (AIFF).” The iPhone user guide says “select the desired audio quality” and does not, in the pages opened this turn, list a numeric bit depth or sample rate for that WAV/AIFF export. Ringtone export is capped at 30 seconds.

**Share sheet vs direct integrations.** The flow is Share → Song or Project → the iOS share sheet / Open in / Save to Files. No first-party Dropbox, Google Drive, or AudioShare button appears in the official pages opened.

**Project sync and desktop transfer.** Songs can live in iCloud Drive (GarageBand for iOS folder). Closing the song updates iCloud. If devices get out of sync, “a copy of the song with the new changes is saved to the same location.” Collaboration is offered on iCloud Drive songs (Share → Project → Send Copy → Collaborate). iCloud Drive or AirDrop can move a project to a Mac. A GarageBand for iOS song can be opened in Logic Pro for iPad (Logic opens “a converted copy”). A standard GarageBand for Mac project cannot be imported into GarageBand for iPhone; a special iPhone-compatible version can be shared from GarageBand for Mac or Logic Pro for Mac, and new iPhone tracks are added back when the project is reopened on the Mac.

**Project files and third-party clouds.** Official restriction: do not save GarageBand *projects* to Dropbox, Google Drive, Box, or Microsoft OneDrive. Those services do not support the project bundle. Create and move projects only on the device or in iCloud Drive. If a project was moved into a third-party cloud on a Mac, it will not be accessible on the iOS device through that service.

**Recording / mixing on the device.** A song “can have up to 32 tracks and be up to 2000 bars long.” Tracks view is a horizontal row per Touch Instrument, with a track header, regions, and a mixer-style track control set (the user guide covers track headers, merging tracks, and volume automation). Official pages opened this turn do not state a USB input-channel count for GarageBand for iOS.

---

## 6. AUM (Kymatica)

**Source:** [AUM Users Guide](http://kymatica.com/aum/help); [App Store: AUM](https://apps.apple.com/gb/app/aum-audio-mixer/id1055636344).

AUM is documented as “the flexible audio mixer, plugin host, and recorder,” not as a timeline DAW. The building block is a **channel strip** (Audio or MIDI) with nodes for hardware I/O, File Players, AUv3 and Inter-App Audio plugins, busses, and hardware sends.

**Export destinations.** Recordings “are written directly into the file space of AudioShare.” From the top-right menu → **Files**, the user can play a recording “or export it in various ways.” Session files in the FILES menu offer “the usual iOS sharing options,” plus Copy URL (a universal link that reopens the session in AUM), Import Channels, and Rename. File Players can load from AudioShare or, via the system folder picker, from “any file stored on your iOS device, including cloud services and external USB drives (iPadOS 13 required).”

**Formats.** Engine setting **Bit Depth** “controls the bit depth of recorded audio. Choose between standard 16 and 24 bit signed integers, or 32 bit floating point.” 32-bit float “allows recordings with levels above +0 dB without clipping.” “AUM always run[s] in the current hardware sample rate, with no sample rate conversion.” A preferred sample rate can be requested; “on iOS, there’s no guarantee that the preferred sample rate will be used, depending on device model, other running apps, and connected audio devices.”

**Share sheet vs direct.** The AudioShare relationship is a direct write into AudioShare’s file space (no extra copy step is described). Further sharing is through AUM’s Files menu and AudioShare, including “the usual iOS sharing options.”

**Project sync / desktop.** Sessions are files that can be shared with the system share options. “The last state is saved automatically when the app is backgrounded.” No first-party desktop DAW round-trip is described in the Users Guide.

**Recording / mixing / interfaces.** Hardware inputs and outputs list “external audio interfaces … including all their channels,” as stereo pairs or individual mono channels. Multi-channel interfaces, mix busses, and hardware sends are documented. Each record-enabled channel is recorded as a **separate file**; a mix of several channels is recorded by using a mix bus. Recording tails continue after pause until record is tapped again. Synchronized recording can start and end on the next sync quantum (for whole-bar loops).

**Background audio.** “AUM keeps running in the background if any of these conditions are true,” including “There are audio or MIDI channel strips in the session.” If those conditions are false, AUM suspends. Clearing the session or swiping AUM away from the multitasking view stops background audio.

**Interop.** Hosts AUv3 and Inter-App Audio instruments, generators, and effects; both receive host transport and beat clock. Audiobus is documented (optional auto-add of Audiobus sources as new channels). IAA latency can be set manually because “IAA does not provide an interface to report latency.”

---

## 7. Cubasis 3 (Steinberg) — iOS

**Sources:** [Share (Cubasis 3.8)](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/mediabay_share_r.html); [Mixdown (Cubasis 3.8)](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/mediabay_mixdown_r.html); [Project settings (Cubasis 3.8)](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/setup_project_r.html); [Import (Cubasis 3.8)](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/media_bay_import_r.html); [FAQ](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/faq.html); [Plug-in and Hardware Support](https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/plugin_and_hardware_support_c.html); [App Store: Cubasis 3](https://apps.apple.com/us/app/cubasis-3-daw-music-studio/id1207839273).

**Export destinations (iOS Share dialog).** Depending on file type, the popup can offer:

- **Cubasis Project** — a compressed `.zip` containing the `.cbp` (CuBasis Project) and all of its WAV audio files; opens the system share dialog.
- **DAWproject** — a `.dawproject` file “to be opened with Cubase or other DAWs”; also opens the system share dialog.
- **MIDI** (not in LE).
- **Email** (iOS only; “available for all file types except projects”).
- **AudioShare** (iOS only) — “Allows you to export audio files to the AudioShare app.”
- **More** — “opens the system’s default share dialog. It offers a multitude of options such as sending the file to other apps that are installed on the device, to cloud drives such as Dropbox or Google Drive, to other devices via AirDrop (iOS only) … or saving it into a folder.”

Wi-Fi is recommended when sharing. The FAQ states that “Cloud services such as Dropbox, Google Drive or iCloud (iOS only) can be used to transfer files between devices and to open them with Cubasis.” Import on iOS offers **AudioShare**, **Apple Music**, and **Files** (including iCloud Drive). Files can also be sent *into* Cubasis from the Dropbox app: “… in the [Dropbox] file viewer … select Export. From the list of available apps, choose Cubasis 3.”

**Formats.** Mixdown formats: **WAV**, **AIFF** (iOS only, not in LE), **FLAC** (not in LE), **M4A** (iOS only, not in LE), **MP3** (not in LE; “Limited to 44.1 and 48 kHz”), **MIDI** (not in LE). Mixdown options include: between locators; include effect tail (on by default); separate files for tracks (stems, not in LE); exclude all effects (dry); normalize to 0 dB; mono downmix.

Project **Sample Rate** (not in LE, iOS only): 44.1, 48, or 96 kHz. New projects default to 48 kHz, or 44.1 kHz if supported by the device. 96 kHz “is only available if audio hardware that supports this sample rate is connected.” Some devices only support 48 kHz unless external hardware is connected. **Bit Resolution** (not in LE): 16, 24, or 32 bit; “This setting only affects audio recordings and mixdown.” Official note: “Mixdown is rendered to a .wav file with the project’s sample rate and bit depth.” Steinberg’s own project-settings page also says, for common projects, “we recommend using 44.1 or 48 kHz at 24 bit” (that sentence is Steinberg’s wording in the manual, recorded here as a vendor statement, not a pick for Santoyi DAR).

**Share sheet vs direct.** AudioShare and Email are direct buttons. Project, DAWproject, and More go through the system share dialog, which is where Dropbox, Google Drive, AirDrop, and Files appear.

**Project sync / desktop.** Shared project zip or `.dawproject` is the documented transfer path to Cubase or other DAWs. An optional “Share Undo History” setting can include the hidden undo file in the zip.

**Recording / mixing / interfaces.** App Store listing: “Unlimited number of audio and MIDI tracks”; “24 assignable physical inputs and outputs”; “32-bit floating-point audio engine”; “Audio I/O resolution of up to 24-bit/96 kHz.” Project settings: “Cubasis supports 24 inputs and 24 outputs by default. The optional 64/64 beta feature option lets you extend the number of physical inputs and outputs to 64 channels at your own risk.” Hardware: class-compliant audio and MIDI; AUv3, Inter-App Audio, and Audiobus on iOS; Ableton Link on all platforms. Full-screen mixer and group tracks are listed in the 3.0 highlight notes. Some Share, Mixdown, and I/O features are marked “not in LE.”

---

## 8. Ferrite Recording Studio (Wooji Juice)

**Sources:** [Ferrite User’s Guide (2.0.2, online)](https://service.wooji-juice.com/ferrite/user-guide/ferrite-user-guide-2.0.2.html); [Ferrite Support](https://www.wooji-juice.com/products/ferrite/support); [Ferrite Overview](https://www.wooji-juice.com/products/ferrite/); [App Store: Ferrite Recording Studio](https://apps.apple.com/us/app/ferrite-recording-studio/id1018780185).

Ferrite is documented as a recording and multi-track editing tool “designed for journalism, podcasting, audiobook production and other voice-oriented work.”

**Export destinations.** The Library **Share** control “export[s] the item, sending it to a person (e.g. by email), or social network, or to another app or file storage service (e.g. iCloud or Dropbox).” “The exact list of sharing services available depends on the other apps you have installed on your device. You may need to tap the ‘More…’ button in the sharing panel to enable the sharing services you want.” The product overview states Ferrite “supports iOS Sharing Extensions, to make the widest range of services available,” and names “email, iCloud or Dropbox.” Multiple items can be shared in one action, “but many sharing services only support a single file at a time.”

Other documented share/export paths:

- **Save to Ferrite Library** — bounce a project to an audio file in the Library. ([Support](https://www.wooji-juice.com/products/ferrite/support))
- **Share Archive** — a temporary `.zip` of a project plus its audio, offered through the share sheet, then deleted; the project itself is unchanged.
- **Archives** can be moved “onto a desktop computer using iTunes App File Sharing, or saving it to a cloud storage service like Dropbox.”
- **Original File** — after tapping Share, an “Original File” option re-opens the share panel and sends the recording unaltered (for example “to save the recording to Dropbox for someone else to edit”).
- Drag and drop, with format determined by Settings (or, in the paid version, the highest-quality format the destination app accepts).

The official overview and user guide name iCloud and Dropbox as examples. They do not, in the pages opened this turn, name AudioShare or Google Drive as first-party destinations; both could still appear through Sharing Extensions or Files if those apps are installed.

**Formats.** Recording compression (Settings) and **Sharing Format** are separate. Sharing Format defaults to Lossy AAC / `.m4a`. Settings also offer Lossy (`.MP3`), Lossless (ALAC `.caf`), and Uncompressed Wave (PCM `.WAV`). For AAC, a bitrate can be chosen; for MP3, CBR or VBR. Lossless formats can be set to convert to mono on export. “Exporting projects in Lossless or Wave format, or as videos or seperate tracks (‘stems’), setting bitrates, as well as mono conversion, are only available to paying customers.” Stems: “a lossless .WAV file … for each track, … packed … into a .zip file.” MP3 chapters are included only when exporting MP3. The pages opened this turn do not list numeric bit-depth choices for the WAV sharing format.

**Share sheet vs direct.** The documented path is the iOS share sheet / Sharing Extensions. Dropbox is named as a file-storage example, not as a separate in-app uploader in the user-guide section opened.

**Project sync / desktop.** Archives (zip of project + audio) and iTunes / Finder File Sharing. Recordings can also be copied as `.ferrite-audio` packages. Presets can be saved to iCloud Drive if Ferrite has permission.

**Recording / mixing / interfaces.** Continuous save to device storage during recording; if the device dies mid-take, Ferrite will offer to finish processing on next launch. **Channel counts** ([Support](https://www.wooji-juice.com/products/ferrite/support)): headset mic = mono; iPad built-in mic = mono; iPhone built-in mics = mono or (from iOS 14) “synthetic stereo” that can be turned off. USB/Lightning: free Ferrite records only the first 1–2 channels; **Ferrite 3 Pro records up to 8 channels** “with the right hardware.” Only one USB/Lightning audio device at a time; multiple USB mics on a hub are not supported — mics must go into one interface or mixer. Imported files with three or more channels use channels 1 and 2 unless the user splits unused channels into new Library files. Headphone monitoring is documented; Ferrite warns against combining it with an interface’s own hardware monitor (echo).

**Background / interruptions.** Recording can be interrupted if another app takes the audio hardware (for example a phone call); Ferrite states this is controlled by iOS. App Store notes for v3.2 (2025-10-01 / 2025-10-31) include “Support for background export, where available.” The support page repeats Apple’s interruption-avoidance list (Airplane Mode, Do Not Disturb, no alarms, and so on).

**Interop.** The user guide has an Audio Unit Extensions chapter. The App Store listing mentions import from the Music Library, iCloud, “and other services such as Dropbox.”

---

## 9. BandLab (iOS app and web Studio)

**Sources:** [Downloading Mixdowns and Tracks](https://help.bandlab.com/hc/en-us/articles/115002959774-Downloading-Mixdowns-and-Tracks) (updated 2026-10-15); [Supported Import and Export File Formats](https://help.bandlab.com/hc/en-us/articles/360036010533-Supported-Import-and-Export-File-Formats) (updated 2026-06-26).

**Cloud first.** “BandLab saves your projects to the cloud, but you can download your tracks to your device, too!” Exporting a segment or section of a project is “currently unsupported.”

**iOS mixdown destinations.** From Library → Projects, tap the song, then Download (or the triple-dot menu → Download), then “Select the download directory.” Official note: “You may need a file-saving app similar to Dropbox or Google Drive to save it directly onto your phone.” The same note appears for exporting an individual track from Mix View as M4A/WAV/MIDI. BandLab’s help does not describe a first-party AudioShare button.

**Formats (official table).**

- **BandLab on iOS — mixdown:** M4A, H.264 (Video). The table does not list WAV as an iOS mixdown format.
- **BandLab on iOS — individual tracks:** MIDI, WAV, M4A.
- **BandLab Web — mixdown:** M4A (128/192 kbps), 16-bit WAV, 44.1 kHz.
- **BandLab Web — individual tracks:** MIDI, WAV.

The iOS Mix View path names “Export as M4A/WAV/MIDI” for a track, which matches the individual-track table. A full-project mixdown on iOS, per the formats table, is M4A (or H.264 video), not WAV.

**Project sync / desktop.** The same cloud project is opened on web and mobile; downloads are optional. No AudioShare, AirDrop, or `.band`/DAW-project interchange is described in the help articles opened.

**Recording / mixing.** The mobile Studio has a Mix View (bottom-left) with per-track export. The help articles opened this turn do not state a track limit, USB interface channel count, AUv3, IAA, or AudioShare interop for the iOS app.

---

## 10. Logic Pro for iPad

**Sources:** [Intro to exporting and sharing](https://support.apple.com/guide/logicpro-ipad/intro-to-exporting-and-sharing-lpip8619872a/ipados); [Bounce and save your Logic Pro for iPad project](https://support.apple.com/en-us/101623) (published 2024-06-30); [AIFF and WAVE file options](https://support.apple.com/guide/logicpro-ipad/aiff-and-wave-file-options-lpip13845bbf/ipados); [M4A file options](https://support.apple.com/guide/logicpro-ipad/m4a-file-options-lpipaf481b01/ipados); [Share to SoundCloud](https://support.apple.com/en-us/105033); [How to share a Logic Pro for iPad project](https://support.apple.com/en-us/101762) (published 2024-03-21); [Work on a Logic Pro project on your iPad and your Mac](https://support.apple.com/en-us/101624) (published 2026-07-06); [Connect external devices](https://support.apple.com/guide/logicpro-ipad/connect-external-devices-lpip26513101/ipados).

**Export destinations (bounced audio).** Project name (top left) → **Export**. After the bounce, the user chooses where to save. Official steps for SoundCloud: bounce, then **Save to Files** (iCloud Drive or On My iPad), not the default Logic Pro for iPad folder, then upload from the SoundCloud app. The default Logic Pro for iPad folder in iCloud Drive “only supports Logic Pro for iPad project files (LOGICX).” Bounced audio must go to another iCloud Drive folder or to On My iPad. Tracks can be exported as individual audio files in a **ZIP**. A project file cannot be attached to email; email is documented for a bounced stereo file. Voice Memos is named in the exporting overview.

**Formats.**

- **Uncompressed:** AIFF or WAVE. Bit depth: **16-bit, 24-bit, or 32-bit float.** Sample rate is choosable in the same Information panel.
- **Compressed (M4A):** encoding **AAC** or **Apple Lossless (ALAC)**. AAC bit rate 64–320 kbit/s, optional VBR. Bit rate and VBR are not available with ALAC.

Export can cover the entire project or a start/end range (Cycle mode sets the range when on). Additional options sit under Processing Details (the pages opened this turn introduce that panel but do not list every checkbox).

**Share sheet vs direct.** Bounce → Share → Save to Files / share sheet. No first-party Dropbox, Google Drive, or AudioShare button in the official pages opened. SoundCloud is a two-step path through Files.

**Project sync and Mac transfer.** Projects are `.logicx` packages. Official transfer methods: **iCloud Drive** (same Apple Account, iCloud Drive on), **AirDrop**, **external storage**, or a **third-party cloud after compressing (zipping)** the project. iCloud collaboration shares a link (Mail or Messages) with view/edit permissions; all participants need Logic Pro for iPad and iCloud Drive. Round-trip with **Logic Pro for Mac 10.7.8 or later** requires the project to be saved as a **package**, not a folder. Some Mac-only features block opening on iPad (surround, binaural panning, sample rates greater than 96 kHz, Producer Kits, time as the primary ruler, projects starting earlier than 1 1 1 1, arrange folders, external MIDI tracks without the External Instrument plug-in, no-output tracks). Plug-ins that exist on only one platform can still be heard; their parameters may not be editable. Incompatible third-party Mac plug-ins can be bounced in place before the project is taken to iPad.

**Recording / mixing / interfaces.** Logic Pro for iPad supports Core Audio and Core MIDI devices. USB-C audio interfaces appear in Audio Devices; the Fader sets each interface input as a track source. The guide says to check the manufacturer for iPadOS compatibility. A powered USB-C hub or a self-powered interface is noted for multiple devices or long sessions. Official pages opened this turn do not state a maximum track count. Multi-track recording is documented in the “Record to multiple audio tracks” topic (URL in the source list).

---

## 11. n-Track Studio for iOS

**Source opened:** [n-Track Studio for iOS product page](https://ntrack.com/ios-multitrack-studio.php). The general [User Guide](https://ntrack.com/help/guide.en.html) opened this turn is written around desktop menus (Settings menu, Audio Devices window) and was not used as the iOS export authority.

**Export and transfer (product page wording).** “Record Audio & MIDI instruments on the move and export as WAVs — or use our .sng format to load iOS sessions on n-Track Studio for Mac & Windows to finalise mixes.” Also listed: “Import and export .wav, .aif & .m4a audio files”; “Import from iTunes library or using iTunes file sharing”; “Single click mixdown & send song via email”; “Export tracks in 16, 24, 32 or 64 bit audio format”; “Audio copy & paste to exchange audio files with other apps (compatible with Sonoma and Intua standards).”

**Formats / I/O.** “24 bit & 192 khz capable (frequencies above 48000 hz require an external audio interface).” “Record audio from device built-in mic — or from up to 32 audio inputs (with external audio interface & camera connection kit).” “Allows monitoring and processing live audio input with near-zero latency.”

**Interop.** “Supports Inter-App audio. Send MIDI and receive audio from 3rd party apps.” “Supports Audiobus.” “AU3 Support — Load your favourite Audio Units instruments and effects.” Songtree integration is listed for making music online from inside a project.

**Share sheet vs direct.** Official iOS page names email mixdown, file import/export of WAV/AIF/M4A, iTunes File Sharing, copy/paste, and `.sng` for desktop. It does not, in the page opened this turn, name AudioShare, Dropbox, or Google Drive as built-in buttons. Whether those appear via the iOS share sheet was not confirmed in official n-Track pages opened this turn. User-forum posts discuss a packed `.sgw` “multitrack song” file; that extension was **not** found in the official product page or guide opened this turn, so it is not treated as a documented fact here.

---

## 12. Auria and Auria Pro (WaveMachine Labs)

**Source:** [Auria Pro product / feature page](https://auriaapp.com/auria). A separate hosted user-guide PDF was not successfully opened from WaveMachine Labs this turn; facts below are limited to that official feature page.

**Export destinations and formats (feature page wording).** “Output as an .m4a or .wav file, use Audio Copy/Paste, or output directly to iTunes, Soundcloud, or Dropbox. Or export an AAF session which you can bring into Pro Tools, Nuendo, Logic, Digital Performer or other DAWs.” The “And more” list includes “DropBox, SoundCloud, AudioShare, and Audio Copy/Paste support.” Sample rates: 44.1, 48, and 96 kHz; “24-bit recording.” AAF import and export is listed under recording/playback.

**Share sheet vs direct.** The page uses the words “output directly to iTunes, Soundcloud, or Dropbox” and names AudioShare as supported. The exact UI (in-app uploader vs share sheet) is not shown on the marketing page opened.

**Project sync / desktop.** AAF is the documented DAW interchange. “Save Project to other App” is described as the way to “backup and restore your Auria projects to external media.” External hard drive support is listed for Auria Pro.

**Recording / mixing / interfaces.** “Unlimited tracks” (Auria Pro); “Up to 24 tracks of simultaneous recording when used with compatible audio interfaces.” “True 100mm faders when used in Portrait Mode.” 64-bit double-precision mixing engine; 8 subgroups and 6 aux sends; up to 32 buses; ChannelStrip on every channel; MasterStrip on subgroups and master. “Auria will record from the iPad mic, but a compatible USB Class 2 audio interface and Camera Connection Kit is recommended.” “Audio Units, Inter-app Audio, and Audiobus support.” WIST wireless sync is listed. Compatibility line: iPad 4 or later recommended; iOS 6.1 or later required (this minimum may be historical relative to current App Store requirements; it is quoted as printed on the page opened).

---

## 13. MultiTrack DAW (Harmonic Dog), Koala Sampler, BeatMaker 3

### MultiTrack DAW

**Source:** [MultiTrack DAW Help](https://www.harmonicdog.com/multitrack/en/help-portable-inline.html).

**Export.** Menu → **Help / Export / Upgrade** → Export tab. **Mixdown** “will render the current song to a file and place it in the MultiTrack Documents folder, aka the Shared tab.” That folder “will also appear in the Files app on the device (Files app → Browse → On My Phone → MultiTrack).” On a Mac, Finder can drag files in and out; on Windows, iTunes File Sharing. After mixdown, a **Share** button on the file can send it to an email app. Options: **Export Loop Only** (if loop markers are on); **Separate Tracks (Stems)** into a folder; optional normalize on stems; **Multi-channel Wav** (stems + wav filetype) combines stems into one multi-channel WAV.

**Destinations.** The Shared / Documents folder (Files app, Finder, iTunes File Sharing), the Share button (email and, by implication of iOS, other share targets — the help page’s worked example is Email), and **Wi-Fi** transfer: an on-device IP address opened in a computer browser on the same network, showing the Documents folder. Projects are shared by archiving first, then long-touching the zipped project to share. Incoming audio from other apps is copied into the Shared tab.

**Formats.** New Project panel sets “name, bit depth, and samplerate.” The help page documents a wav filetype for the multi-channel option; it does not, in the text opened, enumerate every mixdown container (WAV vs AIFF vs AAC) beyond that wav option and the bit-depth/sample-rate project settings.

**Workflow.** Touch **Hotbox** (long-touch on a region or track) for copy, paste, bounce, edit, slice. Track buttons cover input select, arm, Track FX (Compressor, EQ, AU/IAA effects, Bus 1 and 2 sends), mute, solo, freeze. Bounce of selected regions applies volume, fades, panning, normalization, and Track FX, but not Bus FX or Main FX. AU/IAA plugins and track freeze are documented.

### Koala Sampler

**Source:** [Koala Sampler Manual — Main Menu / Export](https://manual.koalasampler.com/mobile/7-main-menu/).

**Export menu.** Selected sample(s), all samples (zipped), current sequence, all sequences, **Share Koala Song** (a `.koala` file “can be opened in any other version of Koala”), current sequence as MIDI, Ableton Drum Rack (`.adg`), and Ableton Live Set (mixed loops for Live Lite, or stems for paid Live, on iOS/macOS/Windows). Sequences export as **MIXED** (one stereo file), **STEMS** (one file per pad, delivered as a zip), or, with the Mixer add-on, **BUSES**.

**Formats.** WAV, FLAC, or AAC. Sample rate: 22.05, 44.1, 48, or 96 kHz (a speaker icon marks the session rate; a different choice resamples). Bit depth: 8, 12, 16, 24, or 32 bit for WAV; a smaller set for FLAC; AUTO for AAC. “16-bit WAV exports use dithering.”

**Destinations / sync.** After render, the manual describes sharing (including Share Koala Song). On iOS and macOS with iCloud Drive enabled, the song list can switch between **DEVICE** and **ICLOUD**. Import Audio can use Koala’s browser, the system picker, or **AudioShare on iOS** (this setting is documented for import). Songs and packs can also be imported when opened from another app or the Files app. The manual does not name Dropbox or Google Drive as built-in buttons; those would be reached only if the system share/picker surfaces them.

**Workflow.** Background save on iOS “with every change.” Perform screen, sequencer, and a mixer (add-on) are part of the product; this is a sampler/sequencer more than a tape-style DAW.

### BeatMaker 3 (Intua)

**Sources:** [Importing, Exporting and Sharing Files](https://support.intua.net/hc/en-us/articles/210181426-Importing-Exporting-and-Sharing-Files) (updated 2021-10-13); [How to convert your song into an audio file](https://support.intua.net/hc/en-us/articles/115003454623-How-to-convert-your-song-into-an-audio-file) (updated 2020-04-30).

**File transfer methods listed:** iTunes File Sharing; an iCloud account; a **Dropbox account** (in-app login, side-by-side browser, Download / Upload buttons); the device Music Library; **AirDrop and other iOS apps** via the iOS sharing panel; the **Files** app (since iOS 11), which can “manage, copy, share and edit all files located within BeatMaker.”

**Bounce / export formats.** Browser → **EXPORT**: **MASTER** (all tracks to one audio file) or **TRACKS** (selected tracks or pads). Export zone can be set to SONG or LOOP markers. File options: **WAVE (uncompressed)** or **AAC (compressed)**; a **bit resolution** can be selected; optional normalize (peak to 0 dB). Intua’s article notes, as information, that “a CD quality audio file is WAVE and 16 bits.” After export, a **SHARE** button “transfer[s] your exported song to another device, app, etc…” AudioShare and Google Drive are not named in these two official articles; they could appear in the iOS sharing panel or Files if installed.

---

## 14. USB class compliance, background audio, and inter-app protocols

**USB Audio Class / Core Audio.** Apple TN3190 (2025-10-07) states that USB audio devices for Mac, iPad, and iPhone “must conform to” the USB-IF Audio Device Class specifications, and discusses ADC 1.0 through 4.0, channel-count and sample-rate limits on older ADC1 Full Speed devices, and the built-in Apple USB audio driver. Logic for iPad documents Core Audio–compliant interfaces on USB-C. Cubasis documents class-compliant audio and MIDI hardware. Auria recommends a USB Class 2 interface plus a Camera Connection Kit. n-Track’s iOS page names “external audio interface & camera connection kit” for up to 32 inputs. Ferrite states that any standard USB audio device should work, with possible extra power needed, and that iPhone/iPad accept only one USB audio device at a time. AUM lists every channel of a connected external interface as a hardware input or output.

**Background audio.** AUM documents continued background running while channel strips exist. Ferrite documents that iOS may interrupt recording when another app (for example the Phone app) takes the audio hardware, and that v3.2 adds “background export, where available.” Other apps’ official pages opened this turn did not give a similarly explicit background-recording policy.

**AUv3, Inter-App Audio, Audiobus, AudioShare.**

- **AUv3** is the current in-process plugin format used by AUM, Cubasis, Logic for iPad (its own and third-party Audio Units, subject to platform compatibility), n-Track, MultiTrack DAW, Auria Pro, and Ferrite (AU extensions chapter).
- **Inter-App Audio (IAA)** is still listed by AUM, Cubasis, n-Track, MultiTrack DAW, and Auria Pro. AUM notes IAA’s lack of a standard latency-reporting interface.
- **Audiobus** is listed by AUM, Cubasis, n-Track, Auria Pro, and AudioShare (AudioShare can record Audiobus-compatible apps).
- **AudioShare** is a file hub and, for AUM, the recordings folder. Cubasis and Auria name it as an export/import destination. Koala can use it as the import picker.

---

## 15. Side-by-side snapshot (facts only)

| App | Documented bounce formats | Documented destinations / handoff | Project / desktop transfer | Interface / tracks (as officially stated) |
| --- | --- | --- | --- | --- |
| GarageBand iOS | Uncompressed WAV or AIFF; compressed quality option; ringtone (≤30 s). Bit depth not stated in pages opened. | Save to Files, Mail, Messages, AirDrop, Open in, sharing extensions, Finder File Sharing. SoundCloud via Files then the SoundCloud app. | iCloud Drive; AirDrop; cable + Finder. Projects must stay on-device or in iCloud Drive — not Dropbox/Google Drive/Box/OneDrive. Openable in Logic for iPad (converted copy). | Up to 32 tracks, 2000 bars. USB channel count not stated in pages opened. |
| AUM | Recordings: 16-bit, 24-bit, or 32-bit float, at the hardware sample rate. | Written directly into AudioShare; Files menu export; usual iOS sharing options; File Player can browse AudioShare and cloud/USB via Files. | Session files shareable via iOS sharing; auto-save of last state. | All channels of a connected interface; per-channel or bus mix recording. Background audio while strips exist. AUv3, IAA, Audiobus. |
| Cubasis 3 | WAV, AIFF, FLAC, M4A, MP3 (44.1/48 kHz), MIDI. Mixdown WAV uses project rate (44.1/48/96 kHz) and bit depth (16/24/32). | Direct Email and AudioShare buttons; More / Project / DAWproject open the system share sheet (Dropbox, Google Drive, AirDrop, Files named). | Zip of `.cbp` + WAVs; `.dawproject` for Cubase and other DAWs. Import from AudioShare, Files, Dropbox app Export. | Unlimited audio/MIDI tracks (App Store). 24 I/O default, optional 64/64 beta. Class-compliant hardware; AUv3, IAA, Audiobus. |
| Ferrite | Default share: AAC M4A. Also MP3, ALAC CAF, WAV (paid for lossless/WAV/stems/video). | iOS share sheet / Sharing Extensions; examples given: email, iCloud, Dropbox. Archives via File Sharing or Dropbox. Save to Ferrite Library bounce. | Archive zip of project + audio. | Free: first 1–2 USB channels. Pro: up to 8. One USB audio device at a time. AU extensions. Background export in v3.2 “where available.” |
| BandLab iOS | Mixdown: M4A, H.264 video. Per-track: MIDI, WAV, M4A. (Web mixdown also offers 16-bit / 44.1 kHz WAV.) | Download directory; help text names a file-saving app “similar to Dropbox or Google Drive.” | Projects live in BandLab’s cloud; same project on web and mobile. | Track / USB limits not in the help articles opened. |
| Logic Pro for iPad | AIFF/WAVE at 16, 24, or 32-bit float, choosable sample rate; M4A as AAC (64–320 kbit/s, optional VBR) or ALAC. Stems as a ZIP. | Save to Files (not the default LOGICX folder), share sheet, AirDrop, email for bounced audio, Voice Memos. SoundCloud via Files then the SoundCloud app. | iCloud Drive, AirDrop, external disk, or zipped third-party cloud. Round-trip with Logic Pro for Mac 10.7.8+ as a `.logicx` package. | Core Audio / Core MIDI interfaces. No track-count cap stated in pages opened. Sample rate >96 kHz blocks Mac→iPad open. |
| n-Track iOS | Export WAV; also AIF and M4A; track export at 16/24/32/64-bit; up to 192 kHz with an interface. | Email mixdown; iTunes File Sharing; copy/paste. `.sng` to open iOS sessions on Mac and Windows. | `.sng` on the official iOS product page. | Up to 32 inputs with interface + camera connection kit. IAA, Audiobus, AUv3. |
| Auria Pro | WAV or M4A output; 24-bit recording at 44.1/48/96 kHz; AAF sessions. | Feature page: iTunes, SoundCloud, Dropbox, AudioShare, Audio Copy/Paste; AAF to desktop DAWs. | AAF; Save Project to other App / external drive. | Unlimited playback tracks; up to 24 simultaneous inputs; USB Class 2 + Camera Connection Kit recommended. AU, IAA, Audiobus. Portrait 100 mm faders. |
| MultiTrack DAW | Mixdown to the Documents folder; wav option for multi-channel stems; project bit depth and sample rate are set when creating a project. | Files app (On My Phone → MultiTrack), Finder / iTunes File Sharing, Share button (email documented), Wi-Fi Drive in a computer browser. | Zip/archive a project, then share the zip. | AU/IAA FX, busses, freeze. Channel count per track is mono or stereo from the first region. |
| Koala Sampler | WAV, FLAC, AAC; 22.05–96 kHz; WAV bit depths 8–32 (16-bit dithered). Mixed, stems (zip), or buses. | Share sheet after render; `.koala` songs; iCloud Drive song list; Ableton `.adg` / Live Set. AudioShare named as an import picker. | `.koala` files; iCloud Device/iCloud song lists; Ableton export. | Sampler/sequencer/mixer; not a full tape DAW. |
| BeatMaker 3 | WAVE or AAC; selectable bit resolution; optional normalize. Master or selected tracks/pads. | In-app Dropbox; iCloud; Files app; AirDrop and the iOS sharing panel; iTunes File Sharing; Share after bounce. | Session files via the same transfer methods. | Not further specified in the two support articles opened. |
| AudioShare | Convert to WAV, AIFF, CAF, AAC, ALAC; 8–96 kHz; 16/24/32-bit play/record. | Open in, Files / File Provider, built-in Dropbox client, Wi-Fi Drive, File Sharing, email, copy/paste, SDK import from other apps. | Wi-Fi Drive and File Sharing to a computer. | Records from mic, interfaces, IAA, Audiobus. |

---

## 16. Gaps — not found in official pages opened this turn

- GarageBand for iOS: numeric bit depth and sample rate of Uncompressed WAV/AIFF; official USB input-channel count.
- AudioShare: no full official user manual on kymatica.com; current status of the built-in Dropbox and SoundCloud clients; no official built-in Google Drive client.
- n-Track: official iOS page does not name AudioShare, Dropbox, or Google Drive; the packed `.sgw` filename used on user forums was not found in official pages opened.
- Auria: mixdown bit-depth menu and the exact Share UI were not in the official user-guide PDF (that PDF was not opened from the vendor this turn).
- BandLab iOS: USB/AUv3/AudioShare behavior; whether a WAV mixdown of the whole song exists on iOS (the formats table lists WAV for iOS individual tracks and for web mixdowns, not for iOS mixdowns).
- Web Share API: no official numeric file-size limit for sharing a WAV from iOS Safari; no official guarantee that AudioShare, Dropbox, or Google Drive icons will appear in that sheet.
- Inter-App Audio’s future status (deprecated or not) was not taken from an Apple page opened this turn; vendor manuals still list it.

---

## 17. Source list

- Apple Support, Share GarageBand for iOS and Logic Pro for iPad songs to SoundCloud, https://support.apple.com/en-us/105033 (2023-12-14)
- Apple Support, About GarageBand for iOS 2.3 and third-party cloud storage apps, https://support.apple.com/en-us/101861 (2023-10-11)
- Apple Support, Back up your GarageBand for iOS songs, https://support.apple.com/en-us/101936
- Apple, Share songs with GarageBand for iPhone, https://support.apple.com/guide/garageband-iphone/share-songs-chs39284d66/ios
- Apple, Use iCloud with GarageBand for iPhone, https://support.apple.com/guide/garageband-iphone/use-icloud-with-garageband-chsdfe5c2c2/ios
- Apple, Build a song in GarageBand for iPhone, https://support.apple.com/guide/garageband-iphone/build-a-song-in-tracks-view-chsb34b9757/ios
- Apple Support, Open a GarageBand project in Logic Pro for iPad, https://support.apple.com/en-us/101622 (2026-07-06)
- Apple Support, Bounce and save your Logic Pro for iPad project, https://support.apple.com/en-us/101623 (2024-06-30)
- Apple Support, How to share a Logic Pro for iPad project, https://support.apple.com/en-us/101762 (2024-03-21)
- Apple Support, Work on a Logic Pro project on your iPad and your Mac, https://support.apple.com/en-us/101624 (2026-07-06)
- Apple, Intro to exporting and sharing in Logic Pro for iPad, https://support.apple.com/guide/logicpro-ipad/intro-to-exporting-and-sharing-lpip8619872a/ipados
- Apple, AIFF and WAVE file options in Logic Pro for iPad, https://support.apple.com/guide/logicpro-ipad/aiff-and-wave-file-options-lpip13845bbf/ipados
- Apple, M4A file options in Logic Pro for iPad, https://support.apple.com/guide/logicpro-ipad/m4a-file-options-lpipaf481b01/ipados
- Apple, Connect external devices with Logic Pro for iPad, https://support.apple.com/guide/logicpro-ipad/connect-external-devices-lpip26513101/ipados
- Apple Developer, TN3190: USB audio device design considerations, https://developer.apple.com/documentation/technotes/tn3190-usb-audio-device-design-considerations (2025-10-07)
- Kymatica, AUM Users Guide, http://kymatica.com/aum/help
- Kymatica, Apps, http://kymatica.com/apps/
- App Store, AudioShare (Kymatica AB), https://apps.apple.com/us/app/audioshare/id543859300
- AudioShareSDK, https://github.com/lijon/AudioShareSDK
- Steinberg Help, Cubasis 3.8 Share, https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/mediabay_share_r.html
- Steinberg Help, Cubasis 3.8 Mixdown, https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/mediabay_mixdown_r.html
- Steinberg Help, Cubasis 3.8 Project settings, https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/setup_project_r.html
- Steinberg Help, Cubasis 3.8 Import, https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/media_bay_import_r.html
- Steinberg Help, Cubasis 3.8 Plug-in and Hardware Support, https://www.steinberg.help/r/cubasis/3.8/en/cubasis/topics/plugin_and_hardware_support_c.html
- App Store, Cubasis 3, https://apps.apple.com/us/app/cubasis-3-daw-music-studio/id1207839273
- Wooji Juice, Ferrite User’s Guide, https://service.wooji-juice.com/ferrite/user-guide/ferrite-user-guide-2.0.2.html
- Wooji Juice, Ferrite Support, https://www.wooji-juice.com/products/ferrite/support
- Wooji Juice, Ferrite Overview, https://www.wooji-juice.com/products/ferrite/
- BandLab Help, Downloading Mixdowns and Tracks, https://help.bandlab.com/hc/en-us/articles/115002959774-Downloading-Mixdowns-and-Tracks (2026-10-15)
- BandLab Help, Supported Import and Export File Formats, https://help.bandlab.com/hc/en-us/articles/360036010533-Supported-Import-and-Export-File-Formats (2026-06-26)
- n-Track, n-Track Studio for iOS, https://ntrack.com/ios-multitrack-studio.php
- WaveMachine Labs, Auria Pro, https://auriaapp.com/auria
- Harmonic Dog, MultiTrack DAW Help, https://www.harmonicdog.com/multitrack/en/help-portable-inline.html
- Elf Audio, Koala Sampler Manual — Main Menu, https://manual.koalasampler.com/mobile/7-main-menu/
- Intua, Importing, Exporting and Sharing Files (BeatMaker), https://support.intua.net/hc/en-us/articles/210181426-Importing-Exporting-and-Sharing-Files (2021-10-13)
- Intua, How to convert your song into an audio file (BeatMaker), https://support.intua.net/hc/en-us/articles/115003454623-How-to-convert-your-song-into-an-audio-file (2020-04-30)
- MDN, Navigator.share(), https://developer.mozilla.org/en-US/docs/Web/API/Navigator/share
- web.dev, Web Share, https://web.dev/articles/web-share
- W3C, Web Share API, https://www.w3.org/TR/web-share/
