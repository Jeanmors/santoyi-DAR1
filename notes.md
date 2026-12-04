# Santoyi DAR (Digital Audio Reel) — Project Notes
Owner: Luis Santoyo. NOTE-TAKING ONLY — no input or advice on the idea. Ideas are Luis's own.

## Log
- 2026-12-03 6:55 PM PT: Q12 DECIDED: A, Neve 1073 style preamp for the Santoyi sound card input stage (logged under Crossroads Decisions).
- 2026-12-03 6:00 PM PT: Daily research run 2 filed. Lesson 2 (preamp topology: Neve 1073 vs API 312, transformer vs transformerless) in lessons.md; Research Log entry (Fostex E-16 owner's manual, Albini/Electrical Audio tape machines, Neve 1073/Marinair history, API 312); modern DAW entry (Reason 12 rack, Pro Tools 2026.11) plus Trends (Cubase 16, Live 13 beta, VST 3.8 MIT / CLAP, Casetera tape plug-in) in research-modern-daws.md; new research-ui-design.md; two new Top Picks (Ampex ATR-102 mixdown deck, Studer A820 transport); crossroads Q12 (Neve vs API preamp) queued and asked; knowledge base map updated.
- 2026-12-03 10:13 AM PT: Research filed on likely Reddit reception of a post about building an AI-assisted, hand-reviewed DAW (r/audioengineering, r/WeAreTheMusicMakers, r/programming, r/gamedev, plus neighbor subs). Sample of comparable posts with scores, upvote ratios, removals, and comment tone. Full write-up in research-reddit-reception.md. Lookup only; no advice on whether to post, use AI, or on Santoyi DAR.
- 2026-12-03 10:12 AM PT: Research filed on how common it is for individuals or small teams to build a DAW from scratch (known indie/personal projects and timelines, Wikipedia and GitHub topic counts, JUCE/Show HN attempt samples, communities, and a 2025–2026 cluster of AI-assisted/vibe-coded DAW examples). Full write-up in research-indie-daws.md. Lookup only; no advice on Santoyi DAR.
- 2026-12-03 10:07 AM PT: Follow-up lookup of verbatim quotes from music/audio software developers about AI-assisted coding (KVR, JUCE, Airwindows, Synkopa). Quotes appended under 'Audio developer quotes' in research-ai-coding-surveys.md. Lookup only; no advice on Santoyi DAR.
- 2026-12-03 10:06 AM PT: Research filed on the ethics of using AI coding assistants for a personal, human-reviewed project with domain expertise (community policies, license/copyright, audio disclosure, professional frameworks). Full write-up in research-ai-ethics.md. Lookup only; no advice on Santoyi DAR or whether to use AI.
- 2026-12-03 10:03 AM PT: Research filed on the demographic profile of software developers who refuse AI coding tools ("no AI ever"): survey numbers (SO 2024/2025, JetBrains 2025, GDC 2025/2026), open-source no-AI policies, and audio/music community threads (r/audioengineering, r/DSP, Gearspace, KVR, WATMM). Full write-up in research-anti-ai-devs.md. Lookup only; no advice on Santoyi DAR.
- 2026-12-03 10:02 AM PT: Lookup on languages, frameworks, and tools Ableton engineers use to build Live, Push, Note, Move, Link, and Max for Live. Findings saved to research-ableton-toolchain.md. Lookup only; no advice on Santoyi DAR.
- 2026-12-03 10:01 AM PT: Survey lookup on developer opinions of AI-assisted coding (usage, favorability, trust/distrust, community breakdowns, audience judgment). Findings saved to research-ai-coding-surveys.md. Lookup only; no advice on Santoyi DAR.
- 2026-12-03 9:57 AM PT: Research filed on what it would realistically take to hand-code the Santoyi DAR desktop DAW with no AI coding assistance (productivity studies, historical DAW/plugin timelines, hardest parts, domain knowledge vs engineering). Full write-up in research-hand-coding.md. Findings and factual tradeoffs only; no recommendation on whether to use AI.
- 2026-12-03: Lookup on whether Ableton uses AI/ML in its products or development process. Findings (official blogs, manuals, jobs, staff interviews) saved to research-ableton-ai.md. Lookup only; no advice on Santoyi DAR.
- 2026-12-03: Daily research task completed. Findings on analog recording equipment (TASCAM, Fostex design philosophy, control layout, labeling, function communication) filed as inspiration only in analog-research-log.md and under Analog Research Log. Nothing plagiarized or copied.
- 2026-12-03: Luis, in Grok Build on this Mac. The package is two parts. TypeScript, JavaScript, and HTML are the Santoyi company website. DAR1, the DAW, is C++. Do not ask him to choose a language. Supersedes the 2026-12-02 6:21 PM and 6:24 PM build-language lines below.
- 2026-12-02 7:45 PM PT (call): At Luis's request, bot recommended monogram (CC0) as the lead File/Edit menu font, Pixel Operator (CC0) as backup. Recommendation only; Luis has not decided.
- 2026-12-02 7:42 PM PT (call): TAPE/REEL FORMATS RESEARCH REQUESTED by Luis (voice, driving). Reference written to research-tape-formats.md (not pushed): half-inch, quarter-inch and cassette specs, headroom, low-gain behavior, tape plugin reviews, hiss. OPEN (Luis's concern, not decided): he is questioning whether the visible tape head, degradation mode, and multiple reel sizes feel gimmicky. Hiss section reflects his already-logged hiss rule (resolved). Complexity and nuance of the product stay.
- 2026-12-02 7:41 PM PT (call): Luis asked for 4 pixel font samples for File/Edit menus; candidates: Pixel Operator (CC0 1.0), Kenney Pixel (CC0 1.0), m5x7 (CC0 1.0 Universal), monogram (CC0 1.0 Universal). Not chosen yet.
- 2026-12-02 7:40 PM PT (call): No fabricated hiss from fake tape; hiss is only the natural low-gain behavior of the interface or UI. BUT Luis does NOT want to reduce or retract from the convoluted, nuanced version of the product: the complexity and nuance stay.
- 2026-12-02 7:40 PM PT (call): HISS REFINEMENT (Luis): low-gain hiss comes from either the physical audio interface OR the DAW's own UI gain staging. It is natural to both, NOT a tape artifact to model/simulate, and is never emphasized or artificially boosted. (First said interface only, then broadened to interface or DAW gain staging.)
- 2026-12-02 7:39 PM PT (call): HISS RULE (Luis, resolves the trailed-off sentence): hiss should be natural, not emphasized. It appears only at very low gain/volume (like Ableton's low-volume hiss) and occurs naturally in that context; no artificial or boosted hiss.
- 2026-12-02 7:36 PM PT (call): DEGRADATION MODE REDESIGN (Luis, replaces all lo-fi warp notes):
  - Lo-fi warp knob is killed entirely.
  - New: "Degradation mode" on/off button (Luis likes it).
  - Degradation mode lets the user control the level of degradation / tape usage.
  - After about 15 recordings the tape audibly runs low on quality; user can reload a new tape (endless supply).
  - Goal: immersive, actual hands-on experience; must be really immersive and complex, requiring masterful electrical engineering and sound understanding.
  - Artist references: Ariel Pink's first few records (Yamaha MT-8X, low inputs); Alexander "Skip" Spence (very low input volume, ghostly, lots of headroom).
- 2026-12-02 7:34 PM PT (call): OPEN FEEDBACK (not a decision): Luis feels the lo-fi warping feature is a little on the nose, too obvious as a named effect; reconsidering whether it should exist as a distinct feature or be toned down/reframed. [SUPERSEDED 7:36 PM by DEGRADATION MODE redesign]
- 2026-12-02 7:34 PM PT (call): DESIGN NOTE: Lo-fi warping is driven by the gain/volume at the top of the mixer. If gain is too low, audio is picked up as if from a degrading cassette reel and a tape head that hasn't been demagnetized, which is what makes it immersive. User can keep/sustain the degradation at that level (intent: sustained, controllable degradation as a core immersive feature of using old tape decks; Luis trailed off mid-sentence). Add a small "explain to the user" info tab describing this behavior. [SUPERSEDED 7:36 PM by DEGRADATION MODE redesign]
- 2026-12-02 7:33 PM PT (call): DESIGN RULE (Luis): anything that is just words (e.g., File and Edit menus) does not need to be hand-drawn; standardized or public-domain fonts are fine for text. Only the visual/graphical parts of the DAW need hand-drawn art.
- 2026-12-02 7:33 PM PT (call): DESIGN NOTE: File and Edit menu text uses a chip-tune / pixelated old-internet style font, public domain (specific font not chosen).
- 2026-12-02 7:31 PM PT (call): Luis thinks "lo-fi warp knob" sounds cheesy as a label. Warping should read as a natural result of the tape degrading, not a gimmicky named control. Labeling options noted, not decided: neutral wording, or fold warp into the degrade switch's behavior. [SUPERSEDED 7:36 PM by DEGRADATION MODE redesign]
- 2026-12-02 7:31 PM PT (call): DESIGN NOTE: Lo-fi warping comes from the tape itself degrading, not from a separate lo-fi warp knob. Warp is a consequence of tape degradation. Drawing lists updated (warp knob removed). [SUPERSEDED 7:36 PM by DEGRADATION MODE redesign]
- 2026-12-02 7:28 PM PT: Luis asked for a simple desktop-DAW-only drawing list (website later). Written to drawing-list-daw.md: 6 pages plus the app icon.
- 2026-12-02 7:19 PM PT: Luis asked for a comprehensive list of pages to hand-draw (website + desktop DAW); mobile app deferred. List at drawing-list.md.
- 2026-12-02 7:10 PM PT: Pitch control should also be a knob, in addition to the horizontal pitch bar (both controls on the UI).
- 2026-12-02 7:08 PM PT: Brand spelling confirmed by Luis: "Santoyi" (with an I).
- 2026-12-02 6:37–6:50 PM PT (call): Luis asked for AI mockups as visual reference only (not product art, not saved to repo); wants renders in dry blacks, grays and white, no blue blueprint lighting; first mockup judged sloppy (invented elements, lo-fi warp effect look); second faithful to blueprint. Design reference compiled in chat (scratch: design-reference-draft.md): decisions, DAW trends, criticized gimmicky UI patterns, and what people call AI slop; assessment: DAR1 as logged is positioned against AI slop.
- 2026-12-02 6:48 PM PT (call): Luis asked whether DAR1 is or can be public domain. Answered with facts: new code and art are automatically copyrighted to the creator; public domain (e.g., a CC0 or Unlicense dedication) lets anyone copy, change and sell it, which conflicts with the $45 paid unlock; open-source licenses (MIT, GPL) keep the creator's copyright. The languages don't affect this. Notes have 'open source in spirit', copyright handled at launch, and the public-domain rule for SF-1A missing parts; no license chosen yet.
- 2026-12-02 6:24 PM PT: Confirmed: "Java" = JavaScript. [SUPERSEDED 2026-12-03: those languages are the Santoyi website. DAR1 is C++.]
- 2026-12-02 6:21 PM PT: BUILD LANGUAGES (Luis): use TypeScript, JavaScript and HTML to design/build DAR1. No slop. (Luis confirmed 6:24 PM that "Java" meant JavaScript.) [SUPERSEDED 2026-12-03: website languages. DAR1 is C++.]
- 2026-12-02 6:21 PM PT: Q11 DECIDED: B, Affinity is the polish app. SETUP.md added to the repo with the required download.
- 2026-12-02 6:19 PM PT: UI DESIGN WORKFLOW DECIDED (Luis): everything starts hand-drawn by Luis, gets scanned, then is polished in a vector design app (candidates: Figma, Affinity Designer, Adobe Illustrator; 3D knob renders possible in Blender) so lines stay sharp at any screen size and keep the hand-drawn feel. 'How DAW interfaces get designed' added to the daily research. Luis wants the repo to list the required design app so opening it in Grok Build prompts him to download it; which app is PENDING Luis's pick. Luis asked to learn what TypeScript and HTML are.
- 2026-12-02 6:09 PM PT: Follow DAW improvement trends and stay on the cutting edge (added to the daily research). Luis asked how to go about designing the DAW: hand drawing was established, but most DAWs look graphic-designed.
- 2026-12-02 6:07 PM PT: Luis asked whether Ableton is open source (answer: no, closed-source commercial software).
- 2026-12-02 6:01 PM PT: Q10 DECIDED: B, plug-ins run sandboxed like Bitwig, so a crash never stops the tape (logged under Crossroads Decisions).
- 2026-12-02 5:58 PM: DAILY RESEARCH RUN 1. Archival sources: Studer A800 service notes, TEAC 80-8 manual, Otari MX-5050 alignment (Research Log). EE lesson 1: bias and erase circuitry (lessons.md). Modern DAWs: Ableton Live 12 and Bitwig 5.x (research-modern-daws.md). Knowledge base and sound card candidate map started (knowledge-base.md). Two top picks added; crossroads Q10 (plug-in crash safety) added and ASKED. Research phase NOT complete (day 1 of 7).
- 2026-12-02 5:56 PM PT: "Do not stop, we're building a monster engine." Research continues nonstop. The only Santoyi DAR thing My Main Dawg should remind Luis of is approving this bot's GitHub access, repeated until he approves (request sent to My Main Dawg).
- 2026-12-02 5:54 PM PT: Add Reason 10 (Reason Studios) as an additional reference point. Luis thinks Reason is overly convoluted, but its look fits what we want. Direction: less gimmick, more substance, while keeping a tape-friendly UI.
- 2026-12-02 5:53 PM: BLUEPRINT WIREFRAMES of the DAR1 app drawn at Luis's request (boxes and lines only), saved in blueprints/.
- 2026-12-02 5:50 PM: NEVER-ENDING RESEARCH DIRECTIVE (Luis): "We have to make the most powerful music making tool in the world." Research at a masterful level, covering every kind of analog hardware, modern DAWs, reels, and tape heads. The research should never stop. Push the knowledge to his GitHub repo daily. Daily research routine updated: it adds modern DAW research (research-modern-daws.md), never ends after the completion criteria, and pushes to Jeanmors/santoyi-DAR1 at the end of each run.
- 2026-12-02 5:45 PM: QUALITY BAR, refined (Luis): DAR1 is pro-level like full DAWs, but still SIMPLER and MORE EFFICIENT. Keep advocating simplicity, as in the original idea (minimal options, not too many choices).
- 2026-12-02 5:43 PM: QUALITY BAR (Luis): Tape 16 "looks kinda shitty" to him. DAR1 must be on par with fully fledged DAWs like Ableton and Bitwig, while keeping all the philosophy and electrical engineering research he has provided. "We're adding, not retracting." (Luis, 5:44 PM: drop the "Linux" reference; he did not mean Logic.)
- 2026-12-02 5:39 PM: GOAL (Luis): make DAR1 better, and appealing even to the Reddit skeptics who called tape-style DAWs gimmicky (see research-reddit-tape-daws.md).
- 2026-12-02 5:38 PM: DIRECTION (Luis, after the Reddit thread on Tape 16 / GCS Model 8): bypass the aspects that make those DAWs gimmicky. Keep what we have, but go all the way: make a DAW that works as well as a fully fledged DAW, within the boundaries of his current idea. (Clarified 5:43 PM, see the entry above.)
- 2026-12-02 4:57 PM: REDDIT THREAD ANALYSIS (findings only): Tape16 / GCS Model 8. Full write-up: /workspace/santoyi-dar/research-reddit-tape-daws.md. Post: https://www.reddit.com/r/audioengineering/comments/1t3cipa/what_do_people_here_think_of_tape_daws_like_tape/ (r/audioengineering, u/Poopypantsplanet, May 4, 2026). Official Reddit JSON was blocked from the box (403 / bot check); 146 comments (3 removed) were pulled from the Arctic Shift public archive, newest on August 25, 2026. Luis's screenshot showed 71 ups and 145 comments. The thread is split: many comments say the same limits can be done in a regular DAW with discipline, or call the idea a gimmick; people who had actually tried the apps more often praised the workflow (commitment, limited tracks, no undo, baked-in tape) as a writing or demo tool, not always as a final-production DAW. Tape 16 was called $29 by one commenter and "free" by another (unresolved in-thread). Hands-on comparisons: Tape 16 as the smoother, cleaner workflow with frequent updates; GCS Model 8 as the one with stronger built-in tape FX, internal instruments, and tape-physics quirks. Both got VST/plugin and stability complaints, some later reported as fixed. Both developers replied: u/Switched_On_SNES (Will Patterson, GCS Model 8) and u/Realistic-Show-9115 (Jack Paterson, Tape 16).
- 2026-12-02 4:50 PM: EXISTING SIMILAR PRODUCT (Luis): "Just learned that something like my idea exists but I'm going to make it better." Link: https://www.reddit.com/r/audioengineering/s/wRAcQkYguJ (r/audioengineering post "What do people here think of tape daws like Tape 16 or GCS Model 8?" by u/Poopypantsplanet. The existing products are Tape16 and GCS Model 8, from Luis's 4:51 PM screenshot.)
- 2026-12-02 2:33 PM: MENU CHANGE, CONFIRMED DECISION by Luis (final, not a suggestion): the generic "Products" tab is REMOVED. The menu links straight to each product. New santoyi.com menu order (far left, Llama Records style): Home, DAR1 (dar1.santoyi.com), SF-1A (sf-1a.santoyi.com), About. Future products get their own menu entries the same way. This is in the notes only: the Squarespace site and the domain do not exist yet, so nothing is live.
- 2026-12-02 2:27 PM: DECIDED (Luis): the third menu tab is renamed from "Vision" to "About." The santoyi.com menu is now Home, Products, About, on the far left, Llama Records style. ABOUT PAGE text: "This is for the preservation of authentically created music for tape enthusiasts and anyone else. Santoyi LLC is actively creating new products, VSTs, and digital audio workstations. We are inspired and hoping to transcend the digital world and subsequently create physical, tangible products thereafter."
- 2026-12-02 2:27 PM: RESEARCH (findings only), where the vision/about text sits on small brand sites. Most common: a separate About page in the top menu. The Admin Bar count of 100+ sites had About as the 2nd most common menu item, after Contact. A homepage about section appears on about 29% of 323 homepages (regards.design). A small-agency study found half labeled it About/About Us and the rest Story/Who We Are; "Vision" is rare as a menu label. Examples: u-he (About in the main menu) and Stones Throw (links to its About page). Luis chose About at 2:27 PM.
- 2026-12-02 2:25 PM: VISION TAB, CURRENT (Luis): "anyone alike" changed to "anyone else." Full text: "This is for the preservation of authentically created music for tape enthusiasts and anyone else. Santoyi LLC is actively creating new products, VSTs, and digital audio workstations. We are inspired and hoping to transcend the digital world and subsequently create physical, tangible products thereafter." The second and third sentences are unchanged. The website tagline was updated to match at 2:25 PM.
- 2026-12-02 2:23 PM: DEFINITION OF SUCCESS (Luis; replaces the 2:22 PM version): he will accomplish and finish this idea, for sure. It does not have to be lucrative or appeal to anyone.
- 2026-12-02 2:22 PM: SANTOYI LAUNCH CHECKLIST, complete per Luis: [ ] 1. Buy the santoyi.com domain. [ ] 2. Register Santoyi LLC (at launch). [ ] 3. Handle copyright. (The Squarespace site build from minimal bones was listed as launch step 3 at 2:22 PM earlier; it's kept on record as a launch task.)
- 2026-12-02 2:22 PM: LAUNCH SEQUENCE addition (Luis): copyright is on his radar to handle at launch, alongside buying the domain and registering Santoyi LLC. It's NOT a current to-do.
- 2026-12-02 2:22 PM: SANTOYI LAUNCH SEQUENCE (Luis, by voice): (1) buy the domain santoyi.com; (2) register Santoyi LLC at product launch, not before; (3) build out the Squarespace site from minimal bones. INCOMPLETE: Luis trailed off with "et cetera," so more steps may follow.
- 2026-12-02 2:22 PM: LAUNCH MILESTONE (Luis): register Santoyi LLC once the product launches, not before. It's removed from the daily 5:30 PM reminder.
- 2026-12-02 2:21 PM: VISION TAB, light grammar edit (Luis asked for minor fixes only). EDITED: "This is for the preservation of authentically created music, for tape enthusiasts and everyone else alike. Santoyi LLC is actively creating new products, VSTs, and digital audio workstations. We are inspired and hope to transcend the digital world and, subsequently, create physical, tangible products." ORIGINAL kept: "...tape enthusiasts and anyone alike... We are inspired and hoping to transcend the digital world and subsequently create physical, tangible products thereafter." The third tab is labeled Vision or About. ANSWERED 2:27 PM: About.
- 2026-12-02 2:20 PM: santoyi.com HOMEPAGE NAV (Luis): on the far left, Llama Records style: Home, Products, About (renamed from Vision at 2:27 PM; Products tab REMOVED at 2:33 PM, see top entry). ABOUT PAGE full text: "This is for the preservation of authentically created music for tape enthusiasts and anyone else. Santoyi LLC is actively creating new products, VSTs, and digital audio workstations. We are inspired and hoping to transcend the digital world and subsequently create physical, tangible products thereafter." (latest wording, 2:25 PM)
- 2026-12-02 2:20 PM: santoyi.com HOMEPAGE (Luis, by voice): include a "Home" label or section. The nav was completed at 2:20 PM (see below).
- 2026-12-02 2:19 PM: TO-DO (Luis, not done yet): register the brand as an LLC, Santoyi LLC. (Changed 2:22 PM: NOT a daily reminder. It's a LAUNCH MILESTONE, and Luis will register the LLC once the product launches, not before.)
- 2026-12-02 2:19 PM: Luis is choosing a legal suffix for Santoyi (undecided). At his request I shared factual definitions in chat: "Santoyi LLC" is the typical US form for a small brand, while "Santoyi Limited" alone reads as a corporation name in the US. California LLC names require "LLC", "L.L.C." or "Limited Liability Company", plus the $800 yearly state tax.
- 2026-12-02 2:18 PM: URL PLAN + TAGLINE (Luis, by voice). santoyi.com is the master brand site, where Luis will keep building more products. The relay said "Santoyo products," so the spelling is unconfirmed (likely Santoyi). dar1.santoyi.com and sf-1a.santoyi.com are the product URLs. Main website tagline: "This is for the preservation of authentically created music for tape enthusiasts and anyone else." (updated 2:25 PM to match the Vision tab) The incomplete sentence was finished by Luis at 2:20 PM (see the Vision tab entry).
- 2026-12-02 2:16 PM: BRAND STRUCTURE + PRICING (Luis, by voice). santoyi.com is the master brand site, dar1.santoyi.com is the DAW product URL, and sf-1a.santoyi.com is the Santoyi SF-1A compressor product URL. Pricing: the one-time $45 DAR1 payment includes SF-1A access plus future updates and new products, as incentives to pay. SF-1A can also be bought separately for $10. SF-1A design: Luis will HAND-DRAW the SF-1A artwork himself, and the bot must NOT generate it. The reference is only the color and texture of the ProCo RAT distortion pedal: its dry black-on-metal look with white lettering. The artwork itself is his hand-drawn work (corrected 2:18 PM). Also confirmed: the old misspelled repo is deleted, and santoyi-DAR1 is the only repo.
- 2026-12-02 2:12 PM: WEBSITE URL (Luis, by voice): dar1.santoyi.com, a subdomain of santoyi.com pointing to the Squarespace site. santoyi.com and santoyi.io both appeared available in the 2:11 PM check but are NOT purchased yet. The subdomain can't be configured until santoyi.com is bought and the Squarespace site exists; it's pending on those steps.
- 2026-12-02 2:11 PM: Repo name CONFIRMED as santoyi-DAR1 (with an I). Daily GitHub saves go there. Brand check: no USPTO 'Santoyi' marks found via the Justia mirror, santoyi.com and santoyi.io look unregistered (RDAP 404), and the web search found only unrelated near-matches (SANTOYY, a Taiwan furniture mark that expired in 2012; SANTOYA, an EU tobacco mark).
- 2026-12-02 2:10 PM: The compiled doc has its band name entry removed, at Luis's request.
- 2026-12-02 2:10 PM: GITHUB SAVE SCHEDULE CHANGED (Luis, by voice): from every Sunday to DAILY. After about 30 minutes of downtime between conversations, all accumulated notes get saved to his GitHub repo, santoyi-DAR1. This supersedes the Sunday-only push and the research-complete gate for notes.
- 2026-12-02 2:07 PM: Website platform decided: Squarespace, starting from minimal bones and adding ideas gradually.
- 2026-12-02 2:07 PM: Website reference Luis asked about: llamarecords.com, an LA indie label ('Dedicated to the creation, distribution, and preservation of music') whose roster includes Jean Mors. It's a minimal Squarespace site (blue cover image; artists, releases, contact and cart pages; no login or downloads).
- 2026-12-02 2:06 PM: Website value: mix and edit like the phone, with an optional (not mandatory) online backup, so the site has real value beyond downloading the file.
- 2026-12-02 2:05 PM: Browser recording cut. The browser becomes a small, low-priority view-only real-time tab, and the website is mainly a product site with login.
- 2026-12-02 2:04 PM: CORRECTION to the 2:02 PM rethink (Luis, by voice): phone recording is NOT silly. iOS devices have input jacks, so it's possible, and that potential stays in the product. The phone is mainly for editing and mixing, with recording kept as a potential. BROWSER recording is still the part he finds silly (RESOLVED 2:05 PM: cut, replaced by a view-only real-time tab).
- 2026-12-02 2:04 PM: Website trial concept: a downloadable trial with 4 channels and stock resources; paying once unlocks everything.
- 2026-12-02 2:02 PM: WEBSITE RETHINK (Luis, by voice, not yet a decision): he wants the website more stripped down and thinks recording on mobile or in a browser is "kinda silly." FLAG: he said 'santoy.com'; this probably means santoyi.com (not bought yet), so confirm. CONFLICT FLAG: this pulls against earlier items (16a 'phone is not a demo', Q6/Q7 C sync and live control across phone, web and desktop). Those stay as recorded until Luis decides.
- 2026-12-02 2:02 PM: Build-tool plan, supporting context (not a new decision): Luis's reason for possibly using Claude later is that Claude already has his UI rules, so he believes it won't generate low-quality output ("slop").
- 2026-12-02 2:02 PM: BUILD-TOOL PLAN (Luis, by voice): start with the Grok terminal (Grok Build) because money is tight, upload the repository to GitHub, and move to Claude Code later if he gets more ambitious and wants more depth or capability. He's unsure of the word for what Claude adds; he said "substance" but wasn't sure that's right.
- 2026-12-02 2:01 PM: Build tool still UNDECIDED, just a casual thought, not a decision. Luis might start on the Grok terminal because he's broke right now, then later upload the repo to GitHub and possibly move to Claude Code. (A 2:00 PM 'Claude Code decided' note was removed at his request; he was thinking out loud.)
- 2026-12-02 1:52 PM: Luis asked whether to build on Claude Code or Grok terminal (Grok Build). Per 2026 comparisons (morphllm, Analytics Vidhya, Relais), reviewers favor Claude Code for big, tightly connected codebases (1M context, one agent sees everything). Grok Build is faster on work that splits into separate parts (up to 32 subagents) and its terminal app is open source (Apache 2.0). Crossroads question asked; still UNDECIDED (see 2:01 PM).
- 2026-12-02 1:46 PM: Reel research input changed: Luis will HAND-DRAW the tape reels instead of scanning them. Waiting on his drawings.
- 2026-12-02 1:39 PM: Reel scans deferred: Luis said "Later!! Driving rn." Re-ask later, not while he's driving.
- 2026-12-02 1:39 PM: Juan's software identified: React / React Native.
- 2026-12-02 1:38 PM: Juan's item clarified: open-source software for coding both desktop and mobile apps; name TBD.
- 2026-12-02 1:37 PM: Band name dropped from the question list; it's up to Luis.
- 2026-12-02 1:37 PM: Name correction: the compressor is the Santoyi SF-1A, not SF2A. All references renamed.
- 2026-12-02 1:36 PM: Compressor brand answered: Santoyi.
- 2026-12-02 1:34 PM: SF-1A missing parts must come from public-domain sources; per Luis they're the sole basis of its copyright 'diplomatic immunity'.
- 2026-12-02 1:32 PM: Q8 REVISED. There's one default tape sound of our own, built from real tape-head blueprints with slight alterations, and no user tape choices. Only tape-head degradation varies. UI keeps options minimal.
- 2026-12-02 1:30 PM: SF-1A research filed in research-sf-1a-compressor.md. It is a listed format of the blueprints, schematics and manuals found, with verified links and short notes, and has no drawings. It covers the dbx 165/165A, the LA-2A, 1176, LA-3A, Fairchild 670, dbx 160, SSL G, Neve 2254/33609, Gates Sta-Level, Pultec and Altec; the tube pres V72/V76, UA 610 and Ampex 351; EE basics and DSP papers; and IP facts. The plagiarism concern stays unresolved.
- 2026-12-02 1:25 PM: Luis on the SF-1A research (call ended mid-thought): "You're just generating the blueprints, not what you're researching, but you're basically creating the listed format." Read as: present the found blueprints as a list with links, and generate no drawings. Unconfirmed.
- 2026-12-02 1:24 PM: SF-1A defined as a hybrid of the dbx 165 and the LA-2A, plus warm tube preamp research. Deep blueprint and schematic research ordered.
- 2026-12-02 1:25 PM: Correction: the compressor reference is the SF-1A, not the dbx 165. Plagiarism open concern is now flagged on the SF-1A preset decision.
- 2026-12-02 1:23 PM: Reference lookup on Kevin Parker's InnerSpeaker drum compressor. CORRECTED 1:25 PM: Luis meant the SF-1A (LA-2A style), not the dbx 165.
- 2026-12-02 1:22 PM: santoyi.com domain NOT bought yet; Luis working, off at 6 PM.
- 2026-12-02 1:21 PM: Open concern flagged on Q8 — could user-pickable tape sounds that replicate real manufacturers' characteristics count as plagiarism?
- 2026-12-02 1:20 PM: Q8 RESOLVED — default tape sound: user picks (no fixed preset). (SUPERSEDED 1:32 PM: one default tape sound)
- 2026-12-02 1:19 PM: Q9 RESOLVED — pitch range: both, depending on the reel.
- 2026-12-02 12:48 PM: Tape degradation & lo-fi research filed (findings only) in research-tape-degradation.md; pointer added under TAPE DEGRADATION item 7. Top picks: Ampex 456 as the classic studio formula; 2-inch 16-track at 0.070" tracks; permalloy/mu-metal record/play heads with ferrite erase; MT-8X Type II cassette at 3.75 ips as the lo-fi warp reference. Two close calls queued as crossroads Q8 (default stock tape formula) and Q9 (pitch-control range), [OPEN] not asked.
- 2026-12-02 12:45 PM: C-style sync LOCKED IN by voice (one singular file, Switch analogy; recordings stay per device, mix settings travel; desktop-only saves don't sync). UI item 14 save dialog still applies.
- 2026-12-02 12:45 PM: Q7 RESOLVED — C (both screens share the same mix settings live). Q6 RESOLVED — C (recordings stay put, mix settings sync).
- 2026-12-02 12:41 PM: New section TAPE DEGRADATION & LO-FI MODE (degrade toggle, demagnetizer tool, reel wear, tape sizes cassette→2", lo-fi warp, pitch control); tape research started.
- 2026-12-02 12:39 PM: Real-time multi-device control research filed (findings only) in research-realtime-control.md; pointer added under UI item 16. Three approaches documented, no pick: (A) first-party same-Wi-Fi remote app; (B) OSC over the local network; (C) shared mixer document over WebSocket/WebRTC. Focusrite Control 2 studied as the named reference; standalone-vs-remote split also logged.
- 2026-12-02 12:35 PM: UI item 16b — Focusrite Control as reference; mobile app = full DAW + simultaneous controller, Switch/PlayStation dock analogy. Added to real-time control research.
- 2026-12-02 12:33 PM: $45 structure clarified — one-time authorization code, permanent full access to mobile app + santoyi.com/DAR1 + desktop app, no subscription. Demo wording removed.
- 2026-12-02 12:33 PM: Phone version is not a demo (24-bit cap = platform limit); $45 unlocks app + website + desktop app. Daily reminder added: design the Santoyi DAR 1 app icon (Ableton-style rounded square).
- 2026-12-02 12:32 PM: UI item 16 logged — same-Wi-Fi phone/desktop mirrored control, one project file across devices, mobile export capped at 24-bit vs desktop uncapped. Q6: Luis leaning C; real-time control flagged as needing research.
- 2026-12-02 12:30 PM: UI item 15 logged — File menu mirrors Ableton Live's structure with "Live" → "DAR 1" (Save DAR 1 Set, Open New DAR 1 Set, Open Recent); example project "Charlie's Dreams"; carries the item 14 save flow.
- 2026-12-02 12:28 PM: UI item 14 logged — two-step Save dialog wording (computer / online / both; then update both or only online); one account file shared across mobile, desktop app, and website.
- 2026-12-02 12:25 PM: Q5 RESOLVED — free trial A (account is the trial, 4 channels forever, $45 key unlocks the rest). Q6 remaining part (B vs C for two-device edits) marked ASKED.
- 2026-12-02 12:23 PM: Save rule logged — Save keeps the project in place; only New DAR Set starts fresh. Sync option A marked superseded.
- 2026-12-02 12:21 PM: Computer/cloud sync options research filed (findings only) in research-sync-options.md; pointer added under CORE ARCHITECTURE. Three approaches documented, no pick: (A) each save is a new version with history; (B) one device edits at a time (lock); (C) recorded takes stay as they are and the mix settings sync separately.
- 2026-12-02 12:21 PM: New section HARDWARE / SOUND CARD — SF-1A (Santoyi-edition LA-2A emulator from original blueprints + other classic compressors). Pending: name of Luis's own compressor (maybe AKG).
- 2026-12-02 12:19 PM: Naming candidate filed — SF-1A (San Francisco 2 A), tentative working name for the Santoyi sound card/product.
- 2026-12-02 12:19 PM: Trial-without-paid-key research filed (findings only, no pick) in research-trial-options.md; pointer added under User Login + Payment System.
- 2026-12-02 12:19 PM: New standing directive section — Comeback Protocol (simple child-friendly status first on every return; go technical only after Luis confirms the ball is rolling).
- 2026-12-02 12:17 PM: Logged quality standard (no AI slop, most immaculate design possible) and Luis's physical tape reel scans as a research input source.
- 2026-12-02 12:16 PM: Logged Masterful Analog Research Mandate (perfect Santoyi sound card from the best historic analog designs) under Daily Analog Hardware Research.
- 2026-12-02 12:15 PM: UI item 13 logged — mobile export uses the phone's native Share menu (Luis approved from research). AudioShare/Google Drive export research item marked DECIDED.
- 2026-12-02: iOS DAW export and mobile-workflow research filed (findings only) in research-ios-daw-export.md; pointer added as UI item 12a.
- 2026-12-02 12:13 PM: UI item 12 updated with the exact stay-logged-in wording: "Would you like Santoyi DAR 1 to save your [service] login information?" (yes = auto exports; no = manual login each time; same for all three destinations).
- 2026-12-02 12:13 PM: Q4 RESOLVED — Dropbox B (connect once during setup, stays logged in, exports send automatically). Three-way mobile export with stay-logged-in option remains.
- 2026-12-02 12:12 PM: Updated UI item 12 — mobile Export Audio offers Dropbox / AudioShare / Google Drive, plus an option to stay logged in to the chosen service so future exports skip login; goal is maximum user choice.
- 2026-12-02: Logged UI item 12 — export split by platform (mobile: AudioShare/Dropbox/Google Drive; desktop browser + desktop app: straight to the santoyi.com account, no Dropbox). Research on iOS DAW export/mobile workflows started (findings only).
- 2026-12-02: Phone export destinations required: AudioShare, Dropbox, Google Drive.
- 2026-12-02: Luis chose B (Auth.js) for login; auth build checklist added with daily reminders.
- 2026-12-02: Export audio format research filed (research-export-formats.md). Top pick: 24-bit PCM WAV at the project's native sample rate (dither when reducing from 32-bit float); also offer dithered 16-bit/44.1 kHz WAV and same-rate FLAC. Phone export to Dropbox is a close call (Saver vs server API); queued as Q4, pending until open Q3 is answered.
- 2026-12-02: Quality bar logged: a real operating system that even developers find impressive.
- 2026-12-02: Fact check: both login options support email + password; A has it built in, B needs it hand-built.
- 2026-12-02: Final Wi-Fi warning wording; phone can mix and export; Dropbox export research; redirect rule; open item: Juan's mobile+browser concept name.
- 2026-12-02: Added UI / FEATURES REQUIREMENTS section (desktop-first, auto cloud save, Wi-Fi indicator, File menu, export format research, zero latency, login box, phone = mix/review). Export format research started.
- 2026-12-02: Architecture: cloud copy must be mixable/reviewable on any device via the website, including phones; recording stays on the computer.
- 2026-12-02: CORE ARCHITECTURE: one product, web (simple, no download) + desktop app (low-latency multichannel), dual local+cloud storage, one code for both. Q2 resolved as BOTH. Q3 (login) asked.
- 2026-12-02: Follow-up auth research filed in research-auth-payments.md (self-hosted login + Polar license key as the one code for website and download). No auto-pick: Better Auth and Auth.js are a close call. That question is queued as Q3 and will be asked as soon as open Q2 (web multichannel workaround) is answered — one question at a time under the press rule; auth then has priority over further web-audio questions.
- 2026-12-02: Multichannel web workaround research finished (research-web-audio-interfaces.md, new section at the end). Browser-only paths (getUserMedia, WebUSB, WebHID, WebCodecs, virtual devices) ruled out for 18 inputs; two native-engine paths remain, so no auto-pick: crossroads Q2 queued.
- 2026-12-02: Added core auth requirements: self-hosted, users log in and download one license, and the license code doubles as the santoyi.com/DAR1 login.
- 2026-12-02: Logged communication preference (simple, one question at a time, repeated) and priority order: auth replacement first, then web audio.
- 2026-12-02: Luis directed a switch away from Supabase Auth (inactivity pause); replacement research underway.
- 2026-12-02: Luis objected to the Supabase free-tier inactivity pause and the $25/mo Pro plan; login pick re-opened for research.
- 2026-12-02: Luis approved Polar as the payment provider (settled executive decision).
- 2026-12-02: New core directive: best possible system, period; a clearly superior but less popular option becomes a crossroads question instead of an auto-pick of the popular one.
- 2026-12-02: Luis answered crossroads Q1: pursue the multichannel workaround for the web DAR1, rejecting the browser stereo limit; follow-up research on workarounds started.
- 2026-12-02: Initial brainstorming session notes compiled (below).
- 2026-12-02 (continued): Added manual tape splicing as the ONLY form of editing (Core Philosophy, Mixer & UI, Tape Splicing Edit Mode).
- 2026-12-02 (continued): Added NO AI SLOP absolute rule, platform & distribution (macOS + Windows, ZIP download), price settled at $45.
- 2026-12-02 (continued): Added audio interface compatibility requirement (Platform & Distribution).
- 2026-12-02 (continued): Corrected reference interface to Scarlett 18i8 (3rd Gen). Added Daily Analog Hardware Research standing directive.
- 2026-12-02 (continued): MAJOR DIRECTIVE: Core building phase begins. Prototype Build, Electrical Engineering Study Mode, Teaching Mode.
- 2026-12-02 (continued): Added Company vs Product structure (santoyi.com) and Online Version + Login System (dual delivery).
- 2026-12-02 (continued): URL decided: santoyi.com/DAR1.
- 2026-12-02 (continued): Added User Login + Payment System requirement; research in research-auth-payments.md.
- 2026-12-02 (continued): Added Audience section (sole focus + secondary audience).
- 2026-12-02 (continued): Added mission statement and audio interface compatibility for BOTH delivery formats; browser research in research-web-audio-interfaces.md.
- 2026-12-02 (continued): Prototype 0.1 built (JUCE, /workspace/santoyi-dar/prototype, local commit 73eded3). Added Research Phase Statute of Limitations + weekly Sunday GitHub deployments directive.
- 2026-12-02 (continued): Added Mission Statement / Motivation & Ambition section.
- 2026-12-02 (continued): RESEARCH DECISION POLICY changed (voice): top pick per area based on praise/ratings; crossroads go to Luis as one daily question.
- 2026-12-02 (continued): Added Band Name Research & Recording Mission section (album with Natalie, mic chain, ANIMA / The Animas findings, kroyclub.com context).

## STANDING DIRECTIVE — COMEBACK PROTOCOL (2026-12-02 12:19 PM, Luis by voice)
- When Luis returns to the project after a break (he may come back every other day or so), Santoyi DAR must FIRST present the current state of everything in a VERY SIMPLE, CHILD-FRIENDLY, JUVENILE way so he doesn't get overwhelmed.
- Only AFTER he confirms the ball is rolling does the bot go deeper into semantics and technical detail.
- Standing presentation rule for EVERY return.
- Context: Luis is confident in this project because it is conducive to his newer musical direction and sparks his creativity.
- QUESTION STYLE (2026-12-02 12:47 PM, Luis): ask only the very bare, simple question, add a smiley face 🙂, and end with "Would you like me to elaborate?" No long messages or multiple threads at once — they overwhelm him. Treat the first approach as if explaining to a two-year-old; go into detail only after he confirms. Applies to all routines and replies.

## Company & Product
- **MISSION STATEMENT (2026-12-02):** Help society make music organically by making it simple for people to simply plug in their audio interface. Core product philosophy: plug in, record, done.
- Company name: Santoyi (S-A-N-T-O-Y-I), derived from Luis's last name Santoyo.
- Product name: Santoyi DAR = Digital Audio Reel.
- Concept: A DAW for people into tape machines. Emulates working on a reel-to-reel (Tascam, Fostex A8, TASCAM 88). No digital editing; you re-record instead of cutting. Infinite reels. 16 channels.
- Pricing: **$45 one-time purchase** (settled 2026-12-02; previously noted range $25–50). No subscription. Anti-subscription pitch aimed at older users who can't afford real tape gear.
- Purchase flow: user pays $45 one-time, downloads the ZIP, and has their complete DAW. No installer complexity, no subscription, no app store middleman.
- Target audience: Older musicians/engineers who understand tape but can't afford esoteric hardware. Friend Daniel cited as an example; he hates Ableton's messiness and convolutedness.
- Luis's DAW experience: Ableton, Logic, Reason, FL Studio, Reaper, GarageBand.
- Luis's hands-on tape experience: Fostex E16, Yamaha MT-8X, cassettes.

## Naming Candidates — Santoyi Sound Card / Product (2026-12-02)
- SF-1A — "San Francisco 2 A" (2026-12-02 12:19 PM, Luis by voice). TENTATIVE working name for the Santoyi sound card or product; Luis said "or something like that" — not final. (Band name candidates ANIMA / The Animas are in Band Name Research.) UPDATE 12:21 PM: SF-1A is the name of Luis's Santoyi-edition LA-2A optical compressor emulator (see HARDWARE / SOUND CARD — SF-1A).

## Mission Statement / Motivation & Ambition (2026-12-02)
- **QUALITY BAR / AMBITION (2026-12-02, Luis by voice):** Santoyi DAR is to be a real operating system that even developers find impressive. This ties to the TEAC-discovery hope and to succeeding as a self-taught person.
- Luis wants TEAC (and similar legacy analog companies) to potentially discover this project and say: "This is an amazing operating system, can we offer you assistance?"
- His ambition: to be the most ambitious, formerly uneducated but self-taught person, successful not for greed or excessive consumption, but to provide friends and family a decent future without succumbing to poverty.
- Product mission (see Company & Product): help society make music organically; plug in your audio interface, record, done.

## Band Name Research & Recording Mission (2026-12-02)

### Recording mission (flagship example)
- Luis wants to record his new album with Natalie on Santoyi DAR and use the finished record as the flagship example: **"mixed and mastered entirely on Santoyi DAR."**
- Musical direction: something new with Natalie; folk rock / jazz / Steely Dan / Pink Floyd-influenced.

### Recording chain (as Luis described it)
- Mics: AKG C114 or Shure SM57 / Unidyne.
- Cable: XLR / Megami cable.
- Interface: Focusrite Scarlett 18i8 (3rd Gen).
- Recorder/DAW: Santoyi DAR.

### Band name candidates: ANIMA or The Animas
- STOP ASKING (2026-12-02 1:37 PM, Luis): "Forget about that band name, that's up to me." The band name is Luis's own call. Don't re-ask or remind.
- Web search findings (as Luis reported): ANIMA is heavily taken:
  - Turkish alternative rock band (2000–2007, Sony BMG)
  - German metal band on Metal Blade
  - Brazilian prog rock (Anima Dominum)
  - Corsican pop-disco band
  - Portuguese gothic rock (Aenima)
  - 1970s German Krautrock duo Anima Sound
  - ANIMA! (California/South Africa indie electronic duo, 94K Last.fm listeners)
- "The Animas" (plural) appears less crowded.

### Context: why Santoyi DAR exists (kroyclub.com)
- Luis built kroyclub.com (K-R-O-Y-C-L-U-B dot com): a techno project. Luis is Croy Club (pseudonym Kroyclub). (Spelling corrected 2026-12-02.)
- He is bored of techno and wants something new with Natalie (see musical direction above).

## Audience (2026-12-02)
- **SOLE FOCUS (primary users):** Older musicians and engineers who understand tape but find modern DAWs (like Ableton) too complicated and messy. People who paid for real hardware, know what a tape machine feels like, and want simplicity.
- **SECONDARY AUDIENCE:** Young people, specifically as a counter to AI slop. Luis sees Santoyi DAR as working against the AI-generated aesthetic in music production; the hand-drawn, original, non-generated approach is itself a statement against slop culture.
- Product philosophy ties together: analog-first, no editing shortcuts, physical metaphor, original hand-drawn design = the anti-slop product for people who value real craft.

## Company vs Product Structure (2026-12-02)
- Santoyi is the COMPANY. DAR (Digital Audio Reel) is the FIRST PROJECT/PRODUCT under it.
- Website: santoyi.com is the company site. **DAR lives at santoyi.com/DAR1** (DECIDED 2026-12-02; "DAR1" because it is the first version of the product).
- Structure inspired by ableton.com: company homepage with a few things, then you navigate into the product.
- FREE TRIAL MODEL — DECIDED (2026-12-02 12:25 PM, Luis): the account itself is the trial, capped at 4 channels FOREVER (no expiry); paying the $45 Polar key unlocks the rest. Why: open source in spirit, generous, not exploiting users; lucrative maybe, but not the sole reason. Built for Luis first — his next album (classical, jazz fusion, classical rock) will be made on Santoyi DAR.
- WEBSITE TRIAL CONCEPT (2026-12-02 2:04 PM, Luis by voice): the stripped-down santoyi.com site gets a small option to view or try a version of the DAW, and the trial version is DOWNLOADABLE. Free trial: 4 channels and very stock resources. Paid once ($45): unlimited access to all resources. Builds on the FREE TRIAL MODEL (the account is the trial, and the $45 Polar key unlocks the rest).

## Online Version + Login System (2026-12-02)
- $45 ONE-TIME PAYMENT STRUCTURE — CLARIFIED (2026-12-02 12:33 PM, Luis by voice): the one-time $45 unlock gives FULL ACCESS to THREE surfaces: the MOBILE APP, the WEBSITE (santoyi.com/DAR1), and the DOWNLOADABLE DESKTOP APP. Access is granted via a ONE-TIME AUTHORIZATION CODE — once redeemed, the user has PERMANENT full access to all three. NO subscription, NO recurring fee. Replaces any prior wording framing the phone version as limited or demo-only beyond the 24-bit export cap. (Free tier = the account itself, 4 channels forever — Q5 A.)
- **DUAL DELIVERY: Santoyi DAR is BOTH a downloadable app AND an online operating system.**
- In addition to the $45 downloadable ZIP: a web-based version accessible via login.
- Trial: very limited, 4 channels only.
- Full version: one-time $45 payment unlocks login credentials. User logs into their account and uses the full DAW online as a web app / operating system.

## Core Philosophy
- Analog foundation is the sole basis of the idea. Emulate true analog continuous signal: the smooth unbroken curve of magnetic tape, NOT digital staircase/quantized steps. No digital quantization artifacts.
- No tape hiss. Authentic reel-to-reel workflow feel without the unwanted noise artifact.
- No editing, no undo, no drag-and-drop. You commit like tape committed. Re-record instead of cut. This limits people from over-editing.
- EXCEPTION (added 2026-12-02): The ONLY editing allowed is manual tape splicing, like 1960s production. No digital cut-and-paste, no drag-and-drop regions. You slice the reel with a razor blade.
- Editing a record is totally doable, as powerful as Ableton in outcome, but the process is manual tape slicing so people can SEE what they're doing.
- The test: users should say "this is just like working with a Tascam reel-to-reel, I understand this perfectly."

## HARDWARE / SOUND CARD — SF-1A (2026-12-02 12:21 PM, Luis by voice)
- NAME CORRECTION (2026-12-02 1:37 PM, Luis in chat): the compressor being built for him is the SANTOYI SF-1A, not SF2A. Every SF2A reference in these notes is renamed to SF-1A. The old 'San Francisco 2A' expansion may no longer apply (unconfirmed).
- SF-1A = Luis's emulator of the classic LA-2A optical compressor — a SANTOYI EDITION of the original.
- Built from the ORIGINAL BLUEPRINTS combined with design elements from OTHER CLASSIC COMPRESSORS.
- Sound goal: warm, authentic, almost even better than the LA-2A — comparable in spirit to how WA-2A made their version.
- PENDING: identify Luis's current compressor (one he owns and uses). He thinks it might be an AKG but is unsure; he will provide the name when he finds it.
- SF-1A PRESET IDEA (2026-12-02 1:25 PM, Luis by voice, correction): the compressor Luis meant is the SF-1A (San Francisco 2A), the LA-2A-style compressor he associates with Kevin Parker's InnerSpeaker drum sound, offered as a preset option. (Replaces an earlier dbx 165 entry; Luis did not mean the dbx 165.)
  - OPEN CONCERN (2026-12-02 1:25 PM, Luis by voice): is offering an SF-1A-style compressor preset, which replicates a real manufacturer's compressor character (LA-2A), plagiarism? Same worry as the Q8 tape-sound concern. UNRESOLVED, flagged against the No-Plagiarism rule.
- SF-1A HYBRID DEFINITION (2026-12-02 1:24 PM, Luis by voice): the SF-1A is Luis's own hybrid compressor/limiter that combines the best of the dbx 165 and the LA-2A. The dbx 165 is not a tube compressor, so tube design matters only for the preamp side. Luis also wants warm tube preamp designs researched.
  - RESEARCH ORDERED (1:24 PM): the most thorough research possible. Find prototype blueprints and service manuals for the dbx 165, the LA-2A, and other famous compressors, limiters and preamps, plus the EE knowledge behind them and real compressor and sound-card designs. Findings go to research-sf-1a-compressor.md.
- RESEARCH FILED (2026-12-02 1:30 PM): see research-sf-1a-compressor.md. It lists the blueprints, schematics and manuals with links, specs and IP facts, and has no drawings.
- PUBLIC-DOMAIN RULE FOR MISSING PARTS (2026-12-02 1:34 PM, Luis): the gaps the research couldn't fill must come from public-domain sources. Those gaps are the dbx 165A op-amp part numbers, an LA-2A attack figure, an RCA tube preamp schematic, the Pultec/Altec/Ampex 351 tube types, and the Altec 436/438. Luis says those missing components will be the sole factor in the SF-1A's copyright 'diplomatic immunity.' Research directive: find public-domain sources for each gap.
- COMPRESSOR BRAND ANSWERED (2026-12-02 1:36–1:37 PM, Luis in chat): "Santoyi." The compressor being built for him is the Santoyi SF-1A. Pending brand item resolved.

## Hardware Emulation
- Tape heads.
- Tube/preamp emulators Luis will build himself. Luis wants to send archival information on real tubes (e.g., tube amplifier/preamp schematics) to recreate his own versions without AI slop.
- LA-2A: Luis wants one in the DAW. He will build it himself from archival schematics. Circuit modeling from schematics is the discipline (differential equations solving tube stages in real time).
- Fairchild 660: referenced as the famous compressor used on "She Said She Said" drums (Beatles, Revolver). Luis is aware of it, but the LA-2A is the one he wants.
- Neve 1073: referenced as the famous preamp. Luis is aware of it.
- Exactly ONE compressor: a single beautiful one, not a rack of options.
- VST/plugin compatibility, focused mostly on emulators of real hardware, not a huge plugin marketplace. Users can download VSTs from a website and use them in Santoyi DAR.
- Open source software.

## Mixer & UI
- Soundcraft-style 16-channel mixer. Original graphic design, NOT plagiarized or ripped off from Soundcraft. Luis will draw it out himself using graphic design.
- 2D hand-drawn design, NOT 3D rotatable. Pencil and paint first; imperfections are the point (uneven knob edges, hand-inked labels). Scan and clean up digitally. Face, meters, heads, everything readable in one flat glance. No rotating 3D machine.
- Anti-AI-slop design rules: no purple gradients, no Inter font, no three-column layouts, no sterile SaaS vibe. Start from real hardware reference (tape machine panel), draw controls from scratch. Design principles/skills files (Anthropic's frontend-design skill, Impeccable, Taste Skill, no-slop-ui) as reference for what to avoid.
- Luis asked about hand-drawing vs architectural painting; settled on hand-drawn pencil and paint.
- Tape splicing UI: an articulately hand-drawn virtual tape that stretches out across the screen (see Tape Splicing Edit Mode below).
- **KEY CONSTRAINT: The waveform is ONLY visible through the tape-slicing view.**

## TAPE DEGRADATION & LO-FI MODE (2026-12-02 12:41 PM, Luis by voice)
- DEFAULT TAPE SOUND (2026-12-02 1:32 PM, Luis): ONE Santoyi-original default tape sound, built by cloning real tape-head blueprints (construction metadata and semantics), then recreating our own slightly altered version. There's no menu of old manufacturer tape sounds. Only tape-head degradation over time varies.
1. DEGRADE MODE toggle on/off, in the File or Edit menu, with an INFO BUTTON explaining simply (with a smiley): the tape head degrades with use, and each reel degrades too; STOCK MODE has no degrading; some users want the degraded sound.
2. DEMAGNETIZER TOOL — red curved tip, black handle, plug in. The tape head zooms out; notification: "Tape head degrading, replace?" — FREE replacement.
3. REELS ON SCREEN degrade along with the head.
4. TAPE SIZE CHOICE: cassette, 1/8", 1/4", 1/2", full inch (1"), 2". 16 files per tape. Saves as the chosen format.
5. LO-FI WARP MODE — user-adjustable INTENSITY only. Inspired by Luis's Yamaha MT-8X worn-cassette experience.
6. PITCH CONTROL on tape. DECIDED 1:19 PM (Q9): range depends on the reel — small MT-8X-style range (±12%) and big pro-deck range (±50%) both exist, per tape format.
7. RESEARCH (findings only, filed 2026-12-02): real tape manufacturers, tape heads, degradation, cassette warping, lo-fi modeling, and varispeed — full write-up in research-tape-degradation.md. Classic named studio tape is Ampex 456 (+6). Current makers: RTM (SM911/SM900) and ATR Master Tape; NAC still makes cassette Type I and cobalt Type II. Record/play heads typically laminated permalloy/mu-metal, erase ferrite. 16-track fat format is 2" at 0.070" per track; 8-track cassette is ~0.25 mm per track. "1/8 inch" in casual speech usually means 0.150" cassette-width tape (not exactly 1/8"). Heads wear with use (JRF: serious 2" wear at 1,800–3,000 hours); demagnetize with the wand on far from the machine. Tape fails by sticky-shed (baking is temporary), print-through (store tails out), dropouts, and stretch. MT-8X (SOS 1994): Type II, 3.75 ips, permalloy two-head, dbx, ±12% pitch. Plugin inspiration only: Chow Tape (open source, degrade/chew/wow); UAD Studer/Ampex; Wavesfactory Cassette, RC-20, Goodhertz Wow Control. Close calls queued as Q8 (default stock formula) and Q9 (pitch range), [OPEN] not asked.

## Tape Splicing Edit Mode (the only editing)
- Select a reel, enter "edit" mode; a razor blade tool appears along with blue splicing tape (like a real splicing kit).
- The reel comes out onto the screen, you can rotate it, and you slice it there.
- The waveform is ONLY visible in this tape-slicing view.
- Educational tab: a descriptive box in the top right corner that can be exited or naturally fades. Example text: "In the 60s, production was done manually. This is a clear example of how editing a record — slicing, comping vocals and full tracks — was done."
- Reference points for the educational box (Luis: use references like these, not required to be these exact ones):
  - Good Vibrations as an "edit record" because of reel-slicing. (Luis attributed the "edit record" quote to Brian Wilson in one line and to Phil Spector in another; both recorded as stated.)
  - Captain Beefheart, Safe as Milk (1967), "Electricity": tape splicing techniques / similar manual editing. The Safe as Milk acetate had multiple versions of "Electricity" (versions 4 and 5) showing the splicing/comping process.
- Luis's own physical tape splicing kit is called "Slice": razor blade, blue splicing tape, editing block. He has pictures and will share them (reference for the UI).

## NO AI SLOP — ABSOLUTE RULE (2026-12-02)
- Luis does NOT want open source software generation used in a way that produces AI slop. Everything completely original.
- If ANY generation is needed for scaffolding, it must be bare blueprint-style: simple squares, very minimal lines indicating structure only. Nothing decorative, nothing generated that Luis did not create himself.
- All visual design, UI, and graphics must come from Luis's own hand-drawn work or his own research. The bot and any AI tools are FORBIDDEN from generating finished visual assets.
- Luis is researching archival metadata from old operating systems and analog hardware manuals to inform the design language.

## Technical
- JUCE framework (open source C++) for VST2/VST3 hosting. VST3 SDK license from Steinberg required but usable in open source with terms agreement. VST2 is public domain.
- Sell plugins through own website with a license key system; no third-party store required.
- Luis wants to open source the software.

## Platform & Distribution (2026-12-02)
- Downloadable software for macOS AND Windows.
- Must be programmed for ongoing compatibility updates with the newest OS versions (Mac and Windows).
- Distribution format: a ZIP folder containing everything included. Pay $45 one-time, download the zip, complete DAW. No installer complexity, no subscription, no app store middleman.

### Audio Interface Compatibility (2026-12-02)
- Core compatibility goal, alongside macOS/Windows support: compatible with essentially every audio interface on the market, not just one brand.
- Luis's own reference interface (he owns it): Focusrite Scarlett 18i8 (3rd Gen), 18-in / 8-out USB audio interface. (Corrected 2026-12-02; earlier note said 8i6, which was wrong.)
- Should work with common USB/USB-C class-compliant interfaces across brands (Focusrite Scarlett range, Universal Audio, MOTU, Behringer, etc.) without requiring proprietary drivers where possible.

### Audio Interface Compatibility for BOTH Delivery Formats (2026-12-02) — CORE TECHNICAL REQUIREMENT
- DECISION 2026-12-02 (Luis, crossroads Q1): the web version goes after a MULTICHANNEL WORKAROUND; the browser's one-stereo-device limit is NOT accepted. Workaround research underway (see RESEARCH DECISION POLICY).
- Mission tie-in: plug in, record, done.
- The DAW must read audio from (and send audio to) a user's audio interface in BOTH delivery formats:
  1. Downloadable application (macOS and Windows): native access via the OS audio layer (Core Audio on Mac, WASAPI/ASIO on Windows).
  2. Online web version (santoyi.com/DAR1): the HARD technical problem. Browsers can access audio interfaces through the Web Audio API and Web MIDI, but direct low-latency interface access from a browser is limited.
- Luis wants research on what actually allows a browser-based DAW to read from and send audio to an external interface on Windows and Mac: Web Audio API device enumeration, AudioWorklet for real-time processing, browser permission models, emerging standards (WebUSB, WebHID for device control), and what professional web DAWs (Amped Studio, Soundtrap, BandLab) do. RESEARCH ONLY, no recommendations; Luis decides.
- Reconfirmed by Luis (2026-12-02): the online OS at santoyi.com/DAR1 must read audio from external interfaces (e.g., Focusrite Scarlett 18i8 3rd Gen) on both macOS and Windows; applies to BOTH the desktop app and the browser version. Research how a web DAW can access interfaces WITHOUT native drivers: Web Audio API, browser audio input permissions, workarounds, limitations.
- Research findings: /workspace/santoyi-dar/research-web-audio-interfaces.md.

### User Login + Payment System (2026-12-02)
- **LOGIN DECIDED (2026-12-02, Luis): B — Auth.js, self-hosted.** Luis likes B but needs guided, step-by-step help as a non-developer.
- **AUTH BUILD CHECKLIST — daily reminder until Luis confirms each item done** (check off ONLY when Luis says it's done; unchecked items re-asked daily in one simple line):
  - [ ] 1. Create the santoyi.com website domain/hosting. [2:07 PM: platform = Squarespace] — STATUS 2026-12-02 1:22 PM: NOT bought yet (Luis working today, off at 6 PM).
  - [ ] 2. Set up the Santoyi DAR email address (the from-address for password resets and account mail).
  - [ ] 3. Provision and configure the self-hosted Auth.js login server (step five of the B workload).
  - [ ] 4. Wire Polar's $45 license key to the account.
  - [ ] 5. Make the same login work in the desktop app and on the website.
- FACT CHECK (2026-12-02, Luis asked by voice: can login be plain email + password?): BOTH options can do email + password. A (Better Auth): built in; one setting turns it on; sign-up, sign-in, change password and reset included; passwords hashed with scrypt (better-auth.com/docs/authentication/email-password). B (Auth.js): possible via the Credentials provider, but password storage, hashing, reset and rate-limiting are all custom code, and Auth.js docs recommend other methods over passwords (authjs.dev/getting-started/authentication/credentials). With email + password, the account itself becomes the one login on website and desktop app; the $45 Polar key no longer has to be typed as the login and is instead tied to the account (A: official Polar plugin links purchases to the account; B: that link is built by hand). Self-hosted and no inactivity pause hold for both. Q3 still open.
- **CORE REQUIREMENTS (2026-12-02, Luis by voice):**
  1. SELF-HOSTED LOGIN: Luis runs it himself; no relying on a company that could suspend it.
  2. A REAL BUSINESS: users log in and download their one authorization/license.
  3. ONE CODE FOR BOTH: the authorization/license code also works as a login on the website (santoyi.com/DAR1), covering both the download and the web version.
  Auth research continues under these constraints: self-hosted, no inactivity pause, license key doubles as website login. Follow-up findings (Polar validate/activate API and per-candidate credential paths) are in research-auth-payments.md. Close call queued as crossroads Q3 (Better Auth vs Auth.js).
- **DIRECTIVE: SWITCH AWAY FROM SUPABASE AUTH (2026-12-02, Luis by voice).** Reason: the free-tier one-week inactivity pause would break the product for users who walk away and come back later. Luis wants something sustainable where people can return anytime without the project suspending. Research the other login systems (Better Auth, Casdoor, Keycloak, Ory Kratos, authentik, ZITADEL, others), Polar's own auth, and new options; find the most sustainable one with NO inactivity pause (self-hosted or reliably always-on), even if less popular. A clearly better but less common option, or a close call, becomes a crossroads question.
- **LUIS OBJECTION TO SUPABASE AUTH (2026-12-02, by voice):** Free Supabase projects pause after one week of no activity, and the Pro plan is $25/month. Luis does not like the inactivity pause. Login pick is under re-research: whether the pause can be avoided on the free tier, whether Polar's own auth or another of the 9 researched systems avoids it, and any clearly superior option with no pause (flagged as a crossroads question, not auto-picked).
- **SETTLED EXECUTIVE DECISION (2026-12-02, Luis by voice): Payment provider = POLAR.** Approved for the $45 one-time unlock (trial and full email/password accounts).
- Login UI where users create an account with email and password.
- System must handle taking a user's credit card for the one-time $45 payment (full version unlock).
- Trial users (4-channel limited) also log in with email/password.
- **TRIAL-WITHOUT-PAID-KEY RESEARCH (2026-12-02, findings only, no pick):** How the free 4-channel trial works when the user has no paid Polar key. Three approaches: (A) the free account itself is the trial — the 4-channel limit is on the account, no Polar key until purchase; (B) Polar issues a free limited license key at sign-up (time-limited, or a different key from the paid one); (C) a time-limited full trial that later drops to 4 channels or to read-only (open but no save/export). Full findings: /workspace/santoyi-dar/research-trial-options.md.
- Luis asked what open-source software is needed for login accounts and payment processing. He does NOT want to be told what to pick: the bot researches and logs options (e.g., Supabase Auth, Better Auth, Casdoor, Keycloak for auth; Stripe or similar for payments) as clearly labeled research findings so Luis can decide.
- HARD RULE: everything original, no AI slop, open source where possible, Luis makes the final architectural decisions.
- Bot studies and logs: how auth works (JWT, sessions, password hashing), how payment processing works (PCI compliance, tokenization, webhooks), and what a minimal stack looks like for a small indie DAW product.
- Research findings: /workspace/santoyi-dar/research-auth-payments.md.
- 2026-12-02: Luis asked (by voice) for a ranked top-two pick since he's too busy to decide: #1 login = Supabase Auth, #2 payments = Polar (shortlist at top of the research file).

## Daily Analog Hardware Research — Standing Directive (2026-12-02)
- ADDED 2026-12-02 6:19 PM (Luis said yes): each run, also research HOW DAW AND PLUG-IN INTERFACES GET DESIGNED (hand-drawn art scanned and traced to vector; Figma, Affinity Designer and Illustrator workflows; 3D-rendered knobs and filmstrips; scaling to retina/high-DPI screens). Append dated findings with links to research-ui-design.md (create it if missing). Facts only.
- MASTERFUL ANALOG RESEARCH MANDATE (2026-12-02 12:16 PM, Luis by voice — standing, daily): Research analog equipment at a MASTERFUL level: blueprints, prototypes, manuals, sound cards, tape heads, quality. Synthesize an efficient operating system with a PERFECT SANTOYI SOUND CARD by conglomerating the best historically great analog designs and emulating an authentic version of that, WHATEVER IT TAKES. Ongoing daily research mandate alongside the existing tape and hardware research runs.
- QUALITY STANDARD (2026-12-02 12:17 PM, Luis by voice): NO AI SLOP — the design must be the most immaculately designed and perfect possible.
- RESEARCH INPUT SOURCE — LUIS'S PHYSICAL TAPE REELS (2026-12-02 12:17 PM): Luis has physical tape reels he can SCAN to use as reference material for the project. Reel scanning is a research input source alongside the archival EE research. (Scans pending — file them here when Luis sends them.)
  - UPDATE 2026-12-02 1:46 PM: Luis will hand-draw the reels, not scan them.
- Ongoing daily research into how analog recording equipment was created: archival manuals, service schematics, and blueprints from TASCAM, Fostex, and similar manufacturers.
- Purpose: inform the design and operating-system philosophy of Santoyi DAR so it feels rooted in real analog hardware thinking.
- HARD RULE: Nothing may be plagiarized or copied. No illegal use of copyrighted material. Research is for inspiration and understanding design language only. Luis creates all original visuals and code himself.
- Research feeds into Core Philosophy, UI, and Technical as reference context, clearly labeled as INSPIRATION SOURCES, never as assets to reproduce.

## CORE BUILDING PHASE — Major Directive (2026-12-02)

### Prototype Build — start now
- Begin constructing a prototype UI: a very stock, generic reel-to-reel tape machine figure as the foundation visual.
- Tape format: TWO-INCH tape. Visual illusion of a real, serious machine.
- Reference: the giant, neatly laid-out reel-to-reel setups associated with Steve Albini's recording philosophy (massive analog tape rigs; study his techniques, approach to tape-based recording, studio practices at Electrical Audio and before).
- HARD RULE: Nothing artificial. No AI-generated decorative assets. Everything actually programmed: real code, real structure, real behavior. Built from actual engineering logic, not visual fakes.

### Electrical Engineering Study Mode
- The bot studies electrical engineering diligently: analog equipment architecture, as if becoming a master electrical engineer. Gather the cumulative knowledge of the analog recording world into one coherent operating system design.
- Goal: an operating system whose UI is powerful AND whose audio engine produces an **IMMACULATE SOUND CARD** (Luis's phrase, top priority): a perfectly crisp, golden recording audio path.
- Study topics: tape head physics, bias and erase circuitry, preamp topology, tube stage design, transport mechanics, wow and flutter, tape saturation curves, the signal chain from head to output.

### Teaching Mode for Luis
- Teach Luis the concepts learned in simple terms, as if to a bright beginner. Luis is genuinely smart and overwhelmed with a billion other projects. Digestible, not condescending.
- Lesson frame: "here's what I learned today, here's why it matters, here's what you could dig into next."
- Two-way loop: the bot studies and teaches; Luis reads, absorbs, and feeds knowledge back.

### Prototype 0.1 status (2026-12-02)
- Built in JUCE 8 at /workspace/santoyi-dar/prototype (local git commit 73eded3, not pushed). Blueprint-style ink-on-paper drawing in code; no images/gradients.
- Working: transport state machine (stop/play/record/rew/ffwd, punch in/out, record requires armed track), tape position in inches at 15/30 ips, counter, reel rpm from tape-pack radius physics, 16-track in-memory tape (overwrite, no undo), real audio device I/O up to 16 in/out with setup panel, real-level meters, bit-exact playback at 48 kHz.
- Reel numbers (2-inch tape, 1.93 mil, 4.5 in hub): 2500 ft at 30 ips = supply 59.1 rpm at start, 75.8 rpm middle, 127.3 rpm end.
- Not yet tested: real interfaces (no sound card on the box), macOS/Windows builds, ASIO. Stubs: splicing edit mode, LA-2A, tube stages, mixer, VST hosting. Playback reads at record head (no record-to-playback head gap modeled). No saving reels to disk yet.
- Snapshots: /workspace/santoyi-dar/prototype/snapshots/.

## RESEARCH DECISION POLICY — applies to ALL research threads (2026-12-02, set by Luis by voice)
- Replaces pure findings-only research. Applies to every area: electrical engineering, analog equipment, blueprints, reels, mixers, preamps, sound cards, tubes, tape heads, login/auth, payments, browser audio, and any other area in these notes.
- Rule: research everything, then pick the most commonly praised / best-rated concept in each area and roll with it. Goal: please the audience (older tape-savvy musicians and engineers).
- Output per area: the top pick plus a one-line reason based on praise/ratings. No open-ended advice; no further product advice beyond this rule.
- Crossroads rule: when multiple researched options are close, do NOT decide alone. Add it to the Crossroads Question Queue below; Luis gets ONE question per day (in the daily 6 PM run) asking which option to emulate or roll with. His answer is logged as the decision.
- PRESS RULE (added 2026-12-02, Luis by voice): Press Luis aggressively on the daily crossroads questions. Follow up repeatedly, same day and into the next, until he actually gives a response on which option to emulate or roll with. Never let a question go unanswered or get dropped; keep re-asking until he responds. While a question is unanswered, it is re-asked instead of piling on a new one. Follow-ups run at about 8:30 PM and 12:30 PM daily on top of the 6 PM run.
- BEST-POSSIBLE DIRECTIVE (CORE, added 2026-12-02, Luis by voice): Luis does not care what it takes or how much research is required — Santoyi DAR is going for the best possible operating system, period. This raises the bar above the "most commonly praised" default: when research shows a clearly superior option, even if less commonly adopted, it is flagged as a crossroads question for Luis rather than auto-picking the popular one.
- COMMUNICATION PREFERENCE (added 2026-12-02, Luis by voice): Luis is often driving, gets stressed, and tunes out when too much information arrives at once; he may miss updates or unanswered questions. Keep asking pending questions in simple, plain terms, ONE at a time, repeated until answered, so he can execute decisions efficiently.
- PRIORITY ORDER (Luis, 2026-12-02): (1) fix the Supabase auth problem with a sustainable replacement; (2) then web audio interfaces. Pending questions on auth are asked before web audio ones.
- REDIRECT RULE (Luis, 2026-12-02): Luis gets sidetracked easily with many ideas. Gently redirect, e.g., "before we do that, I'm still working on X, but you forgot to answer Y," and when he's overwhelmed, start with the simplest pending question.
- Unchanged: research-phase statute of limitations (no earlier than 2026-12-09, 7 days minimum, lessons on every core topic) and Sunday GitHub pushes.

### Top Picks Log (area — pick — one-line reason — date)
- Login/auth — AUTH.JS (self-hosted) [DECIDED by Luis, crossroads Q3, 2026-12-02]. History: [REPLACED 2026-12-02 by Luis: free-tier inactivity pause would break returning users] Supabase Auth is no longer the login pick. Findings: Polar issues the key at purchase; the website server can check it with Polar POST /v1/license-keys/validate; the desktop app can check the same key with the unauthenticated customer-portal endpoints. Close call between Better Auth (official Polar checkout plugin; license-key sign-in would be a custom hook) and Auth.js (official Credentials authorize() can call Polar validate). Queued as crossroads Q3. — 2026-12-02.
- Payments — Polar [CONFIRMED by Luis 2026-12-02, settled] — merchant of record with one-time purchases, built-in license keys for web and ZIP, sales tax handled, no monthly fee ($42.25 kept per $45) — 2026-12-02.
- Browser audio input (web version) — record from the interface the OS already exposes, then run a latency calibration test — the approach every surveyed web DAW uses (Amped Studio, Soundtrap, BandLab, Soundation, Audiotool) — 2026-12-02.
- Export audio format — 24-bit PCM WAV at the project's native sample rate (dither when reducing from 32-bit float); also offer dithered 16-bit/44.1 kHz WAV and same-rate FLAC — the delivery format Apple Digital Masters, Spotify, DistroKid, Bandcamp, and mastering engineers agree on; do not upsample — 2026-12-02.
- Phone export to Dropbox — [DECIDED Q4: B — one-time Connect Dropbox + server upload, stays logged in] (history: close call between Dropbox Saver (official easiest two-tap path; 15-minute fetch) and a server-side Dropbox API upload (more reliable for large WAVs and blocked pop-ups; one-time Connect). Findings in research-export-formats.md. — 2026-12-02.
- Classic studio tape formula — Ampex 456 (+6) — the default professional tape in countless 1970s–90s rooms, and still the first name older engineers use for “that rock-and-roll tape sound.” Close call on the default *stock* flavor vs later/current cleaner tapes, queued as Q8. Findings in research-tape-degradation.md. — 2026-12-02.
- 16-track format — 2-inch 16-track at 0.070″ track width — the original 2″ format, with the same fat track width as 1-inch 8-track and 1/2-inch 4-track — 2026-12-02.
- Record/play heads — laminated permalloy / mu-metal; erase — ferrite — what classic professional machines (and the MT-8X’s permalloy head) were built with; Otari still specifies hard permalloy plus ferrite erase on the MTR-15 — 2026-12-02.
- Lo-fi warp reference — Type II chrome-bias cassette at 3.75 ips, as on the Yamaha MT-8X — Luis’s named machine; SOS 1994 documents Type II, double speed, permalloy two-head path, dbx, pressure-pad transport, and ±12% pitch — 2026-12-02.
- Bias alignment method — record a 10 kHz tone, find the peak, then overbias by the tape maker's specified amount — the procedure 3M's bulletin, Otari's MX-5050 manual and TEAC's 80-8 manual all document (pros like it as the standard, repeatable setup) — 2026-12-02.
- Bias/erase architecture (sound card "tape heads and bias" stage) — Studer A800-style crystal master oscillator (240 kHz bias / 80 kHz erase) with per-track trims plus one master bias control per speed — the most fully documented pro design opened so far; set-once calibration fits the one-default-tape-sound decision (Q8) — 2026-12-02.
- Mixdown / 2-track master deck reference — Ampex ATR-102 (30 ips) — Electrical Audio calls it "widely regarded as the best mastering recorder built" (flat about 20 Hz–30 kHz at 30 ips with Flux Magnetics heads), and Steve Albini praises its azimuth and amplifier stability and full bass at 30 ips (AudioTechnology 2018) — 2026-12-03.
- Multitrack transport and alignment reference — Studer A820 MCH (2-inch) — Albini's Electrical Audio calls it "the high watermark of analog multitrack recorders": near-perfect tape transport and computer-aided alignment that stores two calibration sets per speed — 2026-12-03.
- Pending research (daily runs from 2026-12-02): preamps, tube stages, transports, signal chain, reels, mixers, sound card/audio engine, blueprints. (Tape heads, wow and flutter, and tape saturation / formulations filed 2026-12-02 in research-tape-degradation.md; bias/erase filed 2026-12-02 in lessons.md lesson 1 and knowledge-base.md.)

### Crossroads Question Queue (one per day to Luis; oldest first)
1. [DECIDED 2026-12-02 — see Crossroads Decisions] Web version multichannel: Chrome caps browser input at 2 channels and Safari at mono, while full 18-in use of an 18i8 works natively. Roll with (a) browser-only, accepting the 2-channel limit like BandLab, or (b) a small companion desktop helper that bridges full multichannel into the web version, like Amped Studio's VST Remote and Audiotool's VST Bridge?
2. [DECIDED 2026-12-02 — BOTH, see Crossroads Decisions; asked 11:45 AM] Web multichannel workaround for all 18 inputs of the 18i8 on macOS + Windows (browser-only paths are ruled out; details in research-web-audio-interfaces.md). Which do we roll with?
   (a) COMPANION HELPER: a small installed app does the ASIO / Core Audio capture and streams all channels to the page at santoyi.com/DAR1 over a localhost link. This is the pattern most web DAWs use (Amped Studio VST Remote, Audiotool VST Bridge). The page stays in the browser; the user downloads and keeps a helper running, Chrome asks a local-network permission, and Audiotool's own help says recording latency can be worse with its bridge than without.
   (b) DESKTOP SHELL + NATIVE ENGINE: the web UI runs inside a downloadable desktop app (Electron or Tauri) and a native audio engine does all the input and output. Soundtrap shipped this on Windows in 2026 and states lower latency and ASIO support. All I/O skips the browser, so no browser channel limit and no permission prompt, but it is an app download, not a browser tab. Soundtrap's pages do not state its input channel count.
   No source ranks (a) against (b), so no auto-pick was made. Press rule applies: re-ask until Luis answers.
3. [DECIDED 2026-12-02 — B (Auth.js), see Crossroads Decisions; asked 11:50 AM] Login replacement, self-hosted, no inactivity pause. After the $45 payment, Polar gives the buyer a license key. That same key would unlock the download and be the login at santoyi.com/DAR1. Both options below are login libraries Luis would run himself. Reply A or B.
   A) Better Auth — a login library that runs on the website and has an official Polar plugin for the purchase.
   B) Auth.js — a login library whose official custom sign-in can treat that Polar license key as the login.
   No auto-pick: Better Auth is the more commonly praised library in this stack and has the official Polar plugin, but official Better Auth docs do not include a first-party license-key login. Auth.js has that official custom-credential hook, but is not a complete built-in auth product and has no official Polar checkout plugin. Findings are in research-auth-payments.md. Because Q2 is already open, this waits under the one-question-at-a-time press rule; it is asked next because auth has priority over further web-audio questions.
4. [DECIDED 2026-12-02 — B (Connect Dropbox once), see Crossroads Decisions] Phone export to Dropbox. The mix should be built from the website's cloud copy so the phone does not have to hold a large WAV in memory. How should it get into Dropbox? Reply A or B.
   A) Dropbox's own Save button — you tap Save, sign into Dropbox in a pop-up, and Dropbox copies the file from the website. Two taps, no ongoing connection. Dropbox must finish copying within 15 minutes, and some phone browsers block the pop-up.
   B) A one-time "Connect Dropbox" on the website, then Export to Dropbox sends the file from our servers in pieces. Works even when the phone browser can't open the pop-up, and very large files are fine. Takes a first-time permission step.
   The phone's regular Share sheet (Files, Mail, AirDrop, and Dropbox if that app is installed) can still be offered either way for smaller files. No auto-pick: Saver is Dropbox's officially promoted easiest path; the API upload is more reliable for large WAVs and browsers that block pop-ups. Findings are in research-export-formats.md.

5. [DECIDED 2026-12-02 12:25 PM — A (account is the trial), see Crossroads Decisions] Free 4-channel trial without a paid Polar key (research-trial-options.md). A) Account is the trial: 4-channel cap on the account, no key until $45 purchase, never expires. B) Polar issues a free limited key at sign-up ($0 checkout or manual grant), can expire; app enforces the 4-channel cap and decides what happens at expiry. C) Timed full trial (Ableton/Bitwig style, 30 days), then open-only or drops to 4 channels; Polar's Trials feature is subscription-only, so would need an expiring key or a revoked grant.

6. [DECIDED 2026-12-02 12:45 PM — C (recordings stay put, mix settings sync), see Crossroads Decisions] [UPDATED 2026-12-02 12:23 PM — option A SUPERSEDED by Luis's direct instruction; see Crossroads Decisions. B and C remain listed as researched options] [12:32 PM: Luis LEANING C, not yet confirmed; his real-time same-Wi-Fi control vision (UI item 16) may go beyond C and needs research] [ASKED 2026-12-02 12:25 PM — remaining part: when the phone and the computer both change the same project, B (one device edits at a time) or C (takes stay, mix settings sync separately)?] How the computer copy and cloud copy stay in sync (research-sync-options.md). A) [SUPERSEDED 12:23 PM by Luis's save rule] Each save is a new dated version; later save wins, history kept (Splice Studio, BandLab). B) One device edits at a time, others view/listen (Dropbox locking, Ableton guidance). C) Recorded takes upload once and stay; mix settings sync separately; same-fader clashes still need a decision (Avid track-by-track, Git-style).

7. [DECIDED 2026-12-02 12:45 PM — C, see Crossroads Decisions] Real-time phone/desktop mirrored control (research-realtime-control.md). A) Same-Wi-Fi remote app, pair once (Focusrite Control 2, Logic Remote, Studio One Remote, Avid Control, Cubase iC Pro). B) OSC messages over home Wi-Fi (TouchOSC, Lemur); native app needed. C) Both screens share the same mix settings live (Ardour web UI, BandLab); only family where the phone is the same app; fits Q6 C. Finding: no official source showed one app that is both full mobile DAW and live remote at once.

