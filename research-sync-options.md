# FINDINGS ONLY — no recommendations

**Date:** 2026-12-02  
**Subject:** How a project's computer copy and cloud copy stay in sync: patterns from DAWs and cloud services.  
**Product context:** Santoyi DAR (Digital Audio Reel). Per `notes.md` “CORE ARCHITECTURE REQUIREMENT,” all project data is stored in two places automatically: locally on the user's hard drive and synced to the website/cloud. Projects auto-save to the cloud when Wi-Fi is available. When Wi-Fi is off, the logged wording is: "Warning: data is saved on your computer. You are not logged into Wi-Fi. Do you want to log into your account and save this? Moving forward, everything you save can be on your website account at santoyi.com/DAR1." Users record on a computer (web or desktop app). The cloud copy is mixed and reviewed on the website, including on a phone. The phone is a mixing/review surface, not a recording surface.

This file is **findings only**. It contains no recommendations, no picks, and no product advice. Research is for inspiration only; nothing here is to be copied as UI, code, or assets. Figures and behaviors below are taken only from sources opened for this research and are dated and linked. Where a source is silent, that silence is noted rather than filled in.

The question this file answers is: when the same project exists as a computer copy and a cloud copy, how do real products keep those copies together, what happens if both are edited (for example a phone mix and a desktop change), how large audio is transferred, what happens offline, and how version history is kept.

---

## 1. Scope and method

Official manuals, vendor help centers, product blogs written by the vendor, and platform API docs were opened first. Forum posts, reviews, and third-party tutorials were used only to locate official URLs or to flag a claim that could not be confirmed in official pages opened this turn; those unconfirmed claims are marked as such.

Products and patterns covered: Avid Cloud Collaboration (Pro Tools Projects), historical Splice Studio, BandLab (revisions, Tree View, Live Session), Soundtrap, Steinberg VST Connect and Cubase-with-cloud-folders, Ableton Live with iCloud/Dropbox/OneDrive/Google Drive, LANDR Projects/Sessions, historical Blend.io, Dropbox (conflicted copies, file locking, version history, chunked upload sessions), Google Drive version history, Figma multiplayer and Google Docs-style live editing, and git-style versioning with Git LFS. The open tus resumable-upload protocol is included under large-file transfer.

---

## 2. A pattern that shows up in almost every DAW: the song file is small; the sound files are large and usually not overwritten

Ableton's official Collect All and Save article states the basic split used by most desktop DAWs: when you use ordinary Save, "Live only stores references to the files used in the Set." Collect All and Save copies the actual audio (and video) into the project folder so the whole folder can be moved. Plug-ins are not copied and must be installed on each computer. ([Ableton: Collect All and Save](https://help.ableton.com/hc/en-us/articles/209775645-Collect-All-and-Save))

That split matters for sync:

- A mix or arrangement change is often a change to a small project document (faders, pan, clip placement, which take is active).
- A new recording is usually a **new** audio file. The old take stays on disk. The project document is updated to point at the new file.
- Unchanged audio does not have to travel again if the sync system can recognize that the file is already in the cloud.

