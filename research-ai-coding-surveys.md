# Survey statistics: developer opinions on AI-assisted coding

Lookup compiled 2026-12-03. Figures are taken from the named primary sources (or a clearly labeled secondary write-up of those sources). No numbers were invented. Where a community or question has no published survey, that is stated plainly.

This file is a factual compilation only. It does not advise on the Santoyi DAR project.

---

## How to read these numbers

- "Using or planning to use" is not the same as daily use.
- Enterprise or vendor-sponsored samples (GitHub/Wakefield, GitHub–Accenture, Unity/Cint) are not a random sample of all developers.
- Game-industry "AI use" often mixes coding assistance with art, audio, narrative, and office tasks.
- Consumer surveys mostly measure attitudes toward AI-generated *content* (music, game art, media), not toward a domain expert using AI as a coding assistant.
- A later Stack Overflow blog post (29 Dec 2025) restates some 2025 figures differently than the official results site. This file privileges the official survey pages and notes the conflict.

---

## 1. Broad developer surveys

### Stack Overflow Developer Survey 2025

- **Source:** [AI section](https://survey.stackoverflow.co/2025/ai), [overview](https://survey.stackoverflow.co/2025/), [methodology](https://survey.stackoverflow.co/2025/methodology)
- **Field dates:** 29 May 2025 – 23 June 2025
- **Sample:** 49,009 responses from 177 countries used in the results. About 15,000 further responses were excluded by qualifiers. The AI-usage question reports 33,662 responses (68.7% of the kept sample). The favorability question reports 33,412 responses (68.2%).

Verified figures from the official results pages:

- **84%** of respondents are using or planning to use AI tools in their development process, up from **76%** in 2024.
- **51%** of professional developers use AI tools daily.
- Favorability fell from **70%+** in 2023 and 2024 to **60%** in 2025. Professionals: **61%** favorable. People learning to code: **53%**.
- More developers **actively distrust** the accuracy of AI tools (**46%**) than **trust** it (**33%**). Only **3%** "highly trust" the output. Experienced developers (10+ years) have the lowest "highly trust" rate (**2.6%**) and the highest "highly distrust" rate (**20%**).
- In 2024, **35%** of professional developers believed AI tools struggled with complex tasks; in 2025 that share is **29%**.
- Biggest frustration: **66%** cite "AI solutions that are almost right, but not quite." Second: **45%** say debugging AI-generated code is more time-consuming.
- In a future with advanced AI, **75%** would still ask a person for help "when I don’t trust AI’s answers."
- **72%** of respondents are not "vibe coding"; an additional **5%** are emphatic that it is not part of their development workflow. The survey defines vibe coding, after Wikipedia, as generating software from LLM prompts. The results text does not publish a standalone "yes, I vibe code" percentage.
- AI agents are not mainstream: **52%** either don't use agents or stick to simpler AI tools; **38%** have no plans to adopt them.
- **52%** of developers agree that AI tools and/or AI agents have had a positive effect on their productivity.
- Among agent users: about **70%** agree agents reduced time on specific tasks; **69%** agree they increased productivity; only **17%** agree they improved team collaboration.
- Among respondents who use or develop AI agents, **87%** agree they are concerned about accuracy and **81%** about security and privacy of data.
- Among those using out-of-the-box agents, copilots, or assistants, **ChatGPT is 82%** and **GitHub Copilot is 68%**. These shares are *not* percentages of all survey respondents.
- The overview also states that OpenAI GPT models were used by **82%** of developers who answered that LLM question for development work in the past year, and that Anthropic Claude Sonnet models are used more by professional developers (**45%**) than by people learning to code (**30%**).

**Conflict to flag:** a Stack Overflow blog post dated 29 December 2025, ["Developers remain willing but reluctant to use AI"](https://stackoverflow.blog/2025/12/29/developers-remain-willing-but-reluctant-to-use-ai-the-2025-developer-survey-results-are-here/), says "80% of developers now using them," trust "fallen from 40% in previous years to just 29% this year," and mixes the 45% / 66% frustration figures differently than the official AI results page. The official survey site (84% using or planning, 33% trust / 46% distrust, 66% almost-right, 45% debugging) is treated as canonical here.

The earlier working citation — SO 2025: 84% use or plan to use, 60% favorable, 46% distrust vs 33% trust — matches the official AI page.

### Stack Overflow Developer Survey 2024

- **Source:** [AI section](https://survey.stackoverflow.co/2024/ai), [overview](https://survey.stackoverflow.co/2024/), [methodology](https://survey.stackoverflow.co/2024/methodology); deeper write-up: [Stack Overflow blog, 23 Sep 2024](https://stackoverflow.blog/2024/09/23/where-developers-feel-ai-coding-tools-are-working-and-where-they-re-missing-the-mark/)
- **Field dates:** 19 May 2024 – 20 June 2024
- **Sample:** 65,437 responses from 185 countries. About 20,000 further responses were excluded by qualifiers. The AI-usage question reports 46,049 responses (70.4%).

Verified figures:

- **76%** are using or planning to use AI tools, up from **70%** in 2023. **62%** were already using them, up from **44%**.
- Favorability: **72%** favorable or very favorable, down from **77%** in 2023.
- Trust in accuracy: **43%** "feel good about AI accuracy" and **31%** are skeptical (official AI page). The 23 Sep 2024 blog restates trust as "about 42%" trusting, **31%** not trusting, and **27%** neither. People learning to code trusted accuracy more than professionals (**49%** vs **42%**).
- **45%** of professional developers said AI tools are bad or very bad at handling complex tasks (blog; the official 2025 page later cites **35%** of professional developers in 2024 as believing AI struggled with complex tasks — these wordings are not identical, so both are recorded).
- **70%** of professional developers do not perceive AI as a threat to their job.
- Top ethical concerns: misinformation/disinformation **79%**; source attribution **65%**.
- Workplace challenges (blog, "top concerns about AI within an organization or team"): **66%** cited distrust of the output or answers; **63%** said the tools lack context of the internal codebase. Only **30%** of professional developers blamed user error or lack of training.
- Among current AI-tool users, **82%** used them to write code.
- Tool popularity reported on the 2024 overview: ChatGPT was the most-used AI search/tool; **74%** of ChatGPT users wanted to keep using it the next year; **41%** of ChatGPT users wanted to use GitHub Copilot next year. A contemporaneous press summary ([Logistics IT, 26 Jul 2024](https://www.logisticsit.com/articles/2024/07/26/stack-overflow%E2%80%99s-2024-developer-survey-shows-the-gap-between-ai-use-and-trust-in-its-output-continues-to-widen-among-coders)) gave ChatGPT **82%**, GitHub Copilot **41%**, and Google Gemini **24%** among AI search tools. The official technology charts are image-based; those three tool shares were not re-read as raw tables for this file.

Year-over-year (official pages):

| Measure | 2023 (as cited on later SO pages) | 2024 | 2025 |
| --- | --- | --- | --- |
| Using or planning to use | 70% | 76% | 84% |
| Currently using | 44% | 62% | (daily use among professionals: 51%; "currently using" for all respondents not restated as a single official 2025 headline) |
| Favorable | 77% | 72% | 60% |
| Trust accuracy | ~42–43% (2025 coverage cites 43% for 2024) | 43% | 33% trust / 46% distrust |

### JetBrains State of Developer Ecosystem 2025

- **Source:** [JetBrains blog, 15 Oct 2025](https://blog.jetbrains.com/research/2025/10/state-of-developer-ecosystem-2025/), [AI results page](https://devecosystem-2025.jetbrains.com/artificial-intelligence), official tool-share CSV: [usage_ai_coding_imputed_final2.csv](https://devecosystem-2025.jetbrains.com/_data/usage_ai_coding_imputed_final2.csv)
- **Field dates:** April–June 2025
- **Sample:** 24,534 developers across 194 countries after data cleaning. The related DX/productivity report cites N=23,350 for the AI-tools question.

Verified figures from JetBrains:

- **85%** regularly use AI tools for coding and development.
- **62%** rely on at least one AI coding assistant, agent, or code editor.
- **15%** have not yet adopted AI tools in daily work. The DX report's aggregated chart also shows **9%** "None" and **2%** custom AI tool (chart categories are not mutually exclusive with the 85%/62% headlines in every presentation).
- Nearly nine out of ten developers who use AI save at least an hour a week; one in five saves eight hours or more. A secondary write-up of the official charts ([i-programmer, 29 Oct 2025](https://www.i-programmer.info/news/99-professional/18422-what-does-jetbrains-survey-tell-us-about-ai.html)) gives **88%** saving more than one hour per week and **19%** saving eight or more, plus benefit shares: increased productivity **74%**, faster repetitive tasks **73%**, less time searching **72%**, faster coding **69%**, faster learning **65%**.
- **68%** expect employers to require proficiency in AI tools in the near future.
- Regular-use tool shares, from JetBrains' published CSV: ChatGPT apps **41%**, GitHub Copilot **30%**, Cursor **13%**, JetBrains AI Assistant **13%**, DeepSeek **10%**, Google Gemini apps **9%**, Anthropic Claude apps **8%**, Anthropic Claude Code **4%**, Windsurf **2%**, none **9%**.
- Official top concerns (order only on the JetBrains blog; exact percentages are from the i-programmer chart write-up, not from a JetBrains HTML table): inconsistent quality of AI-generated code (**23%** in that write-up), limited understanding of complex code and logic (**18%**), privacy and security, negative impact on one's own skills (**11%** in that write-up), lack of context awareness, and job security (**9%** in that write-up). i-programmer also reports that only **1%** "do not express some concern." Treat those percentages as a chart reading of the official report, not a JetBrains HTML quote.

### JetBrains State of Developer Ecosystem 2024

- **Source:** [2024 report](https://www.jetbrains.com/lp/devecosystem-2024/)
- **Field dates:** May–June 2024
- **Sample:** 23,262 developers after data cleaning.

- **69%** have tried ChatGPT for coding and other development-related activities; **49%** regularly use it.
- GitHub Copilot has been tried by **40%** and is regularly used by **26%**.
- Almost **80%** of companies either allow third-party cloud AI tools to some extent or have no policy. **11%** of organizations completely prohibit those tools.

### GitHub / Wakefield enterprise survey (2024)

- **Source:** [GitHub Blog, 20 Aug 2024 (updated 15 Apr 2025)](https://github.blog/news-insights/research/survey-ai-wave-grows/)
- **Field dates:** 26 February 2024 – 18 March 2024, conducted online by Wakefield Research for GitHub.
- **Sample:** 2,000 non-student enterprise respondents (not managers) at companies with 1,000+ employees, in the U.S., Brazil, India, and Germany (500 per country). Job titles included software engineers, developers, programmers, data scientists, and software designers. Blinded survey; about 86% from unique companies.

- More than **97%** reported having used AI coding tools at work at some point, consistent across the four countries. The survey asked about use *at any point*, not frequency.
- Company stance varied by market: **59–88%** said their company was "actively encouraging" or "allowing" the tools. The U.S. was highest at **88%** with at least some company support; Germany was lowest at **59%**.
- Perceived quality increase when using AI coding tools: U.S. **90%**, India **81%**, Brazil **61%**, Germany **60%**.
- **60–71%** said the tools made it "easy" to adopt a new language or understand an existing codebase.
- More than **98%** said their organization had experimented with AI tools to generate test cases.

This is an enterprise sample, not a general-developer census. The very high "ever used" rate is not directly comparable to Stack Overflow's "using or planning to use" or JetBrains' "regularly use."

### GitHub–Accenture Copilot study (2024)

- **Source:** [GitHub Blog, 13 May 2024](https://github.blog/news-insights/research/research-quantifying-github-copilots-impact-in-the-enterprise-with-accenture/)
- **Design:** Randomized controlled trial of Accenture developers (Copilot vs no Copilot), plus company-wide adoption analysis and a user survey of Copilot users at Accenture. The article does not publish the RCT headcount.

Survey/adoption figures among Accenture Copilot users, as reported:

- **67%** used Copilot at least 5 days per week (average 3.4 days per week).
- **81.4%** installed the IDE extension on the day they received a license; **96%** of those who installed it accepted a suggestion the same day.
- **43%** found it "extremely easy to use"; **51%** "extremely useful."
- Developers accepted around **30%** of suggestions; **90%** reported committing Copilot-suggested code; **91%** reported their teams had merged PRs containing such code; **88%** of accepted Copilot-generated characters were retained.
- Telemetry: pull requests per developer **+8.69%**; PR merge rate **+15%**; successful builds **+84%**.
- Satisfaction: **90%** felt more fulfilled with their job; **95%** enjoyed coding more; **70%** reported quite a bit less mental effort on repetitive tasks; **54%** spent less time searching.

The article also cites earlier GitHub lab studies: developers coded up to **55%** faster, and **85%** felt more confident in their code quality. Those lab figures are not from the Accenture RCT.

### GitHub Octoverse 2025

- **Source:** [Octoverse 2025, 28 Oct 2025 (updated 28 Feb 2026)](https://github.blog/news-insights/octoverse/octoverse-a-new-developer-joins-github-every-second-as-ai-leads-typescript-to-1/)
- **Type:** platform telemetry, not an opinion poll.

- **80%** of new developers on GitHub use Copilot in their first week.
- More than 1.1 million public repositories now use an LLM SDK, with 693,867 of those projects created in the prior 12 months (+178% year over year, Aug 2025 vs Aug 2024).

Octoverse does not publish a percentage of all developers who consider AI-written code "legitimate" or "slop."

---

## 2. Game developers and studios

### GDC State of the Game Industry 2025

- **Source:** [GDC article](https://gdconf.com/article/gdc-2025-state-of-the-game-industry-devs-weigh-in-on-layoffs-ai-and-more/)
- **Sample:** over 3,000 game developers and industry professionals, ±2% margin of error. Partners: Omdia and Game Developer. Released ahead of GDC 2025 (17–21 March 2025).

- **52%** work for companies that have implemented generative AI.
- **36%** personally use generative AI tools.
- Use by role: Business and Finance **51%**, Production and Team Leadership **41%**, Community/Marketing/PR **39%**.
- **30%** believe generative AI is having a negative impact on the games industry, a 12-percentage-point increase from the prior year. Reasons cited included IP theft, energy use, quality decline, bias, and regulation.

### GDC State of the Game Industry 2026

- **Source:** [GDC article](https://gdconf.com/article/gdc-2026-state-of-the-game-industry-reveals-impact-of-layoffs-generative-ai-and-more/), [report PDF (InvestGame copy, January 2026)](https://investgame.net/wp-content/uploads/2026/01/2026-01-29-dec052f4_d88e_48ce_9f83_a18ce2f2a6e5_541400_GDC26_PDF_SOTI_Report.pdf)
- **Sample:** over 2,300 game industry professionals, ±3% margin of error. Customized questionnaires by role. Partners: Omdia and Game Developer.

From the official article and PDF:

- **36%** use generative AI tools as part of their job; **64%** do not. Personal use is unchanged from the 2025 headline.
- Use is lower at game studios (**30%**) than at publishing companies, support teams, and marketing/PR firms (**58%**). Business professionals **58%**; upper management **47%**; "lower decks" **29%**; studio directors **36%**.
- Demographic splits among all respondents (PDF): men **41%** vs women **35%**; older workers **46%** vs younger **34%**; Master's/PhD **45%** vs Bachelor's or lower **33%**.
- Among adopters, tools (choose all that apply): ChatGPT **74%**, Google Gemini **37%**, Microsoft Copilot **22%**, internal/proprietary tools **21%**, Midjourney **17%**, GitHub Copilot appears in the PDF tool chart, Adobe Generative Fill **13%**, Sora AI **8%**. Several respondents wrote in Claude Code, which was not listed.
- Among adopters, uses (choose all that apply): research/brainstorming **81%**, daily tasks such as emails **47%**, **code assistance 47%**, prototyping **35%**, testing/debugging **22%**, marketing **20%**, asset generation **19%**, procedural generation **10%**, player-facing features **5%**.
- **52%** said generative AI tools are being used at their companies, including **35%** of people who do not use AI themselves. **78%** work at companies with some form of internal AI-use policy.
- **52%** think generative AI is having a negative impact on the game industry, up from **30%** in 2025 and **18%** the year before. Unfavorable views are highest in visual and technical art (**64%**), game design and narrative (**63%**), and game programming (**59%**). About **7%** think it is having a positive impact, down from **13%** in 2025. That positive share is higher for executives and business operations (**19%** each).

GDC measures generative-AI use in the job, not "AI-written code is legitimate." Programming roles are among the most negative on industry impact even though code assistance is a common use among adopters.

### Unity Game Development Report 2026

- **Source:** [Unity 2026 report](https://unity.com/resources/gaming-report)
- **Sample:** Cint survey, 2025, **300** game developers, plus Unity Editor analytics. The report does not publish a full field-date window beyond "2025."

- Chart of what respondents have used AI tools for: **coding assistance 62%**, writing and narrative design **44%**, NPC behavior **40%**, market research **37%**, automated playtesting **35%**, concept art and game assets **35%**, in-game text/voice moderation **35%**, adaptive difficulty **34%**, character animations **30%**, code QA **28%**, **"I do not use AI" 5%**.
- Benefits: improved efficiency **73%**, enhanced decision making **62%**, resource savings **51%**, minimizing human error **46%**, rise in productivity **38%**, increase in team expertise **37%**, automated repetitive tasks **35%**, time savings **35%**, nothing has changed **1%**.
- **64%** of surveyed studios with under 10 team members say they are using this tech. **79%** of polled devs with over 150 team members say AI tools helped them improve efficiency.
- MCP server use: **50%** yes / **50%** no overall; **38%** at 1–9 people, rising to **60%** at 300+ people.

The 62% "coding assistance" figure is a use-case share among this 300-person Cint sample, not a global census of Unity users.

### Unity Gaming Report 2025

- **Source:** [Unity 2025 report](https://unity.com/resources/gaming-report-2025)
- **Sample:** Cint survey, 2024, **300** respondents (and a 2023 Cint survey of 300 for year-over-year). Also "polls and surveys… at major industry events such as GDC and Gamescom in 2024."

- **96%** of the studios surveyed are integrating AI tools into their workflows; "less than half of devs using AI tools in any one workflow."
- **79%** report feeling positive about using AI in gaming; **5%** are apprehensive.
- Use-case year-over-year (2024 survey vs 2023 survey): writing or improving code **47%** (up from **37%**); automated playtesting **41%** (up from **36%**); in-game text and voice chat moderation **44%** (up from **33%**); generating artwork and game levels **35%** (from **36%**); writing and narrative design **22%** (down from **36%**); "I don’t use AI" **4%** in 2024 (**0%** in the 2023 comparison row). The report's "by the numbers" line says "Just 4% of devs don’t plan to use AI in 2025."

### SlashData Q3 2025 game-developer survey

- **Source:** [SlashData blog, 25 Feb 2026](https://www.slashdata.co/blog/what-game-developers-actually-think-about-ai), pointing to *The State of Game Development 2025*
- **Sample:** "Q3 2025 survey with more than 2,000 game developers." The blog does not publish exact field dates in the body (SlashData's Developer Nation surveys are typically online and multi-week).

- **66%** of game developers are currently using AI "to assist with coding or generate creative assets." Among **professional** game developers, **76%**. This is a combined coding-or-assets measure, not coding alone.
- **68%** agree AI accelerates the game development process.
- **62%** believe AI will make it easier for indie developers and smaller studios to compete with large publishers. Agreement is **58%** among indie developers themselves, versus over **70%** of those working for publishers or large studios.
- **55%** believe AI will reduce the number of roles and opportunities in the industry.
- **62%** believe integrating AI improves the overall player experience (**56%** among developers in creative roles: art, asset production, audio).
- **52%** believe AI poses a threat to creative originality (**59%** among those in creative activities).
- **53%** agree AI increases the risk of bugs or unpredictable behaviour.

### Gamedev.js Survey 2025 (web/indie-leaning; many publish on itch.io)

- **Source:** [Gamedev.js Survey 2025 Report](https://gamedevjs.com/survey/2025/)
- **Field dates:** 9–19 December 2025; report published 24 December 2025.
- **Sample:** 445 submitted responses. This is a self-selected web-game-developer community survey, not an official itch.io poll.

- **67.4%** of 439 answers publish on itch.io or similar platforms.
- AI tools are used for graphic-design assets by **28.1%** of 445 people, up from **22.5%** the prior year.
- AI tools account for **18.4%** of sound and music asset sources (440 answers), up from **11.7%**.
- Question 36 ("How has the rapid growth of AI influenced your work as a game developer?"): **79%** of 344 respondents said AI had influenced their work in any form, up from **67.7%**; **21%** said it had not, down from **32.3%**. The report adds that "the sentiment is still quite negative" in the open answers, but it does not publish a coded positive/negative split.

No official itch.io-wide developer poll on AI coding was found. No Unreal Engine official developer survey with AI-coding percentages was found for this compilation.

### Steam generative-AI disclosures (production data, not a poll)

Valve has required a generative-AI disclosure question on the Steam Content Survey since 10 January 2024. In January 2026 Valve rewrote the wording so the focus is content "consumed by players," and added that "Efficiency gains through the use of these tools is not the focus of this section." That means coding-assistant use during development may not appear on the store page.

**Ichiro Lambe / Totally Human Media**

- [13 Jul 2025](https://www.totallyhuman.io/blog/the-surprising-new-number-of-genai-games-on-steam): **7,818** Steam titles disclosed GenAI use, about **7%** of a library of around 114,126 titles. "A little under **20%** of all games released in 2025" had disclosed such use. A year earlier the count had been around 1,000 (~1.1% of the library). Disclosures are voluntary, so this is a lower bound.
- [6 Nov 2025](https://www.totallyhuman.io/blog/games-with-ai-disclosures-have-grossed-an-estimated-660m-on-steam): the disclosed count had risen to **10,258** titles, **8%** of all Steam games. Using the rough Boxleiter method, combined estimated gross was about **$660 million**. Of the 10,258 titles: 12 estimated in the eight-figure range, 33 in seven figures, 170 in six figures, 487 in five figures, and 9,556 below that. Among 45 titles with $1M+ estimated gross, cited uses included in-game art **49%**, voiceover/dialogue **27%**, preproduction/concept **13%**, marketing **11%**, translation/localization **9%**, with upscaling, runtime systems, and other uses each under **5%**.

**P50 Analytics**, [17 Nov 2026](https://www.p50analytics.com/features/steam-ai-disclosure), reading store pages for almost every Steam game released June–September 2026:

- **11,234** pages held of 11,290 releases; **4,817** (**42.9%**) carried a generative-AI disclosure as of an 18 October 2026 export.
- Monthly rates: **38.9%** of June 2026 releases, rising to **46.2%** of September 2026 releases.
- Disclosure falls as review counts rise: **54.7%** of games with no reviews disclose; **12.0%** of games with 1,000+ reviews do.
- Indie definition used: self-published or a publisher with five or fewer games, a developer with five or fewer games, and a list price under $30. For June–August 2026 indies: disclosed games had a median of **2** store-page reviews vs **5** for undisclosed (2,739 disclosed vs 3,874 undisclosed). Among games with 50+ reviews (253 disclosed, 690 undisclosed), median score was **80.8%** positive for disclosed vs **86.6%** for undisclosed. **26.9%** of scored disclosed games sat under 70% positive, vs **14.3%** of undisclosed.
- P50 states clearly that disclosure *marks a kind of game* (cheaper, more often self-published, quicker to make) and that "the box isn't shown to be the reason" for lower scores.
- By disclosure type (June–August indies with 50+ reviews): translation-only median **84.6** (n=20) vs undisclosed **86.6**; in-game art **78.8**; live generation **76.8**; **code 76.2**. Disclosures that claim human editing had a *lower* median (**75.0**) than those that did not (**82.0**).
- Cozy/relaxing games: **90.0** without a disclosure vs **80.6** with one (9.4-point gap).
- In a draw of 34,117 English reviews (7 Oct 2026): **5.7%** of reviews on disclosed games mention generative AI, vs **0.86%** on undisclosed games. About two in three of those mentions on disclosed games sit in negative reviews.
- Score gap by review language: English reviewers **8.6** points lower on disclosed games (87.9 vs 79.3); German **9.3** points lower; Simplified/Traditional Chinese and Korean reviewers showed no drop.

These Steam figures measure store-page disclosure and review scores, not a survey of whether players accept AI-assisted *code* written by a domain expert.

---

## 3. Audio / music-tech developers and producers

### What was not found

- **No published, representative survey of audio-plugin or DAW *engineers* was found that reports the percentage who use Copilot, ChatGPT, Claude, Cursor, or similar tools to write code, or the percentage who call AI-written plugin code "legitimate" or "slop."**
- Native Instruments: no public staff or developer survey with those coding figures was found.
- Audio Developer Conference (ADC): no published talk-poll dataset with usable sample size and percentages on AI-assisted coding was found.
- Moonbase *State of the Independent Audio Plugin Companies — 2025 Report* ([landing page](https://moonbase.sh/reports/state-of-audio-plugin-companies-2025/)): **95** independent audio software companies, survey period "2025," 5 continents. The public summary and highlight statistics cover pricing, growth, support, and operations. **They do not publish AI-coding or AI-tool adoption percentages.** A 2026 follow-up survey was announced on KVR ([news item](https://www.kvraudio.com/news/moonbase-announces-state-of-independent-audio-software-companies-2026-survey-69586)); as of this compilation it had not released results.

### Sonarworks / Sound On Sound producer survey, 2026

- **Source:** [blog overview, 4 Feb 2026](https://www.sonarworks.com/blog/research/future-music-production-human-producer-survey-2026), [full PDF report](https://blog-uploads.nyc3.digitaloceanspaces.com/2026/01/ai-music-production-skills-report-2026-sonarworks.pdf)
- **Field period:** November 2025, in partnership with Sound On Sound.
- **Sample:** **n=1,194** music creators. Roles: music producers **43.1%**, audio engineers **21.3%**, songwriters **13.7%**, other **14.7%**, sound designers **4.1%**, students/educators **3%**. **71.5%** have over a decade of professional experience. This is a survey of *music production* practice, not of C++/JUCE plugin engineering or AI-assisted *coding*.

Written-text usage figures (the report's prose; a pie chart on the same page shows slightly different rounded slices that do not add cleanly, so the written figures are used here):

- Regular users: **20.1%**
- Occasional experimenters: **48.6%**
- No interest: **18.2%**
- Regular users plus those planning to adopt soon: **33.2%**
- **81.8%** are either using AI or open to it.

Tool categories, among the **934** respondents who selected at least one (22% selected none; up to three categories allowed; percentages below are of those 934):

- AI audio restoration: **58.0%** (542)
- AI mixing assistants: **38.0%** (355)
- AI mastering services: **33.9%** (317)
- AI lyrics or idea generators: **29.8%** (278)
- AI vocal processing: **25.7%** (240)
- AI composition/generation: **20.9%** (195)
- AI sound design: **19.1%** (178)

Attitudes toward AI in music production (n=1,194):

- Very positive **4.9%**, positive **14.4%**, neutral **38.9%**, negative **24%**, very negative **17.8%**.
- Combined: negative/very negative **41.8%** (500), neutral **38.9%** (464), positive/very positive **19.3%** (230).

Other:

- **77%** (919) selected loss of originality/creativity as a concern; job displacement **42%** (501).
- Ethical sourcing rated important or very important by **81.2%** (very important **66.3%**).
- Disclosure to clients or audience: fully transparent **37%**, depends on the situation **35%**, prefer not **6.41%**, not applicable **21.5%**.
- Future coexistence: AI as a tool **57.9%**; major automation with human oversight **20.6%**; full automation **8.8%**; minimal impact **5.1%**; not sure **7.6%**.

### KVR Audio forum poll (informal, not a survey)

- **Source:** [KVR thread "Just How Much Love ... AI - POLL"](https://www.kvraudio.com/forum/viewtopic.php?t=635475), opened 19 November 2026.
- **Question:** "How do you judge AI made VST?"
- **Votes at the time the thread was read:** Excellent 0; Great 1 (**3%**); Mediocre 11 (**38%**); "Crap. Mostly slop and potent garbage" 17 (**59%**). That is **29** votes. Combining the bottom two options gives **28/29**, or about **97%**, judging AI-made VSTs mediocre or poor.

This is a self-selected forum poll with a tiny n. Thread comments distinguish "vibe-coded" plugins from "AI-assisted" work; the poll question itself does not separate those.

---

## 4. Audience and peer judgment, including the "domain expert" question

**No published survey was found that isolates how audiences or peers judge an AI-assisted software or music project when the creator is identified as having deep domain expertise.** The sources below are the closest published proxies, and each measures something slightly different.

### Quantic Foundry, gamers' attitudes to GenAI in video games

- **Source:** [Quantic Foundry, 18 Dec 2025](https://quanticfoundry.com/2025/12/18/gen-ai/)
- **Field dates:** October–December 2025, as an optional follow-on to the Gamer Motivation Profile.
- **Sample:** N=1,799. Sample leans core PC/console: male 65%, female 23%, non-binary 9%; ages mostly 18–34; 74% "core," 21% "hardcore"; PC 90%, console 57%, mobile 30%.

- **85%** had a below-neutral attitude toward the use of GenAI in video games; **63%** selected the most negative response option. The author notes that such a skew is rare in their gamer surveys; blockchain-based games had **79%** below-neutral in a 2024 comparison.
- Female and non-binary gamers were about 25–30% more likely than male gamers to select "Very Negative."
- Positive (above-neutral) attitude rose with age: **3%** among ages 13–17, **7%** among 18–24, **22%** among 45+.

This is an attitude toward GenAI *in games*, not a test of AI-assisted engineering by a known expert.

### Deezer / Ipsos AI-music barometer 2025

- **Source:** [Deezer newsroom, 12 Nov 2025](https://newsroom-deezer.com/2025/11/deezer-ipsos-survey-ai-music/)
- **Field dates:** 6–10 October 2025, Ipsos Digital, online.
- **Sample:** n=9,000 adults 18–65 in eight countries (United States, Canada, Brazil, UK, France, Netherlands, Germany, Japan). Music streaming users n=6,791.

- In a blind test with two fully AI-generated tracks and one human-made track, **97%** of respondents failed to tell them apart. **52%** felt uncomfortable about that.
- **80%** agree that 100% AI-generated music should be clearly labeled.
- **73%** of streaming users would like to know if a service is recommending 100% AI-generated music.
- **51%** think AI will lead to more low-quality, generic-sounding music; **64%** believe AI could lead to a loss of creativity; **70%** believe 100% AI-generated music threatens the livelihood of musicians.
- **45%** of streaming users would like to filter out 100% AI-generated music; **40%** would skip it; **66%** would listen at least once out of curiosity.
- **65%** say copyrighted material should not be used to train music-creating AI models; **73%** think it is unethical to do so without approval.

### Deezer / Ipsos second annual barometer, 2026

- **Source:** [Deezer newsroom, 17 Nov 2026](https://newsroom-deezer.com/2026/11/ai-music-labeling-deezer-ipsos-survey/)
- **Sample:** n=9,000 in the same eight countries; music streaming users n=6,672. The press page does not publish field dates in the extracted methodology notes. Announced 17 November 2026.

- **80%** agree that both 100% AI-generated *and AI-assisted* music should be clearly labeled.
- **72%** of streaming users want to know when a platform recommends fully AI-generated music; **60%** believe 100% AI tracks should not sit in major charts with human-made tracks.
- **54%** think AI will lead to more low-quality, generic music (+3 pts vs 2025); creativity-loss concern is cited as **67%** in the headline summary.
- **69%** believe 100% AI-generated music threatens artists' livelihoods.
- **61%** of streaming users would listen once out of curiosity (−5 pts); **41%** would like to filter it out; **43%** would skip it (+3 pts).
- In the U.S., several attitude items moved more negative vs 2025: **69%** believe AI will lead to a loss of creativity (up 4 pts), **51%** believe AI will play a significant role in music creation (down 11 pts), **37%** believe AI is a valuable tool to help musicians create music (down 17 pts).

### Meltwater / YouGov, Trust in the Age of Generative AI (2026)

- **Source:** [press release, 21 Apr 2026](https://www.meltwater.com/en/press-releases/consumer-perception-of-generative-ai), [report PDF](https://d3nkl3psvxxpe9.cloudfront.net/documents/Meltwater-YouGov-Report.pdf)
- **Field dates:** 26 February – 5 March 2026, online.
- **Sample:** 9,869 adults, YouGov, in Australia, Canada, France, Germany, Singapore, the UK, and the U.S., minimum 1,050 per market, weighted to adults 18+ in each country.

- **86%** say it is important that content clearly states when it has been created using generative AI; **9%** say this is not important.
- **59%** say a failure to disclose that a brand is using AI reduces trust; **63%** say misleading or deceptive AI-generated content reduces trust.
- **32%** would trust brands less if content is AI-generated; **15%** would trust them more.
- **39%** are excited about AI; **51%** disagree with that excitement item.
- Acceptance of AI is higher in entertainment (**53%**) and advertising (**47%**), and much lower in news (**21%**) and influencer content (**28%**).
- **73%** are concerned about misinformation.

This is a general-content/brand survey, not a games-or-music-software survey, and it does not condition on the creator's expertise.

### Luminate summary of media-consumer disclosure surveys (5 Aug 2026)

- **Source:** [Luminate, 5 Aug 2026](https://luminatedata.com/blog/consumers-prefer-to-know-when-gen-ai-is-used-to-create-media-content/)
- Luminate reports, as a secondary source, that **97% of U.S. gamers** said developers should disclose AI use in video-game production "in some way," attributing the figure to National Research Group, and that opinions differed on how specific a disclosure should be.
- The same article cites Hub Entertainment Research: **93%** of U.S. consumers felt viewers should be informed if companies use AI when making a TV show or movie, with **72%** saying companies should always disclose any AI use.
- **Primary-source gap:** the NRG 97% figure was not verified from a public NRG table in this lookup. NRG's April 2023 report [*Pressing Play on AI*](https://assets.ctfassets.net/4ivt4uy3jinr/3beozVj5ZfyoDL37nKJTz1/f6413195dcb77ee639cd884d716a53c3/NRG_Pressing_Play_on_AI__2023.pdf) is a study of **1,504** regular gamers (1,001 U.S. and 503 U.K., ages 18–64, per contemporaneous descriptions of that report) and includes findings such as **78%** of players saying it is important that AI use in game development does not push out human creativity, and **35%** seeing a danger that studios could become less innovative if they rely too heavily on AI. A "97% should disclose" item was **not located** in the extracted text of that 2023 PDF. The Luminate 97% claim should be treated as unverified at the primary-table level until NRG's underlying questionnaire and date are published.

### What the proxies do and do not say about domain expertise

- Consumer majorities in Deezer/Ipsos, Meltwater/YouGov, and (if the Luminate/NRG citation holds) gamer disclosure questions want AI involvement labeled. That is a transparency preference, not a verdict on code quality.
- Quantic Foundry shows strongly negative gamer sentiment toward GenAI *in games*.
- P50's Steam review analysis finds lower median scores among disclosed indie games, but also finds that disclosure correlates with cheaper, quicker, less-reviewed titles, and that a claim of human editing in the disclosure text was associated with a *lower*, not higher, median score. That is not a controlled test of "domain expert vs. non-expert."
- Sonarworks shows music producers themselves lean neutral-to-skeptical, prefer AI for cleanup over generation, and mostly favor disclosure or situational disclosure.
- None of these studies asked peers or customers to rate a finished audio application or DAW whose author was described as a domain expert who used AI coding tools under human review.

---

## 5. Cross-cutting reading of the coding-opinion questions

**Usage (general software developers):** high and still rising in the large 2024–2025 developer surveys. Official Stack Overflow 2025: 84% using or planning to use, 51% of professionals daily. JetBrains 2025: 85% regularly use some AI tool for coding/development, 62% use a coding assistant, agent, or AI editor. GitHub's 2024 enterprise sample: 97%+ had ever used AI coding tools. These questions do not ask whether the code is "legitimate."

**Acceptable / legitimate:** no major developer survey was found that used the words "legitimate" or "acceptable" as a stand-alone share of AI-written code. The closest official stand-ins are favorability (SO 2025: 60%, down from 72% in 2024 and 77% in 2023), perceived productivity (SO 2025: 52% agree AI tools/agents had a positive effect; JetBrains: large majorities of AI users report time savings), and "I do not use AI" shares in smaller game-dev polls (Unity 2026 Cint: 5%; Unity 2025 Cint: 4%). Stack Overflow 2025 also reports that most respondents are not "vibe coding" (72%, plus 5% emphatic).

**Slop / distrust:** official SO 2025 is the clearest large-n measure: 46% actively distrust accuracy vs 33% trust, 3% highly trust, 66% frustrated by almost-right answers, 45% say debugging AI code takes more time, 75% would still ask a person when they don't trust AI. SO 2024 workplace challenge: 66% cited distrust of output. JetBrains 2025's leading concern is inconsistent quality of AI-generated code. Game industry sentiment is harsher on *industry impact* than general-developer favorability: GDC 2026 finds 52% negative impact vs 7% positive, including 59% negative among game programmers. Audio *coding* distrust has no large survey; the only quantitative audio-dev-adjacent poll found is the KVR 29-vote forum poll on "AI made VST."

**Community breakdowns:**

- General / professional software developers: high use, falling favorability, trust lagging use (SO, JetBrains).
- Enterprise software teams: very high "ever used" rates and high self-reported satisfaction in GitHub-sponsored studies.
- Game industry professionals: personal generative-AI use around 36% in both GDC 2025 and 2026, well below general-developer AI-coding adoption; studio staff lower than marketing/publishing; code assistance is common among adopters (47%) but programming, art, and design roles are the most negative on industry impact.
- Indie / web game developers: Gamedev.js 2025 shows rising AI asset use and 79% saying AI influenced their work, with still-negative open-comment sentiment; SlashData finds 66% using AI for coding or assets (76% of professionals) and a more mixed set of impact beliefs. Unity's small Cint samples show high integration and coding assistance as the top use.
- Audio/music software *engineers*: no adequate survey. Music *producers* (Sonarworks) are a different population: only about one in five are regular AI users, and attitudes toward AI in music are more negative than positive.

---

## 6. Source list (exact URLs)

- https://survey.stackoverflow.co/2025/ai
- https://survey.stackoverflow.co/2025/
- https://survey.stackoverflow.co/2025/methodology
- https://stackoverflow.blog/2025/12/29/developers-remain-willing-but-reluctant-to-use-ai-the-2025-developer-survey-results-are-here/
- https://survey.stackoverflow.co/2024/ai
- https://survey.stackoverflow.co/2024/
- https://survey.stackoverflow.co/2024/methodology
- https://stackoverflow.blog/2024/09/23/where-developers-feel-ai-coding-tools-are-working-and-where-they-re-missing-the-mark/
- https://www.logisticsit.com/articles/2024/07/26/stack-overflow%E2%80%99s-2024-developer-survey-shows-the-gap-between-ai-use-and-trust-in-its-output-continues-to-widen-among-coders
- https://blog.jetbrains.com/research/2025/10/state-of-developer-ecosystem-2025/
- https://devecosystem-2025.jetbrains.com/artificial-intelligence
- https://devecosystem-2025.jetbrains.com/_data/usage_ai_coding_imputed_final2.csv
- https://www.jetbrains.com/lp/devecosystem-2024/
- https://www.i-programmer.info/news/99-professional/18422-what-does-jetbrains-survey-tell-us-about-ai.html
- https://github.blog/news-insights/research/survey-ai-wave-grows/
- https://github.blog/news-insights/research/research-quantifying-github-copilots-impact-in-the-enterprise-with-accenture/
- https://github.blog/news-insights/octoverse/octoverse-a-new-developer-joins-github-every-second-as-ai-leads-typescript-to-1/
- https://gdconf.com/article/gdc-2025-state-of-the-game-industry-devs-weigh-in-on-layoffs-ai-and-more/
- https://gdconf.com/article/gdc-2026-state-of-the-game-industry-reveals-impact-of-layoffs-generative-ai-and-more/
- https://investgame.net/wp-content/uploads/2026/01/2026-01-29-dec052f4_d88e_48ce_9f83_a18ce2f2a6e5_541400_GDC26_PDF_SOTI_Report.pdf
- https://unity.com/resources/gaming-report
- https://unity.com/resources/gaming-report-2025
- https://www.slashdata.co/blog/what-game-developers-actually-think-about-ai
- https://gamedevjs.com/survey/2025/
- https://www.totallyhuman.io/blog/the-surprising-new-number-of-genai-games-on-steam
- https://www.totallyhuman.io/blog/games-with-ai-disclosures-have-grossed-an-estimated-660m-on-steam
- https://www.p50analytics.com/features/steam-ai-disclosure
- https://moonbase.sh/reports/state-of-audio-plugin-companies-2025/
- https://www.sonarworks.com/blog/research/future-music-production-human-producer-survey-2026
- https://blog-uploads.nyc3.digitaloceanspaces.com/2026/01/ai-music-production-skills-report-2026-sonarworks.pdf
- https://www.kvraudio.com/forum/viewtopic.php?t=635475
- https://quanticfoundry.com/2025/12/18/gen-ai/
- https://newsroom-deezer.com/2025/11/deezer-ipsos-survey-ai-music/
- https://newsroom-deezer.com/2026/11/ai-music-labeling-deezer-ipsos-survey/
- https://www.meltwater.com/en/press-releases/consumer-perception-of-generative-ai
- https://d3nkl3psvxxpe9.cloudfront.net/documents/Meltwater-YouGov-Report.pdf
- https://luminatedata.com/blog/consumers-prefer-to-know-when-gen-ai-is-used-to-create-media-content/
- https://assets.ctfassets.net/4ivt4uy3jinr/3beozVj5ZfyoDL37nKJTz1/f6413195dcb77ee639cd884d716a53c3/NRG_Pressing_Play_on_AI__2023.pdf

---

## Audio developer quotes

Lookup compiled 2026-12-03 as a follow-up. Only verbatim text from pages opened in this pass is quoted. Speakers are named exactly as shown on the source. Signatures that appear in the same post are noted, but a real name is never inferred from a handle alone. Forum timestamps that carried a UTC offset, or ISO stamps ending in Z, are also given in Pacific Time.

This section is about **AI-assisted coding of audio software**. It is not a set of quotes about AI music generators.

### What was opened, and what was not

Opened and quoted: the KVR poll thread [t=635475](https://www.kvraudio.com/forum/viewtopic.php?t=635475); the KVR Instruments thread [Vibe coded plugins (t=629251)](https://www.kvraudio.com/forum/viewtopic.php?t=629251); the KVR DSP thread [vibecoding plugins (t=622935)](https://www.kvraudio.com/forum/viewtopic.php?t=622935); the JUCE threads [I'm stupid not using AI coding agents yet?](https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725) and [What's the best AI helper for juce coding?](https://forum.juce.com/t/whats-the-best-ai-helper-for-juce-coding/57842); the [Airwindows Support page](https://www.airwindows.com/support/); and the [Synkopa README](https://github.com/miskibin/synkopa/blob/main/README.md).

**Not quoted, because the pages could not be read:** the requested Reddit threads were blocked (HTTP 403 / login wall) by both WebFetch and curl, including [r/audioengineering 1v2whmc](https://www.reddit.com/r/audioengineering/comments/1v2whmc/), [r/ClaudeAI 1ps8uy7](https://www.reddit.com/r/ClaudeAI/comments/1ps8uy7/), [r/ClaudeCode 1psk7cx](https://www.reddit.com/r/ClaudeCode/comments/1psk7cx/), and [r/DAWs 1vyvika](https://www.reddit.com/r/DAWs/comments/1vyvika/). Jatin Chowdhury's Medium article "An Experiment With AI-Assisted Programming" (listed on his profile as Dec 29, 2025) returned HTTP 403, so no sentences from it are quoted.

**Opened but no usable verbatim AI-coding quote:** [Sonarworks / Sound On Sound 2026](https://www.sonarworks.com/blog/research/future-music-production-human-producer-survey-2026) surveys music production practice, not plugin/DAW engineering. [Moonbase 2025](https://moonbase.sh/reports/state-of-audio-plugin-companies-2025/) published no AI-coding comments. Julian "Jules" Storer's [WolfTalk #032](https://thewolfsound.com/talk032/) (recorded Jan 30, 2026; posted Mar 12, 2026) lists chapters on his Claude workflow and reviewing AI-generated code, but the public page has no transcript. His ADC 2026 session [Goodbye Audio Crafting.. Hello Audio Clanking](https://conference.audio.dev/session/2026/goodbye-audio-crafting-hello-audio-clanking/) (Nov 11, 2026) has an abstract only, no talk transcript found. No public AI-assisted-coding statements were found for FabFilter, Signalsmith, or Matt Tytel / Vital.

### Supportive

**stoopidlou**, KVR DSP and Plugin Development, "vibecoding plugins (i just made two plugins)," Aug 11, 2025, 6:25 PM UTC (11:25 AM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9117079#p9117079

> it took me about 8 weeks from the first coding session to having a finished product. i did an online course on coding some time ago and knew a tiny bit on how to code, but whenever i set up a projucer project and the projucer version was different than the one i did the course on, i was completely lost. i found AI so helpful to troubleshoot (loading errors, clicks and pops, running on mac and windows systems).

> it def helped to be able to give very specific directions to the Ai (add a high shelf that starts at 8khz and ducks the signal by 12db when turned to 100%).

> Still feels surreal to have something that actually works and doesn't crash the DAW!

**Paul_Pulsonix** (post also lists www.beatforge.nl), same thread, Sep 9, 2025, 3:43 AM UTC (Sep 8, 2025, 8:43 PM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9128280#p9128280

> I use gemini Pro for coding all the time, but whenever i'm on doubt i ask another ai a second opinion. And I make the ai explain why it is doing something a certain way and if that is the best way to do it. And with Juce, it helps alot if I sent it links to the juce documentation. The tools are there too use, so why not, why should I keep myself busy with the boring stuff, i want to move forward, and if my code is a bit of a mess now, it doesn't matter, AI will keep getting better and refactor everything. As long as everything works and I keep seeing those low cpu numbers while my does smoothly what I want it to do I'm good. In the meantime I'm learning alot about how plugins work, how things are done best etc.

**ImJimmi**, JUCE forum, "I'm stupid not using AI coding agents yet?", Apr 29, 2026, 1:05:43 PM UTC (6:05 AM PT). Permalink: https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725/7

> In the past I’d waste errors googling generic error codes and messages trying to piece together some clues as to why my build has failed. Now I just throw the logs at Claude and tell it to find the problem and 90% of the time it does, and in under a minute or so.

> I recently had an idea for a new audio effect, I prompted Claude to build a Python script to process a wav file with a description of the effect and was able to verify that it did indeed sound absolutely awful without having to waste a whole afternoon implementing it myself.

> Being able to prompt an AI to do it for me and reviewing the results afterwards is not only a much quicker way to build, but also a good way to learn.

**cpr2323**, same JUCE thread, Apr 29, 2026, 1:58:11 PM UTC (6:58 AM PT). Permalink: https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725/9

> I use them as automated typers (not asking it to actual write/create any logic). This is a feature that I have wanted from an IDE for so many years.

### Skeptical

**Chris**, Airwindows Support page, as read Dec 3, 2026 (no first-published date on the page). Permalink: https://www.airwindows.com/support/

> If you don’t get a response it’s because I didn’t respond: I’d rather not respond at all, than use AI to make any of this, whether it’s code or interacting with people.

**nicolasdanet**, JUCE forum, "I'm stupid not using AI coding agents yet?", Apr 29, 2026, 12:33:39 PM UTC (5:33 AM PT). Permalink: https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725/4

> I boycott AI also (and smartphones, and cars, and airplanes and tech giants and …).
>
> At the same time i’m old and unemployed.

**quikquak** (post signed "Dave Hoskins" and http://www.quikquak.com), KVR DSP and Plugin Development, "vibecoding plugins (i just made two plugins)," Aug 31, 2025, 8:21 PM UTC (1:21 PM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9124935#p9124935

> Yeah. Debugging other people's (robot's) regurgitated code is so much fun!
> no... no... it is NOT.
> I'm no Luddite, but I don't use A.I. for coding. It's a handy tool for algorithm and formula questions. For me, the elation of generating a lot of code quickly is immediately diminished by the horrible time debugging the unknown code. I found it demoralising and stupifying to work with, sorry. Also a MASSIVE TIME SINK, then you realise you could have written the code yourself much quicker!

Same speaker, Sep 7, 2025, 9:21 PM UTC (2:21 PM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9127784#p9127784

> AI is still shit at shader programming btw, it can do basic stuff, but it doesn't understand what the code is doing. It doesn't follow the variables at all - it's just vague copies of presumed working ideas.

> If I want use someone's code on github, then I'll take notice of their copyright. AI doesn't give a damn, and neither do you, it seems.
> if you don't enjoy coding, good luck with the souless journey with your saviour AI.

**Saffran**, KVR poll "Just How Much Love ... AI," Nov 20, 2026, 4:13 AM UTC (Nov 19, 2026, 8:13 PM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9332006#p9332006

> If AI plugins where truly innovative and unique i'll applaud. I only see simili and badly masked clones so i stay with what i have and stop buying plugins. I'm probably not alone in that. I would like to see their faces when they understand that the goldmine they thought to have struck, was an illusion.

### Mixed

**Urs** (post ends with u-he.com), KVR Instruments, "Vibe coded plugins," Apr 12, 2026, 8:46 PM UTC (1:46 PM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9228375#p9228375

> We use AI to find bugs and help with documentation. It's really good at that. It's also good at explaining "what's the quickest way to do this and that with this kind of data?". It can build little tools, mostly scripts, that can help make life easier. It can even implement a few nice things or refactor some code for better maintainability. But it doesn't have ears.

**mparker-tristar** (posts signed "Matt Parker" and https://tristaradvanced.com), KVR poll thread, Nov 19, 2026, 11:26 PM UTC (3:26 PM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9331903#p9331903

> The question is too broad. You don't separate Vibe Coded from AI Assisted, and even then it depends on the plugin. Just like a plugin written completely by hand, there are good ones, and there are bad ones.

Same speaker, Nov 20, 2026, 10:01 PM UTC (2:01 PM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9332409#p9332409

> I don't vibe code. Of course I utilize AI for some workflows, but it's a tool, it's not in the driver's seat, unlike with the vibe folks.

**Debutante**, same KVR poll thread, Nov 19, 2026, 11:34 PM UTC (3:34 PM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9331910#p9331910

> I have NOOOOO problem with AI Assisted, - but almost none of the new seeming entirely vibe-coded stuff are offering anything new - a lot of the working offerings are dull impersonations of what existed before - and over half of what I frantically tried have been gloriously unstable.

**Transfigurationsofbeing**, same thread, Nov 20, 2026, 6:13 AM UTC (Nov 19, 2026, 10:13 PM PT). Permalink: https://www.kvraudio.com/forum/viewtopic.php?p=9332030#p9332030

> Whenever I see a plugin created using AI, I have some reservations; the same ones I’ve long held regarding free plugins or those from lesser-known brands. You never know how much genuine effort —trial and error, over and over again— has gone into it. It’s not the arrival of AI as a tool that bothers me, but rather the tendency for people to become simplistic in their thinking. The craft of the artisan (<<being in contact with>>) is what’s increasingly at risk of being lost.

**miskibin**, Synkopa README (first-person project page on GitHub), as read Dec 3, 2026. Permalink: https://github.com/miskibin/synkopa/blob/main/README.md

> Yes, it is vibe-coded with Claude Fable, but I know what the code is doing.

> Version 0.9, developed openly with community contributors and AI-assisted coding.

> How is audio stability verified if much of the codebase is AI-assisted?
> The project is directed by a musician who works professionally in telecom DSP, with open-source contributors. Every change runs automated engine tests for clicks, aliasing, and loudness, alongside a real-time benchmark verifying zero allocations on the audio callback and reproducible desktop latency/dropout timings against FL Studio

**zsliu98**, JUCE forum, "I'm stupid not using AI coding agents yet?", Apr 29, 2026, 1:16:35 PM UTC (6:16 AM PT). Permalink: https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725/8

> I don’t vibe-code the whole thing, as I find it won’t provide creative ideas. However, for some specific tasks, I find it quite useful.

**swar**, same thread, Apr 29, 2026, 12:40:33 PM UTC (5:40 AM PT). Permalink: https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725/5

> I don’t use integrated AI tools in my IDE, but have found Claude to be very helpful for specific tasks or pieces of code. Of course you need to be able to check the output.

**ZioGuido**, same thread, Apr 29, 2026, 12:45:29 PM UTC (5:45 AM PT). Permalink: https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725/6

> I use them like if they were that friend that knows everything in theory but is good at nothing. Most of the time they represent a waste of time, but they can also help you see things that you had under your nose all the time and weren’t aware of.

**kunitoki**, same thread, May 3, 2026, 9:45:26 PM UTC (2:45 PM PT). Permalink: https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725/19

> Never ask llms to do something you don’t know and instead it would be better to learn first. Use them for the tedious things that you know how to do but that takes precious time from you focusing on most important detail. And keep an eye on cognitive debt.

**Qfactor**, same thread, May 3, 2026, 4:09:42 PM UTC (9:09 AM PT). Permalink: https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725/16

> Definitely dig into the topic. It’s a game changer in good hands. You have to change your role though and focus on code review + learn when to take the wheel and when AI will be useful to fill in the gaps.

Same speaker, May 3, 2026, 4:41:05 PM UTC (9:41 AM PT). Permalink: https://forum.juce.com/t/i-m-stupid-not-using-ai-coding-agents-yet/68725/17

> I expect a huge pandemic of vibe coders in the years to come and a lot of painful work to fix AI messes. What terrifies me the most is that I’m not sure if I will be able to refuse it…

**Mrugalla**, JUCE forum, "What's the best AI helper for juce coding?", Sep 13, 2023, 8:47 AM (as shown on the forum). Permalink: https://forum.juce.com/t/whats-the-best-ai-helper-for-juce-coding/57842/2

> Copilot can be extremely useful. It gives you suggestions nonstop based on a lot of code before the point where you are currently writing yours.

> Copilot Chat however halucinates a lot and generally is more of a smart sounding idiot than a helpful tool, or I just don’t know how to ask questions.

**ans**, same thread, Oct 6, 2024, 1:29 PM (as shown on the forum). Permalink: https://forum.juce.com/t/whats-the-best-ai-helper-for-juce-coding/57842/15

> Also a fan of Claude 3.5. Although most of the time AI assistants are a waste of time. I’m more efficient and focused with muscle memory and intuition alone. Claude is nice for quick refreshes of rarely used design patterns, bizarro meta-programming syntax, or unfamiliar languages.