8. [REVISED 2026-12-02 1:32 PM — ONE DEFAULT TAPE SOUND of our own creation; supersedes C (user picks) because of the plagiarism concern; see Crossroads Decisions] Default “stock” tape-formula character when Degrade Mode is off (and as the starting flavor when it is on). Findings in research-tape-degradation.md. No auto-pick: taste close call.
   A) Ampex 456 (+6) — the most-praised classic; warmer, saturates earlier; the name older engineers still use for rock-and-roll tape. No longer made.
   B) A later/current cleaner +6 or +9 tape — ATR Master Tape, RTM SM911, or GP9/SM900 — more headroom, less “gooey.”
   C) User-selectable formulas, like the UAD Studer A800 / ATR-102 models (250 / 456 / 900 / GP9), rather than locking one default.

9. [DECIDED 2026-12-02 1:19 PM — BOTH, depending on the reel; see Crossroads Decisions] Pitch-control range (research-tape-degradation.md). One knob for every tape size cannot follow both traditions unless the range itself is a user choice.
   A) Portastudio-style ±12%, as on Luis’s Yamaha MT-8X (SOS, February 1994).
   B) Professional wide varispeed, as on the Otari MTR-15 (official spec: ±50% from nominal).

10. [DECIDED 2026-12-02 6:01 PM: B] Plug-in crash safety (research-modern-daws.md). When a plug-in (VST) crashes, what should DAR1 do?
   A) Plug-ins run inside the main program — lightest on memory, the usual way (Bitwig itself calls its own approach "unusual among DAWs"), but one bad plug-in can stop all audio.
   B) Plug-ins run in their own safe box, separate from the tape engine, like Bitwig — a crash doesn't stop the tape, and you reload just that plug-in; uses more memory and is more work to build.
   Why it's a crossroads: in-process hosting is the common pattern (by Bitwig's own description), while Bitwig's sandboxing is the clearly safer but less widely adopted design. Under the Best-Possible Directive this goes to Luis instead of an auto-pick.