Avid describes the same idea at cloud scale: a Pro Tools **Project** is "like a Session that's stored online in your Avid cloud space and cached locally on your system," and the Project format "enables Pro Tools to run different services to handle all of the asset management for you." A regular **Session** stays on a local hard drive. ([Avid: What is the difference between a Pro Tools session and a Project](https://kb.avid.com/pkb/articles/en_US/Knowledge/What-is-the-difference-between-a-Pro-Tools-session-and-a-Project), last updated 2026-09-28)

---

## 3. Product-by-product findings

### 3.1 Avid Cloud Collaboration (Pro Tools Projects) — local cache plus cloud, synced in the background; changes move track by track

The Pro Tools Reference Guide (version 2024.6) describes Projects as cloud-enabled. Project data and media are written to a **local project cache** and mirrored in the Avid Cloud Account. Offline projects store media and project data in the local cache only. Online projects are stored in the cloud account and mirrored locally (the local cache can be cleared so the project lives only in the cloud). You must be online and signed in the first time you create a project; after that you can work offline. Pro Tools "will synchronize your local project with your account the next time you online." That process "runs in the background" and can be watched in Window > Task Manager. You cannot open a project by browsing the file system; it is opened from the Pro Tools Dashboard. ([Pro Tools Reference Guide 2024.6](https://resources.avid.com/SupportFiles/PT/Pro_Tools_Reference_Guide_2024.6.pdf), "Pro Tools Projects")

Collaboration is **not** a live shared timeline. Each person works in a local copy. A track must be shared before others receive it. Changes are uploaded and downloaded on purpose: Upload Track Changes / Upload All New Changes, and Download All New Changes. There is no automatic live merge of two people typing into the same timeline. ([Lazi Akademie summary of the Reference Guide 2026.4, used here only as a locator for the official guide's track-sharing model](https://www.lazi-akademie.de/wiki/software-tools/pro-tools/pro-tools-collaboration/); the upload/download and conflict wording below is from the 2024.6 Reference Guide itself.)

**Track ownership** shows who is working on a shared track. If you edit a free track, you become the owner; others can request ownership. Ownership is **not** a hard lock. If more than one person edits the same shared track, Pro Tools shows a conflict and you choose what to do.

**Conflicts** between the local active version and the latest cloud version are warned, with the mismatched track names listed. The official choices in the 2024.6 Reference Guide are:

- Upload and overwrite tracks and project data in the cloud.
- Download and overwrite local tracks and project data.
- Do nothing and leave both the local and cloud data unchanged (the sentence in the public PDF extract ends at "leave both the loca…"; the third option is "do nothing / leave both").
- The same guide's earlier conflict discussion also includes unsharing a conflicting track as a way out.

A common official example: you save version X of a shared project, make edits, save as version Y and upload, then restore version X. The cloud holds Y and the local active version is X, so shared tracks conflict.

As of December 2025, Avid required Cloud Client Services 2025.12 for Cloud Collaboration to keep synchronizing; without it, new media would not upload or download. ([Avid KB, last updated 2025-12-19](https://kb.avid.com/pkb/articles/en_US/knowledge/Pro-Tools-Cloud-Projects-and-Track-Collaboration-have-stopped-syncing))

**How this maps to the questions in the brief (findings, not a pick):** Avid keeps a computer copy (the local cache) and a cloud copy automatically, including offline work that syncs when the computer is back online. Large audio is handled as project media in that cache, not as a user dragging a whole folder. Concurrent edits are resolved **per shared track**, by a person choosing upload, download, or leave both — not by silently merging a phone mix and a desktop edit.

### 3.2 Splice Studio (historical, shut down 2023) — each save becomes a new version; no automatic merge

Splice Studio was a free backup, version-control, and collaboration service for supported desktop DAWs (Ableton Live, FL Studio, Logic Pro X, GarageBand, PreSonus Studio One, in later coverage). A small desktop app watched a Splice project folder. When the user saved a project in that folder, the app uploaded the project and its dependent files and added that save to a timeline of revisions. Users could open or restore earlier revisions, add comments, and invite collaborators, who then saw the same history. Projects were private by default. Storage was described as unlimited and free while the product existed. ([CDM, 2021-04-19](https://cdm.link/splice-studio-is-free-backup-version-control-and-collaboration-for-your-daw/); [TechCrunch, 2013-10-09](https://techcrunch.com/2013/10/09/splice-music/))

CDM's 2021 description: "It uploads when you save, you download, and you go." The same article notes that people still had to coordinate so they were not working on the same project at the same time, and that "you still won't overwrite changes — that's the advantage of version control," because earlier revisions remained.

User reports (not official Splice docs; official Studio docs are no longer posted) describe the no-merge behavior clearly: if two people both open version 1, and person A saves first (creating version 2), person B's later save creates version 3 **from version 1**, so version 3 does not contain person A's version-2 changes. Splice did not warn if the open copy was not the latest, and it did not merge the two lines of work. ([r/ableton, 2020-12-18](https://www.reddit.com/r/ableton/comments/kfvzi8/collaboration_tips_for_ableton_splice_studio/); [r/Splice, 2020-11-26](https://www.reddit.com/r/Splice/comments/k19vnf/ensuring_local_version_is_current/))

Splice announced the shutdown of Studio on 2023-03-09. New web projects, stems, bounces, and collaborators were turned off that day; new desktop projects stopped on 2023-04-07; on 2023-06-05 Studio was removed and "your sessions and revisions will no longer automatically sync." The CEO letter said the feature had not been a focus since 2017 and that "we haven't been able to provide the quality of experience of which we can be proud." ([Splice: Our journey to make Splice better, 2023-03-09](https://splice.com/blog/studio-shutdown/))

**How this maps:** this is a snapshot / version-history pattern. The computer copy and the cloud copy meet at each save. Two devices editing at once do not get a combined result unless a person later copies work from one revision into another. Old work is not deleted; it sits on the timeline.

### 3.3 BandLab — a tree of revisions, plus an optional real-time Live Session

BandLab treats each save as a **Revision**. Official Tree View documentation: "When you record something and save it, you create your first Revision. … When you decide to add something (or make a change), you create a new Revision. Your previous Revisions will always be there in case you decide to go back to work on it." Tree View is "a visual roadmap" of those revisions. A published revision is marked. People only see revisions the owner decides to publish. ([BandLab Blog: Tree view, originally 2016-04-12, updated 2026-10-21](https://blog.bandlab.com/tree-view-watch-your-music-grow/))

The Help Center describes the Project Page as the place to browse Revision History, see collaborators, and invite members. Revision History "allows you to view and access previous versions of Content, and to track how that Content has been used and developed." ([BandLab Help: Navigating the Project Page, updated 2026-10-12](https://help.bandlab.com/hc/en-us/articles/4402292152857-Navigating-the-Project-Page); [BandLab Help: Protecting my Content](https://help.bandlab.com/hc/en-us/articles/360018947313-Protecting-my-Content-on-BandLab))

Separately, BandLab documents a **Live Session** in the web Mix Editor: invited collaborators "work in real-time," including "laying down a beat at the very same time as another collaborator recording their instrument." ([BandLab Blog: Forking and collaboration, 2021-03-19, updated 2026-10-21](https://blog.bandlab.com/forking-and-collaboration-on-bandlab-explained/)) Official pages opened for this research do not spell out what happens if two ordinary (non-Live-Session) revisions are saved at the same time. A 2021 user thread states that each artist's revision is saved separately and someone later gathers parts from different revisions; that account is **not** official and is marked as such. ([r/Bandlab, 2021-02-20](https://www.reddit.com/r/Bandlab/comments/lo7vrx/collaborations/))

BandLab also has **forking**: a published, "forkable" song can be copied into another user's Mix Editor as a separate project, with credit to the original. That is a branch-off copy, not a sync of one project between a computer and the cloud.

**How this maps:** the everyday BandLab model is revision snapshots (approach A). Live Session is a different, live-editing model (see §3.4 and §3.9). Official docs do not describe a lock that stops a second device from saving a new revision.

### 3.4 Soundtrap — live cloud project, auto-save, previous versions on leave

Soundtrap is a browser DAW (Chrome, Edge, and Safari officially supported) with desktop apps described in third-party reviews as wrappers around the same web engine, plus iOS and Android apps. Official product and blog pages describe real-time collaboration: invited people edit the same project, changes are saved in the cloud, and built-in chat and (in later coverage) video or voice calling are available. The 2022 Soundtrap blog post: "Every change, every take, every idea is saved instantly in the cloud, so you're always working on the most up-to-date version of your track." ([Soundtrap Blog: Made Together, 2022-11-16](https://blog.soundtrap.com/collaboration/); [Soundtrap product page](https://www.soundtrap.com/content/product/online-daw-features))

Soundtrap for Education announced Live Collaboration "in unison with our Auto-Save feature, meaning that any changes collaborators make will automatically save." ([Soundtrap EDU product updates](https://edu.soundtrap.com/product-updates-and-releases/))

**Version history (official):** File > Previous versions. "A new version is created whenever you leave the project (switch tabs in your browser, leave the studio, or close the browser down)." Opening a previous version "becomes a new unique project that you can work on separately," and that new project "will not have the other previous versions found on the original project." This is available on named paid/EDU subscription tiers, not described as free. ([Soundtrap Support: How to Restore Previous Project Versions, updated 2026-07-29](https://support.soundtrap.com/hc/en-us/articles/115002725805-How-to-Restore-Previous-Project-Versions-in-Soundtrap))

A third-party review (MusicProductionWiki, updated May 2026) states changes sync within 1–2 seconds, collaborators have colored cursor indicators on the timeline, undo history syncs across collaborators, and version history is on paid plans. Cursor indicators and the 1–2 second figure were **not** confirmed on the official pages opened this turn.

Official pages opened for this research do not describe a full offline recording-and-later-sync workflow for Soundtrap the way Avid does for Pro Tools Projects. The product is presented as a cloud studio.

**How this maps:** Soundtrap is closer to Google Docs / Figma (live shared document, auto-save, later snapshots) than to "save a file, then upload the file." Mixer and arrangement changes can appear on other devices quickly while everyone is online. That model assumes the project already lives in the cloud, which fits a phone mix of a cloud copy, and does not by itself explain how a large new recording made on a desktop while offline is later uploaded in chunks.

### 3.5 Steinberg VST Connect, and Cubase folders in Dropbox / OneDrive / Google Drive

**VST Connect is a remote recording link, not a project-sync system.** Official positioning: the studio records a performer who is running the free VST Connect Performer app somewhere else. Uncompressed audio is loaded into the studio DAW; HD recordings are also saved on the performer's local hard drive and can be reloaded later. Official copy: "You never need to worry about the internet connection — all VST Connect Performer HD recordings are saved on the musician's local hard drive and can be reloaded into VST Connect Pro at any time." Record up to 16 channels at up to 192 kHz. A minimum of 256 Kbit/s upstream is specified. ([Steinberg: VST Connect](https://www.steinberg.net/vst-connect/))

The official in-depth article explains the timing: the studio starts internally and feeds a cue mix; the performer's audio is kept in sync with a Remote Latency buffer (default one second). ([Steinberg Help: VST Connect in-depth information](https://helpcenter.steinberg.de/hc/en-us/articles/360012899079-VST-Connect-In-depth-information-and-troubleshooting))

The VST Connect manager documentation (Steinberg Help document) adds: HD files can be requested and transferred while both sides stay connected; if that is impractical, "Get Local Files" can import recordings moved by "FTP, Dropbox or the like." Auto-save can store mixer and HD-audio information with the Cubase/Nuendo project. This is a take-transfer path (new audio files move, then replace the stand-in clips), not a two-way sync of an entire project between a phone mix and a desktop session.

**Cubase itself has no official "Cubase Cloud" project sync in the pages opened for this research.** Steinberg forum threads (2022–2023) discuss putting a self-contained project folder in OneDrive or Google Drive. One user reported that opening a `.cpr` from OneDrive worked when Files On-Demand was off (local files). Other users, including a reply that appears to come from Steinberg staff in the 2022 thread, warn of "known issues and crashes" when cloud-sync services touch Cubase project directories, and of problems when the project file is open (locked) while the sync client copies it. Forum advice in those threads is to work locally, save or Save As, then sync, and to avoid two people editing the same project at once. Those are **forum reports**, not a Cubase feature list. Steinberg's own docs for transferring work require a **self-contained project** (quoted in the 2023 thread): "To share your work or to transfer it to another computer, your project must be self-contained." ([Steinberg forum: How to transfer entire project to the cloud, 2023-04-10](https://forums.steinberg.net/t/how-to-transfer-entire-project-to-the-cloud/843738); [Steinberg forum: Syncing Projects to Cloud, 2022-08-11](https://forums.steinberg.net/t/syncing-projects-to-cloud/801246))

### 3.6 Ableton Live (and Logic-style desktop DAWs) with iCloud, Dropbox, OneDrive, or Google Drive

Ableton publishes official guidance for this exact situation.

**Cloud storage best practices:** services like Dropbox, OneDrive, iCloud, and Google Drive "allow you to conveniently share files, access media remotely, and back up projects. However, cloud storage is generally not optimized to meet the demands of music production." Official tips: store all media and project files **locally** (do not use cloud-only / Files-On-Demand placeholders); do not sync the Live application or plug-ins; "Turn off cloud synchronization before launching Live," because background sync "can interfere with Live's performance" and cause dropouts. iCloud Optimized Storage can delete older files from Desktop and Documents; OneDrive Files On-Demand should be set to "Always keep on device." Troubleshooting symptoms officially associated with cloud folders include unreadable audio ("EOF"), missing media, corrupted Live Sets, duplicated files, and files that reappear after deletion. ([Ableton: Cloud storage best practices](https://help.ableton.com/hc/en-us/articles/360002855960-Cloud-storage-best-practices))

**Remote collaboration:** "When syncing a single Live Project across multiple systems, it is important to only open it from one system at a time. Always double-check that your partner has finished uploading their version of the Project Folder (and that you have fully downloaded the updated version) before opening it on your computer." Other official methods: send a collected project or stems (WeTransfer, pCloud), use in-DAW tools (Audiomovers Listento, Cockos Ninjam, Endlesss, Sessionwire), or screen-share. ([Ableton: Best Practices for Collaborating Remotely](https://help.ableton.com/hc/en-us/articles/360012680119-Best-Practices-for-Collaborating-Remotely))

That is a **take-turns / one-device-at-a-time** rule on top of a generic folder-sync service, not a DAW-aware merge.

Logic Pro was not found, in official Apple pages opened this turn, to offer its own computer-to-cloud project sync comparable to Avid Projects. Third-party and forum write-ups describe the same Dropbox/iCloud folder pattern, including missing-content errors when iCloud evicts files; those reports are not treated here as Apple documentation.

### 3.7 LANDR, and historical Blend.io — file sharing and comments, not automatic DAW-project sync

**LANDR Projects** is an online dashboard: upload tracks, albums, or masters (from a hard drive or the LANDR Library), invite collaborators, and leave time-stamped text or video comments. After more work is done in a DAW, the official last step is: "Once you've made changes or created new files, upload them to the Project." **LANDR Sessions** is a video-calling tool with DAW-quality audio, launched from a Project; it streams conversation and (in support articles) DAW audio, it does not keep a live two-copy project file in sync. ([LANDR: How to Use LANDR Collaboration Tools, 2022-11-30](https://blog.landr.com/how-to-collaborate/))

**Blend.io** was a separate collaboration site with a desktop app for project backup. Official site: "Blend.io is now closed." Coverage and user reports place the shutdown in June 2024, with a deadline to download projects (commonly cited as 2024-06-26). Official pages still up do not document a detailed conflict or chunked-upload model, so Blend is noted here only as a historical collaboration/backup service that is no longer available. ([blend.io](https://blend.io/))

### 3.8 Dropbox, Google Drive, and similar folder sync — last change is kept, or both copies are kept; optional lock

These services sync whatever files sit in a folder. They do not understand a DAW project (which take is active, which fader moved). That is why Ableton and many Cubase users treat them as backup or handoff tools, with "only one computer opens the project at a time."

**Dropbox conflicted copies (all Dropbox users):** "A conflicted copy is a file that Dropbox creates when multiple people edit the same file at the same time." The editor's username, the words "conflicted copy," and the save date are added to the filename. Official causes: two users change the same file at the same time; someone edits offline while someone else edits the same file; a file is left open on another computer and Dropbox treats that as a new edit — "especially common when using applications with an auto-save feature." Official note: "The last version saved will always appear as the conflicted copy." Resolution: "compare both versions and merge them manually." Prevention tips include editing in a real-time app (Dropbox Paper, Office Online), moving the file out of the Dropbox folder while working, an "In Use" folder, or taking turns when the Dropbox badge shows someone else is editing. ([Dropbox Help: What's a conflicted copy?, updated 2025-05-15](https://help.dropbox.com/organize/conflicted-copy))

**Dropbox file locking (paid/professional and business plans, not all accounts):** "File locking is a feature that prevents a file from being edited" so teams can "avoid conflicted copies." People with access can still view, comment, and share a link. Only the person who locked the file, or a team admin, can unlock it. Only shared files (or files in shared folders) can be locked. A person who needs to edit can click Ask to Unlock, or make a copy — "any changes made to the copy won't be reflected in the original file when it's unlocked." ([Dropbox Help: How to lock or unlock a Dropbox file, updated 2026-11-25](https://help.dropbox.com/organize/file-locking))

**Dropbox version history:** on dropbox.com or in the desktop app, Version history lets you preview and "Roll back to this version." The older version replaces the current file and keeps the same name. Retention length depends on the plan (extended version history is a separate official topic). ([Dropbox Help: How to recover older versions of files](https://help.dropbox.com/delete-restore/recover-older-versions))

**Dropbox large-file uploads:** the official API uses **upload sessions** for files over 150 MiB: start, append chunks (each request under 150 MiB), then finish. Sessions last up to 7 days. On a failed append, the client retries from the server's offset, so a dropped Wi-Fi connection does not require restarting a multi-gigabyte upload from byte zero. ([Dropbox API: Upload Session Start](https://docs.dropboxapi.com/dropbox-api/api-reference/user-endpoints/files/upload-session-start))

**Google Drive:** official Help documents **Manage versions** for ordinary files (PDFs, images, and other non-Docs files): older versions "might be permanently deleted after 30 days or if there are 100 newer versions," unless you click Keep forever. You can upload a new version of a file, download an old one, or delete a version. Version history for Google Docs, Sheets, and Slides is a different, finer-grained system. ([Google Drive Help: Check activity & file versions](https://support.google.com/drive/answer/2409045?hl=en)) Official Help pages opened this turn do not use the exact "conflicted copy" wording Dropbox uses. Community threads describe extra copies or a desktop "Lost and Found" folder when two devices edit the same non-Docs file; that behavior is **not** quoted here as official.

### 3.9 Figma and Google Docs — live shared document; different properties can merge; the same property is last-value-to-the-server

These are not DAWs. They are included because the brief asked for this pattern, and because Soundtrap and BandLab Live Session are marketed in the same family ("a shared project everyone is already looking at").

**Figma** (official 2019 engineering post): clients talk to a server over WebSockets. "Figma's multiplayer servers keep track of the latest value that any client has sent for a given property on a given object. This means that two clients changing unrelated properties on the same object won't conflict, and two clients changing the same property on unrelated objects also won't conflict. A conflict happens when two clients change the same property on the same object, in which case the document will just end up with the last value that was sent to the server." That is described as similar to a last-writer-wins register. Edits are shown immediately on the device that made them; the server is the decider of order. Undo in a multiplayer file is handled so that undoing and redoing your own steps does not wipe other people's later work. ([Figma Blog: How Figma's multiplayer technology works, 2019-10-16](https://www.figma.com/blog/how-figmas-multiplayer-technology-works/))

**Google Docs** popularized **operational transformation**: concurrent text edits are transformed against each other (for example, insertion positions shift) so both typists' words can be kept, rather than one overwrite winning. Figma's post states they chose not to use operational transforms, which they call "the standard multiplayer algorithm popularized by apps like Google Docs." ([Figma Blog, same post](https://www.figma.com/blog/how-figmas-multiplayer-technology-works/); historical Google context: [What's different about the new Google Docs, 2010-09](https://drive.googleblog.com/2010/09/whats-different-about-the-new-google-docs.html))

**Mapped to a tape project (findings, not a pick):** a fader move and a pan move are "unrelated properties" and would both survive in a Figma-style model. Two devices setting the **same** fader would keep only the last value that reached the server. A new recorded take is not a small property; it is a large new file that still has to be uploaded. Live property sync also assumes both devices are talking to the server; it does not, by itself, define what happens when the desktop is offline and the phone is mixing the cloud copy.

### 3.10 Git-style versioning and Git LFS

Git stores a snapshot of a project at each commit. For large audio, **Git Large File Storage (LFS)** keeps the sound file out of the regular Git history: Git stores a small text pointer with the file's SHA-256 hash and size; the audio bytes live in an LFS object store keyed by that hash. An unchanged take keeps the same hash, so it is not stored or uploaded again. A changed or new take is a new complete object (LFS does not typically store "only the bytes that changed inside the WAV"). Checkout replaces the pointer with the real file. ([Git LFS spec](https://github.com/git-lfs/git-lfs/blob/main/docs/spec.md); [GitLab Docs: Git LFS](https://docs.gitlab.com/topics/git/lfs/); [Atlassian: Git LFS](https://www.atlassian.com/git/tutorials/git-lfs))

Git does not automatically merge two people editing the same binary audio file. It can merge structured text (and, with care, some project formats) when changes do not touch the same lines. Concurrent edits to the same project file still produce a conflict a person has to resolve, unless the work was in different files (for example, a new audio file plus a mix-settings file).

This is the same underlying idea as "upload only new or changed audio": name each sound file by its content, keep takes immutable, and treat the mix document as a separate, smaller thing.

### 3.11 Chunked, resumable uploads (used whenever a take is large)

Two widely documented patterns:

1. **Dropbox upload sessions** (see §3.8): start / append / finish, chunks under 150 MiB, session lives up to 7 days, retry from the last confirmed offset.
2. **tus resumable upload protocol 1.0:** create an upload with POST, send bytes with PATCH and an `Upload-Offset`, and after a drop use HEAD to read the stored offset and PATCH the rest. This is an open protocol, not a DAW product. ([tus: Resumable upload protocol](https://tus.io/protocols/resumable-upload))

VST Connect's "record HD locally, transfer later, or hand the files over through Dropbox/FTP" is the same idea at the product level: do not depend on one uninterrupted upload of a live take.

---

## 4. Three approaches the research actually supports

All three shapes named in the research brief appear in real products. No pick is made here. A fourth, related pattern (live multiplayer, as in Soundtrap, BandLab Live Session, Figma, and Google Docs) is summarized under C and in §3.9, because it is how mixer-like settings can update while both sides are online, but it is not a complete answer for large offline recordings.

### A. Each save is a new version (snapshots, with history)

**How it works, in plain words.** Every time the project is saved, that save becomes a new dated copy in the cloud. Older copies stay. The computer copy and the cloud copy meet at the save. If two devices change the project from the same starting point, the later save does not automatically combine both sets of changes. The earlier work is still in the history and can be opened again. Some folder-sync tools (Dropbox) keep **both** files side by side as a "conflicted copy" instead of quietly replacing one, and they also offer a version history you can roll back.

**Who uses it.** Historical Splice Studio (save in the Splice folder → a new revision on a timeline; shut down 2023). BandLab Tree View / Revision History (each save is a revision you can go back to). Dropbox conflicted copies plus version history. Google Drive Manage versions for ordinary files. Git commits (each commit is a snapshot; LFS holds the large sound files). Soundtrap's "previous versions created when you leave the project" is a snapshot layer on top of live editing.

**Upside visible in the sources.** Work is not silently deleted: Splice, BandLab, Dropbox, and Drive all keep earlier copies. CDM's Splice write-up calls that the point of version control. Auto-save to the cloud can be "on each save" or "when you leave," which matches a Wi-Fi-available auto-save. Offline work can sit on the computer and upload as a new version when the connection returns (Dropbox names offline-plus-online-edit as a cause of a conflicted copy, which is how both sides are preserved).

**Downside visible in the sources.** Two devices do not get a merged song unless a person copies work from one version into the other (Splice user reports; Dropbox: "merge them manually"). Auto-save makes this more likely: Dropbox officially warns that a file left open with auto-save is a common cause of conflicted copies. If the phone saved a mix and the computer then saved a new take from an older copy, the mix and the take can end up in two different versions. Splice's CEO letter is a reminder that a free, DAW-folder sync-and-history product was hard for that company to keep at a quality they were proud of, and they shut it down.

### B. Only one place edits at a time (check-out / lock); others can look

**How it works, in plain words.** The project, or a file in it, is locked while one device is working. Other devices can view, listen, comment, or share a link, but they cannot change it until it is unlocked. A person can ask for the lock, or make a separate copy that will not write back. Some products do not technically lock, but their official instructions are the same: open the project on only one computer at a time, and wait until the upload and download have finished.

**Who uses it.** Dropbox file locking on Professional, Education, Essentials, Standard, Business, Advanced, Business Plus, and Enterprise plans (view/comment still allowed; only the locker or an admin unlocks). Ableton's official remote-collaboration rule: one system at a time, and wait for the folder to finish syncing. Dropbox's own non-lock advice: move the file out of the folder while you work, or use an "In Use" folder. Avid track ownership is a **related but weaker** form: it shows who is working on a track and lets others request it, but Avid states ownership does not fully lock the track, and conflicting edits still appear for a person to resolve. Steinberg forum practice for Cubase-in-the-cloud is take-turns after a self-contained save.

**Upside visible in the sources.** Dropbox presents locking as the way to "avoid conflicted copies." Ableton presents one-at-a-time opening as what keeps a shared project from diverging or corrupting when a generic cloud folder is in use. The listening/review surface can still open a read-only cloud copy (Dropbox: view, comment, share).

**Downside visible in the sources.** A phone cannot save a mix while the desktop holds the lock (or, under Ableton's rule, while the desktop still has the project open). A forgotten lock has to be released by the locker or an admin (Dropbox). A copy made "to get around" a lock does not write back to the original (Dropbox official). Avid's softer ownership still allows the same-track conflict the lock was meant to prevent. This approach does not, by itself, decide how a large new take uploads; it only decides who is allowed to change the project while that is happening.

### C. Keep recorded takes as they are; sync the mix (and other parts) separately

**How it works, in plain words.** A recorded take is a new sound file. It is uploaded once (in chunks, resumable if Wi-Fi drops) and is not overwritten later. Mixer settings — faders, pan, mute, and which take is active — live in a small document that can update on its own. If the phone only changes the mix and the computer only adds a new take, both changes can be kept, because they are different parts. If both change the **same** fader, that one setting still has to be decided (last value, or a person chooses), the same way Figma keeps the last value sent to the server when two people change the same property, and the same way Avid asks you to upload, download, or leave both when the same shared track does not match.

Avid's official model is the closest DAW product to this: people work in a local cache; they upload and download **track by track**; media for shared clips is handled as project media rather than re-sending the whole session as one blob; conflicts are listed by mismatched track. Git LFS is the same idea for files: hash the take, do not re-upload an unchanged file. VST Connect is a narrower version: new recorded audio is stored locally first, then transferred (or handed over later) and placed into the studio project, without syncing the whole project both ways. Figma-style live sync is how unrelated mix settings can all be kept while both devices are online.

**Who uses it.** Avid Cloud Collaboration (track-by-track upload/download, local cache plus cloud, offline then sync). Git LFS and content-addressed storage (unchanged audio skipped). VST Connect (local HD take, later transfer). Figma / Google Docs / Soundtrap / BandLab Live Session for the small, property-level or live-editing layer — not for the whole audio library.

**Upside visible in the sources.** Unchanged tape does not have to travel again. A phone mix and a new desktop take are different kinds of change, so a part-wise system can keep both. Offline recording has a documented path: Avid works offline and syncs when back online; VST Connect and tus/Dropbox sessions allow a take to finish uploading after a drop. Background sync is visible (Avid Task Manager).

**Downside visible in the sources.** Same-part conflicts do not disappear: Avid still presents upload-or-download choices when the same shared track differs, including after a version restore. Figma still last-write-wins on the exact same property. Live mix sync needs a live connection; Soundtrap's official version history is a snapshot taken when you leave, and restoring it creates a separate project without the original's full history. Avid collaboration is not automatic live merge; someone still presses upload and download. Part-wise sync is more moving parts than "save the folder and keep old copies."

---

## 5. The four questions from the brief, across the three approaches

### 5.1 Conflicts when the same project is edited in two places (phone mix vs. desktop)

| Approach | What the surveyed products do |
| --- | --- |
| A. Each save is a new version | The two saves become two versions (Splice, BandLab) or two files (Dropbox conflicted copy). They are not combined by themselves. A person can open the older version and copy work across. Auto-save makes this more common (Dropbox official). |
| B. One place edits at a time | The second device is blocked, asked to wait, or told to work on a copy that will not write back (Dropbox lock). Ableton's official cloud-folder rule is: do not open the project in two places. Avid ownership alone does not fully prevent the conflict. |
| C. Takes stay; mix syncs separately | A phone-only mix and a desktop-only new take can both be kept, because they are different parts (Avid track-level share; Figma unrelated properties; Git when the changes are in different files). If both change the same mix setting or the same track, a person still chooses, or the last value to the server is kept. |

### 5.2 Large audio files (upload only changed or new audio; chunked, resumable uploads)

Surveyed facts, used in more than one approach:

- DAWs already treat audio as separate files referenced by a small project document (Ableton Collect All and Save).
- A new take is typically a new file, so "upload only new or changed audio" means: detect that an existing take's bytes are already in the cloud (hash / LFS / Avid media already attached to shared clips) and send only what is new.
- Chunked, resumable transfer is standard for large files: Dropbox upload sessions (chunks under 150 MiB, up to 7 days, retry from offset); tus (PATCH with Upload-Offset, HEAD to resume). VST Connect records HD locally and transfers in the background, or offline via Dropbox/FTP.

Approach A can still re-upload a whole project folder if the tool is not DAW-aware (a generic Dropbox folder sync will re-send a file that changed, and may not understand that a 2 GB take inside the folder was unchanged if the wrapper changed). Splice was DAW-aware and uploaded the project "along with any dependent sample files." Approach C is where "don't send the same take twice" is built in.

### 5.3 Offline behavior

- **Avid:** after the first online, signed-in create, you can work offline; sync runs in the background when you are back online (Task Manager). Offline projects that were never online stay only in the local cache and are not collaborated on from another computer.
- **Dropbox / generic folders:** the computer copy remains usable offline. When the machine is back online, changes upload. If the cloud copy was also edited (for example a phone mix), Dropbox creates a conflicted copy. Ableton asks that cloud sync be turned off while Live is running, and that files stay local, not cloud-only placeholders.
- **Splice:** upload happened at save, in the Splice folder; an offline save would wait for a connection (the official shutdown letter and contemporary coverage do not spell out a special offline conflict UI).
- **Soundtrap / live multiplayer:** official pages present a cloud studio with instant saves. A full "record offline on the desktop, mix on the phone, merge later" path is not documented in the official Soundtrap pages opened this turn.
- **Santoyi DAR context (already decided, quoted for reference only):** auto-save to the cloud when Wi-Fi is available; when it is not, the on-screen warning tells the user the data is saved on the computer and asks whether they want to log in and save it to the website account.

### 5.4 Version history

- Splice Studio: every save was a revision on a timeline, with comments, restorable.
- BandLab: Tree View of revisions; previous revisions remain; published ones can be shared.
- Soundtrap: a version is created when you leave the project; opening it makes a **new** project without the original's other previous versions; paid/EDU tiers.
- Dropbox: Version history, roll back in place; plan-dependent retention.
- Google Drive (ordinary files): Manage versions; 30 days or 100 newer versions unless Keep forever.
- Avid: project versions exist; restoring an older version while the cloud holds a newer one is an official example of a shared-track conflict.
- Git: every commit is a snapshot of pointers; LFS objects remain as long as they are referenced.
- Figma / Google Docs: live documents also keep a change history, at property or operational-transform granularity, which is a different kind of history than "a dated copy of the whole song."

---

## 6. Short pointer for notes

Findings only; no pick. Three approaches the research supports: (A) each save is a new version, with history — Splice Studio (historical), BandLab revisions, Dropbox conflicted copies and version history; (B) one device edits at a time — Dropbox file locking, Ableton's official one-system-at-a-time cloud-folder rule, Avid track ownership as a weaker relative; (C) recorded takes stay as they are and mix settings sync separately — Avid track-by-track share, Git LFS / content-addressed audio, VST Connect take transfer, with Figma-style last-value-on-the-same-property when the same fader is changed in two places. Full sources are in the sections above.

---

## 7. Source list

- [Pro Tools Reference Guide 2024.6 (PDF)](https://resources.avid.com/SupportFiles/PT/Pro_Tools_Reference_Guide_2024.6.pdf)
- [Avid: What is the difference between a Pro Tools session and a Project](https://kb.avid.com/pkb/articles/en_US/Knowledge/What-is-the-difference-between-a-Pro-Tools-session-and-a-Project) (updated 2026-09-28)
- [Avid: Pro Tools Cloud Projects and Track Collaboration have stopped syncing](https://kb.avid.com/pkb/articles/en_US/knowledge/Pro-Tools-Cloud-Projects-and-Track-Collaboration-have-stopped-syncing) (updated 2025-12-19)
- [CDM: Splice Studio is free backup, version control, and collaboration for your DAW](https://cdm.link/splice-studio-is-free-backup-version-control-and-collaboration-for-your-daw/) (2021-04-19)
- [TechCrunch: Splice Is GitHub For Musicians](https://techcrunch.com/2013/10/09/splice-music/) (2013-10-09)
- [Splice: Our journey to make Splice better (Studio shutdown)](https://splice.com/blog/studio-shutdown/) (2023-03-09)
- [r/ableton: Collaboration Tips for Ableton + Splice Studio](https://www.reddit.com/r/ableton/comments/kfvzi8/collaboration_tips_for_ableton_splice_studio/) (user report, 2020-12-18)
- [BandLab Blog: Tree view – Watch your music grow](https://blog.bandlab.com/tree-view-watch-your-music-grow/) (updated 2026-10-21)
- [BandLab Help: Navigating the Project Page](https://help.bandlab.com/hc/en-us/articles/4402292152857-Navigating-the-Project-Page) (updated 2026-10-12)
- [BandLab Help: Protecting my Content on BandLab](https://help.bandlab.com/hc/en-us/articles/360018947313-Protecting-my-Content-on-BandLab)
- [BandLab Blog: Forking and collaboration on BandLab explained](https://blog.bandlab.com/forking-and-collaboration-on-bandlab-explained/) (updated 2026-10-21)
- [Soundtrap Blog: Made Together](https://blog.soundtrap.com/collaboration/) (2022-11-16)
- [Soundtrap Support: How to Restore Previous Project Versions](https://support.soundtrap.com/hc/en-us/articles/115002725805-How-to-Restore-Previous-Project-Versions-in-Soundtrap) (updated 2026-07-29)
- [Soundtrap EDU: Product Updates and Upcoming Releases](https://edu.soundtrap.com/product-updates-and-releases/)
- [Soundtrap: The Complete Online DAW for Music Production](https://www.soundtrap.com/content/product/online-daw-features)
- [Steinberg: VST Connect](https://www.steinberg.net/vst-connect/)
- [Steinberg Help: VST Connect in-depth information and troubleshooting](https://helpcenter.steinberg.de/hc/en-us/articles/360012899079-VST-Connect-In-depth-information-and-troubleshooting)
- [Ableton: Collect All and Save](https://help.ableton.com/hc/en-us/articles/209775645-Collect-All-and-Save)
- [Ableton: Cloud storage best practices](https://help.ableton.com/hc/en-us/articles/360002855960-Cloud-storage-best-practices)
- [Ableton: Best Practices for Collaborating Remotely](https://help.ableton.com/hc/en-us/articles/360012680119-Best-Practices-for-Collaborating-Remotely)
- [LANDR: How to Use LANDR Collaboration Tools](https://blog.landr.com/how-to-collaborate/) (2022-11-30)
- [Blend.io (closed)](https://blend.io/)
- [Dropbox Help: What's a conflicted copy?](https://help.dropbox.com/organize/conflicted-copy) (updated 2025-05-15)
- [Dropbox Help: How to lock or unlock a Dropbox file](https://help.dropbox.com/organize/file-locking) (updated 2026-11-25)
- [Dropbox Help: How to recover older versions of files](https://help.dropbox.com/delete-restore/recover-older-versions)
- [Dropbox API: Upload Session Start](https://docs.dropboxapi.com/dropbox-api/api-reference/user-endpoints/files/upload-session-start)
- [Google Drive Help: Check activity & file versions](https://support.google.com/drive/answer/2409045?hl=en)
- [Figma Blog: How Figma's multiplayer technology works](https://www.figma.com/blog/how-figmas-multiplayer-technology-works/) (2019-10-16)
- [Git LFS spec](https://github.com/git-lfs/git-lfs/blob/main/docs/spec.md)
- [GitLab Docs: Git Large File Storage (LFS)](https://docs.gitlab.com/topics/git/lfs/)
- [tus: Resumable upload protocol 1.0.x](https://tus.io/protocols/resumable-upload)
