# FINDINGS ONLY — no recommendations

**Date:** 2026-12-03 (America/Los_Angeles)  
**Subject:** Whether Ableton (maker of Live, Push, and Note) uses AI or machine learning in its products or development process.  
**Scope:** Official Ableton statements, blogs, manuals, help articles, release notes, job listings, partnerships, and public commentary from Ableton staff. Lookup only. This file contains no product advice.

Sources were opened this turn. Every claim below is tied to a URL. Where nothing was found, that is stated plainly. Third-party pages are labeled as such and are used only when they quote or reproduce a public statement, or when an official page is no longer online.

---

## 1. Short answer

Ableton already ships machine-learning features inside Live, and it has said it is exploring more. The two product features that official Ableton pages, or an Ableton engineering manager on the record, tie to ML or deep learning are:

1. **Sound Similarity Search / Similar Sample Swapping** in Live 12’s browser.
2. **Stem Separation** in Live 12.3 Suite and Push 3 Standalone, powered by algorithms from Music AI (the company behind Moises), running a local deep-learning model.

Ableton has also: published a 2023 two-part blog on AI and music-making (industry survey and ethics, not a product announcement); listed an external AI consultant on its corporate page; posted a Senior Machine Learning Research Engineer opening in January 2026; and, in June 2026, told users that the experimental Extensions SDK works well with AI coding assistants.

What was **not** found in official sources opened this turn:

- A statement that Ableton trains generative-music models, or trains models on users’ audio, Sets, or creative work.
- A public inventory of the training data used for Sound Similarity or for the Music AI stem-separation models.
- A statement that Ableton’s own engineers use, or are forbidden from using, AI coding tools (Copilot, ChatGPT, etc.) when writing Live.
- Official language calling Live 12’s built-in MIDI Tools (Rhythm, Seed, Shape, Stacks, Euclidean, and so on) machine learning or AI.
- Official AI/ML features in Note or Move.
- Comments about AI in CEO Gerhard Behles’s September 2026 MusicTech interview, or a 2024–2026 Ableton Loop talk on AI from Ableton staff.

---

## 2. Stem Separation (Live 12.3 Suite and Push 3 Standalone)

Ableton announced the Live 12.3 public beta on September 2, 2025. The post says Live 12 Suite and Push 3 Standalone can split vocals, bass, drums, and other sounds from any audio clip, and states:

> “Powered by algorithms from Music AI, creators of Moises, Stem Separation opens up a ton of new options for sampling, reworking and inspiring ideas.”

