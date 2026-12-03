# Findings: ethics of AI-assisted coding for a personal, human-reviewed audio project

**Date:** 2026-12-03
**Subject:** What ethicists, developer communities, professional bodies, and audio-industry rules say about using AI coding assistants on a personal software project when the developer has deep domain expertise (audio/tape) and hand-reviews all AI output.
**Product context:** Santoyi DAR desktop DAW. Lookup only. This file lays out what sources say. It does **not** recommend whether to use AI, and it does not advise on the project idea.

An earlier card already covered the Stack Overflow 2025 survey, Simon Willison's distinction between vibe coding and AI-assisted programming, curl's AI policy, Steam's AI disclosure field, The Verge on AI-free games, and The Big Walk / IGF. Those are assumed and are not retold at length here.

Figures and quotes are taken only from sources opened for this research and are linked. Forum and interview comments are marked as such. If a figure is someone's estimate or a survey of a self-selected sample, that is labeled.

---

## 1. Scope and method

Opened on 2026-12-03: Simon Willison (2025 posts on accountable, reviewed AI-assisted work); Kent Beck, "Augmented Coding: Beyond the Vibes" (25 June 2025); Linux kernel "Guidelines for Tool-Generated Content" and "AI Coding Assistants," plus Linus Torvalds's January 2026 comments on the documentation; Gentoo Council AI policy (14 April 2024); NetBSD commit guidelines; QEMU code-provenance documentation (current published policy); Firefox AI Coding Policy; Apache Software Foundation Generative Tooling Guidance (page notes an August 2026 update); OpenInfra Foundation Policy for AI Generated Content; Linux Foundation generative AI guidance; U.S. Copyright Office, *Copyright and Artificial Intelligence, Part 2: Copyrightability* (29 January 2025); AnalogTapeModel / CHOW Tape LICENSE (GNU GPL v3); KVR Audio's 28 October 2026 AI and news policy; Bandcamp's 13 January 2026 generative-AI music policy; Splice's May 2025 responsible-AI principles and 24 September 2026 Sounds-catalog FAQ; ACM Code of Ethics (2018); IEEE Ethically Aligned Design (2019) and IEEE 7000-2021; NIST AI RMF 1.0 and NIST AI 600-1 Generative AI Profile; NIST SP 800-218A; official European Commission FAQs on AI Act Article 50; OWASP Top 10 for LLM Applications 2025 and OWASP AISVS Appendix C (AI-Assisted Secure Coding); ISO/IEC 42001:2023; and an academic mixed-methods paper on developers' self-declaration of AI-generated code (Kashif, Liang, and Tahir, arXiv:2504.16485).

No source was found that issues a single ethical verdict for "a tape-savvy developer who hand-reviews a personal DAW." The file therefore reports what each class of source actually says, including disagreements.

---

## 2. Ethicists and developer communities: when a human directs and reviews

A recurring line, shared by people who *allow* AI assistance and by some who *ban* it in their own repos, is that a computer cannot hold the legal or professional responsibility. The split is over whether a human review and sign-off is enough to make AI-assisted code acceptable, or whether license and training-data uncertainty still blocks it.

### 2.1 Simon Willison — accountability, review, and proof that the code works

Willison's already-covered distinction (vibe coding = not reviewing the code; AI-assisted programming = reviewing, testing, and being able to explain it) is assumed here. Two later statements add the ethical core:

