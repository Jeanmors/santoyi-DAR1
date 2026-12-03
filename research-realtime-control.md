# FINDINGS ONLY — no recommendations

**Date:** 2026-12-02  
**Subject:** Real-time multi-device control: when a phone and a computer are on the same Wi-Fi and logged into the same account, moving a mix knob on one moves it on the other, like a video game.  
**Product context:** Santoyi DAR (Digital Audio Reel). One codebase: a website at santoyi.com/DAR1 plus a desktop app (the web UI wrapped with a native low-latency audio engine; Electron vs Tauri not chosen; a JUCE prototype exists). A phone app/website is used for mixing. Login is a self-hosted Auth.js account. Luis leans toward C-style sync: recordings stay put and mix settings travel (`notes.md`, CORE ARCHITECTURE and crossroads Q6). UI item 16 describes same-Wi-Fi mirrored control and one project file across phone, desktop, and website. UI item 16b adds Luis's reference point (Focusrite Control) and the vision that the mobile app is itself a full DAW **and** a simultaneous controller for the desktop app — one whole unit, like a Nintendo Switch or PlayStation docked or undocked.

This file is **findings only**. It contains no recommendations, no picks, and no product advice. Research is for inspiration only; nothing here is to be copied as UI, code, protocol, or assets. Figures and behaviors below are taken only from sources opened for this research and are dated and linked. Where a source is silent, that silence is noted rather than filled in.

The question this file answers is: how existing DAWs, remote-control apps, interface-control apps, and collaborative web apps achieve (or do not achieve) live mirrored control, what the most praised approaches actually require, and how those patterns sit next to C-style sync and next to a phone app that is also a standalone DAW.

---

## 1. Scope and method

Official manuals, vendor help centers, vendor product pages, and platform API docs were opened first. Magazine reviews and third-party blogs were used only where they report a firsthand observation or to locate official URLs; those are marked as such. Forum posts and reverse-engineered protocol notes are marked unofficial.

Products and patterns covered: Ableton Link; Logic Remote; GarageBand for iOS as a standalone DAW versus Logic Remote as a controller; Avid Control / EUCON; Steinberg Cubase iC Pro and Cubasis; PreSonus Studio One Remote / UC Surface / UCNET; Focusrite Control 2 (desktop and iOS/Android); FL Studio Remote versus FL Studio Mobile; Bitwig via R-KONTROL; TouchOSC and Lemur (OSC); Apple Network MIDI / RTP-MIDI; Mackie Control / HUI; Ardour's WebSockets Server; WebRTC data channels; Figma multiplayer and Yjs / Liveblocks; browser limits on raw UDP, mDNS, and Direct Sockets.

"Most praised" below is judged by documented adoption (first-party shipping products, official protocol ecosystems) and published praise from sources opened this turn — not by a ranking invented here.

---

## 2. A limit that shows up immediately: Ableton Link does not move mix knobs

Ableton Link is often named in the same sentence as "devices staying in time on a local network." Official documentation is clear about what it actually shares.

Ableton's Link documentation: "Ableton Link is a technology that synchronizes musical beat, tempo, phase, and optionally start/stop commands and arrangement position across multiple applications running on one or more devices." Apps on the same local network discover each other and form a session. Anyone can change tempo; the others follow. Link is "not designed to orchestrate multiple instruments so that they play together in lock-step along a shared timeline." Each app keeps its own timeline. ([Ableton Link documentation](https://ableton.github.io/link/))

Ableton's official FAQ, under "What kind of data is sent via Link?": "Link provides tempo sync and a grid to which apps can align. In Live 9, there are no Song Position or Start/Stop messages sent via Link, nor can any other MIDI data be sent. In Live 10 the feature 'Start Stop Sync' additionally shares Transport Start and Stop Commands." To send MIDI notes or Control Change messages to another computer, Ableton points users to "a virtual MIDI network instead." Link does not work on a VPN and is not supported over Bluetooth. ([Ableton: Link features and functions FAQ](https://help.ableton.com/hc/en-us/articles/209776125-Link-features-and-functions-FAQ))

**Finding:** Link is widely adopted for tempo, beat, and phase. The official pages opened for this research do not describe Link sending fader, pan, mute, plugin, or other mixer-parameter values. It is not a solution, on those pages, for "move a knob on the phone, see it move on the computer."

---

## 3. Reference implementation: Focusrite Control 2