Source: [Ableton, “Live 12.3 is coming – with Stem Separation and more”](https://www.ableton.com/en/blog/live-12-3-is-coming/) (posted September 2, 2025). The same Music AI / Moises credit appears in the official YouTube description for [“Coming in Live 12.3 – Stem Separation”](https://www.youtube.com/watch?v=uSahY-HGKt4).

Live 12.3 was released as a free update on November 25, 2025. The launch post describes Stem Separation in Live 12 Suite but does not repeat the Music AI credit in the body text opened this turn: [Ableton, “Live 12.3 is here – see what’s new”](https://www.ableton.com/en/blog/live-12-3-is-here/) (posted November 25, 2025).

The Live 12 manual describes the method as a local deep-learning model:

> “In Live, this process uses a deep learning model specifically trained for source separation, which has been optimized for local use. This means you can extract stems directly within Live without being connected to the internet or needing to install any other external tools.”

It splits mono or stereo audio into four stems: Vocals, Drums, Bass, and Others. There are High Speed (single pass) and High Quality (separate passes for Vocals, Drums, and Bass; Others is the remainder) modes. On Apple-silicon Macs the process can use the GPU; on Intel Macs and Windows it uses the CPU.

Source: [Ableton Reference Manual, “22. Stem Separation”](https://www.ableton.com/en/manual/stem-separation/).

Ableton’s help FAQ is explicit that the feature “uses machine learning.” It is available in **Live 12 Suite starting with 12.3**, and “is not available in Live Standard, Intro, or Lite.” On Apple-silicon Macs, “Stem Separation models increase the installed size of the Live by ~2GB.” Push 3 Standalone supports High Speed mode only. The FAQ also says results can suffer “if the source differs significantly from any of the separation models used to train the software,” which acknowledges that models were trained, but it does **not** say on what audio, or by whom (Ableton vs. Music AI). As of Live 12.4, users can separate a time selection in Arrangement View and merge selected stems to a single track.

Source: [Ableton Help, “Stem Separation in Ableton Live FAQ”](https://help.ableton.com/hc/en-us/articles/23730994755996-Stem-Separation-in-Ableton-Live-FAQ).

---

## 3. Sound Similarity Search (Live 12)

Live 12, previewed on November 14, 2023, listed Sound Similarity Search among the new features: [Ableton, “What’s coming in Live 12”](https://www.ableton.com/en/blog/whats-coming-in-live-12/).

The manual describes Sound Similarity recognition used in two features: Similarity Search and Similar Sample Swapping. It compares a reference file to items in the Core Library and User Library, works with samples up to 60 seconds, instrument presets, and drum presets, and can swap similar samples in Drum Rack, Simpler, or Drum Sampler. Analysis of new user audio runs in the background; Core Library content is pre-analyzed.

Source: [Ableton Reference Manual, “3.4 Sound Similarity”](https://www.ableton.com/en/live-manual/12/live-concepts/).

The official FAQ explains the scoring (“spectral and temporal characteristics, timbre, pitch and other attributes”), that the first two seconds of a sample are analyzed, that sounds longer than 60 seconds are skipped, and that analysis can be turned off under Settings → File & Folder → Sound Content Analysis. **This FAQ does not use the words “machine learning,” “neural network,” or “deep learning.”**

Source: [Ableton Help, “Sound Similarity Search FAQ”](https://help.ableton.com/hc/en-us/articles/11386675465628-Sound-Similarity-Search-FAQ).

The public statement that the feature uses a trained neural net comes from Tobi Hahn, then described on the show as Ableton’s engineering manager / tech principal for Live, on Software Engineering Daily, January 22, 2025:

> “So, if my understanding is correct, we train a custom machine learning model there, and we have a neural net that we used to do the similarity search on those different sounds to cluster them and say, ‘Okay, this is the closest sound based on the analysis that we have here.’”

Sources: [Software Engineering Daily episode page](https://softwareengineeringdaily.com/podcasts/ableton-live-with-tobias-hahn/) and the [published transcript](https://softwareengineeringdaily.com/wp-content/uploads/2025/01/SED1796-Ableton.txt).

Henrik Hahn, a former Ableton engineering manager (per his public LinkedIn, February 2021–October 2024), writes that he “played a pivotal role in the research & development of Ableton’s first Deep Learning-based feature: a search algorithm based on sound similarity.” That is a former employee’s profile wording, not an Ableton blog post.

Source: [Henrik Hahn LinkedIn profile](https://www.linkedin.com/in/dr-henrik-hahn).

---

## 4. MIDI Tools, Splice, Magenta Studio, Note, Move, and Extensions

**Live 12 MIDI Tools.** Official docs describe Transform and Generate panels in Clip View (native tools plus Max for Live tools such as Euclidean). Generators “add new notes to the clip loop or time selection.” The word “generative” here means note generation, not generative AI. The manual and FAQ opened this turn do **not** mention machine learning, neural nets, or AI.

Sources: [Ableton Reference Manual, “11. MIDI Tools”](https://www.ableton.com/en/manual/midi-tools/); [Ableton Help, “MIDI Tools and Device Updates in Live 12 FAQ”](https://help.ableton.com/hc/en-us/articles/11535349458588-MIDI-Tools-and-Device-Updates-in-Live-12-FAQ).

Live 12.3 also added the Pack “Generators by Iftah” (Sting and Patterns). Ableton describes these as MIDI Tools, not as ML models: [Live 12.3 announcement](https://www.ableton.com/en/blog/live-12-3-is-coming/).

**Splice integration (Live 12.3).** Ableton added Splice’s library inside Live’s Browser, including “Search with Sound.” The announcement attributes the match to Splice (“Splice will find samples that fit the rhythms and harmonies of your track”), not to an Ableton model. Source: [Live 12.3 announcement](https://www.ableton.com/en/blog/live-12-3-is-coming/).

**Magenta Studio (2019, third-party).** On July 2, 2019, Ableton’s blog published “Magenta Studio: Free AI tools for Ableton Live,” about Google Magenta’s open-source Max for Live / standalone MIDI tools (Generate, Continue, Interpolate, Groove, Drumify). These require Live 10.1 and Max for Live. They are Google Magenta research tools that run in Live, not built-in Live features. The same post says Magenta Studio first appeared at Ableton’s Loop conference in Los Angeles, in a talk titled “The Computer as Collaborator,” with Jesse Engel and Adam Roberts from the Google Brain research team.

Source: [Ableton, “Magenta Studio: Free AI tools for Ableton Live”](https://www.ableton.com/en/blog/magenta-studio-free-ai-tools-ableton-live/) (posted July 2, 2019).

**Note and Move.** The Live 12.3 announcement covers Note 1.5 (full Drift parameters as an in-app purchase) and Move 1.6 (sliced-loop presets, reverse, set upload). No AI or machine-learning features are named for Note or Move in that post or in the official [Note](https://www.ableton.com/en/release-notes/note/) and [Move](https://www.ableton.com/en/release-notes/move-1/) release-notes hubs as summarized from search this turn. Nothing was found that adds stem separation to Note or Move.

**Extensions SDK (user-facing AI coding, June 2026).** Ableton’s June 2, 2026 blog and FAQ for the experimental Extensions SDK (JavaScript/Node tools in Live 12 Suite beta 12.4.5+) say:

> “The SDK is built on standard web technologies that AI coding assistants handle well. If you can clearly describe your idea for an Extension, you may be able to build a working Extension with AI assistance, without any coding experience.”

This is guidance for **users and third-party developers** building add-ons, not a statement about Ableton’s internal engineering practice.

Sources: [Ableton, “Introducing Extensions SDK”](https://www.ableton.com/en/blog/introducing-extensions-sdk/) (June 2, 2026); [Ableton Help, “Ableton Extensions FAQ”](https://help.ableton.com/hc/en-us/articles/27303428331420-Ableton-Extensions-FAQ); [Extensions SDK product page](https://www.ableton.com/en/live/extensions/).

---

## 5. Official writing on generative AI and training data

On May 30 and June 6, 2023, Ableton published a two-part blog by Angus Finlayson, “AI and Music-Making.” Part 1 surveys terms (AI, machine learning, deep learning), stem separation, MIDI generation, Magenta Studio, and the then-absence of a “ChatGPT for music.” Part 2 covers voice deepfakes and the ethics of training data. On training, the article discusses industry practice generally (for example Stable Diffusion and LAION-5B) and states:

> “Generating media from a deep learning model trained on non-consenting artists’ work isn’t so different from sampling their work without permission. In both cases, the original creators can’t give consent and don’t get paid.”

These posts do **not** say that Ableton itself trains generative models, or that Ableton has trained models on artists’ or users’ work. They are a company blog survey of the field, not a product or data-policy announcement.

Sources: [Part 1, “The State of Play”](https://www.ableton.com/en/blog/ai-and-music-making-the-state-of-play/) (May 30, 2023); [Part 2, “Tomorrow is the Question”](https://www.ableton.com/en/blog/ai-and-music-making-part-two-tomorrow-is-the-question/) (June 6, 2023). A year-end 2023 recap linked the series: [“Robots, Rhythms and Creative Reinvention”](https://www.ableton.com/en/blog/robots-rhythms-and-creative-reinvention-eight-features-and-videos-from-2023/).

**Usage data and user audio.** Ableton’s Usage Data help page states: “Live never collects your audio, your Sets’ contents, or your creative work.” Default and optional usage data are technical and feature-use information. Source: [Ableton Help, “Usage Data”](https://help.ableton.com/hc/en-us/articles/209069529-Usage-Data).

The Live manual’s claim that stem separation is optimized for local use and works without an internet connection is consistent with audio not being uploaded for that feature. That still leaves unanswered what data the models were originally trained on.

**Privacy Policy (updated May 2026).** A search of the full policy text opened this turn found no clause about training machine-learning models on user audio or Live Sets. The only “artificial intelligence” sentence is in section 8, about visitors to Ableton’s social media pages:

> “Depending on the social media service usage data may also be analyzed to improve our social media presence. Artificial intelligence may be used for this purpose in accordance with applicable law.”

Source: [Ableton Privacy Policy](https://www.ableton.com/en/privacy/) (updated May 2026).

**Not found:** an official Ableton page that names the training corpus for Sound Similarity or for the Music AI stem-separation models, or that says Ableton does or does not train on licensed catalogs, public datasets, or customer music.

---

## 6. Jobs, an ML team, and an AI consultant

**Official jobs page on 2026-12-03.** [ableton.com/en/jobs](https://www.ableton.com/en/jobs/) listed only one opening this turn: a part-time German legal traineeship (Referendar:in) in Commerce. No machine-learning, AI-engineer, or “AI coding tools” role was listed.

**January 2026 opening (no longer on the jobs page).** On January 13, 2026, Ableton’s official LinkedIn account posted:

> “We are looking for a Senior Machine Learning Research Engineer (d/f/m) to help design, build, and scale ML features into Live and other parts of the Ableton ecosystem. Are you someone who’s excited by music technology, comfortable navigating ambiguity, and eager to define the future of ML in the creative space?”

Source: [Ableton LinkedIn post, January 13, 2026](https://www.linkedin.com/posts/ableton_machinelearning-ml-activity-7416822396923535360-kL6H). The in-post apply link is a LinkedIn short URL (`https://lnkd.in/d8KmJYMJ`). A reported DoorsOpen job URL (`https://www.doorsopen.co/job/14985/senior-machine-learning-research-engineer-d-f-m/`) returned HTTP 404 when fetched on 2026-12-03.

A third-party German job board reproduced a longer description dated January 27, 2026. That copy is **not** currently hosted on ableton.com. It says Ableton “is expanding its machine learning capabilities,” that the hire would “join a focused ML team,” and lists responsibilities including designing, training, evaluating, and optimizing ML models; leading ML research; guiding “data collection, curation and ongoing dataset maintenance”; and building infrastructure for model development, with models that are “fast, reliable, and usable by musicians on real-world machines.” Required background includes deep learning, PyTorch, data curation, and ML Ops. Locations named: Germany, Netherlands, Spain, UK, or the US (CA, IL, NY, TX, GA, PA, CO, UT). Source: [startupsucht.com job reproduction](https://startupsucht.com/startup-job/startup-job-ableton-berlin-senior-machine-learning-research-engineer). Treat this fuller JD as a third-party reproduction unless an official Ableton page is recovered.

**AI consultant.** Ableton’s Corporate Information page lists, under External Consultants: “AI Consultant: Thomas Walther (LinkedIn)” and an Impact Consultant. Source: [Ableton Corporate Information](https://www.ableton.com/en/corporate-information/).

Walther’s own site says he is a startup entrepreneur and AI researcher, founder of Tape It, previously founder of Sonalytic (acquired by Spotify), and that he is “advising leadership in startups and established music tech companies like Ableton on music AI,” including “teaching technical foundations of generative AI methods, evaluating team structure and research roadmaps, as well as explaining strategic and legal implications of generative AI in the music industry.” Source: [thomas-walther.com](https://thomas-walther.com/).

**Internal use of AI coding tools.** Apart from the user-facing Extensions SDK language above, no official Ableton job post, blog, or staff interview opened this turn said that Ableton developers use or are banned from using Copilot, ChatGPT, or similar tools to write Live or other products.

---

## 7. Public commentary from Ableton staff

**Tobi Hahn (engineering manager / tech principal for Live), Software Engineering Daily, January 22, 2025.** After describing Sound Similarity as a custom neural net, he was asked about generative AI for music. He said:

> “I mean, we’re obviously exploring what it means for music making, but it’s also a bit of a sensitive topic because a lot of artists, I think rightfully have the impression that their art is used often without them being compensated for it. So, there is something to navigate what is ethical to do here and what possibilities do we have. Also, we are not any of the big companies that can host like big clusters of GPUs to train models. So, I think there’s something like our sound similarity search that we can use and there are other features where we’re looking into if we can use machine learning for them. So, it’s definitely something on our mind, but it’s also something where we have to be a bit careful and be sure to do the right thing here.”

Sources: [episode page](https://softwareengineeringdaily.com/podcasts/ableton-live-with-tobias-hahn/); [transcript](https://softwareengineeringdaily.com/wp-content/uploads/2025/01/SED1796-Ableton.txt).

**Robert Henke (Ableton co-creator), MusicRadar interview published August 27, 2024.** In a stretch about Live’s age and future, he said people are used to the software “so we have to be careful when we change anything not to alienate existing users,” then:

> “In broader terms, it is clear that AI will change a lot of things in the music industry and already has. We are looking at ways to incorporate that into our workflow in a way that’s inspiring, beneficial and interesting. It’s the big development of our times and as important as sampling or the development of laptop computers and will definitely change the way that music is made.”

He compared the shift to drum machines versus human drummers, and added: “We’ll understand that certain things will be taken over but in 20 or even 50 years people will still like to plug a single oscillator into a filter.” He did not name a specific Live AI feature or ship date. An earlier sentence in the same answer — “We have tons of ideas regarding things we would like to do, or because our competitors are doing them and the market demands it” — is about product ideas and competition generally, not a direct claim that those ideas are AI.

Source: [MusicRadar, Danny Turner, August 27, 2024](https://www.musicradar.com/news/monolake-interview). (Secondary write-up: [Gearnews, August 28, 2024](https://www.gearnews.com/ableton-live-getting-ai/).)

**Gerhard Behles (CEO and co-founder), MusicTech, September 25, 2026.** Interview on independence, longevity, and community. The article as fetched this turn does **not** mention AI, machine learning, stem separation, or generative music.

Source: [MusicTech, Sam Willings, September 25, 2026](https://musictech.com/features/interviews/ableton-ceo-gerhard-behles-interview/).

**Loop conference.** Ableton’s 2019 Magenta Studio blog is the official source found for a Loop AI-related talk (Loop in LA; Google Magenta, “The Computer as Collaborator”). Searches this turn did not turn up an official 2024, 2025, or 2026 Loop talk by Ableton staff on AI. That is a search gap, not proof that none occurred.

---

## 8. What was not found (summary)

- No official statement that Ableton builds or ships a generative “type a prompt, get a song” feature in Live, Push, Note, or Move.
- No official description of Live 12 MIDI Tools as machine learning or AI.
- No official AI/ML feature list for Note or Move.
- No official disclosure of training datasets for Sound Similarity or Music AI stem models.
- No official statement that Ableton trains models on user audio; Usage Data says Live does not collect audio, Sets, or creative work.
- No official statement about Ableton engineers using or banning AI coding assistants internally.
- No current ML/AI vacancy on [ableton.com/en/jobs](https://www.ableton.com/en/jobs/) as of 2026-12-03; the January 2026 Senior ML Research Engineer post is no longer on that page, and the reported DoorsOpen listing returned 404.
- No AI comments in Behles’s September 2026 MusicTech interview.
- No official 2024–2026 Loop staff talk on AI located this turn.