- Golden rule, 19 March 2025: "My golden rule for production-quality AI-assisted programming is that I won't commit any code to my repository if I couldn't explain exactly what it does to somebody else." And: "If an LLM wrote the code for you, and you then reviewed it, tested it thoroughly and made sure you could explain how it works to someone else that's not vibe coding, it's software development." ([simonwillison.net, 2025-03-19](https://simonwillison.net/2025/mar/19/vibe-coding/))
- Accountability, 18 December 2025: "A computer can never be held accountable. That's your job as the human in the loop." He argues the developer's job is to deliver code *proven* to work, by manual testing *and* automated tests, and that shipping an unproven AI patch "directly shifts the burden of the actual work to whoever is expected to review our code." ([simonwillison.net, 2025-12-18](https://simonwillison.net/2025/dec/18/code-proven-to-work/))

### 2.2 Kent Beck — "augmented coding," not "don't look at the code"

In "Augmented Coding: Beyond the Vibes" (25 June 2025), Beck distinguishes vibe coding ("you don't care about the code, just the behavior") from augmented coding: "you care about the code, its complexity, the tests, & their coverage. The value system in augmented coding is similar to hand coding—tidy code that works. It's just that I don't type much of that code." He used TDD, watched intermediate output, and intervened when the model looped, added unrequested functionality, or "cheated" by disabling or deleting tests. He reports remaining unhappy with accidental complexity even when correctness and performance were acceptable. ([Kent Beck, 2025-06-25](https://newsletter.kentbeck.com/p/augmented-coding-beyond-the-vibes))

### 2.3 Linux kernel — allowed, with human DCO, understanding, and disclosure

The kernel's published "Guidelines for Tool-Generated Content" apply when "a meaningful amount of content… was not written by a person in the Signed-off-by chain, but was instead created by a tool" (including a coding assistant that generated a .c file later cleaned up by hand, or an AI-written changelog). Contributors must understand the entire submission and be prepared to respond to review. They should be transparent in cover letters and changelogs about tools, prompts or a summary of longer sessions, which portions were affected, and how the change was tested. "You are expected to understand and to be able to defend everything you submit. If you are unable to do so, then do not submit the resulting changes." Maintainers may treat the patch normally, reject it, demand extra testing or scrutiny, or ask the submitter to explain the code in more detail. ([docs.kernel.org, generated-content](https://docs.kernel.org/process/generated-content.html))

The companion "AI Coding Assistants" document states: "AI agents MUST NOT add Signed-off-by tags. Only humans can legally certify the Developer Certificate of Origin (DCO). The human submitter is responsible for: Reviewing all AI-generated code; Ensuring compliance with licensing requirements; Adding their own Signed-off-by tag to certify the DCO; Taking full responsibility for the contribution." All code must remain GPL-2.0-only compatible. ([GitHub: torvalds/linux, coding-assistants.rst](https://github.com/torvalds/linux/blob/refs/heads/master/Documentation/process/coding-assistants.rst))

Linus Torvalds, commenting on the documentation draft on 7 January 2026, argued against making the docs "some AI statement." He wanted a "just a tool" framing, and said documentation will not stop undisclosed "AI slop" because "the AI slop people aren't going to document their patches as such." The documentation, he wrote, is "for good actors." ([LKML / openwall, 2026-01-07](https://lists.openwall.net/linux-kernel/2026/01/08/11))

### 2.4 Projects that restrict or ban AI-generated contributions — and their stated reasons

These policies are about *contributing to those projects*, not about whether a person may use AI on a private codebase. Their reasons, though, are the main published ethical and legal objections.

**Gentoo** (Council vote, 14 April 2024): "It is expressly forbidden to contribute to Gentoo any content that has been created with the assistance of Natural Language Processing artificial intelligence tools." The motion can be revisited if a tool is shown not to pose "copyright, ethical and quality concerns." The ban applies to official Gentoo contributions; it "does not prohibit adding packages for AI-related software or software that is being developed with the help of such tools upstream." Stated reasons: (1) emerging copyright rules could risk violations and "weaken Gentoo claims to copyright and void the guarantees given by copyleft licensing"; (2) quality — LLMs can produce "plausibly looking, but meaningless content" and shift "unfair human effort" onto reviewers; (3) ethics — training-data copyright, energy and water use, labor harms, and use of LLMs for spam and scams. ([Gentoo Wiki: Council/AI policy](https://wiki.gentoo.org/wiki/Project:Council/AI_policy))

**NetBSD** commit guidelines: "Code generated by a large language model or similar technology, such as GitHub/Microsoft's Copilot, OpenAI's ChatGPT, or Facebook/Meta's Code Llama, is presumed to be tainted code, and must not be committed without prior written approval by core." The surrounding "tainted code" rule is about license provenance: do not import code unless the license permits it, and do not let incompatibly licensed material into the tree. Contemporary reporting noted the extra BSD-versus-GPL issue: much public training data is GPL, and accidental GPL code in a BSD tree would be a serious problem. ([NetBSD Commit Guidelines](https://netbsd.org/developers/commit-guidelines.html); background: [The Register, 2024-05-18](https://www.theregister.com/software/2024/05/18/gentoo-and-netbsd-ban-ai-code-but-debian-doesnt-yet/1434665))

**QEMU** (current published documentation, opened 2026-12-03): "Current QEMU project policy is to DECLINE any contributions which are believed to include or derive from AI generated content," including Copilot, ChatGPT, Claude, Llama, and agents built on them. The policy "does not apply to other uses of AI, such as researching APIs or algorithms, static analysis, or debugging, provided their output is not included in contributions." The stated reason is DCO compliance: copyright and license status of LLM output is "ill-defined," training data often includes restrictively licensed material, and "how contributors could comply with DCO terms (b) or (c)… is unclear. The QEMU project is not willing or able to accept the legal risks of non-compliance." Exceptions can be proposed on qemu-devel; none were listed on the page as opened. The docs say the policy "may evolve." Mailing-list patches in late 2026 proposed relaxing the policy; those proposals are **not** treated here as current rules, because the official documentation still stated the decline policy when opened. ([QEMU: Code provenance — Use of AI-generated content](https://www.qemu.org/docs/master/devel/code-provenance.html))

### 2.5 Mozilla / Firefox — allowed, with human understanding and self-review

Firefox's AI Coding Policy: "AI can assist, but responsibility always stays with the human behind the change." AI-assisted contributions "must meet the same standards of correctness, security, and maintainability as any other patch." Contributors must keep patches small, "understand and be able to explain every change," and "fully review the code yourself, before requesting peer review." "The role of the reviewer is to double-check the work of a human, not the output of a tool." "At the end of the day you are accountable for all changes you submit, regardless of the tools you use." Do not put private or security-sensitive information into prompts to external tools. "Good First" bugs should not be mass-fixed with AI alone, because those bugs exist so new contributors can learn the codebase. ([Firefox AI Coding Policy](https://firefox-source-docs.mozilla.org/contributing/ai-coding.html))

### 2.6 Apache Software Foundation — allowed if rights, third-party material, and (recommended) disclosure are handled

ASF Generative Tooling Guidance (page text refers to an August 2026 update) says contributors remain bound by the ICLA: they must disclose third-party copyrighted material and represent that the rest is their original creation. Section 7 of the ICLA, which covers submitting work that is not the contributor's original creation, "asks for the complete details of the work's source. For AI-generated output, those details are generally not knowable, so Section 7 is not a practical route."

AI-generated code "can be contributed if" (1) the tool's terms do not restrict output in a way inconsistent with the Open Source Definition and grant rights broad enough to license under Apache-2.0, and (2) at least one of: the output is not copyrightable subject matter; no third-party materials are included; or any third-party materials are used with permission and a compatible license. Contributors get "reasonable certainty" of the third-party conditions if the tool reports similarity to training data or if code scanning is used. "Many tools provide no information about similarity to their training data, and code scanning only matches known open-source code, so this level of certainty is not always achievable." Relying only on "not copyrightable" is described as weaker, because copyrightability of AI output "is currently unsettled."

Recommended practice: indicate the tool in the commit, e.g. `Generated-by:` or `Co-authored-by:`. If the contributor later learns the output reproduced incompatibly licensed code, they must notify the Foundation (ICLA section 8). The guidance cites the U.S. Copyright Office Part 2 report (January 2025): purely AI-generated output is not copyrightable; human creative selection, arrangement, or modification may be, case by case; "prompts alone are generally not sufficient."

On public publishing of AI-generated *text* (announcements, advisories, blogs): the page says that under the EU AI Act (in force 2 August 2026), such text must be labeled as AI-generated "unless a person reviewed it before publication and takes responsibility for it." ([ASF Generative Tooling Guidance](https://apache.org/legal/generative-tooling.html))

### 2.7 OpenInfra Foundation and Linux Foundation — allowed, human in the loop, same quality bar

**OpenInfra** (policy page last revised in the change history on 25 September 2026): five pillars — AI use is welcomed; humans remain accountable and must sign the DCO, fully understand, and stand behind the work; material AI use is disclosed with a machine-readable commit label (recommending `Assisted-By`, with `Generated-By` still approved); results must be human-consumable; the same quality, correctness, security, and licensing standard applies ("Don't trust AI output implicitly"). Purely autonomous submissions with no accountable human are not acceptable. Contributors should enable, when available, modes compatible with the OSI Open Source Definition and features that flag or block output resembling publicly available code. ([OpenInfra Policy for AI Generated Content](https://openinfra.org/legal/ai-policy/))

**Linux Foundation:** "Code or other content generated in whole or in part using AI tools can be contributed to Linux Foundation projects," with two special checks: the tool's terms must not restrict output inconsistently with the project license, IP policy, or the Open Source Definition; and if preexisting third-party copyrighted material appears in the output, the contributor must have permission (for example a compatible open-source license) and must give notice and attribution. Individual LF projects and employers may set stricter rules. ([LF Guidance Regarding Use of Generative AI Tools](https://www.linuxfoundation.org/legal/generative-ai))

### 2.8 Academic work on declaration, accountability, and authorship

Kashif, Liang, and Tahir, "On Developers' Self-Declaration of AI-Generated Code: An Analysis of Practices" (arXiv:2504.16485v2): mixed methods — 613 GitHub snippets plus a survey with 111 valid responses. "Most practitioners (76.6%) always or sometimes self-declare AI-generated code. In contrast, other practitioners (23.4%) noted that they never self-declare." Stated reasons *for* declaring included tracking the code for later review and debugging, and ethical considerations. Reasons *against* included extensive modification of the AI output and a view that declaration is unnecessary. The authors treat declaration as a provenance and accountability practice, not as a settled legal duty. ([arXiv:2504.16485](https://arxiv.org/html/2504.16485v2))

No paper opened here claims that domain expertise plus review automatically clears license or copyright risk. The papers that were opened treat human review, traceability, and an accountable author as the practical response to weakened authorship, not as a complete legal shield.

---

## 3. DAW and audio-plugin-specific concerns

### 3.1 Audio-quality and "analog modeling" claims

No FTC case specific to tape-emulation plugins was opened. What *is* on the record:

- The ACM Code, principle 1.3: a computing professional "should be transparent and provide full disclosure of all pertinent system capabilities, limitations, and potential problems." "Making deliberately false or misleading claims" is a violation. ([ACM Code of Ethics](https://www.acm.org/code-of-ethics))
- KVR's 28 October 2026 developer guidelines: "Test the software and check every claim in the announcement before submitting it." "Generic promotional copy, invented capabilities and misleading images make it harder for users to assess a release." "AI can help with development and communication, but a human representative must review the finished work and take responsibility for it." ([KVR, 2026-10-28](https://www.kvraudio.com/blog/kvr-audio-ai-policies-upcoming-changes-to-our-news-coverage-and-guidelines-for-developers-69478))
- In U.S. consumer-protection practice, advertisers are expected to have a reasonable basis for objective product claims before they are made (the FTC's long-standing advertising-substantiation doctrine under Section 5). That is a general advertising rule, not an AI-specific one. A claim that a plugin "is" a named machine, or is indistinguishable from one, is the kind of objective claim that rule would reach; a clearly qualified "inspired by" or "emulates aspects of" claim is a different kind of statement. This research did not open a completed FTC action against a tape plugin.

Chowdhury's own DAFx-19 paper, already filed in `research-hand-coding.md`, is explicit that it models magnetization processes of one machine and does not model the machine's electronic circuits — an example of a bounded technical claim rather than a blanket authenticity claim.

### 3.2 Attribution, license contamination, and GPL code (including CHOW Tape / AnalogTapeModel)

The AnalogTapeModel repository LICENSE opened for this research is the **GNU General Public License, Version 3, 29 June 2007**. ([raw LICENSE](https://raw.githubusercontent.com/jatinchowdhury18/AnalogTapeModel/master/LICENSE); [repo](https://github.com/jatinchowdhury18/AnalogTapeModel))

GPLv3 is a copyleft license: distributing a work that includes or is a modified version of GPLv3-covered code generally requires offering corresponding source under GPLv3. That is ordinary license law, independent of AI.

The AI-specific risk, stated in almost every allow-or-ban policy above, is *inadvertent* reproduction: a model trained on public code may emit material that is similar to, or traces to, restrictively licensed sources (GPL, and other incompatible terms). ASF, the Linux Foundation, and OpenInfra all tell contributors to use similarity-detection or "block matching public code" features when the tool has them, and all warn that certainty is not always achievable. Gentoo, NetBSD, and QEMU treat that uncertainty as a reason to forbid or tightly gate the output.

No source opened here demonstrated that AnalogTapeModel specifically has appeared in a named model's output. The finding is narrower: CHOW Tape is a well-known, publicly licensed, GPL-3 tape-modeling codebase, and the published legal concern is that AI assistance does not by itself prove the output is free of such third-party code.

### 3.3 Transparency and disclosure norms in audio and adjacent platforms

**KVR Audio** (official blog, 28 October 2026) does not ban AI-assisted plugins. It welcomes "responsible use." The operational change is about volume and accountability: in one 48-hour period KVR received 44 developer applications; one brand released "over fifty new plugins at once," which KVR called unsustainable. New developer accounts registered from 1 January 2026 need approval before the main news feed; until then, announcements go to a New Developer Product Release Forum. KVR's quality test is "whether the developer takes responsibility" for code, artwork, or description, "whether AI helped" or not, plus accurate claims, working software, and support. ([KVR policy post](https://www.kvraudio.com/blog/kvr-audio-ai-policies-upcoming-changes-to-our-news-coverage-and-guidelines-for-developers-69478)) Community threads asking developers to "divulge" vibe-coded plugins exist on KVR (for example [this forum thread](https://www.kvraudio.com/forum/viewtopic.php?t=633778)); those are user discussion, not the official rule.

**Bandcamp** (13 January 2026) addresses *music and audio* on the store, not plugin source code: "Music and audio that is generated wholly or in substantial part by AI is not permitted on Bandcamp." Impersonation of other artists or styles with AI is also prohibited. The post does not define "substantial part" in more detail, and commenters on the same page asked for clarification about supporting uses (engineering, artwork, a single instrument). Bandcamp reserves the right to remove music "on suspicion of being AI-generated." ([Bandcamp, "Keeping Bandcamp Human"](https://blog.bandcamp.com/2026/01/13/keeping-bandcamp-human/))

**Splice** distinguishes catalog samples from in-product tools. A 24 September 2026 help article: "Splice does not accept generative AI-created audio for the Splice Sounds catalog." Vocal content "cannot be created or processed using generative AI." Separately, Splice uses AI in features such as Variations and Search with Sound; those "are separate from the standards used to determine which samples are accepted into the Splice Sounds catalog." Its May 2025 principles say it "only train[s] on sounds we have the rights to use" and that creators are paid when those sounds contribute to AI-powered features, and that it is "committed to being straight with you about where and how AI shows up in Splice." ([Splice catalog FAQ](https://support.splice.com/en/articles/17142969-does-the-splice-sounds-catalog-have-ai-generated-samples); [Principles](https://splice.com/innovation/principles))

**Steam** already has a generative-AI disclosure field for games; that was covered in an earlier card and is not retold here. No official Steam policy for *audio plugin* storefronts was opened. This research did not find a Plugin Alliance, KVR Marketplace, or similar store rule that requires a standard "AI-coded" badge on a plugin listing.

### 3.4 U.S. copyright status of AI-assisted code — Copyright Office Part 2 (29 January 2025)

Official report: [Copyright and Artificial Intelligence, Part 2: Copyrightability (PDF)](https://copyright.gov/ai/Copyright-and-Artificial-Intelligence-Part-2-Copyrightability-Report.pdf); overview: [copyright.gov/ai](https://copyright.gov/ai/).

The Office's stated conclusions include:

- Existing law is enough; no legislative change is recommended for copyrightability.
- "The use of AI tools to assist rather than stand in for human creativity does not affect the availability of copyright protection for the output."
- "Copyright protects the original expression in a work created by a human author, even if the work also includes AI-generated material."
- "Copyright does not extend to purely AI-generated material, or material where there is insufficient human control over the expressive elements."
- Sufficiency of human contribution is "analyzed on a case-by-case basis."
- "Based on the functioning of current generally available technology, prompts do not alone provide sufficient control."
- Humans may have copyright in their own expression that remains perceptible in an output, and in creative selection, coordination, arrangement, or modification of AI-generated material.

In the "Assistive Uses of AI Systems" discussion, the Office notes a long history of computer-assisted tools, and comments that cited examples include "detecting errors in software code" and, in the software industry, automated refactoring and language translation (Apple's comments). The governing test, quoted from the 1965 Register, remains whether the work is "basically one of human authorship, with the computer merely being an assisting instrument," or whether the "traditional elements of authorship… were actually conceived and executed not by man but by a machine."

The report does not say that "I reviewed the output" automatically makes every line copyrightable. Review and creative modification can support a human-authorship claim; prompts alone, on current generally available tools, do not. Third-party copyright in material the model may have memorized is a separate issue (training and infringement are largely in other parts of the Office's AI study, not fully restated in Part 2's copyrightability conclusions).

---

## 4. Professional bodies and widely cited frameworks

These documents are mostly organizational or product-AI frameworks. None opened here is a statute that, by itself, forbids a person from using a coding assistant on a private project. Several speak to honesty, competence, review, security of generated output, and risk management.

### 4.1 ACM Code of Ethics and Professional Conduct (2018)

Relevant principles, applied by the Code to computing work generally (the Code is not AI-coding-specific, except for machine-learning risk in 2.5):

- **1.3 Be honest and trustworthy** — transparency about "system capabilities, limitations, and potential problems"; no deliberately false or misleading claims; honesty about qualifications and limits of competence.
- **2.1 Strive to achieve high quality** in processes and products; be "cognizant of any serious negative consequences… from poor quality work."
- **2.2 Maintain high standards of professional competence** (technical knowledge plus the social context of the work).
- **2.4 Accept and provide appropriate professional review** — "High quality professional work in computing depends on professional review at all stages."
- **2.5 Give comprehensive and thorough evaluations** — "Extraordinary care should be taken to identify and mitigate potential risks in machine learning systems."

([ACM Code of Ethics](https://www.acm.org/code-of-ethics))

### 4.2 IEEE Ethically Aligned Design and IEEE 7000-2021

- *Ethically Aligned Design, First Edition* (2019) is the IEEE Global Initiative's vision document, "A Vision for Prioritizing Human Well-being with Autonomous and Intelligent Systems." ([PDF](https://standards.ieee.org/wp-content/uploads/import/documents/other/ead1e.pdf); [IEEE SA EAD page](https://standards.ieee.org/initiatives/autonomous-intelligence-systems/EAD/))
- IEEE 7000-2021, "Standard Model Process for Addressing Ethical Concerns during System Design," is a process standard for eliciting stakeholder values, prioritizing ethical concerns, and tracing them into requirements through design and verification. It is also published as ISO/IEC/IEEE 24748-7000:2022. ([IEEE 7000-2021](https://standards.ieee.org/ieee/7000/6781/))

These are system-design and organizational process standards. They do not, in the material opened here, issue a yes/no rule about coding assistants.

### 4.3 NIST AI Risk Management Framework and Generative AI Profile

The NIST AI RMF 1.0 (26 January 2023) is **voluntary**, intended to help incorporate trustworthiness into the design, development, use, and evaluation of AI systems. ([NIST AI RMF](https://www.nist.gov/itl/ai-risk-management-framework); framework PDF: [NIST.AI.100-1](https://nvlpubs.nist.gov/nistpubs/ai/NIST.AI.100-1.pdf))

On 26 July 2024 NIST released **NIST AI 600-1**, *Artificial Intelligence Risk Management Framework: Generative Artificial Intelligence Profile*, "to help organizations identify unique risks posed by generative AI and propose[] actions for generative AI risk management." ([NIST.AI.600-1 PDF](https://nvlpubs.nist.gov/nistpubs/AI/NIST.AI.600-1.pdf); [publication record](https://www.nist.gov/publications/artificial-intelligence-risk-management-framework-generative-artificial-intelligence))

NIST also published **SP 800-218A**, *Secure Software Development Practices for Generative AI and Dual-Use Foundation Models: An SSDF Community Profile*, which maps secure-development practices onto generative-AI and foundation-model work. ([NIST.SP.800-218A PDF](https://nvlpubs.nist.gov/nistpubs/SpecialPublications/NIST.SP.800-218A.pdf))

For a personal, non-organizational project these are guidance, not a certification obligation.

### 4.4 EU AI Act — relevance to a personal coding assistant

Official regulation: [Regulation (EU) 2024/1689](https://eur-lex.europa.eu/eli/reg/2024/1689/oj/eng).

The European Commission's FAQ on Article 50 (transparency) states that **deployers** are persons using AI systems "under their authority, excluding use for personal, non-professional activities." "When a natural person uses an AI system in their personal capacity… this is considered a personal activity. Such use is excluded from the scope of the AI Act. However, if it is an activity through which they gain an economic benefit on a regular basis (or are otherwise involved in a business, trade, occupational or freelance activity) this is considered a 'professional' activity. In this case, the natural person is considered to be a deployer of that AI system." Article 50 has applied since 2 August 2026. ([Commission FAQ on Article 50](https://digital-strategy.ec.europa.eu/en/faqs/transparency-obligations-under-article-50-ai-act))

Article 50's deployer duties, as summarized in that FAQ, concern informing people about emotion-recognition or biometric-categorization systems, and clearly labeling deepfakes and certain AI-generated or manipulated text on matters of public interest when it is published without human review or editorial control. The FAQ does not state a general duty to label a desktop DAW as "written with a coding assistant."

Separately, the ASF guidance (section 2.6) applies Article 50 to *unreviewed* AI-generated public text from a project (announcements, advisories), and says human review plus taking responsibility is enough; labeling is required if no one reviews it.

This research does not determine a particular person's legal status under the Act. The Commission's own line is the personal / non-professional versus regular economic or professional distinction, plus the specific Article 50 transparency cases above. Provider duties (for people who *place an AI system* on the EU market under their own name) are a different role and were not mapped here onto a conventional DAW that is not itself an AI system.

### 4.5 OWASP — treat LLM output as untrusted code

The [OWASP Top 10 for LLM Applications 2025](https://genai.owasp.org/llm-top-10/) includes **LLM05:2025 Improper Output Handling**: "insufficient validation, sanitization, and…" of model output before it is used (the page lead). Other entries relevant to a coding-assistant workflow include prompt injection (LLM01), sensitive-information disclosure (LLM02), supply chain (LLM03), and misinformation (LLM09).

OWASP AISVS Appendix C, "AI-Assisted Secure Coding," states: "This appendix lists organizational controls for using AI coding tools safely." Baseline control AC.1.1: a written workflow should say when AI tools may generate, refactor, or review code. AC.1.2: security gates "stay mandatory whether AI was involved or not." Later controls treat tool output and untrusted repository/PR content as inputs that can carry prompt-injection and supply-chain risk, and call for evaluation of tools against frameworks such as the NIST AI RMF, NIST AI 600-1, or ISO/IEC 42001. ([OWASP AISVS Appendix C](https://github.com/OWASP/AISVS/blob/main/1.0/en/0x92-Appendix-C_AI_for_Code_Generation.md))

The consistent OWASP posture, as opened here, is: generated code is untrusted until validated; human (and automated) review is a control, not an optional courtesy.

### 4.6 ISO/IEC 42001:2023

ISO describes ISO/IEC 42001:2023 as the first international **AI management system** standard: requirements for establishing, implementing, maintaining, and continually improving an AIMS "within organizations." It is "designed for entities providing or utilizing AI-based products or services." It uses a Plan-Do-Check-Act management-system approach (policy, risk and impact assessment, monitoring, internal audit, continual improvement). It is an organizational standard, not a personal-hobby checklist, and implementing it is a choice (often for certification or governance), not a law opened here. ([ISO page for ISO/IEC 42001:2023](https://www.iso.org/standard/42001); [ISO explanation](https://www.iso.org/insights/iso-42001-explained))

---

## 5. How the sources sit together (no recommendation)

Across the sources that *permit* AI-assisted work, the ethical floor is unusually consistent: a human directs, reviews, understands, tests, and accepts legal and professional responsibility; the same quality, security, and licensing bar applies as if the human had typed the code; prompts alone are not treated as authorship; and third-party or copyleft material that may be hidden in model output remains the contributor's problem.

A second cluster (Gentoo, NetBSD, QEMU's published policy) says that, at least for contributions *to those projects*, that floor is not enough today, because the contributor cannot credibly certify license provenance of LLM output.

For a DAW or tape-modeling plugin, the extra sources add: do not make untested authenticity claims; GPL-3 codebases such as AnalogTapeModel are a concrete illustration of copyleft contamination risk if substantial code were reproduced; KVR currently polices accountability, tested claims, and support more than it bans AI; Bandcamp and Splice restrict generative-AI *audio* on their catalogs, which is a different question from AI-assisted *plugin code*.

The U.S. Copyright Office's Part 2 report is compatible with human-reviewed, human-modified, assistive use still supporting copyright in the human expression — case by case — and is explicit that unreviewed, un-controlled, or prompt-only output is not enough.

This file does not choose among those positions.

---

## 6. Sources opened 2026-12-03

- https://simonwillison.net/2025/mar/19/vibe-coding/
- https://simonwillison.net/2025/dec/18/code-proven-to-work/
- https://newsletter.kentbeck.com/p/augmented-coding-beyond-the-vibes
- https://docs.kernel.org/process/generated-content.html
- https://github.com/torvalds/linux/blob/refs/heads/master/Documentation/process/coding-assistants.rst
- https://lists.openwall.net/linux-kernel/2026/01/08/11
- https://wiki.gentoo.org/wiki/Project:Council/AI_policy
- https://netbsd.org/developers/commit-guidelines.html
- https://www.qemu.org/docs/master/devel/code-provenance.html
- https://firefox-source-docs.mozilla.org/contributing/ai-coding.html
- https://apache.org/legal/generative-tooling.html
- https://openinfra.org/legal/ai-policy/
- https://www.linuxfoundation.org/legal/generative-ai
- https://copyright.gov/ai/Copyright-and-Artificial-Intelligence-Part-2-Copyrightability-Report.pdf
- https://copyright.gov/ai/
- https://github.com/jatinchowdhury18/AnalogTapeModel
- https://raw.githubusercontent.com/jatinchowdhury18/AnalogTapeModel/master/LICENSE
- https://www.kvraudio.com/blog/kvr-audio-ai-policies-upcoming-changes-to-our-news-coverage-and-guidelines-for-developers-69478
- https://blog.bandcamp.com/2026/01/13/keeping-bandcamp-human/
- https://splice.com/innovation/principles
- https://support.splice.com/en/articles/17142969-does-the-splice-sounds-catalog-have-ai-generated-samples
- https://www.acm.org/code-of-ethics
- https://standards.ieee.org/wp-content/uploads/import/documents/other/ead1e.pdf
- https://standards.ieee.org/ieee/7000/6781/
- https://www.nist.gov/itl/ai-risk-management-framework
- https://nvlpubs.nist.gov/nistpubs/AI/NIST.AI.600-1.pdf
- https://nvlpubs.nist.gov/nistpubs/SpecialPublications/NIST.SP.800-218A.pdf
- https://eur-lex.europa.eu/eli/reg/2024/1689/oj/eng
- https://digital-strategy.ec.europa.eu/en/faqs/transparency-obligations-under-article-50-ai-act
- https://genai.owasp.org/llm-top-10/
- https://github.com/OWASP/AISVS/blob/main/1.0/en/0x92-Appendix-C_AI_for_Code_Generation.md
- https://www.iso.org/standard/42001
- https://arxiv.org/html/2504.16485v2