Luis named the Focusrite Control app as the reference point: the phone controls interface inputs and outputs while the desktop handles the audio; the phone is a remote control surface. Official pages describe the current product as **Focusrite Control 2** (desktop on Windows and macOS) plus a pairing **Focusrite Control 2** app for iOS and Android. Features "may vary depending on your platform and which device is connected." ([Focusrite Control 2 product page](https://focusrite.com/software/focusrite-control-2))

### 3.1 How the phone connects

Official pairing and user-guide wording:

- The mobile app "allows you to remotely control your devices **via Focusrite Control 2 on your desktop computer**." It "requires the device to be connected to your desktop computer and the Focusrite Control 2 desktop app to be installed and running." ([Focusrite Support: problems pairing Focusrite Control 2 for iOS and Android](https://support.focusrite.com/hc/en-gb/articles/21402515137042-I-m-having-problems-pairing-Focusrite-Control-2-for-iOS-and-Android-to-my-desktop-computer), updated 2026-11-30)
- "The mobile app lets you connect mobile devices on the same Wi-Fi network as your computer to control and view Focusrite Control 2." A Remote Devices tab on the desktop app "lets you manage any phones or tablets you've previously connected." ([Focusrite User Guides: Using Focusrite Control 2 with your 2i2 3rd Gen](https://userguides.focusrite.com/hc/en-gb/articles/37292591777426-Using-Focusrite-Control-2-with-your-2i2-3rd-Gen), updated 2026-10-05)
- To start: install Focusrite Control 2 on the computer, then connect the phone or tablet to the **same network**. ([Focusrite Control 2 product page](https://focusrite.com/software/focusrite-control-2))

Official troubleshooting adds the discovery and pairing conditions:

- Computer and phone must be on the **same network** and the **same subnet**. A "Home" network and a "Guest" wireless network are "likely" on different subnets and "will not be able to talk to each other."
- **Multicast** must be enabled on the router, or the mobile app cannot connect. VPNs should be disconnected on both sides.
- The desktop app must be allowed through the computer firewall (Windows: "Public" checkbox for Focusrite Control 2; macOS: "Allow incoming connections").
- On iOS, the app needs **Local Network** permission, and **Camera** permission "to scan the QR code on your computer." Android needs Camera permission.
- Supported interfaces for the mobile app (as of the 2026-11-30 article): ISA C8X; Scarlett 4th Generation; Scarlett 3rd Generation; Clarett+ and Clarett USB; Scarlett 6i6, 18i8, and 18i20 2nd Generation.

Sound on Sound's January 2025 review of the Scarlett 18i20 4th Gen, written from firsthand use, describes the start of a session: "Connection is initiated by scanning a QR code generated from the desktop Focusrite Control 2." ([Sound on Sound: Focusrite Scarlett 18i20 4th Gen](https://www.soundonsound.com/reviews/focusrite-scarlett-18i20-4th-gen), January 2025)

**Protocol:** official pages opened for this research do **not** name the wire protocol (they do not say OSC, MIDI, WebSocket, or a public specification). What they do require — same subnet, multicast, incoming desktop connections, iOS Local Network permission, QR-code pairing — is consistent with a local-network discovery and then a direct connection to the running desktop app. That is an observation about the documented requirements, not a claim about the undocumented packet format.

### 3.2 What the phone can control

From Focusrite's product page and related official article:

- Preamps, Auto Gain, Clip Safe, and Air modes, including multi-channel Auto Gain "via the desktop app or remotely on iOS and Android."
- Headphone / monitor mixes: "control of the level, pan, mute, and solo for each channel." Multiple musicians can each use the mobile app "to manage their own headphone mix."
- "Adjust output levels and other monitoring functions" when the interface is in a rack or out of reach. "Available controls vary by device."
- "Seamless wireless pairing" for "wireless control over inputs and monitoring mixes."

([Focusrite Control 2 product page](https://focusrite.com/software/focusrite-control-2); [Focusrite: Control 2 apps now support Scarlett 3rd Gen, Clarett+, and more](https://us.focusrite.com/articles/focusrite-control-2-ios-and-android-apps-now-support-scarlett-3rd-gen-clarett-and-more/))

Sound on Sound: the app "looks and feels identical and works as well from a touchscreen as the desktop version does under mouse control," and "closely mirrors its desktop counterpart." Auto Gain can be triggered from the phone "as long as WiFi is available." ([Sound on Sound, January 2025](https://www.soundonsound.com/reviews/focusrite-scarlett-18i20-4th-gen))

### 3.3 What the phone cannot control

Official limits, stated more than once:

- "The Focusrite Control 2 mobile app can only control the Focusrite Control 2 when it's running on your computer. It's not possible to use the mobile app to control your Scarlett directly." ([2i2 3rd Gen user guide](https://userguides.focusrite.com/hc/en-gb/articles/37292591777426-Using-Focusrite-Control-2-with-your-2i2-3rd-Gen))
- "The FC2 mobile app acts as a remote control for the desktop Focusrite Control 2 application. It does not recognise and cannot control the features of an interface connected directly to the iPhone or iPad." Sample rate and clock source are set in the desktop app's Device Preferences **before** connecting the interface to an iPhone or iPad. ([Focusrite Support: Preparing a mains-powered audio interface for use with an iPhone or iPad](https://support.focusrite.com/hc/en-gb/articles/37892145926546-Preparing-a-mains-powered-audio-interface-for-use-with-an-iPhone-or-iPad), updated 2026-11-19)
- The iOS App Store listing: "Focusrite Control 2 cannot control your Scarlett when it is connected via USB to your mobile/tablet." ([App Store: Focusrite Control 2](https://apps.apple.com/no/app/focusrite-control-2/id6479611881))

The mobile app is therefore a **remote view of the desktop control panel**, not a standalone interface mixer that keeps working if the computer is off or if the Scarlett is plugged only into the phone. Official pages do not describe it as a DAW.

### 3.4 How this sits next to Luis's Switch analogy (finding, not a judgment)

Luis's analogy is: dock it and see it on the TV (desktop), undock it and take it elsewhere (phone), **same system throughout**; the mobile app is itself a full DAW **and** a simultaneous controller. Focusrite Control 2, on the official pages, matches the **mirrored control surface** half of that picture (same-looking UI on phone and computer, bidirectional control of the desktop mixer while both are on the same Wi-Fi) and does **not** match the **undocked standalone** half (the phone app does not run the interface, or a DAW, on its own).

---

## 4. How existing products handle "a phone that is a full app and also a remote"

The Switch/PlayStation picture — one system, docked or undocked — is uncommon in the music products opened for this research. The usual pattern is a **split**: one app is the standalone mobile DAW (or sketchpad), and a **different** app is the live remote for the desktop DAW. Project hand-off, when it exists, is usually a file share or a cloud copy, not a live knob-for-knob mirror.

### 4.1 Apple: Logic Remote is a controller; GarageBand for iOS is a separate standalone DAW

**Logic Remote** is "a companion app for Logic Pro and GarageBand on the Mac." It turns the iPad or iPhone into "a mixer, transport control, and a flexible Touch Instrument." It does not run a song by itself. The first time it opens, it lists Macs on the same Wi-Fi that are running Logic Pro, GarageBand, or MainStage. The user picks a Mac; an alert on the Mac asks the user to accept. Later connections with the same device "should happen automatically." A USB-C or Lightning cable is an official alternative if Wi-Fi drops. ([Apple: Connect Logic Remote on iPad](https://support.apple.com/guide/logicremote-logicpro-ipad/connect-logic-remote-chsa0054e974/ipados); [App Store: Logic Remote](https://apps.apple.com/us/app/logic-remote/id638394624); [Apple: Get started with Logic Remote on iPad](https://support.apple.com/guide/logicremote-garageband-ipad/get-started-chsff8c943/ipados))

What it can do, from Apple's listing and guides: mixer volume, pan, solo, mute, automation modes, level meters; transport (start, stop, record, cycle); markers and navigation; Smart Controls, patches, key commands, Touch Instruments, Live Loops and Step Sequencer on supported versions. Some features (Smart Controls, Sound Library, Smart Help, full mixer, plug-in controls) are listed as iPad-only. Multiple iOS devices can be used at once (noted in the 1.3.1 App Store release notes). Apple's pages opened here do not name the wire protocol; discovery is on the local network (or USB), and the Mac must accept the first pairing.

**GarageBand for iOS** is a standalone DAW on the phone or iPad. It is not Logic Remote. Sharing from Logic Pro for Mac to GarageBand for iOS is an iCloud export: "a special GarageBand for iOS-compatible version." In GarageBand's My Songs browser it appears "as a new song with a single track containing a reference mix of the entire project." New tracks can be added on iOS and later "added to the original project" when it is reopened in Logic. This requires an internet connection and an iCloud login. It is not described as a live, same-Wi-Fi mirror of the Mac mixer. A standard GarageBand-for-Mac project cannot be imported into GarageBand for iPhone. ([Apple: Share a project to GarageBand for iOS from Logic Pro for Mac](https://support.apple.com/guide/logicpro/share-a-project-to-garageband-for-ios-lgcpa81aa804/mac); [Apple: Share songs with GarageBand for iPhone](https://support.apple.com/en-ca/guide/garageband-iphone/chs39284d66/ios))

**Finding:** Apple ships both a live remote and a standalone mobile DAW, as **two apps**, with **two different connection models** (local accept-to-pair remote versus cloud file share). Official pages do not describe one Apple app that is both a full iOS DAW and a live controller of Logic on the Mac at the same time.

### 4.2 Steinberg: Cubasis is the mobile DAW; Cubase iC Pro is the remote; they are not the same app

**Cubase iC Pro** is "the Cubase remote control app." The App Store listing states: "Cubase iC Pro is a remote control app and will not function without a connection to Cubase." The computer needs Cubase 11 or newer, Apple Bonjour (built into macOS; a separate install on Windows), and the free Steinberg SKI Remote extension. The phone and computer must be on the same Wi-Fi. In Cubase, the user adds "Steinberg SKI Remote" as a remote device. An optional password ("Enable Authentication") can protect the connection. The app provides a Project page, MixConsole (faders, labels, pan, mute, solo, record/monitor or automation read/write), cue mixes (Control Room versions of Cubase), and a Key Commands page. Steinberg's manual calls the link "a proprietary protocol." ([Steinberg Help: Cubase iC Pro installation and setup](https://helpcenter.steinberg.de/hc/en-us/articles/12980237699218-Cubase-iC-Pro-system-requirements-installation-and-setup-in-Cubase), updated 2026-01-16; [Cubase iC Pro manual PDF](https://support.steinberg.de/downloads_software/Cubase_iC_Pro/Cubase_iC_Pro.pdf); [App Store: Cubase iC Pro](https://apps.apple.com/us/app/cubase-ic-pro/id573140262))

A third-party write-up (not official Steinberg) notes that SKI Remote also exposes `http://<PC-IP>:45000` (TCP port 45000), with an optional password, so a phone browser can open a limited remote view. That HTTP endpoint is **not** documented as a supported product path in the official Steinberg pages opened this turn, and the same write-up says it is not officially supported and that many functions do not work. ([diminished7.net write-up](https://diminished7.net/computer_music/87024), unofficial)

**Cubasis** is Steinberg's "fully equipped mobile DAW" for iPhone, iPad, and Android. Projects can be exported toward Cubase (and, in later versions, via DAWproject). In a 2019 Steinberg forum thread, a user asked whether Cubasis 3 could be used as a remote for desktop Cubase or Nuendo. Lars Slowak of Steinberg replied: "Cubasis is our fully equipped mobile DAW for iPhone and iPad. There are no plans to make the app a Cubase or Nuendo remote." ([Steinberg Forums, 2019-12-19](https://forums.steinberg.net/t/cubasis-3-as-a-remote-for-cubase-or-nuendo/138976))

**Finding:** Steinberg also splits the two jobs. Official materials do not describe Cubasis as a live controller of Cubase, or Cubase iC Pro as a standalone DAW.

### 4.3 Image-Line: FL Studio Remote is a controller; FL Studio Mobile is a separate standalone DAW

**FL Studio Remote** is officially "a free Android or iOS… user-configurable MIDI controller application for FL Studio." "Just open FL Studio on your computer and FL Studio Remote on your mobile device and you will be controlling it from your phone or tablet." Up to 15 devices can be used at once. It connects automatically when both are on the same network and "Enable FL Studio Remote" is on in FL Studio's MIDI settings. The first activation typically requires a firewall allowance. Official troubleshooting names **UDP ports 9050 and 9100** (and says FL Studio Remote "only uses port 9050" in one sentence, while also telling users to allow 9050 and 9100). Default tabs include Main (transport), Mixer, a clip launcher, and instrument pads. Linking follows "standard MIDI controller procedures." It replaces the older Image-Line Remote. Requirements stated on the page: FL Studio 2025.1 or higher, and Android 7.0 or iOS 13.0. ([FL Studio Remote manual](https://www.image-line.com/fl-studio-learning-content/fl-studio-online-manual/html/fl_studio_remote.htm))

**FL Studio Mobile** is a separate standalone mobile DAW. Official pages describe bringing a Mobile project into desktop FL Studio through the FL Studio Mobile plugin, not through the Remote app. ([FL Studio Mobile plugin documentation, located via search; the Remote manual itself does not present Mobile as a live remote](https://www.image-line.com/fl-studio-learning-content/fl-studio-online-manual/html/fl_studio_remote.htm))

**Finding:** same split as Apple and Steinberg: one free remote app for the desktop DAW, a different paid/standalone mobile DAW for working on the phone alone.

### 4.4 Focusrite Control 2, again, in this frame

Covered in §3: one product family, visually similar desktop and mobile UIs, live bidirectional control — but the mobile app is officially a remote for the running desktop app, not a standalone mixer or DAW.

### 4.5 A closer "same app on both devices" pattern: BandLab (cloud, not same-Wi-Fi hardware control)

BandLab ships one Studio that runs in a browser and in a mobile app. Official help: "All your projects are synced through the cloud and available from any of your devices with full compatibility." Mix View on mobile includes mute, solo, and a Mix Panel. ([BandLab Blog: The Beginner's Guide to BandLab Studio](https://blog.bandlab.com/studio-faq/))

Separately, BandLab documents **Live Sessions** in the web Mix Editor: invited collaborators "work in real-time." A 2020 BandLab blog post (still posted) says that in a Live Session collaborators can add parts to the mix, but "Only one person can record a Live Session at any one time," and "control can be passed to any other collaborator." Ordinary (non-live) collaboration is revision-based; collaborators listen, chat, and create their own revisions. ([BandLab Blog: Seven features on BandLab Web, 2020-06-16](https://blog.bandlab.com/seven-features-on-bandlab-web-you-may-not-know-about/); also summarized in `research-sync-options.md`)

**Finding:** BandLab is a case of "the same DAW on the phone and the computer," with cloud sync always and an optional live session. Official pages describe that live session as internet collaboration with a single recorder at a time, not as a same-Wi-Fi hardware-style mirror that keeps working if the internet is down. They do not document a Nintendo-Switch-style local dock/undock of one running session between a desktop engine and a phone.

### 4.6 Short comparison (facts only)

| Product | Standalone mobile DAW? | Live remote for the desktop app? | Same app does both? | How the two sides meet |
| --- | --- | --- | --- | --- |
| Logic Remote | No | Yes (Logic Pro, GarageBand, MainStage on a Mac) | No | Local Wi-Fi or USB; Mac accepts first pairing |
| GarageBand for iOS | Yes | No | No | iCloud share of a special iOS-compatible copy; not a live mirror |
| Cubase iC Pro | No | Yes (needs Cubase + SKI Remote + Bonjour) | No | Same Wi-Fi; optional password |
| Cubasis | Yes | No (Steinberg: no plans, 2019) | No | Project export / DAWproject into Cubase |
| FL Studio Remote | No | Yes (MIDI-style controller over the LAN) | No | Same network; UDP 9050 (and 9100 in firewall notes) |
| FL Studio Mobile | Yes | No (not in the Remote manual) | No | Project into desktop via the Mobile plugin |
| Focusrite Control 2 mobile | No (not a DAW; cannot drive the interface alone) | Yes (remote for the desktop Control 2 app) | No | Same Wi-Fi/subnet, multicast, QR pairing |
| BandLab Studio | Yes (phone and browser) | Not a desktop-DAW remote; it *is* the DAW | Same app family, via the cloud | Cloud sync; optional Live Session on the internet |

No official page opened for this research describes a shipping music product whose **one** mobile app is both a full standalone DAW and, at the same time, a live same-Wi-Fi controller of the desktop copy of that same DAW, in the docked/undocked sense Luis described. The closest published pieces are: (1) first-party remotes that **mirror** a desktop mixer (Focusrite Control 2, Logic Remote, Studio One Remote, and the others in §5), and (2) cloud DAWs that **are** the same app on phone and computer (BandLab).

---

## 5. How other first-party remotes and open protocols do the "knob moves on both screens" job

### 5.1 Logic Remote, Avid Control / EUCON, Studio One Remote / UCNET, Cubase iC Pro, R-KONTROL

These are first-party or first-party-adjacent **remote control surfaces**. The desktop DAW (or, for Focusrite, the desktop control app) is the engine. The phone or tablet is a live view and a set of controls. Fader moves travel both ways so meters and knobs stay visually in sync while the session is connected.

**Avid Control and EUCON.** EUCON ("Extended User Control") is Avid's "high-speed Ethernet protocol" between Avid surfaces (S6, S4, S1, Dock, and the Control app) and EUCON-aware applications (Pro Tools and partners including Logic Pro, Cubase, Nuendo, and others). Avid contrasts it with "traditional control protocols that rely on MIDI or USB": Ethernet "handle[s] significantly more data and deliver[s] faster response times." EuControl software on the workstation "links your workstation computer to the Control app and other Avid media controllers via the EUCON protocol." The tablet and the workstation must be on the same network (Wi-Fi or wired). Official networking guidelines recommend a dedicated NIC / separate network for best reliability, especially when Dante or other high-bandwidth audio is also present; they also say a separate network "is not always required" in simpler setups. ([Avid: EUCON](https://www.avid.com/control-surfaces/eucon); [Avid Control Guide v2025.12 (PDF)](https://resources.avid.com/SupportFiles/ProMixing/Avid_Control_Guide_v2025.12.pdf); [EUCON Networking Guidelines v2025.6 (PDF)](https://resources.avid.com/SupportFiles/ProMixing/EUCON_Networking_Guidelines_v2025.6.pdf))

A 2016 Production Expert community test of the then-named Pro Tools Control app over USB-Ethernet versus Wi-Fi, on an iPad 3 / EuControl 3.3.1 / Pro Tools HD 11.3.2, reported these **round-trip** times in milliseconds (one tester, that hardware, not an Avid lab figure):

- Camera Connection Kit and USB-Ethernet adapter: min 0.645, avg 0.709, max 0.771
- Wi-Fi router: min 2.110, avg 40.281, max 118.158
- Ad-hoc: min 25.801, avg 31.991, max 31.933 (the source prints that maximum)

The tester described the wired path as "much more responsive." This is a single 2016 community measurement, not a current official specification. ([Production Expert, 2016-03-16](https://www.production-expert.com/home-page/2016/3/16/pro-tools-control-app-shown-working-over-a-hard-wired-connection))

**PreSonus Studio One Remote and UC Surface (UCNET).** Studio One Remote is "a free remote control app" for Studio One on Mac and Windows. Official Play listing: it uses "the PreSonus UCNET protocol for network connectivity and remote control," "the same technology that powers… UC-Surface." It can "control any Studio One system on the same network" and "control a single Studio One with multiple remote apps simultaneously." Features listed include transport, mix console, plugin parameters via Control Link, cue mixes, and a commands page. PreSonus's technology page: UCNET "provides discovery, realtime monitoring, parameter control, and DFU" and is "registered at the Internet Assigned Numbers Authority (IANA)." It is built into Studio One, Studio One Remote, Notion, UC Surface, and StudioLive Series III, among others. ([Google Play: Studio One Remote](https://play.google.com/store/apps/details?hl=en_US&id=com.presonus.dawremote); [PreSonus Software: Technology](https://presonus.software/technology))

Official troubleshooting: devices on the same network; Windows firewall must allow Studio One; ISP-provided routers sometimes block device-to-device traffic; the UDP port named in that article is **UDP 47809**; Studio One must have "Allow remote control apps to discover this DAW" enabled. Wireless UC Surface connections to StudioLive mixers are "for control only"; "wireless technology does not currently support low latency audio transmission for live application." ([PreSonus: Studio One Remote not connecting](https://support.presonus.com/hc/en-us/articles/360003373651-Studio-One-Remote-not-connecting-to-Studio-One); [PreSonus: StudioLive AI/RM wireless connectivity](https://support.presonus.com/hc/en-us/articles/210048643-StudioLive-AI-RM-How-does-the-wireless-connectivity-work))

An unofficial reverse-engineered description of UCNET as used by Revelator units (not an official PreSonus spec) describes UDP broadcast discovery on port 47809, then a TCP control connection, plus UDP for level meters. That packet-level detail is **not** from PreSonus and is recorded only as third-party analysis. ([oddbear/Revelator.io24.Api, unofficial](https://deepwiki.com/oddbear/Revelator.io24.Api))

**R-KONTROL for Bitwig.** Bitwig does not ship an official first-party iPad remote in the pages opened here. R-KONTROL is a third-party iOS app plus a free Bitwig extension. Official site: the iOS device and the computer must be on the same Wi-Fi or Ethernet network; the computer "should appear automatically"; manual IP is a fallback; "optional password protection for use on public networks" is listed; the v1.7 notes mention a "modernized OSC stack." It controls transport, mixer, clips, remote controls, and devices. ([R-KONTROL](https://www.r-kontrol.com/))

**Praise / adoption notes (from sources opened):** Logic Remote has been the standard free iPad controller for Logic since 2013; MusicRadar covered it as a comprehensive official mixer/transport/instrument surface on launch. ([MusicRadar, 2013-07-17](https://www.musicradar.com/news/tech/apple-logic-remote-ipad-controller-app-what-does-it-do-580192)) Sound on Sound (January 2025) called Focusrite Control 2's new iOS/Android app one of the biggest software developments on the larger 4th Gen Scarletts, and listed "works well and closely mirrors its desktop counterpart" among the review's Pros. EUCON and UCNET are the control languages of entire hardware/software ecosystems (Avid surfaces; PreSonus mixers and Studio One), which is a form of industry adoption rather than a magazine quote.

### 5.2 OSC (Open Sound Control) over the local network — TouchOSC, Lemur, and similar

OSC is a CNMAT message format, commonly carried as UDP datagrams, also framable on TCP (OSC 1.0 length prefix, or OSC 1.1 SLIP). It is widely used for custom touch surfaces. It is transport-independent; UDP is the usual choice for live controls. ([CNMAT / Open Sound Control 1.0 spec](https://github.com/CNMAT/OpenSoundControl.org/blob/master/spec-1_0.md); [TouchOSC Connections · OSC](https://hexler.net/touchosc/manual/connections-osc))

**TouchOSC** (hexler) can run on phones, tablets, and desktops. Official manual: up to ten OSC connections; types are **UDP** (described as "the most common protocol for communication between OSC enabled applications and devices"), TCP client, or TCP server. Each connection has a host, send port, and receive port. The receive port can be advertised with **Zeroconf** (zero-configuration networking, the same family as Apple's Bonjour) so other apps can **Browse** and fill in host and port. Ableton Live, among others, has a dedicated TouchOSC setup path in the same manual set. TouchOSC also speaks MIDI, including networked MIDI, at the same time. ([TouchOSC: Connections · OSC](https://hexler.net/touchosc/manual/connections-osc); [TouchOSC product page](https://hexler.net/touchosc))

This is a **controller-to-host** model: the phone is a surface; the DAW (or a DAW extension such as DrivenByMoss for Bitwig) listens for OSC addresses and maps them to parameters, and can send values back so the on-screen faders follow the DAW. It is not, by itself, two copies of the same DAW.

Official TouchOSC pages opened here do not publish a millisecond latency figure. A 2026 third-party blog on iPad DAW controllers (not a vendor measurement) states that "WiFi adds 5–30ms of round-trip latency," called "usually acceptable" for fader moves and "noticeable" for tight automation, and recommends USB when possible. That range is the blog's claim, not a lab figure from hexler or Apple. ([TouchDaw blog, published 2026-07-14](https://touchdaw.com/blog/ipad-daw-controller/))

### 5.3 Network MIDI (RTP-MIDI / Apple MIDI Network) and Mackie Control / HUI

Apple's Audio MIDI Setup can "send and receive MIDI information between computers over a network" by creating a Network MIDI 2.0 or RTP session, publishing a network name, and setting a connection policy for "who may connect." Sessions are discovered on the local network (Apple's older developer documentation describes Bonjour advertisement as `_apple-midi._udp`). ([Apple: Share MIDI information over a network](https://support.apple.com/guide/audio-midi-setup/share-midi-information-over-a-network-ams1012/mac); [Apple MIDI Network Driver Protocol, archived](https://developer.apple.com/library/archive/documentation/Audio/Conceptual/MIDINetworkDriverProtocol/MIDI/MIDI.html))

Ableton's Link FAQ, already quoted, tells users to use "a virtual MIDI network" if they want to send MIDI notes or Control Change messages between computers.

Mackie Control (MCU) and HUI are MIDI-based control-surface languages used by many hardware desks and by DAWs including Ardour and Pro Tools (HUI especially). They can ride on USB MIDI or on network MIDI. They automatically map faders and buttons, at MIDI resolution. Official pages opened here do not present them as a modern first-choice for a custom phone app, but they are the compatibility fallback Avid mentions for workstations that do not speak EUCON. ([Avid: EUCON](https://www.avid.com/control-surfaces/eucon); [Ardour: Devices Using Mackie/Logic Control Protocol](https://manual.ardour.org/using-control-surfaces/devices-using-mackielogic-control-protocol/))

**Finding:** Network MIDI can move faders, and it works from native apps that can open MIDI ports. Classic MIDI CC is 7-bit (0–127) unless 14-bit or MIDI 2.0 is used. Ordinary browsers do not expose raw RTP-MIDI. This path is widely used for hardware surfaces and for some phone apps (FL Studio Remote presents itself as a MIDI controller). It is not the protocol Focusrite or Logic Remote document, and it is not what TouchOSC uses when it is in OSC mode.

### 5.4 WebSocket shared state, including a browser on the same LAN — Ardour, and the Figma / Yjs family

**Ardour's official WebSockets Server** is "an experimental control surface that allows controlling a running Ardour session via a web browser on any computer in the same local network." The connection is "two-way: any changes made in the web-based surface are immediately available in Ardour, and vice versa." Supported features on the manual page: channel faders and panners, mute, already-loaded LV2 plugin settings, and transport roll/pause. The Record toggle in that UI is "currently non-functional." Enabling "Web Sockets Server (Experimental)" in Preferences > Control Surfaces starts a server on **port 3818**. On the same computer: `http://localhost:3818/`. From another device on the LAN: `http://<host-ip>:3818/`. The log prints a listening URL such as `http://fedora:3818/`. This is a browser page; no extra phone app is required. The manual does not publish a latency figure and marks the feature experimental and not feature-complete. ([Ardour Manual: Using the WebSockets Server](https://manual.ardour.org/using-control-surfaces/websockets-server/))

**Figma multiplayer** (not a DAW, included because it is a well-documented "both screens show the same document" system): clients are web pages that talk to a cluster of servers **over WebSockets**. "Our servers currently spin up a separate process for each multiplayer document which everyone editing that document connects to." The service is **authoritative**: it "handles validation, ordering, and conflict resolution" and holds file state in memory. Figma deliberately did not use operational transforms; the 2019 engineering post describes a custom, simpler model inspired in part by CRDT literature. A 2022 follow-up: "95% of edits to a Figma file get saved within 600ms" — that figure is **time to durable save**, not the on-screen echo of a drag. ([Figma Blog: How Figma's multiplayer technology works](https://www.figma.com/blog/how-figmas-multiplayer-technology-works/), 2019-10-16; [Figma Blog: Making multiplayer more reliable](https://www.figma.com/blog/making-multiplayer-more-reliable/), 2022-10-20)

**Yjs** is a CRDT library "for building collaborative applications that sync automatically." Shared types (maps, arrays) "automatically merge without merge conflicts." Yjs is "network agnostic": "as long as all changes eventually arrive, the documents will sync." Community providers include **y-websocket** and **y-webrtc**. Hosted options named on the docs site include Liveblocks, Y-Sweet, and Tiptap. Official Yjs pages opened here do not publish an end-to-end millisecond figure for a fader move on a LAN. ([Yjs Docs](https://docs.yjs.dev/))

**WebRTC data channels** can move messages **directly between two browsers** (or between a browser and a native app that speaks WebRTC), with DTLS encryption mandatory. Delivery can be reliable and ordered (TCP-like) or unreliable and unordered (UDP-like, `ordered: false`, `maxRetransmits: 0`). Google's web.dev article: performance of the two modes "is about the same when there are no packet losses"; in reliable ordered mode, a lost packet blocks the ones behind it. A signaling server is still needed to introduce the peers; STUN/TURN servers are used when a direct path cannot be opened. ([web.dev: WebRTC data channels](https://web.dev/articles/webrtc-datachannels))

**Cloud relay versus local-network direct (finding):** a cloud WebSocket (Figma, Liveblocks, BandLab Live Session) works when the two devices are not on the same Wi-Fi, and it needs the internet. A local WebSocket (Ardour on port 3818) or a local WebRTC data channel works on the LAN and does not need a public server for the messages themselves, once the peers have found each other. Luis's stated mode is **same Wi-Fi**. The already-decided architecture also has a **cloud copy** for mixing on the website when the user is not at the computer; that is a different mode (continue later) unless both devices stay joined to a live session.

### 5.5 What a browser or phone website can and cannot do

Chrome's official Isolated Web Apps documentation is direct: "Standard web applications are typically restricted to specific communication protocols like HTTP and APIs like WebSocket and WebRTC. … They cannot establish raw TCP or UDP connections." The Direct Sockets API (`TCPSocket`, `UDPSocket`) exists only for **Isolated Web Apps** with a `direct-sockets` permission policy — "trusted, explicitly installed applications," not ordinary websites or everyday PWAs. ([Chrome Developers: Direct Sockets](https://developer.chrome.com/docs/iwa/direct-sockets))

Consequences that follow from pages opened this turn:

- A phone **website** or ordinary PWA can use **WebSocket** and **WebRTC data channels**. It cannot speak raw UDP OSC, raw RTP-MIDI, or raw EUCON/UCNET sockets, unless a native helper or an Isolated Web App is in the middle, or the desktop app exposes an HTTP/WebSocket endpoint (the Ardour pattern; the unofficial Cubase `:45000` HTTP pattern).
- Browsers do not offer general **mDNS / Bonjour browse** to ordinary pages. Ardour's instructions are: read the IP or hostname from the computer and type the URL. Focusrite and Logic Remote discovery run inside **native** apps (and need iOS Local Network permission).
- A public HTTPS site that then opens `ws://192.168.x.x` or similar is in the browser's **local network access** bucket: supporting browsers gate this with a permission prompt (`local-network` / `loopback-network`), and the feature is restricted to secure contexts. Mixed content to local HTTP can be relaxed only after that permission. ([MDN: Local network access](https://developer.mozilla.org/en-US/docs/Web/Security/Defenses/Local_network_access))

Native phone apps (Logic Remote, Focusrite Control 2, TouchOSC, Studio One Remote, Cubase iC Pro, FL Studio Remote) are not bound by those browser socket limits.

### 5.6 Pairing and security on the local network, as documented

Patterns that appear in official pages:

- **Accept on the computer, then remember the device:** Logic Remote.
- **QR code from the desktop app, camera on the phone:** Focusrite Control 2 (SOS firsthand; official support requires Camera permission for that QR code; previously connected devices are managed in a Remote Devices tab).
- **Optional password:** Cubase iC Pro ("Enable Authentication"); R-KONTROL ("optional password protection for use on public networks").
- **Firewall / Local Network permission / same subnet / no VPN / multicast or Bonjour:** Focusrite Control 2, Studio One Remote, Cubase iC Pro (Bonjour), FL Studio Remote (UDP 9050).
- **WebRTC:** encryption (DTLS) is mandatory. ([web.dev](https://web.dev/articles/webrtc-datachannels))
- **An open local WebSocket with no password** (the default Ardour 3818 example is a URL on the LAN) means anyone on that network who can load the page can move faders, unless the host adds their own gate. Ardour's manual page opened here does not describe a password prompt.

Same-account login (Santoyi DAR already has Auth.js) is a possible gate on a cloud relay. Official first-party remotes in this survey usually pair by **local accept / QR / password**, not by "log into the same website account," because the control path is local and the desktop app is already running as the authenticated session.

---

## 6. The top approaches the sources support (findings only; Luis decides)

Judged by adoption in shipping products and by published praise in the sources opened this turn, three approaches keep coming back for "move a mix knob on the phone, see it move on the computer." They are described below as A, B, and C so they can be compared. This is not a pick.

Ableton Link, Network MIDI, and Mackie/HUI were surveyed (§2, §5.3) and remain available as supporting tools (tempo sync; hardware-surface compatibility). They are not listed as one of the three, because Link officially does not carry mixer parameters, and Network MIDI / MCU are the compatibility layer rather than the most praised phone-mirror path in the sources opened.

### A. A first-party same-Wi-Fi remote app (the Focusrite Control 2 / Logic Remote / Studio One Remote / Avid Control / Cubase iC Pro family)

**How it works, in plain words.** The computer is running the real mixer (the DAW, or Focusrite's desktop Control 2). The phone app finds that computer on the same Wi-Fi, the user pairs once (accept a prompt, or scan a QR code, or enter an optional password), and after that the phone is a live picture of the same knobs. Move a fader on the phone, it moves on the computer; move it on the computer, it moves on the phone. Several products allow more than one phone at once (Logic Remote; Studio One Remote; Focusrite headphone mixes; FL Studio Remote up to 15 devices).

**What it requires technically.** A **native** phone app (or a desktop helper talking a private protocol). Local discovery: Bonjour/mDNS (Cubase iC Pro, Apple MIDI, TouchOSC's browse; Focusrite officially requires multicast), or a UDP broadcast (Studio One / UCNET discovery on UDP 47809), or an enabled MIDI-remote flag plus UDP 9050 (FL Studio Remote). Then a persistent local connection (EUCON over Ethernet; UCNET; proprietary Logic / Focusrite / SKI links; or MIDI). The desktop firewall must allow incoming connections. iOS Local Network permission is required for discovery. Pairing is local (accept / QR / password), not "the same website login." Ordinary browsers cannot speak these raw protocols without a helper or an HTTP/WebSocket gateway.

**Typical latency.** Official vendor pages opened here do not publish a standard millisecond figure for Wi-Fi fader moves. The one numeric comparison opened is the 2016 Production Expert / community EUCON test: about **0.7 ms average round trip** on USB-Ethernet versus about **40 ms average** (max about 118 ms) on a Wi-Fi router, on that era's iPad and EuControl. A 2026 third-party iPad-controller blog cites **5–30 ms round trip** as a general Wi-Fi add-on and calls it usually acceptable for mixing. USB or Ethernet, where offered (Logic Remote cable; EUCON wired), is consistently described as more stable than Wi-Fi.

**Who uses it.** Logic Remote with Logic Pro / GarageBand / MainStage; Focusrite Control 2 with Scarlett / Clarett / ISA; Avid Control and S-series surfaces with Pro Tools and other EUCON DAWs; Studio One Remote and UC Surface with Studio One and StudioLive; Cubase iC Pro with Cubase; FL Studio Remote with FL Studio; R-KONTROL (third-party, OSC) with Bitwig.

**Fit with C-style sync and with the Switch picture.** This path carries **mix settings and control values**, not audio recordings, which matches C ("recordings stay put, mix settings travel") during a live session. The computer remains the audio engine. It matches the **mirrored controller** half of Luis's picture (Focusrite is the named reference). In every official case above, the mobile app is **not** also a full standalone DAW: if the computer is off, or the interface is plugged only into the phone, the remote does not become the whole system. That undocked-standalone half is a different product in Apple, Steinberg, and Image-Line's lineups (§4).

### B. OSC over the local network (the TouchOSC / Lemur / custom-surface family)

**How it works, in plain words.** The phone runs a control-surface app whose knobs send small "this fader is now at such-and-such" messages, usually over UDP, to a program on the computer. The computer program (the DAW, or a bridge) applies the move and can send values back so the phone's faders stay in sync. Layouts are often user-designed. Discovery can be a typed IP address, or a Zeroconf/Bonjour browse.

**What it requires technically.** OSC messages, most often **UDP**; optionally TCP with OSC 1.0 or 1.1 framing. Ports are chosen per connection (TouchOSC: send port, receive port, up to ten connections). **Zeroconf** advertisement and browse are built into TouchOSC. Native apps can do this directly. Ordinary browsers **cannot** send raw UDP OSC; a local bridge that speaks OSC on one side and WebSocket on the other is the usual workaround, or Direct Sockets inside an Isolated Web App (Chrome, not a normal website). Security on a raw UDP LAN is whatever the apps add; TouchOSC's official connection page opened here does not describe a login or pairing password for OSC, only host, port, and Zeroconf.

**Typical latency.** No official millisecond figure was published on the TouchOSC or CNMAT pages opened. UDP is used because it avoids TCP's "wait for a lost packet" stall, which matters when a fader is moving continuously. The same unofficial 5–30 ms Wi-Fi round-trip blog claim in §5.2 applies to any Wi-Fi controller, OSC included.

**Who uses it.** TouchOSC and Lemur as general surfaces; R-KONTROL's Bitwig extension (the vendor describes a "modernized OSC stack"); many Ableton setups, because Live has no official Logic-Remote-style mixer app in the pages opened, and Ableton itself points MIDI CC to a virtual MIDI network rather than to Link.

**Fit with C-style sync and with the Switch picture.** OSC is a good match for **traveling mix settings** (each message can be one parameter). Recordings do not travel in those messages. It is a controller-to-host pattern: it does not, by itself, make the phone app a full copy of the DAW, and it does not by itself sync a project file when the phone is used alone later. That later hand-off would still be the cloud/local project sync already described in `research-sync-options.md`.

### C. A shared mixer document over WebSocket (and optionally WebRTC) — the Ardour browser surface, and the "same web app on both screens" family

**How it works, in plain words.** Both screens are looking at the same small set of mix settings. When a knob moves, that change is sent to the other screen and applied there. Two documented shapes:

- **Local:** the desktop DAW hosts a WebSocket (and a web page) on the LAN. Any phone browser that opens that page becomes a live mixer. Ardour does this officially on port 3818, two-way, experimental.
- **Same account / same app:** both the phone and the computer run the **same web (or wrapped-web) application** and stay joined to one live document, either through a local WebSocket the desktop app hosts, through a peer-to-peer WebRTC data channel, or through a cloud server (Figma, Yjs+Liveblocks, BandLab Live Session). This is the only family in the survey where the phone surface can be the **same product** as the desktop UI, not a separate "Remote" app.

**What it requires technically.** A WebSocket server (local, like Ardour, or hosted) and/or a WebRTC data channel plus a signaling step. Ordinary phone websites and PWAs **can** do this; they cannot do raw OSC/UDP or mDNS. If the website is served from the public internet (santoyi.com/DAR1) and then talks to a computer on `192.168.x.x`, modern browsers may show a **local-network permission** prompt, and the page must be a secure context. Auth can sit on the same account the product already uses (cloud relay), or on a local pairing gate (the accept/QR/password pattern from A, applied to whoever may open the local page). Shared-state libraries in this family include Yjs (CRDT, network-agnostic) and Figma-style authoritative servers (last value on the same property wins; see `research-sync-options.md`). For continuous fader motion on an unreliable Wi-Fi, WebRTC can be configured unreliable/unordered so a lost packet does not stall the next one; WebSocket is reliable and ordered (a lost packet can stall the ones behind it, the same way official web.dev describes for reliable WebRTC).

**Typical latency.** Ardour's manual does not publish a figure. Figma's published "95% of edits saved within 600 ms" is **save-to-storage** time on a cloud service, not LAN knob-echo. web.dev states that reliable and unreliable WebRTC data channels perform similarly when nothing is dropped, and that unreliable mode avoids head-of-line blocking when packets are lost. No first-party millisecond figure for "Ardour fader move on Wi-Fi" or "Yjs map update on a home LAN" was on the official pages opened.

**Who uses it.** Ardour (official, experimental, browser on the LAN). Figma and many web collaborative tools (cloud WebSocket). Yjs-based editors and Liveblocks (docs-site naming). BandLab's one Studio on phone and browser, with optional Live Session (cloud; one recorder at a time in the 2020 blog post). Cubase's unofficial `:45000` HTTP page is a cousin of the local-web-surface idea, not an official Steinberg product path.

**Fit with C-style sync and with the Switch picture.** This is the closest documented match to **both** halves at once, if the shared document is the mix-settings file and the audio files stay where C-style sync already puts them: recordings stay on each device (or upload once in the background); the live session is the mix. When both devices are on the same Wi-Fi, a **local** WebSocket or WebRTC path is the one that does not depend on the internet. When the phone is used later, alone, as a full DAW against the cloud copy, that is the BandLab-like "same app, continue later" path, which is already in Santoyi DAR's architecture (any-device mixing of the cloud copy). Official pages still do not show a shipping DAW that literally docks and undocks one running engine the way a Switch docks to a TV; they show either a live remote to a desktop engine (A) or a same cloud app on two devices (BandLab, Figma). A wrapped web desktop app plus the same web UI on the phone, joined to one mixer document, is the combination those two patterns suggest; that combination is described here as a finding about fit, not as a recommendation.

---

## 7. How this sits next to C-style sync (summary)

C-style sync, as already researched in `research-sync-options.md`, is: recorded takes stay as files and are not rewritten; mix settings are a small separate document that can travel. Live mirrored control is a **live, low-delay view of that mix document** while two devices are on the same Wi-Fi. It does not replace save, New DAR Set, or the two-step save dialog (UI items 14–15). It does not, by itself, move audio. If both devices move the **same** fader at the same moment, the surveyed live systems pick a single current value (often last-write-wins, as in Figma's same-property rule) rather than storing two mixes.

When the devices are **not** on the same Wi-Fi, the already-logged product behavior is: continue later from the same account file (UI item 16b / one file; cloud copy). BandLab's everyday mode is that slower, cloud-synced "same project, any device" path. The same-Wi-Fi "video game" path is the extra, session-time layer this file surveyed.

---

## 8. Short pointer for notes

Findings only; no pick. Ableton Link officially syncs tempo, beat, and phase (and optionally start/stop), not mix knobs. Focusrite Control 2 (Luis's reference): the phone pairs on the same Wi-Fi/subnet (multicast, QR code, firewall and iOS Local Network permission) to the **running desktop app**; it mirrors that mixer and cannot control a Scarlett plugged only into the phone. Shipping DAWs usually split "standalone mobile DAW" and "live remote" into two apps (Logic Remote vs GarageBand iOS; Cubase iC Pro vs Cubasis; FL Studio Remote vs FL Studio Mobile). Three approaches the research supports for live mirroring: (A) a first-party same-Wi-Fi remote app (Logic Remote, Focusrite Control 2, Studio One Remote / UCNET, Avid Control / EUCON, Cubase iC Pro, FL Studio Remote); (B) OSC over the local network (TouchOSC, Lemur, R-KONTROL), native apps, not ordinary browsers; (C) a shared mixer document over WebSocket / WebRTC (Ardour's official browser surface on port 3818; Figma/Yjs-style same UI on both screens; BandLab as the same DAW on phone and computer via the cloud). Full sources are in the sections above.

---

## 9. Source list

- [Ableton Link documentation](https://ableton.github.io/link/)
- [Ableton: Link features and functions FAQ](https://help.ableton.com/hc/en-us/articles/209776125-Link-features-and-functions-FAQ)
- [Apple: Connect Logic Remote on iPad](https://support.apple.com/guide/logicremote-logicpro-ipad/connect-logic-remote-chsa0054e974/ipados)
- [Apple: Use Logic Remote without a shared Wi-Fi network](https://support.apple.com/en-us/101885) (updated 2025-03-20)
- [Apple: Get started with Logic Remote on iPad](https://support.apple.com/guide/logicremote-garageband-ipad/get-started-chsff8c943/ipados)
- [Apple: Get started with Logic Remote on iPhone](https://support.apple.com/guide/logicremote-garageband-iphone/get-started-chsff8c943/ios)
- [App Store: Logic Remote](https://apps.apple.com/us/app/logic-remote/id638394624)
- [Apple: Share a project to GarageBand for iOS from Logic Pro for Mac](https://support.apple.com/guide/logicpro/share-a-project-to-garageband-for-ios-lgcpa81aa804/mac)
- [Apple: Share songs with GarageBand for iPhone](https://support.apple.com/en-ca/guide/garageband-iphone/chs39284d66/ios)
- [Apple: Share MIDI information over a network](https://support.apple.com/guide/audio-midi-setup/share-midi-information-over-a-network-ams1012/mac)
- [Apple MIDI Network Driver Protocol (archived)](https://developer.apple.com/library/archive/documentation/Audio/Conceptual/MIDINetworkDriverProtocol/MIDI/MIDI.html)
- [MusicRadar: Apple Logic Remote iPad controller app: what does it do?](https://www.musicradar.com/news/tech/apple-logic-remote-ipad-controller-app-what-does-it-do-580192) (2013-07-17)
- [Avid: EUCON](https://www.avid.com/control-surfaces/eucon)
- [Avid Control and Avid Control Desktop Guide v2025.12 (PDF)](https://resources.avid.com/SupportFiles/ProMixing/Avid_Control_Guide_v2025.12.pdf)
- [EUCON Networking Guidelines v2025.6 (PDF)](https://resources.avid.com/SupportFiles/ProMixing/EUCON_Networking_Guidelines_v2025.6.pdf)
- [Production Expert: Pro Tools Control App over a hard-wired connection](https://www.production-expert.com/home-page/2016/3/16/pro-tools-control-app-shown-working-over-a-hard-wired-connection) (2016-03-16; community measurement)
- [Google Play: Studio One Remote](https://play.google.com/store/apps/details?hl=en_US&id=com.presonus.dawremote)
- [PreSonus Software: Technology (UCNET)](https://presonus.software/technology)
- [PreSonus: Studio One Remote not connecting to Studio One](https://support.presonus.com/hc/en-us/articles/360003373651-Studio-One-Remote-not-connecting-to-Studio-One)
- [PreSonus: StudioLive AI/RM — How does the wireless connectivity work?](https://support.presonus.com/hc/en-us/articles/210048643-StudioLive-AI-RM-How-does-the-wireless-connectivity-work)
- [Steinberg Help: Cubase iC Pro system requirements, installation and setup](https://helpcenter.steinberg.de/hc/en-us/articles/12980237699218-Cubase-iC-Pro-system-requirements-installation-and-setup-in-Cubase) (updated 2026-01-16)
- [Steinberg Help: Cubase iC Pro troubleshooting](https://helpcenter.steinberg.de/hc/en-us/articles/206531824-Cubase-iC-Pro-troubleshooting)
- [Cubase iC Pro manual (PDF)](https://support.steinberg.de/downloads_software/Cubase_iC_Pro/Cubase_iC_Pro.pdf)
- [App Store: Cubase iC Pro](https://apps.apple.com/us/app/cubase-ic-pro/id573140262)
- [Steinberg: Compare the versions of Cubasis](https://www.steinberg.net/cubasis/compare-editions/)
- [Steinberg Forums: Cubasis 3 as a remote for Cubase or Nuendo?](https://forums.steinberg.net/t/cubasis-3-as-a-remote-for-cubase-or-nuendo/138976) (2019-12-19)
- [Focusrite Control 2 product page](https://focusrite.com/software/focusrite-control-2)
- [Focusrite Support: Problems pairing Focusrite Control 2 for iOS and Android](https://support.focusrite.com/hc/en-gb/articles/21402515137042-I-m-having-problems-pairing-Focusrite-Control-2-for-iOS-and-Android-to-my-desktop-computer) (updated 2026-11-30)
- [Focusrite User Guides: Using Focusrite Control 2 with your 2i2 3rd Gen](https://userguides.focusrite.com/hc/en-gb/articles/37292591777426-Using-Focusrite-Control-2-with-your-2i2-3rd-Gen) (updated 2026-10-05)
- [Focusrite Support: Preparing a mains-powered audio interface for use with an iPhone or iPad](https://support.focusrite.com/hc/en-gb/articles/37892145926546-Preparing-a-mains-powered-audio-interface-for-use-with-an-iPhone-or-iPad) (updated 2026-11-19)
- [Focusrite: Control 2 iOS and Android apps now support Scarlett 3rd Gen, Clarett+, and more](https://us.focusrite.com/articles/focusrite-control-2-ios-and-android-apps-now-support-scarlett-3rd-gen-clarett-and-more/)
- [App Store: Focusrite Control 2](https://apps.apple.com/no/app/focusrite-control-2/id6479611881)
- [Sound on Sound: Focusrite Scarlett 18i20 4th Gen](https://www.soundonsound.com/reviews/focusrite-scarlett-18i20-4th-gen) (January 2025)
- [FL Studio Remote manual](https://www.image-line.com/fl-studio-learning-content/fl-studio-online-manual/html/fl_studio_remote.htm)
- [R-KONTROL](https://www.r-kontrol.com/)
- [TouchOSC: Connections · OSC](https://hexler.net/touchosc/manual/connections-osc)
- [TouchOSC product / introduction](https://hexler.net/touchosc)
- [Open Sound Control 1.0 specification (CNMAT)](https://github.com/CNMAT/OpenSoundControl.org/blob/master/spec-1_0.md)
- [Ardour Manual: Using the WebSockets Server](https://manual.ardour.org/using-control-surfaces/websockets-server/)
- [Ardour Manual: Devices Using Mackie/Logic Control Protocol](https://manual.ardour.org/using-control-surfaces/devices-using-mackielogic-control-protocol/)
- [Figma Blog: How Figma's multiplayer technology works](https://www.figma.com/blog/how-figmas-multiplayer-technology-works/) (2019-10-16)
- [Figma Blog: Making multiplayer more reliable](https://www.figma.com/blog/making-multiplayer-more-reliable/) (2022-10-20)
- [Yjs documentation](https://docs.yjs.dev/)
- [web.dev: WebRTC data channels](https://web.dev/articles/webrtc-datachannels)
- [Chrome Developers: Direct Sockets (Isolated Web Apps)](https://developer.chrome.com/docs/iwa/direct-sockets)
- [MDN: Local network access](https://developer.mozilla.org/en-US/docs/Web/Security/Defenses/Local_network_access)
- [BandLab Blog: The Beginner's Guide to BandLab Studio](https://blog.bandlab.com/studio-faq/)
- [BandLab Blog: Seven features on BandLab Web you may not know about](https://blog.bandlab.com/seven-features-on-bandlab-web-you-may-not-know-about/) (2020-06-16)
- [TouchDaw: iPad as a DAW Controller (third-party; 2026-07-14)](https://touchdaw.com/blog/ipad-daw-controller/)
- [diminished7.net: Cubase SKI Remote in a web browser (unofficial)](https://diminished7.net/computer_music/87024)
