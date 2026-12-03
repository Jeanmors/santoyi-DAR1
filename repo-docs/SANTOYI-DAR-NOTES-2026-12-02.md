# Santoyi DAR 1 (Digital Audio Reel): Project Notes, 2026-12-02

Author: Luis Santoyo (Jean Mors). Open source in spirit. Every design is original: nothing is copied or plagiarized, and no copyrighted material is used illegally.

## 1. Tape sound
- There is ONE default tape sound of our own creation, and no menu of old tape or MPEG sound "cards" for users to pick.
- It is built by studying real tape-head blueprints (how heads are constructed: their metadata and semantics), then recreating our own slightly altered version.
- The only thing that varies is tape-head degradation over time.
- Plagiarism concern (raised by Luis): offering copies of real manufacturers' tape sounds could count as plagiarism. The one-default approach addresses it.
- Degrade Mode is an on/off toggle in the File or Edit menu, with a smiley info button. Stock Mode has no degradation.
- Demagnetizer tool: red curved tip, black handle. The prompt reads "Tape head degrading, replace?" and the replacement is free.
- The on-screen reels degrade along with the head.
- Tape sizes are cassette, 1/8", 1/4", 1/2", 1" and 2", with 16 files per tape. A project saves in the chosen format.
- Lo-fi warp mode has an intensity control only. It is inspired by Luis's Yamaha MT-8X.
- The pitch range depends on the reel: about ±12% on cassette (MT-8X style) and up to ±50% on pro reel decks.
- UI principle: keep options minimal and don't give the user too many choices.

## 2. Santoyi SF-1A compressor/limiter (the name is SF-1A, not SF2A)
- An original hybrid compressor/limiter inspired by the dbx 165 (solid-state VCA) and the LA-2A (optical, with tubes).
- Tubes matter only on the preamp side; warm tube preamp designs are being researched.
- Reference blueprints are kept as a LIST (links plus notes) and never redrawn. See `research-sf-1a-compressor.md`.
- The research couldn't fill some gaps: the dbx 165A op-amp part numbers, an LA-2A attack figure, an RCA tube preamp schematic, the Pultec/Altec/Ampex 351 tube types, and the Altec 436/438. These must come from PUBLIC-DOMAIN sources, and per Luis they are the sole basis of the SF-1A's copyright clearance.
- Plagiarism concern (open): is offering a compressor preset that replicates a real manufacturer's character plagiarism?
- Luis's own compressor brand: Santoyi.
- Reference fact: Kevin Parker used a vintage dbx 165 / 165A on the drums for Tame Impala's InnerSpeaker (2010).

## 3. Trial and pricing
- The free account IS the trial: 4 channels and very stock resources, with no expiry.
- A one-time $45 payment buys a Polar license key, which unlocks everything with unlimited access. There's no subscription.
- One code unlocks all three: the mobile app, the website (santoyi.com/DAR1) and the downloadable desktop app.
- The phone version is not a demo. Its 24-bit export cap is a platform limit.

## 4. Login and authentication
- Self-hosted Auth.js with email and password. The Polar license key is tied to the account behind the scenes, and Polar handles payments.
- Build checklist, with a daily reminder at 5:30 PM:
  1. Create the santoyi.com domain and hosting (Squarespace).
  2. Set up the Santoyi DAR email address.
  3. Set up the self-hosted Auth.js login server.
  4. Tie Polar's $45 license key to the account.
  5. Make the same login work in the desktop app and on the website.
- There's also a daily reminder to design the Santoyi DAR 1 app icon (Ableton-style rounded square, designed by Luis).

## 5. Sync (option C)
- Raw recordings stay on the device that made them. Only mix settings travel, and they sync live between phone and desktop.
- It's the same app on both, working on one project file (for example, "Charlie's Dreams"). Start on one device and continue on another, like Switch save data.
- On the same Wi-Fi, the phone and desktop mirror and control each other in real time. The phone is a full DAW and a controller at the same time (Focusrite Control is the reference).
- Save keeps the project in place. Only "New DAR 1 Set" starts fresh.
- The save dialog asks two questions in order: "Would you like to save these files on your computer, on your online account, or both?" then "Would you like to update both of these files on your computer and online, or only online?"
- The File menu follows Ableton's structure, with "Live" changed to "DAR 1": Save DAR 1 Set, Open New DAR 1 Set, Open Recent.

## 6. Export
- Mobile: Export Audio offers Dropbox, AudioShare or Google Drive through the phone's native Share menu. Dropbox connects once and stays logged in.
- The stay-logged-in prompt reads: "Would you like Santoyi DAR 1 to save your [service] login information?" Yes means future exports send automatically; No means logging in each time.
- Desktop: exports save to the user's Santoyi DAR account, and there's no export cap. (The 2:09 PM summary said "sandbox"; the earlier notes say the website account.)

## 7. Website (santoyi.com)
- Built on Squarespace, starting from minimal bones (like the Llama Records site) and adding ideas little by little.
- Its main job is to be a product site with login.
- It offers a downloadable trial with 4 channels and stock resources. A one-time $45 payment gives unlimited access.
- Browser recording is out. Instead there's a small, low-priority, view-only tab for watching your session in real time.
- On the website, users can mix and edit like on the phone, with an OPTIONAL (never required) online backup. The site should feel crucial, not just a place to download the file.

## 8. Build tool (undecided, casual plan)
- Start on the Grok terminal (Grok Build) because money is tight, push the repository to GitHub, and possibly move to Claude Code later for more depth. Luis's word for what Claude adds was "substance," and he wasn't sure about it.
- His reason for Claude later: it already has his UI rules, so he thinks it won't produce slop.

## 9. Phone
- Mainly for editing and mixing. Recording through an iOS device's input jack stays as a possibility.

## 10. Other
- The cross-platform software Juan taught is React (React Native).
- Luis will hand-draw the reel artwork instead of scanning it.
- santoyi.com hasn't been bought yet.
- These notes stay in the Santoyi DAR bot only.
- No AI-generated visual assets, at most bare blueprint boxes.
