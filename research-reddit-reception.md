# Research: likely Reddit reception of an AI-assisted DAW post

Compiled Thursday, December 3, 2026, mid-morning Pacific Time (America/Los_Angeles), for Luis Santoyo (Santoyi DAR). Lookup only. This is an estimate of how similar posts have been received, not advice on whether to post or whether to use AI, and not advice on the project idea. No invented numbers: every statistic traces to listed threads.

## Method and limits

**Question.** What has happened, in public numbers, when people posted on Reddit about building an audio tool, plugin, DAW, game, or other software with AI assistance or "vibe coding"?

**Subs.** The four named targets are r/audioengineering, r/WeAreTheMusicMakers, r/programming, and r/gamedev. Neighbors included because close analogues also appear there: r/DAWs, r/edmproduction, r/synthesizers, r/ClaudeAI, r/ClaudeCode, r/vibecoding, and r/SideProject.

**How numbers were collected.** Official Reddit JSON (`www.reddit.com` and `old.reddit.com` thread `.json` and `about/rules.json`) returned **HTTP 403** bot-wall HTML from this box (curl with a browser user-agent). WebFetch of Reddit rules pages was also blocked. Post scores, `upvote_ratio`, comment counts, `removed_by_category`, and `locked` come from the [Arctic Shift](https://arctic-shift.photon-reddit.com/) public archive (`/api/posts/ids` and `/api/posts/search`). Comments come from `/api/comments/search?link_id=…`. Rule text comes from official moderator posts and in-thread mod comments, plus two third-party pages that quote r/programming's published rules (flagged as secondary).

**What "upvote ratio" means.** Reddit's `upvote_ratio` is the share of votes that are upvotes (for example 0.19 means about 19% up, 81% down among counted votes). A post can show **score 0** and still be heavily downvoted. Score and ratio can change after an archive snapshot.

**Sample definition.** The **core sample** is posts where the original poster presents a project they built or are building with AI assistance or vibe coding (a tool, plugin, DAW, game, or app), in the four target subs. Discussion-only threads ("avoiding vibe-coded plugins," "I will never use AI," official policy posts) are kept in a climate section and are **not** mixed into the core medians. A failed vibe-coding postmortem on r/gamedev is reported separately because it is a different kind of post and scored very differently.

**Limits, stated plainly.** This is a small, self-selected sample of posts that were findable by title keywords (vibe coded, AI assistance, and similar). Posts removed at submit time often never appear in search, so the removal rate here is a **lower bound**. Some comment archives are incomplete (a 379-comment thread only returned 100 comments; a few threads returned few top-level comments). One core post, the r/audioengineering "Vibe coded daw, would you use?" thread, was posted **today (December 3, 2026)** and may still be changing. Arctic Shift marked many r/ClaudeAI posts `automod_filtered`; those posts still have public scores and comments, so they appear to have been allowed through after a filter, not silently killed.

## Subreddit rules (what would apply to a project post)

Official `about/rules.json` could not be fetched (403). The wording below is from moderator posts or removal comments, except where a third-party quotation is noted.

**r/audioengineering**

- Rule titles collected from the sub's published rules (via a [third-party rules listing](https://nichory.com/r/audioengineering), data dated 2026-11-29) include "No Critique Requests" and **"No Promoting or Requesting Services."**
- An official mod removal in 2024 quoted Rule 7 in full: "Any requests for help with editing, repairing, composition, mixing, mastering, format conversion, or any other audio services will be removed. Similarly, no offering of services, promoting, giveaways, contests, or selling products." Source: [mod comment](https://www.reddit.com/r/audioengineering/comments/1b5ftdt/lets_make_plugin_creation_easier_i_need_your/).
- On November 14, 2026, after a producer posted two free "vibe coded" plugins, r/audioengineering's mod team wrote: "This post has been removed. Unfortunately, there are just too many vibe coded apps being promoted across Reddit. It's widely considered to be spam and self-promotion by the subscribers here." Source: [mod comment on that thread](https://www.reddit.com/r/audioengineering/comments/1xw8m8u/input_appreciated_2_vibe_coded_free_machines_and/).
- A 2019 [mod PSA](https://www.reddit.com/r/audioengineering/comments/lb0os3/psa_we_love_helpful_original_content_here_but_if/) said helpful original content is welcome, but accounts that only drop their own links without participating are treated as spam.

**r/WeAreTheMusicMakers**

- A June 15, 2025 [mod PSA](https://www.reddit.com/r/WeAreTheMusicMakers/comments/1lc5v46/psa_no_ai_generated_posts/) (archive: score 727, upvote ratio 0.95, 155 comments) said: "If you post AI bullshit you will be banned." An edit clarified: "This new rule means we will delete your post if you're text is AI generated. It does not mean there can't be meaniful discussion about AI in making music. But posts like, 'I use AI to make music how do I publish it?' will be removed."
- On November 30, 2026, a locked thread asking where to share vibe-coded music apps received a [mod-team comment](https://www.reddit.com/r/WeAreTheMusicMakers/comments/1y8yi5m/is_there_a_music_subreddit_where_people_can_share/) stating a stricter line: "NO AI / This is a sub for humans making music, no ChatGPT created text, no AI generated music, no AI assisted music creation, No AI music tools, no discussions about the use of AI."
- Older practice, from a [2018 removal comment](https://www.reddit.com/r/WeAreTheMusicMakers/comments/7xcxpn/hey_guys_new_here_can_i_get_some_feedback_on_a/): "We do not permit blatant self promotion OR feedback requests on the main page." A 2021 AI bass-plugin post was also [removed for a rule break](https://www.reddit.com/r/WeAreTheMusicMakers/comments/qwri87/introducing_the_worlds_first_aidriven_bass_plugin/).

**r/programming**

- A May 5, 2026 official [mod post](https://www.reddit.com/r/programming/comments/1t4odyl/looking_for_feedback_on_ai_content_in/) (score 135, upvote ratio 0.91): "To be clear we always have and will continue to ban content that's **generated** by an LLM. If you don't want to write it, we don't want to read it." The same post discussed a trial ban on posts *about* AI, separate from the standing ban on LLM-written text.
- An April 1, 2026 thread was removed; the [mod comment](https://www.reddit.com/r/programming/comments/1s9fifq/vibe_coding_vs_vibe_engineering_why_the/) was: "No content written mostly by an LLM. If you don't want to write it, we don't want to read it."
- Rule titles and quoted body text from [willitstay.com/r/programming](https://willitstay.com/r/programming) and [oneup.today](https://oneup.today/tools/reddit-self-promotion-checker/programming) (secondary; they say they copied the sub's published rules, last checked 2026-07-13 on OneUp): **"No Product Promotion/'I Made This' Project Demo Posts"** — "r/programming is not the place to post a project to get feedback, ask for help, or otherwise promote it. Technical write-ups on what makes a project technically challenging, interesting, or educational are allowed and encouraged, but just a link to a GitHub page or a list of features is not." Also listed: "No LLM-Written Content," including (on willitstay's quotation) LLM use for translation or summarisation.

**r/gamedev**

- Official [Policy on AI Use](https://www.reddit.com/r/gamedev/comments/1vrnqyt/rgamedev_policy_on_ai_use/) (score 1051, upvote ratio 0.62, locked): the sub "does not prohibit the use of AI, and using AI does not automatically make a post low effort." They moderate "the contribution," not the tool. Self-promotion rules still apply. Personal attacks over someone's AI position are not allowed.
- Official follow-up, [Policy on Removing Posts about AI](https://www.reddit.com/r/gamedev/comments/1wb1n69/rgamedev_policy_on_removing_posts_about_ai/) (score 586, upvote ratio 0.80): low-effort posts that amount to little more than "I hate AI," "I love AI," "Can I use AI?," or "Is AI ethical?" are removed. Concrete development experience is welcome, including "I used an AI coding assistant to prototype a Unity system faster, but spent more time fixing architectural problems later."
- Official [Rule 3 update](https://www.reddit.com/r/gamedev/comments/1x6s41i/rgamedev_updates_to_rule_3_no_showcasing_projects/) (score 148, upvote ratio 0.82): sharing your own tools is allowed if they are free, you include technical takeaways (challenges, how you solved them, examples), and you engage with comments. The mods wrote that a bare showcase has "been banned for years already."

## Core sample (target subs): "I made this with AI / vibe coding"

Thirteen posts. Median **score 0**. Median **upvote ratio 0.21** (about 21% upvotes). Ten of the thirteen have score 0. Two were later or immediately treated as removals (see notes). One is an outlier at score 75.

### r/audioengineering (6 project posts)

Median score **0**. Median upvote ratio **0.35**.

| Date (UTC) | Post | Score | Upvote ratio | Comments | Removed / locked | Top-comment tone (visible top-level) |
|---|---|---:|---:|---:|---|---|
| 2026-12-03 | [Vibe coded daw, would you use?](https://www.reddit.com/r/audioengineering/comments/1ybljl4/vibe_coded_daw_would_you_use_i_want_to_hear_from/) | 0 | 0.036 | 45 | not flagged in archive | Hostile. Highest comments: "no" (19); "Why in the world do you think a vibe coded daw would be any better…" (15); "No? DAWs like Reaper are already very accessable…" (13); "A hundred times no" (8). |
| 2026-11-14 | [Input appreciated, 2 vibe coded free machines](https://www.reddit.com/r/audioengineering/comments/1xw8m8u/input_appreciated_2_vibe_coded_free_machines_and/) | 2 | 1.00 | 1 | Archive `removed_by_category` is empty, but the only comment is a **mod removal** calling vibe-coded app promo spam | No community comments to code. |
| 2026-09-19 | [Open source driver for the Motu 828x](https://www.reddit.com/r/audioengineering/comments/1wkbxe7/so_i_did_a_thing_open_source_driver_for_the_motu/) | 75 | 0.96 | 18 | no | Supportive. OP wrote they "vibe/coded (real engineer, 20+ years of experience in the industry)" a free driver so an old interface keeps working. Top comments: "this is impressive!" (9); thanks and port requests. |
| 2026-07-21 | [Vibe coded a few JS plugins](https://www.reddit.com/r/audioengineering/comments/1v2whmc/vibe_coded_a_few_js_plugins/) | 0 | 0.19 | 26 | no | Hostile / mixed. "I wouldn't touch a 'vibe coded plugin' with a 10ft pole" (4). A comment at −4 said "be prepared to get downvoted to hell here, wrong sub." |
| 2026-04-05 | [I vibe coded my own Noise Reducer](https://www.reddit.com/r/audioengineering/comments/1sct3m8/i_vibe_coded_my_own_noise_reducer/) | 0 | 0.33 | 27 | no | Hostile at the top: "No thanks. Code it yourself next time" (10); sarcasm at 7 and 6. A later supportive "Thanks for sharing the source" sat at −6. OP replied that it was free and open source. |
| 2025-06-21 | [Vibe Coding VST Plugins with A.I.](https://www.reddit.com/r/audioengineering/comments/1lh8qc6/vibe_coding_vst_plugins_with_ai_ft_claude_code/) | 0 | 0.37 | 1 | no | Almost no engagement. A public-page snippet showed one +1 comment: "This is really cool!" The comment archive request for this id failed (HTTP 422), so the tone read is thin. |

The Motu driver is the only clearly well-received post in this set. It is also the only one that led with long professional experience, a narrow real-world hardware problem, and free open-source code, rather than "here is a vibe-coded DAW/plugin, would you use it?" The "vibe coded daw, would you use?" thread, posted the same day as this write-up, is the closest title match to a new-DAW announcement and was heavily ratioed (about 4% upvotes) with a long string of "no."

### r/WeAreTheMusicMakers (2 relevant posts)

Median score **1**. Median upvote ratio **0.36**.

| Date (UTC) | Post | Score | Upvote ratio | Comments | Removed / locked | Tone |
|---|---|---:|---:|---:|---|---|
| 2026-11-30 | [Is there a music subreddit where people can share vibe-coded music apps?](https://www.reddit.com/r/WeAreTheMusicMakers/comments/1y8yi5m/is_there_a_music_subreddit_where_people_can_share/) | 0 | 0.056 | 22 | **locked**; not marked `removed_by_category` | Hostile, and a mod "NO AI" rule comment (quoted above). Top visible comment: "Why would you want anyone to know you vibe coded it?" (4). |
| 2021-11-18 | [Introducing the world's first AI-driven bass plugin](https://www.reddit.com/r/WeAreTheMusicMakers/comments/qwri87/introducing_the_worlds_first_aidriven_bass_plugin/) | 2 | 0.67 | 1 | **`removed_by_category`: moderator** | The only comment is a removal notice for a rule break. |

A 2025 "I vibe-coded my first SaaS MVP" post in the same sub ([1p6e4z4](https://www.reddit.com/r/WeAreTheMusicMakers/comments/1p6e4z4/i_vibecoded_my_first_saas_mvp_after_failing_to/)) also sat at score 0 and ratio 0.17, but it is not a music tool, so it is not in the median.

### r/programming (1 clear project-demo post)

| Date (UTC) | Post | Score | Upvote ratio | Comments | Removed / locked | Tone |
|---|---|---:|---:|---:|---|---|
| 2025-04-18 | [Why My "Vibe-Coded" App Has Over 260,000 Lines of Code](https://www.reddit.com/r/programming/comments/1k2flmp/why_my_vibecoded_app_has_over_260000_lines_of/) | 0 | 0.05 | 21 | no | Dismissive. Top comments include "Ok" (19) and "Nobody cares?" (14). Several comments argued that reviewing AI output is not "vibe coding." |

Related, not in the project-demo median: [Vibe Coding - The End of Developers](https://www.reddit.com/r/programming/comments/1jwohe5/vibe_coding_the_end_of_developers/) (blog link, score 0, ratio 0.06, 11 comments) and the [removed LLM-written post](https://www.reddit.com/r/programming/comments/1s9fifq/vibe_coding_vs_vibe_engineering_why_the/) (score 0, ratio 0.15, `removed_by_category`: moderator). A show-and-tell post that is mostly a feature list or a GitHub link is also likely to hit the "I Made This" rule quoted above, even before votes.

### r/gamedev (4 showcase posts, plus one postmortem kept separate)

Showcase median score **0**. Median upvote ratio **0.175**.

| Date (UTC) | Post | Score | Upvote ratio | Comments | Removed / locked | Tone |
|---|---|---:|---:|---:|---|---|
| 2025-09-10 | [We made. A game and got 10,000 visits…](https://www.reddit.com/r/gamedev/comments/1ndb645/we_made_a_game_and_got_10000_visits_in_a_week/) (vibe coded, Cursor/Claude) | 0 | 0.08 | 23 | no | Hostile. "if you can't be bothered making the thing why should anyone be bothered to play it?" (18); "Looks like shit" (10); "Wrong sub" (9); "Delete your account" (5). |
| 2026-04-09 | [Shipped a Steam game using only AI — I didn't write a single line](https://www.reddit.com/r/gamedev/comments/1sgiuve/a_backend_developer_with_zero_game_dev_experience/) | 0 | 0.14 | 30 | no | Hostile. "I suspect your game is about as well-built as your markdown?" (18); "Guess you used AI to make this post too" (9). |
| 2026-01-22 | [What I learned building my first game with AI tools](https://www.reddit.com/r/gamedev/comments/1qka3tf/what_i_learned_building_my_first_game_with_ai/) (accountant, lessons-learned frame) | 0 | 0.32 | 36 | no | Mixed, leaning skeptical. "Soo it took 6 months for ai to build multiplayer snake for you?" (9); "Wrong sub. Try r/aigamedev" (8). Some congratulations and workflow comments, including at negative score. |
| 2026-01-26 | [I made a game with AI assistance and hit 100k downloads](https://www.reddit.com/r/gamedev/comments/1qntlnt/i_made_a_game_with_ai_assistance_and_hit_100k/) | 0 | 0.21 | 35 | no | Hostile / incredulous. "OP made a free AI chatbot." (19); "This post was also written by AI" (10). |

**Separate: a failure postmortem scored very differently.** [Post-mortem: I tried and failed vibe coding a metroidvania](https://www.reddit.com/r/gamedev/comments/1sty2af/postmortem_i_tried_and_failed_vibe_coding_a/) (2026-04-23): **score 271**, upvote ratio **0.65**, **379 comments**, not removed. This matches the sub's stated preference for concrete development experience, including where AI failed. The comment archive for this thread was incomplete (100 of 379 comments, many scores appearing flattened), so a full tone percentage is not claimed. The vote total itself is the hard number.

## Neighbor subs (context, not in the 13-post median)

**Closest DAW analogues**

- r/DAWs, [My vibe coded DAW](https://www.reddit.com/r/DAWs/comments/1vyvika/my_vibe_coded_daw/) (Nota, OP a programmer and electronic musician, "about 99% of the code is written by various AI agents"), 2026-08-26: score **0**, ratio **0.50**, 2 comments (archive also had later comments). Visible comments included "Boo" (2), "this is awesome" (1), and "I do not get why people are downvoted for using AI to code if the idea is good" (1). Quiet and split, not a pile-on, but not an upvote either.
- r/ClaudeAI, [I built a DAW (Ableton) with Claude Code, then put Claude inside it](https://www.reddit.com/r/ClaudeAI/comments/1wvbh1l/i_built_a_daw_ableton_with_claude_code_then_put/): score **42**, ratio **0.66**, 74 comments, `automod_filtered` in the archive but clearly visible. Comments were mixed-to-interested (people building similar tools, "can you make it open source?" at 19, plus some "why would anyone pay for something made by ai").
- r/ClaudeAI, [A year ago I vibe-coded VST plugins… Now I've built a DAW](https://www.reddit.com/r/ClaudeAI/comments/1yba669/a_year_ago_i_vibe_coded_vst_plugins_with_claude/): score **6**, ratio **1.00**, 10 comments.
- r/ClaudeAI, [Claude helped me build an open-source DAW](https://www.reddit.com/r/ClaudeAI/comments/1y8cqyd/claude_helped_me_build_an_opensource_daw_now/) (OP: 23 years in FL Studio and a professional software engineer): score **5**, ratio **0.86**, 3 comments.
- r/vibecoding, [A year after vibe-coding VST plugins, I vibe-coded a whole DAW](https://www.reddit.com/r/vibecoding/comments/1ybamji/a_year_after_vibecoding_vst_plugins_i_vibecoded_a/): score **4**, ratio **0.75**, 2 comments.
- r/edmproduction, [I started developing my own dream DAW](https://www.reddit.com/r/edmproduction/comments/1r2uwp4/i_started_developing_my_own_dream_daw_someone/) (2026-02-12): score **31**, ratio **0.73**, 54 comments. This is **not** clearly a "I vibe-coded the DAW" post; it describes a native Swift/Metal DAW with built-in AI features (stem split, MCP). It is included only as climate: several high comments rejected the AI features ("you lost me at ai tools" at 21; "do not want anything to do with AI tools" at 16), and one developer asked how much of it was vibe coded.

**Other neighbor project posts**

- r/edmproduction, [I'm a producer, not a dev. I "vibecoded" a free… Reference Mastering tool](https://www.reddit.com/r/edmproduction/comments/1phm83j/im_a_producer_not_a_dev_i_vibecoded_a_free/): score **0**, ratio **0.22**, 7 comments (comment archive came back empty).
- r/synthesizers, [Try it: Vibe-coded a MIDI compatible, browser-based synth](https://www.reddit.com/r/synthesizers/comments/1owlplu/try_it_vibecoded_a_midi_compatible_browserbased/): score **0**, ratio **0.38**, 18 comments.
- r/synthesizers, [I tried vibe coding my first VST](https://www.reddit.com/r/synthesizers/comments/1p487yt/i_tried_vibe_coding_my_first_vst/): score **0**, ratio **0.16**, 25 comments. One comment: "Get ready to get shit on (unfairly)" (−1 in the archive).
- r/synthesizers, [Vibecoded a dark electro drum machine app](https://www.reddit.com/r/synthesizers/comments/1sdk6vz/vibecoded_a_dark_electro_drum_machine_app_i_think/): score **0**, ratio **0.34**, 21 comments. Visible comments mixed (some "awesome," one "Congrats on your slop").
- r/ClaudeAI, [Made a My Bloody Valentine style Reverse Reverb VST](https://www.reddit.com/r/ClaudeAI/comments/1q0n4fi/made_a_my_bloody_valentine_style_reverse_reverb/): score **6**, ratio **0.88**, 10 comments, mostly supportive.
- r/ClaudeCode, [From Idea to Built and Shipped Plugin in Just 5 Days](https://www.reddit.com/r/ClaudeCode/comments/1psk7cx/from_idea_to_built_and_shipped_plugin_in_just_5/): score **17**, ratio **0.90**, 8 comments, supportive.

**Climate threads (not project posts, not in medians)**

These show the surrounding mood, especially in r/audioengineering, where skepticism posts score well and project posts usually do not:

- [Avoiding vibe coded software](https://www.reddit.com/r/audioengineering/comments/1v1lnpz/avoiding_vibe_coded_software/): score **112**, ratio **0.76**, 179 comments.
- [Are you afraid of trying new plugins because of vibe coding?](https://www.reddit.com/r/audioengineering/comments/1w60kv4/are_you_afraid_of_trying_new_plugins_because_of/): score **114**, ratio **0.83**, 214 comments.
- r/edmproduction, [If a plugin used AI to assist in the coding of certain parts…](https://www.reddit.com/r/edmproduction/comments/1smwo3o/if_a_plugin_used_ai_to_assist_in_the_coding_of/): score **0**, ratio **0.23**, 16 comments; several replies treated ordinary AI assistance as normal, while "full blown vibe coded VSTs" were called horrible in the question itself.

## Simple stats

**Core sample, four target subs, 13 project/showcase posts**

- Sample size: **13**
- Median score: **0**
- Median upvote ratio: **0.21** (21% upvotes)
- Posts with score 0: **10 / 13** (77%)
- Posts with upvote ratio under 0.50: **11 / 13** (85%)
- Clearly well-received (score well above 0 and ratio above 0.80): **1 / 13** — the Motu 828x driver
- Documented removals: **2 / 13** (the free MASKINHALLEN plugins, by a r/audioengineering mod comment; the 2021 WATMM bass plugin, `removed_by_category`: moderator). The WATMM "where can I share vibe-coded apps" thread was **locked**. This is a lower bound on enforcement.
- Comment tone on visible top-level comments, for the threads with a usable comment archive: **hostile or dismissive comments sit at the top** of the vibe-coded DAW, JS-plugin, noise-reducer, and r/gamedev showcase threads. The Motu driver thread is the clear supportive exception. A complete comment-by-comment percentage for every thread is not claimed, because some archives are incomplete.

**r/gamedev failure postmortem (excluded from the 13):** score 271, ratio 0.65, 379 comments.

**Neighbor "I built a DAW/plugin with AI" posts** in r/ClaudeAI, r/ClaudeCode, and r/vibecoding were typically small-but-positive or mixed (scores in this set from 4 to 42, ratios from 0.66 to 1.00). r/DAWs, r/edmproduction, and r/synthesizers vibe-coded tool posts in this set were usually score 0 with ratios from 0.16 to 0.50.

## Estimate of likely reception (not advice)

This is a reading of the sample, not a recommendation.

If the post is a show-and-tell that leads with "I am building a DAW with AI / Grok / vibe coding" on **r/audioengineering**, the closest title match in the sample (a "vibe coded daw, would you use?" post, 45 comments, December 3, 2026) landed at score 0 and about 4% upvotes, with the highest comments all some form of "no." Other vibe-coded plugin announcements in that sub also sat at 0 with upvote ratios from 0.19 to 0.37, and one free-plugin promo was removed as spam. The one strong counter-example is a veteran engineer posting a free open-source driver for dying hardware, with the AI mention in parentheses, which scored 75 at a 0.96 upvote ratio.

On **r/WeAreTheMusicMakers**, both the written 2025 PSA and a November 2026 mod comment make an AI-tool or vibe-coded-app post a poor fit, and the "where can I share vibe-coded music apps?" thread was locked at about 6% upvotes.

On **r/programming**, a project demo is likely to collide with the "I Made This" rule, and the one vibe-coded-app demo in the sample scored 0 with a 0.05 upvote ratio. LLM-written post text is also a stated removal reason.

On **r/gamedev**, AI use is formally allowed, but four "I shipped this with AI" showcases in the sample all scored 0 (upvote ratios 0.08 to 0.32) with hostile or skeptical top comments. A long, specific postmortem about vibe coding *failing* scored 271. The written rules ask for technical takeaways, not a bare launch post.

AI-specialist subs (r/ClaudeAI, r/ClaudeCode, r/vibecoding) in this sample were substantially less hostile to "I built a DAW/plugin with an assistant" posts, though even there scores were usually modest and comments still asked about source, price, and whether the work was original.

A post that emphasized hand-review and long audio/tape experience would more closely resemble the Motu-driver frame than the "vibe coded daw, would you use?" frame, but this sample does not contain an exact match (a domain expert announcing an AI-assisted, hand-reviewed DAW on r/audioengineering). That gap is a limit of the data, not a prediction that the Motu result would repeat for a new DAW.

## Ready-to-post chat card

The block below is plain markdown for chat (no # headers). Findings only. No advice on whether to post or use AI.

---

**What similar Reddit posts have actually done**

This is a look at real posts, not a recommendation. Official Reddit data feeds were blocked from the research machine (HTTP 403), so scores, upvote ratios, comment counts, and removal flags come from the public Arctic Shift archive. The sample is small and incomplete: removed-on-sight posts are easy to miss, so the removal rate here is a floor, not a ceiling. One close match, a "vibe coded daw, would you use?" thread, was posted today, December 3, 2026, and may still be moving.

**The headline numbers**

In the four subs named — r/audioengineering, r/WeAreTheMusicMakers, r/programming, and r/gamedev — a core sample of **13** "I made this with AI / vibe coding" project posts had a **median score of 0** and a **median upvote ratio of 0.21** (about 21% upvotes). Ten of the 13 scored 0. Only one was clearly well received.

**r/audioengineering**

Six project posts, median score 0, median upvote ratio 0.35.

- The closest DAW match, [Vibe coded daw, would you use?](https://www.reddit.com/r/audioengineering/comments/1ybljl4/vibe_coded_daw_would_you_use_i_want_to_hear_from/) (today): score 0, upvote ratio 0.036, 45 comments. Top comments included "no" (19), "Why in the world do you think a vibe coded daw would be any better than the programs folks have been using for 20+ years" (15), and "A hundred times no" (8).
- [Vibe coded a few JS plugins](https://www.reddit.com/r/audioengineering/comments/1v2whmc/vibe_coded_a_few_js_plugins/): score 0, ratio 0.19, 26 comments, including "I wouldn't touch a 'vibe coded plugin' with a 10ft pole."
- [I vibe coded my own Noise Reducer](https://www.reddit.com/r/audioengineering/comments/1sct3m8/i_vibe_coded_my_own_noise_reducer/) (free, open source): score 0, ratio 0.33, 27 comments. The top comment was "No thanks. Code it yourself next time" (10).
- [2 vibe coded free machines](https://www.reddit.com/r/audioengineering/comments/1xw8m8u/input_appreciated_2_vibe_coded_free_machines_and/): the archive still shows score 2 and ratio 1.00, but the only comment is a **mod removal**: "there are just too many vibe coded apps being promoted across Reddit. It's widely considered to be spam and self-promotion."
- The exception: [an open-source Motu 828x driver](https://www.reddit.com/r/audioengineering/comments/1wkbxe7/so_i_did_a_thing_open_source_driver_for_the_motu/) from someone who wrote they "vibe/coded (real engineer, 20+ years of experience in the industry)." Score **75**, ratio **0.96**, 18 comments, mostly thanks and port requests. That post led with a concrete hardware problem and long experience, not with a new DAW for people to switch to.
- For mood, not as project scores: [Avoiding vibe coded software](https://www.reddit.com/r/audioengineering/comments/1v1lnpz/avoiding_vibe_coded_software/) and [Are you afraid of trying new plugins because of vibe coding?](https://www.reddit.com/r/audioengineering/comments/1w60kv4/are_you_afraid_of_trying_new_plugins_because_of/) scored **112** (ratio 0.76) and **114** (ratio 0.83). Skepticism posts did well here. The written rules also include no promoting or selling products.

**r/WeAreTheMusicMakers**

- A 2025 [mod PSA](https://www.reddit.com/r/WeAreTheMusicMakers/comments/1lc5v46/psa_no_ai_generated_posts/) bans AI-generated post text and "how do I publish my AI music?" type posts (score 727, ratio 0.95).
- In November 2026, [Is there a music subreddit where people can share vibe-coded music apps?](https://www.reddit.com/r/WeAreTheMusicMakers/comments/1y8yi5m/is_there_a_music_subreddit_where_people_can_share/) was **locked** at score 0 and ratio 0.056. A mod comment said: "NO AI… no AI assisted music creation, No AI music tools, no discussions about the use of AI."
- A 2021 [AI bass plugin intro](https://www.reddit.com/r/WeAreTheMusicMakers/comments/qwri87/introducing_the_worlds_first_aidriven_bass_plugin/) was **removed by moderators**.

**r/programming**

- Written rules, as quoted from the sub and from a 2026 official [mod post](https://www.reddit.com/r/programming/comments/1t4odyl/looking_for_feedback_on_ai_content_in/), ban LLM-written post text ("If you don't want to write it, we don't want to read it") and, separately, **"I Made This" project demos**. Technical write-ups about how something was built can stay; a feature list or GitHub launch post is the stated problem.
- The one project demo in the sample, [Why My "Vibe-Coded" App Has Over 260,000 Lines of Code](https://www.reddit.com/r/programming/comments/1k2flmp/why_my_vibecoded_app_has_over_260000_lines_of/), scored 0 with a 0.05 upvote ratio. Top comments included "Ok" (19) and "Nobody cares?" (14). Another AI-topic post was [removed](https://www.reddit.com/r/programming/comments/1s9fifq/vibe_coding_vs_vibe_engineering_why_the/) with the LLM-text rule quoted.

**r/gamedev**

- Official policy: [AI use is allowed](https://www.reddit.com/r/gamedev/comments/1vrnqyt/rgamedev_policy_on_ai_use/). Low-effort "AI is good/bad" threads are [removed](https://www.reddit.com/r/gamedev/comments/1wb1n69/rgamedev_policy_on_removing_posts_about_ai/). [Rule 3](https://www.reddit.com/r/gamedev/comments/1x6s41i/rgamedev_updates_to_rule_3_no_showcasing_projects/) allows sharing your own free tools only with technical takeaways and follow-up in the comments.
- Four "I shipped a game with AI" showcases in the sample all scored **0**, with upvote ratios from 0.08 to 0.32, and hostile or skeptical top comments, including "Wrong sub" and "if you can't be bothered making the thing why should anyone be bothered to play it?"
- A different kind of post did well: [Post-mortem: I tried and failed vibe coding a metroidvania](https://www.reddit.com/r/gamedev/comments/1sty2af/postmortem_i_tried_and_failed_vibe_coding_a/) scored **271** (ratio 0.65, 379 comments). That one is a failure write-up, not a launch.

**Nearby audio and AI subs**

- On [r/DAWs, "My vibe coded DAW"](https://www.reddit.com/r/DAWs/comments/1vyvika/my_vibe_coded_daw/) (a programmer-musician, 99% AI-written code) scored 0 with a 0.50 ratio and almost no thread.
- r/synthesizers and r/edmproduction vibe-coded tool posts in this set also usually scored 0 (ratios about 0.16 to 0.38).
- On r/ClaudeAI and r/ClaudeCode, "I built a DAW/plugin with Claude" posts were milder: examples include [a Claude-built DAW](https://www.reddit.com/r/ClaudeAI/comments/1wvbh1l/i_built_a_daw_ableton_with_claude_code_then_put/) at score 42 (ratio 0.66) and a [shipped plugin](https://www.reddit.com/r/ClaudeCode/comments/1psk7cx/from_idea_to_built_and_shipped_plugin_in_just_5/) at score 17 (ratio 0.90). That is a different audience.

**How to read this**

The pattern in the target subs is consistent enough to say, with the limits above: a post that leads with "I vibe-coded a DAW / plugin" was usually ignored or ratioed, and sometimes removed. Skepticism threads on r/audioengineering scored over 100. The rare warm reception was a free, narrow tool from a veteran engineer solving a hardware problem people already had. AI-specialist subs were less harsh. This sample does not contain an exact copy of a hand-reviewed, domain-expert DAW announcement, so it cannot measure that exact frame — only the posts that actually exist.

---