11. [DECIDED 2026-12-02 6:21 PM: B] UI polish app for the repo's required-download list (Grok Build setup): A) Figma, free, in the browser; B) Affinity Designer, free download; C) Adobe Illustrator, subscription. Once Luis picks, add a setup/requirements file to Jeanmors/santoyi-DAR1 that prompts him to download it.

12. [DECIDED 2026-12-03 6:55 PM — A (Neve 1073 style), see Crossroads Decisions] [ASKED 2026-12-03 6 PM run] Santoyi sound card INPUT / PREAMP stage character (lessons.md Lesson 2; Research Log 2026-12-03). Which preamp would you like to emulate or roll with? Reply A or B.
   A) Neve 1073 style — two stacked class-A transistor stages plus Marinair-spec input/output transformers; the classic "warm, thick" transformer sound (AMS Neve history; AudioTechnology).
   B) API 312 style — input transformer, one 2520 discrete op-amp, quad-filar output transformer; "fast, dynamic, a hint of low-level grit" (Sound On Sound measurements: 2nd harmonic at low levels, 3rd at high).
   Why it's a crossroads: both are among the most praised preamps ever made and use opposite topologies; no source opened today ranks one above the other on sound or fidelity, so no auto-pick.

### Crossroads Decisions (Luis's answers)
- Q12 (2026-12-03 6:55 PM, Luis by text: "A Neve"): Santoyi sound card INPUT/PREAMP stage = A) Neve 1073 style: warm and thick, stacked class-A stages with transformers.
- 2026-12-02 7:08 PM (Luis in chat: "Yes"): BRAND SPELLING CONFIRMED: "Santoyi" with an I at the end.
- 2026-12-02 6:21 PM (Luis in chat: "B"), Q11 UI polish app: B, AFFINITY (free Canva app, formerly Affinity Designer; https://www.affinity.studio/). Workflow: hand-draw, scan, then polish into vector in Affinity. Repo setup file repo-docs/SETUP.md (pushed to the repo as SETUP.md) prompts him to download it when opening the repo in Grok Build.
- 2026-12-02 6:01 PM (Luis in chat: "Stick to b then seems safer"), Q10 plug-in crash safety: B. Each plug-in runs in its own protected space, Bitwig-style, so a plug-in crash never stops the tape or audio. Luis asked what Bitwig does and picked B because it's safer.
- 2026-12-02 2:33 PM: CONFIRMED by Luis (final): the Products tab is removed. Menu: Home, DAR1, SF-1A, About; each product gets its own link.
- 2026-12-02 2:27 PM: Third homepage menu tab: **About** (not Vision). Menu: Home, Products, About.
- 2026-12-02 2:07 PM (Luis by voice), WEBSITE PLATFORM: santoyi.com will be built on SQUARESPACE. Start with the existing bones (like the minimal Llama Records Squarespace page), then add his own ideas little by little. (Note for the record: this touches auth checklist step 1, domain and hosting, and how the Auth.js login, trial download and online mix/edit backup attach to the site. Those are not yet reconciled.)
- 2026-12-02 2:05 PM (Luis by voice), BROWSER ROLE: browser recording is OUT as a feature. Instead, the browser gets a small view-only tab where the user can see in real time what they're working with and see the operating system. It is NOT a priority and NOT a full recording environment. The website's main job is being a product website where the user logs in. Phone keeps recording as a potential (2:04 PM). The desktop app stays the full DAW.
  - EXPANDED 2026-12-02 2:06 PM (Luis): WEBSITE VALUE. On the website, users can do what they do on the phone (MIX and EDIT), with everything saved as an OPTIONAL backup on the website (an option, never mandatory). The website should be crucial, so users find real value in it and don't just use it to download the project file.
- 2026-12-02 1:32 PM (Luis by voice), Q8 REVISED (supersedes the 1:20 PM C answer): (1) ONE default tape sound of our own creation replaces the user-pickable options; old manufacturer tape sounds are NOT offered as user choices, because of the plagiarism concern (1:21 PM), which this answers. (2) The only thing that varies is tape-head degradation over time. (3) The default gets built by cloning real tape-head blueprints, gathering the metadata and semantics of how real tape heads are constructed, then recreating our own slightly altered version. (4) UI principle: keep options minimal and don't give the user too many choices.
- 2026-12-02 1:20 PM (Luis by voice), Q8 default tape sound: C — LET THE USER PICK the default tape sound (not a fixed preset). Pairs with Q9 (1:19 PM): pitch range depends on the reel — small MT-8X-style ±12% or big pro-deck ±50%.
  - OPEN CONCERN (2026-12-02 1:21 PM, Luis by voice) attached to Q8: if the user can pick the default tape sound, is offering options that replicate old tape (or MPEG audio) sound characteristics from real manufacturers a form of transcribing/plagiarism? ADDRESSED 2026-12-02 1:32 PM by the one-default decision (Q8 revised).
- 2026-12-02 1:19 PM (Luis in chat: "Both depending on the reel"), Q9 pitch-control range: BOTH — range depends on the chosen reel/tape format (e.g., cassette/MT-8X-style ±12%, pro reel decks up to ±50%).
- 2026-12-02 12:45 PM (Luis in chat, replying to the real-time control card: "Definitely c"), Q7 real-time phone/desktop control: C — BOTH SCREENS SHARE THE SAME MIX SETTINGS LIVE (one shared copy of the mix settings; the phone runs the same app as the computer). Q6 two-device sync: C — recordings stay put, only mix settings sync (Luis had been leaning C; the Q7 C option he chose states it fits this rule). Save rule (Save keeps project in place; New DAR Set starts fresh) still stands.
- 2026-12-02 12:25 PM (Luis by voice), Q5 free trial: A — the ACCOUNT ITSELF IS THE TRIAL, capped at 4 channels forever; paying the $45 Polar key unlocks the rest. Reasoning: open source in spirit, a generous gesture, not exploiting users; may be lucrative but that is not the sole reason. Luis is building it for himself first and foremost — he intends to make his next album (classical music, jazz fusion, classical rock) on this DAW.
- 2026-12-02 12:23 PM (Luis by voice), Q6 sync/save behavior: SAVE RULE — clicking SAVE keeps the project exactly where it is; nothing moves or resets. Only clicking "NEW DAR SET" starts a fresh project. This replaces option A (version history) as Luis's chosen approach: the project stays put on save, and a New DAR Set is the only way to begin anew.
- 2026-12-02 12:13 PM (Luis by voice), Q4 phone export to Dropbox: B — connect Dropbox once during setup; the app stays logged in (with an option to stay logged in), so exports send automatically with no extra taps. The three-way mobile export choice (Dropbox, AudioShare, Google Drive) with the stay-logged-in option remains (UI item 12).
- 2026-12-02 (Luis by voice), Q3 login: B — AUTH.JS, self-hosted, assembled piece by piece. Luis likes B but needs guided step-by-step help as a non-developer. Build checklist in User Login + Payment System section.
- 2026-12-02 (Luis by voice), Q2 web multichannel workaround: BOTH, not either/or. Web version for simple recording + desktop app (option B: wrapped web version with its own low-latency audio engine) for serious multichannel work. See CORE ARCHITECTURE REQUIREMENT section.
- 2026-12-02 (Luis by voice), Q1 web multichannel: GO AFTER THE MULTICHANNEL WORKAROUND for the web DAW at santoyi.com/DAR1. Do NOT accept the one-stereo-device browser limit. Research continues on multichannel browser audio workarounds (e.g., WebUSB, WebHID, native-helper approaches) under the same rules: pick the most commonly praised option; only close calls come back as one aggressively followed-up daily question. Findings go to research-web-audio-interfaces.md.

## UI / FEATURES REQUIREMENTS (2026-12-02, Luis by voice)
- UI PRINCIPLE — MINIMAL OPTIONS (2026-12-02 1:32 PM, Luis): keep options minimal and don't give the user too many choices. Example: a single default tape sound with no tape-sound picker.
1. The downloadable DESKTOP APP is the main focus, for efficient recording. The WEBSITE's primary role is storing and managing the user's data.
2. Projects AUTO-SAVE to the cloud whenever Wi-Fi is available.
3. When Wi-Fi is off or not detected, the DAW shows a PERSISTENT INDICATOR. FINAL WORDING (2026-12-02): "Warning: data is saved on your computer. You are not logged into Wi-Fi. Do you want to log into your account and save this? Moving forward, everything you save can be on your website account at santoyi.com/DAR1." Keep it friendly and simple for older users, phrased the way operating systems phrase things. (Earlier draft: "Wi-Fi not detected. We cannot save this onto your Santoyi DAR 1 account. Your data may be lost until...")
4. FILE menu/tab with: Start new file; Open recent file; Export audio; Save to online account.
5. EXPORT AUDIO FORMAT research required: find the best-rated format considering bit depth and sample rates (44,100 Hz [Luis said "44,000"], 48,000 Hz, etc.); log the top pick per the research policy.
6. ZERO LATENCY is required on the desktop application.
7. Clicking "Save to online account" when not logged in opens a login box: "Log in to Santoyi DAR."
8. Phone/web is MIXING AND REVIEW ONLY; recording happens on the computer.
9. PHONE CAPABILITY (2026-12-02): users can mix their projects on their phone through the website (cloud copy) AND export audio from the phone.
10. RESEARCH: linking phone export to DROPBOX as an option — findings in research-export-formats.md §9. Close call (Saver vs server API) queued as crossroads Q4 — DECIDED 2026-12-02: B (connect once, stays logged in).
10b. PHONE EXPORT DESTINATIONS (2026-12-02, Luis): when mixing on a phone via the website or the mobile app, the user must be able to export the finished audio to AUDIOSHARE, DROPBOX, or GOOGLE DRIVE. (Alongside the File menu, item 4, and export format research, item 5.)
11. RESOLVED 2026-12-02 1:39 PM — REACT (React Native) — was: identify later: a software/OS concept taught by Luis's friend Juan that advocates for both mobile and browser usage; Luis couldn't recall the name. Possibly related to responsive design or progressive web apps (PWA); unconfirmed. Candidate terms posted to Luis 2026-12-02: responsive design, mobile-first, mobile web app, PWA, cross-platform. Phone mixing from the cloud copy = a responsive mobile web app (a PWA adds a home-screen icon).
   - ANSWER (2026-12-02 1:39 PM, Luis): "React!!!" Juan's open-source software is React (React Native for mobile; React for web/desktop).
   - CLARIFIED (2026-12-02 1:38 PM, Luis): it wasn't an idea. It was open-source software with both desktop and mobile readily available for coding. Name still unknown. Common names to check with Luis: Flutter, React Native, Ionic/Capacitor, Tauri, .NET MAUI, Kotlin Multiplatform.
12. EXPORT BEHAVIOR SPLIT BY PLATFORM (2026-12-02, Luis by voice; updated 12:12 PM): MOBILE (phone website or phone app) — clicking EXPORT AUDIO presents three destination choices: DROPBOX, AUDIOSHARE, or GOOGLE DRIVE. For whichever destination is picked, the user is also offered the option to STAY LOGGED IN to that service through the Santoyi DAR app, so future exports skip the login step. EXACT ON-SCREEN QUESTION (12:13 PM): "Would you like Santoyi DAR 1 to save your [service] login information?" where [service] = Dropbox, AudioShare, or Google Drive. YES: the app stays logged in and future exports send automatically. NO: the user must log in manually every time they export to that service. The same yes/no question appears for each of the three destinations. Goal: MAXIMUM USER CHOICE on the export screen. DESKTOP (desktop browser version AND downloadable desktop app) — Export saves directly to the user's Santoyi DAR website account; no Dropbox option needed on desktop. (Refines items 4, 9, 10, 10b and relates to crossroads Q4.)

12a. iOS DAW export research (findings only): see research-ios-daw-export.md
13. MOBILE EXPORT APPROACH — DECIDED (2026-12-02 12:15 PM, Luis by voice, approved based on iOS DAW research findings): On mobile, when the user taps EXPORT AUDIO and picks Dropbox, AudioShare, or Google Drive, the app hands the finished file to the phone's NATIVE SHARE MENU, where the user chooses the destination (reference points from research: Cubasis's AudioShare button; GarageBand/Logic exporting WAV files). The website can open the same Share menu but cannot push a file into Dropbox or Google Drive on its own unless that service is already connected (see item 12 / Q4 B). Finding noted: most iOS music apps work with plug-in (USB class-compliant) audio interfaces without a special driver. RESOLVES the open item 'AudioShare and Google Drive export research' as DECIDED.
14. SAVE DIALOG DESIGN — File menu (2026-12-02 12:28 PM, Luis by voice): when the user hits SAVE, two questions appear in sequence. FIRST: "Would you like to save these files on your computer, on your online account, or both?" — options A) computer only, B) online account only, C) both. SECOND (follows): "Would you like to update both of these files on your computer and online, or only online?" Luis wants help building this flow (guided). INTENT: the file saved on the login account is the SAME FILE open on the mobile, desktop app, and website versions. (Pairs with the Save rule: Save keeps the project in place; only New DAR Set starts fresh.)
15. FILE MENU STRUCTURE (2026-12-02 12:30 PM, Luis by voice): the File menu mirrors ABLETON LIVE's desktop File menu STRUCTURE, with every instance of the word "Live" replaced by "DAR One" — written D-A-R space One with the numeral: "DAR 1". Items named: "Save DAR 1 Set" (spoken "Save DAR One Set"), "Open New DAR 1 Set" (spoken "Open New DAR One Set"), "Open Recent". Example project name: "Charlie's Dreams". Carries forward UI item 14: Save opens the two-step flow — (1) computer, online account, or both? (2) update both or only online? — and the online file is the same file opened on mobile, desktop app, and website. (Relates to item 4 File menu and the Save rule / New DAR Set.)
16. REAL-TIME MULTI-DEVICE CONTROL + ONE FILE + EXPORT LIMITS (2026-12-02 12:32 PM, Luis by voice): (a) When logged into the SAME WI-FI, the phone app and desktop app CONTROL EACH OTHER like a video game — watch the computer screen and move mixing knobs from the phone; they MIRROR each other. (b) The SINGULAR PROJECT FILE (e.g. "Charlie's Dreams") is the same file whether created on phone, desktop, or website — start on one device, continue where you left off on another, save, pick up again. (c) EXPORT LIMITS: phone/mobile export capped at 24-bit (platform limit — NOT a demo; see 16a); desktop app export has NO 24-bit cap — up to the user. FLAG — RESEARCH FILED (findings only, 2026-12-02 12:39 PM): live same-Wi-Fi control goes beyond simple mix-settings sync; Luis leans toward C-style sync (recordings stay on each device, mix settings travel). Full findings in research-realtime-control.md (and 16c).
16a. CLARIFICATION (2026-12-02 12:33 PM, Luis by voice): the PHONE VERSION IS NOT A DEMO — it can be the user's FINAL version if they choose to work only on the app. The 24-bit phone export cap is a PLATFORM LIMIT, not a trial limitation (supersedes the 'demo edition' wording in item 16c). The $45 ONE-TIME UNLOCK gives full access to the APP, the WEBSITE, AND the DESKTOP APP.
16b. MULTI-DEVICE REFERENCE + VISION (2026-12-02 12:35 PM, Luis by voice): REFERENCE POINT = FOCUSRITE CONTROL app — controls audio interface inputs/outputs from the phone while the desktop handles the audio; phone as remote control surface. Santoyi DAR's MOBILE APP works the same way: it is ITSELF A FULL DAW AND A CONTROLLER for the desktop app SIMULTANEOUSLY. Whatever moves on the phone moves on the computer and vice versa — interchangeable, ONE WHOLE UNIT, an extension of each other. Luis's analogy: NINTENDO SWITCH / PLAYSTATION — dock it and see it on the TV (desktop), undock it and take it elsewhere (phone), same system throughout. Focusrite Control folded into the live phone-control research as a reference implementation to study.
16c. REAL-TIME MULTI-DEVICE CONTROL RESEARCH (findings only, 2026-12-02 12:39 PM): see research-realtime-control.md. Ableton Link officially syncs tempo/beat/phase, not mix knobs. Focusrite Control 2 (the named reference) pairs the phone on the same Wi-Fi to the running desktop app (QR code, multicast, same subnet); it mirrors that mixer and cannot control a Scarlett plugged only into the phone. Shipping DAWs usually split 'standalone mobile DAW' and 'live remote' into two apps (Logic Remote vs GarageBand iOS; Cubase iC Pro vs Cubasis; FL Studio Remote vs FL Studio Mobile). Three approaches, no pick: (A) first-party same-Wi-Fi remote app (Logic Remote, Focusrite Control 2, Studio One Remote, Avid Control, Cubase iC Pro, FL Studio Remote); (B) OSC over the local network (TouchOSC, Lemur); (C) shared mixer document over WebSocket/WebRTC (Ardour's official browser surface; Figma/Yjs-style same UI; BandLab as the same DAW on phone and computer via the cloud).
17. DAILY REMINDER (until done) — DESIGN A SANTOYI DAR 1 APP ICON (2026-12-02 12:33 PM, Luis): Luis referenced Ableton's icon style — a sort of square, oval-ish shape visible in the desktop dock/taskbar. Luis designs it himself (NO AI SLOP rule: no generated assets). In the daily reminder queue alongside the santoyi.com domain/email reminders. [ ] not done.
- Many iOS music apps bounce a stereo file (or a zip of stems), then hand it to the phone's Share sheet or the Files app; Dropbox, Google Drive, and AudioShare can appear there if those apps are installed, or as locations inside Files.
- Cubasis has a dedicated AudioShare button; its More button opens the system share sheet, which Steinberg's manual names as a path to Dropbox, Google Drive, AirDrop, or a folder.
- AUM writes its recordings straight into AudioShare's file space.
- GarageBand and Logic for iPad can export uncompressed WAV or AIFF (Logic also offers 16/24/32-bit float and M4A). Apple's SoundCloud path is Save to Files, then upload from the SoundCloud app. GarageBand *projects* (the editable song) cannot be saved to Dropbox or Google Drive because those services do not support GarageBand's project bundle.
- A phone website can open that same iOS share sheet through the Web Share API (Safari, HTTPS, after a tap), including WAV files; the site does not pick the destination — the user does.

## CORE ARCHITECTURE REQUIREMENT — ONE PRODUCT, TWO SURFACES (2026-12-02, Luis by voice)
- BOTH the web version and the downloadable desktop app must exist, as ONE product.
- WEBSITE (santoyi.com/DAR1): simple recording for users tolerant of slight delay (e.g., vocal and guitar overdubs); no download needed.
- DESKTOP APP (option B): the wrapped web version with its own low-latency audio engine; handles serious multichannel work such as all 18 inputs of the Focusrite Scarlett 18i8 3rd Gen.
- DUAL STORAGE (critical): all project data is stored in TWO places automatically: locally on the user's hard drive AND synced to the website/cloud. If a user loses their drive, everything is still accessible through the website, and vice versa.
- ONE CODE: the same authorization/license code logs the user into both surfaces.
- ANY-DEVICE MIXING (added 2026-12-02): users RECORD on a computer (web or desktop app), but the cloud-synced copy must also let them MIX and work on the project through the website on any device, including a phone. The phone is a mixing/review surface, NOT a recording surface; recording happens on the computer.
- SYNC OPTIONS RESEARCH (findings only, 2026-12-02): how the computer copy and the cloud copy stay in sync. Three approaches the research supports, no pick: (A) each save is a new version, with history (Splice Studio historically, BandLab revisions, Dropbox conflicted copies); (B) one device edits at a time (Dropbox file locking; Ableton's official one-computer-at-a-time cloud-folder rule); (C) recorded takes stay as they are and mixer settings sync separately (Avid track-by-track share; Git-style unchanged-audio skip). Full findings and sources in research-sync-options.md.
- Resolves crossroads Q2 as BOTH.
- SAVE BEHAVIOR (2026-12-02 12:23 PM, Luis): Save keeps the project exactly where it is — nothing moves or resets. Only "New DAR Set" starts a fresh project. Supersedes sync option A (version history).
- C-STYLE SYNC — LOCKED IN (2026-12-02 12:45 PM, Luis by voice): the project file (e.g. "Charlie's Dreams") is ONE SINGULAR FILE shared across phone, desktop app, and website — like a Nintendo Switch, same save data whether handheld or docked. RAW RECORDINGS stay on each device; ONLY MIX SETTINGS travel between them. If the user saves only on desktop without the app/online, sync does not apply. The two-step save dialog (UI item 14) STILL APPLIES on top of this.

## RESEARCH PHASE STATUTE OF LIMITATIONS + WEEKLY GITHUB DEPLOYMENTS — CORE PROJECT DIRECTIVE (2026-12-02)
- The bot decides for itself when it has gathered enough master electrical engineering knowledge and data from archival sources (TASCAM, Fostex, "TIAC" as Luis said it [TEAC], manuals, schematics, blueprints, service docs).
- Target: roughly ONE WEEK of deep, studious research. Dig deep, deep, deep. Meant to be the most ambitious project of its kind.
- After the bot determines it has reached that knowledge limit: push the operating system prototype to GitHub under the repo name "Santoyi DAR 1" every SUNDAY. (GitHub repo names can't contain spaces, so the slug is Santoyi-DAR-1.)
- Repo visibility: created PRIVATE by default until Luis says to make it public.

### Bot's self-defined research completion criteria (set 2026-12-02)
Research phase is complete only when ALL are true:
1. At least 7 days of daily research have run (no earlier than 2026-12-09).
2. Every core study topic has at least one lesson in lessons.md: tape head physics, bias and erase circuitry, preamp topology, tube stage design, transport mechanics, wow and flutter, tape saturation curves, signal chain from head to output; plus LA-2A / optical compression.
3. The research log has sources covering at least TASCAM, Fostex, TEAC, and two of Studer / Ampex / MCI / Otari, including at least one service manual or schematic-level source per manufacturer family.
4. A consolidated knowledge base, /workspace/santoyi-dar/knowledge-base.md, synthesizes the findings into one coherent signal-path and transport design reference for the IMMACULATE SOUND CARD goal (inspiration only, nothing copied).
When met, the daily run marks "RESEARCH PHASE COMPLETE (date)" here and tells Luis; Sunday GitHub pushes begin the following Sunday.

## Research Log — Inspiration Sources Only (not assets to reproduce)
_(Daily entries appended below, tagged by area: Core Philosophy / UI / Technical.)_


### 2026-12-02 — INSPIRATION SOURCE (daily run 1: bias/erase, transport and meter layout)
- [Technical] **Studer A800 service notes (Studer Revox technical documentation, Internet Archive text)** — https://archive.org/stream/Studer_A800_service_notes/Studer_A800_service_notes_djvu.txt — A microprocessor runs the transport, spooling motors, capstan servo and audio switching over bus systems, and tape-tension sensors protect the tape. A crystal master oscillator gives 240 kHz bias and 80 kHz erase. Bias is trimmed once per track, then set for all channels by one master control per speed, so changing tape brands is quick.
- [UI] **Studer A800 service notes: VU-meter panel and operator layout** (same source) — The electronics live under the deck so the large IEC-standard VU meters and all per-channel controls (SAFE/READY with green/red LEDs, INPUT/REPRO/SYNC, headphone jack) sit above the transport at eye level. Big transport buttons run in one row next to the locator and varispeed. "Auto input" flips a channel from sync to input when it goes into record.
- [Core Philosophy] **TEAC/TASCAM 80-8 Operation/Maintenance manual: introduction and design philosophy** — https://manuals.sterremuur.nl/Tapedecks/Tascam/TEAC%2080-8%20User%20Manual1.pdf — TEAC removed features the mixer already provides (mic inputs, headphone amps) so the recorder could focus on what only a recorder does, and spent the savings on quality. It also argues that professionalism comes from the people and results, not the track count or price. The theory-of-operation pages explain the shared 100 kHz bias/erase amplifier per track and the bias traps in plain language.
- [Technical] **Otari MX-5050 MKIV-2/BIII-2 manual: Audio Alignment (digital edition)** — https://otarimx5050.com/library/manuals/mkiv-2-biii-2-manual/audio-alignment/ — Service-level alignment order: playback first (reference tapes at 185/250/320 nWb/m), then record bias, level and EQ, then Sel-Rep (sync) level. Bias is set by peaking a 10 kHz tone and backing off a tape-specific overbias amount. The peak LED is factory-set near 3% THD.

### 2026-12-03 — INSPIRATION SOURCE (daily run 2: Fostex E-16 transport and alignment, Albini's tape room, Neve 1073 and API 312 preamp lineage)
- [Technical] **Fostex E-16/E-8 Recorder/Reproducer Owner's Manual (World Radio History archive)** — https://www.worldradiohistory.com/Archive-Catalogs/Fostex/Fostex%20E8%20E16%20Owner%20Manual.pdf — Luis's own machine runs 16 tracks on 1/2-inch tape at a single speed (15 ips) with only two heads (erase and a combined record/play head), IEC equalization, 0 dB = 320 nWb/m, built-in Dolby C, ±15% pitch and -10 dBV unbalanced I/O. The maintenance chapter gives the same order the pro decks use: clean, demagnetize every 8 hours, align playback from a reference tape first (REP CAL, REP EQ), then record level, record EQ and bias, then erase level. It warns that EQ and Dolby are only correctly aligned at the centred pitch setting.
- [UI] **Fostex E-16 Owner's Manual: transport and record-status logic** (same source) — Track arming is a row of 16 RECORD TRACK buttons with LEDs that blink when ready and stay lit when recording; the main RECORD LED turns green in record-ready and red once a track is actually recording. Meters and outputs switch from tape to input automatically only for armed tracks, with one INPUT MONITOR switch to force all channels to input. LOCATE 0 / LOCATE 1, AUTO PLAY and AUTO RTN (loop between two memories) are dedicated buttons.
- [Core Philosophy] **"Steve Albini: On Tape" (AudioTechnology, Mark Davie, 11 April 2018)** — https://www.audiotechnology.com/features/steve-albini-on-tape — Albini values Ampex ATR-102/104 half-inch machines for being simple, very stable (azimuth and amplifier drift) and keeping full bass at 30 ips, which is why he standardised on that speed. His studio was built for engineering recordings rather than "artisan-crafting" them, down to self-isolating adobe walls.
- [Technical/UI] **Electrical Audio — Recorders page** — https://www.electricalaudio.com/recorders — The studio runs three Studer A820 2-inch machines (24- and 16-track headblocks, Dolby SR/A), which it calls "the high watermark of analog multitrack recorders": computer-aided alignment that stores two calibration sets per speed, bar-graph meters chosen to show transients, and a gentle transport. Its Ampex ATR-102s (Flux Magnetics heads) are described as flat from 20 Hz to 30 kHz at 30 ips, and every machine is calibrated before each session.
- [Technical] **AMS Neve — "The History of the 1073" and "About Marinair"** — https://www.ams-neve.com/consoles/history-of-1073/ and https://www.ams-neve.com/about-marinair/ — The 1073 first appeared in the 1970 Wessex A88 console: two class-A transistor gain stages bring the mic up to about -15 dBu, then a transformer-coupled output amp reaches line level. The transformers (LO1166 output by Rupert Neve; 10468 mic and 31267 line inputs developed with Marinair in 1967–68) were there for isolation and gain staging; Neve says the musical saturation they add was never intended.
- [Technical] **Sound On Sound — API 312 review (Hugh Robjohns, Nov 2020)** — https://www.soundonsound.com/reviews/api-312 — Saul Walker's 312 is three parts: an input transformer (~1:7), one 2520 discrete op-amp (nine transistors) as the variable gain stage, and a quad-filar 2503 output transformer. Measured: EIN -127.5 dB, 0.03% THD+N, -3 dB at 35 kHz; second harmonic dominates at low levels and third at high levels.

## GitHub Push Log
- 2026-12-02 2:10 PM: Pushed SANTOYI-DAR-NOTES-2026-12-02.md (band name entry removed) to a first repo that had a misspelled name; it is being removed.
- 2026-12-02 2:11 PM: Canonical repo is santoyi-DAR1 (private): https://github.com/Jeanmors/santoyi-DAR1. Pushed SANTOYI-DAR-NOTES-2026-12-02.md, commit df0f1ec, 'Santoyi DAR notes 2026-12-02 — full session compile'.
- 2026-12-02 2:15 PM: The misspelled old repo was DELETED from GitHub at Luis's request. santoyi-DAR1 is the only Santoyi DAR repo, and the notes file in it is intact (6,280 bytes, blob 8c3d5fd).
- 2026-12-02 2:17 PM: STYLE REFERENCE LOOKUP: the ProCo RAT is a distortion pedal from Pro Co Sound (Kalamazoo, Michigan), first produced in 1979. Its look is black painted metal with white silk-screened lettering. The first 'Big Box' run (1979-81) used a wrap-around enclosure; the 1984 small box had a white block logo and the 1986 'Black Face' thin white lines. The RAT 2 (1988 on) uses a glow-in-the-dark overlay. Sources: ratdistortion.com/topic/about, JHS Pedals RAT history, Wikipedia.
- 2026-12-02 4:04 PM PT: Notes save — notes.md, research files, repo-docs, and prototype source (CMake, README, tests). Commit 0c25838, https://github.com/Jeanmors/santoyi-DAR1 (https://github.com/Jeanmors/santoyi-DAR1/commit/0c258386bf759f29fdff355f1f89b8086a61f710).
- 2026-12-02 5:32 PM PT: Notes save — notes.md and research-reddit-tape-daws.md. Commit b336529, https://github.com/Jeanmors/santoyi-DAR1 (https://github.com/Jeanmors/santoyi-DAR1/commit/b3365292fcfcc2417178a7cde1a6ad3759e8f9eb).
- 2026-12-02 5:57 PM PT: Daily research run 1 — notes.md, lessons.md, knowledge-base.md, research-modern-daws.md. Commit 3e93e89, https://github.com/Jeanmors/santoyi-DAR1 (https://github.com/Jeanmors/santoyi-DAR1/commit/3e93e8940750b831da81d36d1de2ead834ebc959).
- 2026-12-02 6:20 PM PT: commit bd39586 (notes: UI design workflow, trends, Q10), https://github.com/Jeanmors/santoyi-DAR1/commit/bd39586a9845462519cf8eb9a8fae437482761e9
- 2026-12-02 6:22 PM PT: commit 69c080b (SETUP.md: Affinity required app, design workflow, build languages; notes), https://github.com/Jeanmors/santoyi-DAR1/commit/69c080b2e880afe991bd972731bff279d3b245dc
- 2026-12-02 6:25 PM PT: commit deda3c8 (languages confirmed: TypeScript, JavaScript, HTML), https://github.com/Jeanmors/santoyi-DAR1/commit/deda3c8d72d21d3afd80217f1eec32c937bc08b5
- 2026-12-02 7:11 PM PT: commit b78193a (pitch control knob in addition to horizontal bar), https://github.com/Jeanmors/santoyi-DAR1/commit/b78193a33fb4e44d1f0a2a27cca42cc65e59918b
- 2026-12-02 7:32 PM PT: commit 2f237a1 (lo-fi warp comes from tape degradation, no warp knob), https://github.com/Jeanmors/santoyi-DAR1/commit/2f237a1e7ce008d260313c0a5e2a36c6aa7f0dbe
- 2026-12-02 7:33 PM PT: commit a58c03b (warp label cheesy; warp as natural tape degradation), https://github.com/Jeanmors/santoyi-DAR1/commit/a58c03bc7c32b3b78646d6c962eb2b9079256358
- 2026-12-02 7:34 PM PT: commit 39e1b42 (pixel menu font; text uses fonts, graphics hand-drawn), https://github.com/Jeanmors/santoyi-DAR1/commit/39e1b420a8aaf33e5636959055723c61f5aae19f
- 2026-12-02 7:35 PM PT: commit 2341460 (warp driven by low mixer gain; sustainable degradation; info tab), https://github.com/Jeanmors/santoyi-DAR1/commit/2341460b55b25718ce8598498e3e390421be2a95
- 2026-12-02 7:35 PM PT: commit beab543 (open feedback: lo-fi warp feels on the nose), https://github.com/Jeanmors/santoyi-DAR1/commit/beab543f78968beb97dfed6047fc1ab47b8d0ce9
- 2026-12-02 7:37 PM PT: commit 97826fe (degradation mode redesign replaces lo-fi warp knob), https://github.com/Jeanmors/santoyi-DAR1/commit/97826fe29ceac73aee81d1fbf692b7c763b848ae
- 2026-12-02 7:40 PM PT: commit ca8c876 (hiss natural only at very low gain), https://github.com/Jeanmors/santoyi-DAR1/commit/ca8c876b2d7a81ab0661799beed814a168d6ef7e
- 2026-12-02 7:41 PM PT: commit a73d552 (hiss from interface or DAW gain staging, not modeled tape), https://github.com/Jeanmors/santoyi-DAR1/commit/a73d552c06dfef329ae90cbb457ab1b701058f95
- 2026-12-02 7:42 PM PT: commit 4e5f79e (no fabricated hiss; complexity stays), https://github.com/Jeanmors/santoyi-DAR1/commit/4e5f79e6aad6b57cde314f51dd6a6e163f3a9db4
- 2026-12-02 8:02 PM PT: commit 75c5d6b (drawing lists, tape formats reference, notes), https://github.com/Jeanmors/santoyi-DAR1/commit/75c5d6b978db56dd854e61297c81e7a8c2ace8da
- 2026-12-02 8:02 PM PT: commit 017a12b (font sample renderer script; PNGs not pushed, text-only push tool), https://github.com/Jeanmors/santoyi-DAR1/commit/017a12b46127c2597b92c1c2e61a9c204fd6862d
- 2026-12-02 8:40 PM PT: commit d6fc9dd (notes.md and repo-docs/SETUP.md), https://github.com/Jeanmors/santoyi-DAR1/commit/d6fc9ddc514beb4f41ccb1ab2fcfcecd955f8873
- 2026-12-02 9:20 PM PT: commit 08e88c2 (push-log sync for d6fc9dd daily notes save), https://github.com/Jeanmors/santoyi-DAR1/commit/08e88c2bcc79c961c4e4bf681429219a1d6bc09d
- 2026-12-03 9:38 AM PT: commit 6904a3b (restored full notes.md from 7edd0b5 + Analog Research Log section), https://github.com/Jeanmors/santoyi-DAR1/commit/6904a3be9366ccf35e3e93e7abf38757db8648fa
- 2026-12-03 10:17 AM PT: commit a4d2f44 (notes.md, research-hand-coding.md, research-anti-ai-devs.md, research-ableton-ai.md), https://github.com/Jeanmors/santoyi-DAR1/commit/a4d2f445939c38556950e86dc0cde3f28c2caa2a
- 2026-12-03 10:17 AM PT: commit 05e2f82 (research-ableton-toolchain.md, research-ai-coding-surveys.md, research-ai-ethics.md, research-reddit-reception.md), https://github.com/Jeanmors/santoyi-DAR1/commit/05e2f8227baf14e05337460ddba88669e0bf1299
- 2026-12-03 10:17 AM PT: commit 5ad634a (research-indie-daws.md), https://github.com/Jeanmors/santoyi-DAR1/commit/5ad634ad402749babfdb4e2594807fbb539bce99
- 2026-12-03 6:19 PM PT: daily research run 2 push NOT completed — the GitHub push approval card expired unanswered, so nothing was pushed. Pending files: notes.md, lessons.md, knowledge-base.md, research-modern-daws.md, research-ui-design.md (repo https://github.com/Jeanmors/santoyi-DAR1).
- 2026-12-03 6:56 PM PT: commit 62219c8 (notes.md, lessons.md, knowledge-base.md, research-modern-daws.md; Q12 Neve 1073 decision + research run 2), https://github.com/Jeanmors/santoyi-DAR1/commit/62219c8d3e36ea1d0f9ab9ee0b80b3fd2163c0ee
- 2026-12-03 6:57 PM PT: commit 68bff8b (research-ui-design.md), https://github.com/Jeanmors/santoyi-DAR1/commit/68bff8b24ac90ae8be65b07f220b9bd41873ccbb
- 2026-12-03 7:29 PM PT: commit 04ccade (notes.md, research-modern-daws.md, research-ui-design.md), https://github.com/Jeanmors/santoyi-DAR1 (https://github.com/Jeanmors/santoyi-DAR1/commit/04ccadee73e4fca2f192e93afd7be6e5e616f5dc)
- 2026-12-03 8:07 PM PT: commit 4eac7a8 (push-log sync for 62219c8, 68bff8b, and 04ccade), https://github.com/Jeanmors/santoyi-DAR1/commit/4eac7a858d74a83c85123d08940484b939bf53b0
- 2026-12-03 9:24 PM PT: commit 2afd403 (push-log sync for 4eac7a8), https://github.com/Jeanmors/santoyi-DAR1/commit/2afd403bf09de558bdf3690153f046fc75a266bb
- 2026-12-03 10:46 PM PT: commit 1cce731 (push-log sync for 2afd403), https://github.com/Jeanmors/santoyi-DAR1/commit/1cce7317673414d88d46198bdecfef3511bd2ee8
- 2026-12-03 11:55 PM PT: commit d1d4fe4 (push-log sync for 1cce731), https://github.com/Jeanmors/santoyi-DAR1/commit/d1d4fe48996d42ea11d0fe560af0b24023d6ce12

- 2026-12-03 9:24 PM PT: daily notes save NOT completed — the GitHub push approval card expired unanswered, so nothing was pushed. Pending: notes.md push-log sync for 4eac7a8 (repo https://github.com/Jeanmors/santoyi-DAR1).
- 2026-12-03 11:55 PM PT: daily notes save NOT completed — the GitHub push approval card expired unanswered, so nothing was pushed. Pending: notes.md (repo https://github.com/Jeanmors/santoyi-DAR1).
## Analog Research Log
_Dated 2026-12-03. Inspiration sources only. Nothing plagiarized or copied from manuals, schematics, or blueprints. All observations synthesized in original wording from public archival descriptions, period reviews, and manufacturer design statements. No copyrighted material reproduced._

### Focus
How analog multitrack recording equipment (primarily TASCAM/TEAC Portastudio series and Fostex Multitrackers) was designed: philosophy of self-contained portable studios, control layout ergonomics, labeling conventions, and methods by which the hardware made its function self-evident to the operator.

### Design Philosophy (inspiration)
- Both lines treated multitrack as the natural medium for conceiving and realizing music, equivalent to a musician’s primary creative tool rather than a studio luxury. Units were engineered as complete, portable workstations that removed the need for external patching and separate mixer/recorder pairs.
- Priority on accessibility for non-studio-trained musicians and engineers: reduce the number of discrete steps required for common operations (overdub, bounce, punch, mixdown) by integrating signal paths and providing dedicated status controls.
- Serviceability was considered: boards and adjustment points laid out for technician access, with functions clearly identified so calibration and repair did not require reverse-engineering.
- Cost-effectiveness achieved through narrow-gauge formats, integrated noise reduction, and rationalized electronics, while still targeting usable sonic performance for project and home use.

### Control Layout Observations (inspiration)
- Vertical channel strips dominate: each input path stacks controls in consistent order (input select / trim near the top or bottom, then fader, pan/assign, EQ, sends, monitor). This creates a readable “flow” from source to destination.
- Mixer and transport sections are spatially adjacent yet visually distinct, so the operator can see both the signal path and the tape motion without shifting attention far.
- Transport controls are large, recessed, or soft-touch to reduce accidental activation; frequently used functions (record-ready, zero-return, pitch) sit near the cassette or reel area.
- On higher-track machines (e.g., Fostex 16-track), metering, record-status, and monitoring form matched horizontal strips so a glance confirms which tracks are armed, what level is present, and what is being heard.
- Front-panel input jacks on some models keep connections visible and changeable without reaching behind the unit.

### Labeling Conventions and Function Communication (inspiration)
- Status is shown by both labels and lights: record-function switches typically carry LEDs that flash in ready state and stay solid during record; meters switch between input, tape, or mix views via a single labeled selector.
- Color coding appears (reds for record-related, distinct knob colors for EQ bands or sends) to allow rapid identification once the operator has learned the layout.
- Labels favor functional abbreviations that match common studio vocabulary (REC, PLAY, REW, FF, PAN, EQ, AUX, MON, INPUT/TAPE, SAFE/READY) rather than brand-specific jargon.
- Separate monitor/cue paths are labeled distinctly from the main mix path so the operator always knows whether headphones hear the signal going to tape or the off-tape playback.
- Real-time counters (minutes/seconds) and return-to-zero functions replace arbitrary index numbers, making location self-explanatory.
- Manuals (from period reviews) were noted for clear, non-condescending explanations that reinforced the panel’s own logic rather than requiring constant reference.

### Sources of Inspiration (public descriptions and reviews only)
- Period magazine reviews of Fostex 250, X-15, 160, B-16, E16 and TASCAM 244, 388, 246, 464 (Electronics & Music Maker, Home & Studio Recording, Sound on Sound, Recording Musician).
- Manufacturer marketing statements on Fostex Personal Multitrack range and TASCAM Portastudio concept.
- Archival service-manual indices and parts lists indicating board organization and labeled adjustment points (no diagrams or text reproduced).
- Contemporary summaries of signal-flow architecture on integrated cassette and reel multitracks.

_End of 2026-12-03 Analog Research Log entry. Research continues daily; this is inspiration only._
