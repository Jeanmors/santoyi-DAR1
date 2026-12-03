# FINDINGS ONLY — no recommendations

**Date:** 2026-12-02  
**Subject:** How a free 4-channel trial can work when the paid unlock is a one-time $45 Polar license key, and a trial user has not yet paid.  
**Product context:** Santoyi DAR (Digital Audio Reel). Login is self-hosted Auth.js email/password; the account is the one login; the Polar key is tied to the account behind the scenes. Payment provider is Polar (settled). Pricing is a one-time $45 purchase, no subscription (see `notes.md`, Company & Product, and User Login + Payment System). Trial users also log in with email/password and are limited to 4 channels. Dual delivery: website at santoyi.com/DAR1 and a downloadable desktop app, with a local copy and a cloud copy of a project. The earlier auth research recorded this as an open gap, not a pick: “A trial user who has not paid $45 does not yet have that paid Polar license key, unless a separate Polar benefit or key is created for trials.” (`research-auth-payments.md`, around the “one code for both” section.)

This file is **findings only**. It contains no recommendations, no picks, and no product advice. Research is for inspiration only. Figures and behaviors below are taken only from sources opened for this research and are linked. Where a source is silent, that silence is noted rather than filled in.

---

## 1. Scope and method

Official Polar documentation was opened for free products, license keys, feature flags, manual benefit grants, customer state, and subscription trials. Official product or support pages were opened for REAPER, Ableton Live, Bitwig Studio, FL Studio, Tracktion Waveform Free, Harrison Mixbus, iZotope, Plugin Alliance, and Cakewalk Sonar’s free tier.

The earlier auth research already noted two general shapes, as application logic rather than a vendor decision: “Trial users can have an account with a ‘trial’ entitlement and no key, or a key that only unlocks 4 channels.” This pass checks what Polar actually documents, and which real audio products use which shape, including what happens to saved work when a trial ends (or whether it ends at all).

Three approaches are described below, matching the shapes requested:

- **A.** The free account itself is the trial. The 4-channel limit is enforced on the account. There is no Polar key until the user buys, and buying adds the paid key.
- **B.** Polar issues a free limited license key at sign-up (time-limited, or a different key from the paid one).
- **C.** A time-limited full trial that later drops back to 4 channels or to read-only.

These are researched options, not a shortlist to auto-pick. Luis decides.

---

## 2. What Polar actually supports

Polar’s documented tools that can be used for a free or trial tier are listed here as facts. Polar does not, on the pages opened, offer a product named “trial license,” and it does not store, open, or delete a user’s Santoyi DAR project files or cloud copies. What happens to songs when access changes is decided by the application, not by Polar.

### 2.1 Free products (price of $0)

Polar documents a **Free tier** as a fixed price of 0, on either a one-time or a recurring product. “The customer still checks out, becomes a customer and gets the benefits, so your app reads access the same way for free and paid plans. Checkout skips payment details when nothing is due.” ([Pricing models](https://polar.sh/docs/features/pricing-models); [Fixed pricing — Free products](https://polar.sh/docs/features/fixed-pricing))

The Fixed pricing page says a free product can be used “for a free tier, a lead magnet or a free download,” and that “Checkout doesn't ask for payment details when nothing is due now or later.” A free price stands alone and cannot be combined with seat-based or unit-based prices.

Any Polar benefit type can be attached to a free product, including License Keys and Feature Flags.

### 2.2 License Keys benefit

A License Keys benefit “issues a unique license key to each customer who buys the product.” Polar’s API validates the key. Documented options ([License Keys benefit](https://polar.sh/docs/features/benefits/license-keys); [Integrate License Keys](https://polar.sh/docs/features/benefits/validate-license-keys)):

| Option | What Polar documents |
| --- | --- |
| Prefix | Optional string on the key, e.g. `ACME-…` |
| Expires | After N days, months, or years (`ttl` + `timeframe`). Default: no expiry |
| Limit Activations | Optional device/instance cap |
| Limit Usage | Optional quota consumed by `increment_usage` on validate (docs’ examples: credits, API calls, or generations). Default: unlimited |
| Visibility | Visible by default. A hidden key is still issued, but “the customer never sees it. Hide it only if you deliver the key some other way.” |

Expiration behavior depends on how the key was granted:

- **One-time purchases:** if Expires is on, the key expires `ttl` days, months, or years after the purchase (including, by the same rule, a $0 one-time “purchase”).
- **Subscriptions:** the expiration setting is ignored. Keys stay valid while the subscription is active (or trialing; see Benefits below) and are **revoked** when it ends. A revoked key fails validation.

Validate returns `200` when the key is `granted`, has not expired, and the request matched. A `404` is treated as no access, including when the key is `revoked`, `disabled`, or expired. If more than one product issues keys, `benefit_id` is passed so “a key for one product can't unlock another.”

Polar license keys have **no documented property for a channel count** (or any other feature cap such as “4 channels”). The documented limits on a key itself are expiry, activations, and a usage quota. A 4-channel cap would be application logic, for example by issuing a different License Keys benefit for the trial than for the $45 product and checking `benefit_id` on validate.

### 2.3 Feature Flag benefit

A Feature Flag is “an entitlement your application checks.” Polar grants it when a customer buys a product that includes it, or when it is granted manually, and revokes it when access ends. “Your code decides what the flag unlocks.” Metadata can carry configuration such as a plan tier or a limit; Polar’s own examples include `tier: pro` and `max_projects: 10`. The application reads `granted_benefits` from the customer state and can use that metadata (for example a max-channels figure) without hardcoding product IDs. Flags are hidden from the customer by default. ([Feature Flag benefit](https://polar.sh/docs/features/benefits/feature-flags); [Check access with customer state](https://polar.sh/docs/integrate/customer-state))

On revocation, the grant disappears from `granted_benefits` and Polar sends `customer.state_changed`. Polar does not, on these pages, automatically change files on the seller’s website or in a desktop app.

### 2.4 Manual grants, without a purchase

Benefits are not tied only to orders. Polar documents granting a benefit to any customer without a purchase, including “to unlock a feature for a trial, compensate a customer, or deliver a deal agreed outside checkout.” A manual grant “lasts until you revoke it.” Dashboard, API (`POST /v1/benefit-grants/`, `DELETE /v1/benefit-grants/{id}`), and Polar’s agent path are documented. The Manage benefits page marks this as **available from API version 2027-01**. Meter Credits cannot be granted this way. ([Manage benefits](https://polar.sh/docs/features/benefits/introduction); [Benefits](https://polar.sh/docs/concepts/benefits))

### 2.5 Official “Trials” are for subscription products

Polar’s [Trials](https://polar.sh/docs/features/subscriptions/trials) page describes “a free period at the start of a **subscription**.” The customer gets the product’s benefits right away. The subscription status is `trialing` until the trial ends. A trial can be set on a recurring product, a Checkout Link, or a Checkout Session, with a length in days, weeks, months, or years. Checkout can require a card up front (charged when the trial ends) or, in the dashboard and from API version 2027-01, skip the card.

What Polar documents when a card-less trial ends without billing details:

1. The subscription moves to Trial ended (`trial_ended`) and “the customer loses access to its benefits.”
2. The customer can add billing details in the Customer Portal; Polar charges them and the subscription becomes `active`.
3. If they don’t, Polar revokes the subscription 14 days after the trial ended.

“Free products never move to `trial_ended`, since nothing is charged after the trial.” Polar can also email a reminder before a trial ends, and can limit each customer to one trial across products (“Prevent trial abuse”).

The Benefits concept page states: “A subscription grants [benefits] while it's `active` or `trialing`, and revokes them when it ends.” A one-time purchase “grants its benefits for good, unless you revoke them when refunding the order.”

**Implication recorded as a fact, not a pick:** Santoyi DAR’s settled price is a one-time $45 purchase with no subscription. Polar’s built-in Trials feature, as documented, applies to **recurring** products. A time limit on a one-time (including $0) Polar product would use the License Keys expiry setting, or a manual grant that is later revoked, rather than the subscription Trials feature.

### 2.6 Customer state

`GET /v1/customers/external/{external_id}/state` returns the customer’s `granted_benefits` (including license-key properties when that benefit is held), `active_subscriptions`, and meter balances. The `customer.state_changed` webhook sends the same object when a benefit is granted or revoked, or when a license key changes. ([Customer state](https://polar.sh/docs/integrate/customer-state))

---

## 3. What comparable audio products do (findings)

### 3.1 REAPER (Cockos)

Official download page: “a free, fully functional 60-day evaluation. No registration or personal details are required.” ([REAPER Download](https://www.reaper.fm/download.php))

Official EULA (`https://www.reaper.fm/license.txt`, opened 2026-12-02): “You may download and use the Software for free for sixty (60) days after installation (‘Trial Period’). … The evaluation copy of the Software is fully functional.” After that period, “If you continue to use this Software after the Trial Period, you are required to purchase a license.”

The official pages opened for this research do not describe a technical lockout, a feature cut, or a change to saved project files after day 60. They also do not describe a “nag screen” as a product feature. Third-party and community write-ups commonly report that REAPER continues to run after 60 days with a short startup reminder; those reports are not official Cockos documentation of intended behavior. The official legal position is that a paid license is required after 60 days.

### 3.2 Ableton Live

Official trial page for Live 12: full Live Suite features, including save and export, for 30 days. No credit card. The user creates or signs into an Ableton.com account; “the trial license will authorize and your 30 day trial will begin.” ([Try Ableton Live 12](https://www.ableton.com/en/trial/))

After 30 days, official wording: “you can still open Live Sets created using the Trial, but you will no longer be able to save or export your work.” The user is not automatically charged. To continue, they buy and separately install and authorize Intro, Standard, or Suite. ([Buying Live after using the free Trial](https://help.ableton.com/hc/en-us/articles/115001085364-Buying-Live-after-using-the-free-Trial))

Project fate, official:

- Sets created in the Trial can later be opened in a purchased edition of the same version or higher.
- If a Set used Suite-only features, opening it in Intro or Standard can disable saving and exporting until those devices are frozen/flattened or a Suite license is used.
- “Once the trial period expires, an unsaved Live Trial Set cannot be saved, even if you purchase a Live license afterward.” Ableton’s stated path for unsaved work is to record or export audio before the trial ends.

Ableton’s EULA also limits a Trial Version to “one time-use per user and per hardware device.” ([Ableton EULA](https://www.ableton.com/en/eula/))

### 3.3 Bitwig Studio

Official support: “The Bitwig Studio trial lets you try out the full version of Bitwig Studio free for 30 days without limitations.” A Bitwig user account is required. The trial needs an internet connection and is “available once per user account and per computer.”

“What happens when my trial expires? You’ll still be able to start Bitwig Studio in demo mode and open your projects, but save and export will be disabled.” ([Bitwig Studio Trial](https://www.bitwig.com/support/shop_license_activation/bitwig-studio-trial-48/))

Bitwig also documents a separate downloadable demo that is “a fully functional version with save and export disabled” (no 30-day full period). ([How can I try Bitwig Studio?](https://www.bitwig.com/support/shop_license_activation/how-can-i-try-bitwig-studio-20/))

### 3.4 FL Studio (Image-Line)

Official download page: “The trial is fully functional and never expires — you can use all features, but saved projects can't be reopened.” “In trial mode FL Studio won’t reopen project files (.flp). You’re able to save and export projects, but once you close FL Studio, your project is locked until you buy an Edition.” Saved projects “are safely stored on your disk and you can reopen them later once you unlocked FL Studio.” ([Download FL Studio](https://www.image-line.com/fl-studio/download))

After purchase: “any projects saved during Trial mode should now be accessible as normal (in the locations in which they were saved).” ([Image-Line knowledge base, answer 879](https://support.image-line.com/action/knowledgebase?ans=879))

This is a never-ending trial with a reopen lock, not a 4-channel or feature-limited free edition, and not a timed drop to read-only.

### 3.5 Waveform Free (Tracktion)

Official product page: “With no track-count restrictions or trial expiry, creators can build ambitious arrangements, record full bands and finish productions at their own pace.” It is described as expandable: paid expansion packs (including a **Multi Channel** pack for custom multi-channel input and output busses) add features later. Official feature copy lists a built-in set of effects, MIDI effects, utilities, and instruments in the Free edition. ([Waveform Free](https://www.tracktion.com/products/waveform-free); [Waveform Free Features](https://www.tracktion.com/products/waveform-free-features))

This is a forever-free, feature-limited (not time-limited) edition. Saved projects remain editable. Buying unlocks extra features; the official pages opened do not describe a lock or a read-only drop.

### 3.6 Cakewalk Sonar Free Tier

Official comparison (updated 2026-10-13): “You can try Cakewalk Sonar for free, with full access to its main features and only a few minor limitations. You can create a free BandLab account; no paid subscription is required to get started.” The Free Tier can “Record, edit, mix, save, and export your projects,” with unlimited audio, MIDI, and instrument tracks. Limits listed vs Membership include one Arranger Track, and no Plugin Oversampling, Track Manager, Jump-to-track, Workspaces, Elastique stretch, POWR dithering, BandLab Sounds, or some bundled plugins. ([Sonar Free Tier vs Membership Tier](https://help.cakewalk.com/hc/en-us/articles/62569737652889-Sonar-Free-Tier-vs-Membership-Tier))

This is a forever-free account-gated tier. The trial, as documented, does not end. Projects stay editable and exportable within the Free Tier’s feature set.

### 3.7 Harrison Mixbus

Official support (17 April 2024): without a paid Mixbus or Mixbus Pro license, the software “runs in Demo mode for your evaluation.” Documented limits: a quiet hiss injected at random on program outputs and file exports (not recorded to tracks); no ADM / Dolby immersive-master export; bundled XT plugin control panels become inaccessible after one minute. The pages opened do not state a time limit after which Demo mode stops working. Applying a paid license removes those Demo limits (and changes which extra processors are active, depending on Mixbus vs Mixbus Pro). ([What are the Demo limitations when evaluating Mixbus?](https://support.harrisonaudio.com/hc/en-gb/articles/18268719120541-What-are-the-Demo-limitations-when-evaluating-Mixbus))

### 3.8 iZotope

Official support (updated 2026-11-21): “A serial number is not needed to demo iZotope software.” The user signs into an iZotope account and chooses Continue/Demo. “For the first 10 days after installation, an unauthorized plug-in can run in Trial mode, which offers full functionality with no restrictions.” After 10 days, “the plug-in will continue to run in Demo mode. In Demo mode, the plug-in's output will insert silence at regular intervals.” “Saving and Exporting will be disabled for standalone applications, such as RX and Ozone, in Trial and Demo mode.” ([How to Demo iZotope Software](https://support.izotope.com/hc/en-us/articles/47669616688781-How-to-Demo-iZotope-Software))

So: account-based, no typed key; plugins stay usable after day 10 with periodic silence; standalone apps cannot save or export even during the 10-day trial.

### 3.9 Plugin Alliance

Official Activation Manual: licensing is account-based and stored in a license file; “No hardware license dongle, special drivers, or serial numbers are required.” “A trial license allows you to try a product for 14 days. Trial licenses are free of charge and fully-functional… A trial license can be activated on up to 99 devices, but it will only be active for 14 days after the first activation.” The in-plugin toolbar shows license type and, for licenses with an expiration date, “the number of days until they expire.” ([Plugin Alliance — Activation Manual](https://support.plugin-alliance.com/hc/en-us/articles/52323590977684-Plugin-Alliance-Activation-Manual))

The official page opened describes the 14-day window clearly. It does not, in the text opened, spell out the post-expiry plugin behavior (for example silence, a lock, or a remaining demo mode). That after-expiry behavior is therefore not invented here.

---

## 4. The three approaches (findings, not a pick)

Each approach states how it would work in Santoyi’s already-settled setup (Auth.js email/password account; Polar for the $45 key; 4-channel trial; local + cloud copies), what Polar documents that can support it, which real products use a similar shape, plain-word trade-offs taken from those facts, and what happens when the trial ends — including saved projects and cloud copies.

Polar does not host or delete Santoyi project files. Any change to a cloud copy would be application behavior. That is stated in each approach rather than assumed.

### A. The free account itself is the trial (no Polar key until purchase)

**How it works.** The user creates a Santoyi DAR account with email and password. That account is marked as a 4-channel trial in the product’s own records (the “entitlements” record already described in `research-auth-payments.md`). There is no Polar license key yet. The website and the desktop app both honor the account: 4 channels, and the user can save. When the user pays $45, Polar issues the paid license key, the key is tied to the same account, and the account’s entitlement becomes full.

This matches Polar’s role as documented for paid unlocks, and it does not require a Polar customer or key to exist before checkout. The 4-channel cap is enforced by the app, not by a Polar key property (Polar has no channel-count field).

**Who uses a similar shape.** Tracktion Waveform Free (forever free, no trial expiry, some features and multi-channel I/O sold as expansions). Cakewalk Sonar Free Tier (free BandLab account, save and export allowed, some features reserved for Membership). FL Studio is related only in that its trial never expires, but FL Studio’s limit is “cannot reopen saved projects,” not a reduced channel count.

**What happens when the trial ends.** In this shape the trial does not end. The 4-channel account remains. Saved projects and cloud copies stay on the account and stay editable, within 4 channels. Paying $45 does not create a new account; it lifts the cap on the same login. Comparable forever-free products leave existing projects open and editable after a later purchase; they do not lock or delete them.

**Upside, as a documented fact.** Sign-up does not depend on Polar being reachable, and a trial user does not have to complete a Polar checkout (even a $0 one) before making music. The pattern is already common in free-tier DAWs that keep save and export working. It matches the wording already in the notes: trial users log in with email and password, and the $45 payment unlocks the full account.

**Downside, as a documented fact.** Until purchase, Polar is not the source of truth for “is this user allowed in?” The desktop app cannot call Polar’s license validate API for a user who has no key; the app has to trust the Auth.js session and the product’s own trial flag (the “account activation” pattern already described in the auth research). A trial user also does not yet appear as a Polar customer unless something else creates that record. This is the gap the earlier research named.

### B. Polar issues a free limited license key at sign-up

**How it works.** At sign-up, Polar is asked to issue a license key that is not the $45 paid key. Polar documents two ways to do that:

1. A **free ($0) product** with a License Keys benefit attached. The user still goes through Polar checkout, but is not asked for a card. They become a Polar customer and receive the benefit, “so your app reads access the same way for free and paid plans.”
2. A **manual grant** of a License Keys benefit to the Polar customer, “to unlock a feature for a trial,” with no order. The grant lasts until it is revoked. (API version 2027-01 for the grant/revoke API; the dashboard path is also documented.)

That trial key can be:

- **Time-limited:** on a one-time $0 product, turn Expires on (N days, months, or years after issue). After that, validate returns 404.
- **Not time-limited, but a different key:** a second License Keys benefit (for example a “trial” benefit vs the “full” benefit on the $45 product). Validate is scoped with `benefit_id`. The 4-channel cap is still application logic keyed off which benefit the key belongs to. Polar has no built-in channel field.
- **Hidden:** Polar can issue the key without showing it in the Customer Portal, which matches the already-settled rule that the user signs in with email and password and the key is tied to the account behind the scenes.

A Feature Flag with metadata (Polar’s own example shape is `max_projects: 10`) can be attached to the same $0 product or granted by hand, if the app is reading customer state rather than only validating a key.

When the user later buys the $45 product, Polar grants the paid License Keys benefit on that order. The app would then treat the paid benefit as full access. What happens to the old trial key (left in place, revoked, or ignored) is not specified in Polar’s trial docs; both keys can exist as separate benefits.

**Who uses a similar shape.** Plugin Alliance issues a free, fully functional **trial license**, active for 14 days after first activation, stored in an account license file rather than typed as a serial. Ableton and iZotope also authorize a time-limited trial through an account (“the trial license will authorize”; “a serial number is not needed”). Polar itself documents license keys on free products, optional expiry on one-time keys, and manual grants for a trial of a feature.

**What happens when the trial ends.** If the free key has **no expiry** (a lasting 4-channel key), the trial does not end, same as A, except Polar remains in the path for every trial user. If the free key **expires** or the grant is **revoked**, Polar stops validating it (`404` / the grant leaves `granted_benefits`). Polar does not delete project files or cloud copies. The application then has to apply one of the end-states seen in other products: stay at 4 channels (Waveform / Sonar style, if a fallback flag remains), become read-only (Ableton / Bitwig: projects can be opened, save and export stop), or lose plugin-style access (Plugin Alliance’s trial “will only be active for 14 days”; post-expiry behavior was not spelled out on the page opened). Those end-states are not chosen by Polar automatically.

**Upside, as a documented fact.** Trial and paid users are both Polar customers with benefits, so the same validate or customer-state check can be used on the website and in the desktop app. Expiry, revocation, activation limits, and “one trial per customer” (on Polar subscriptions; see C) are Polar-hosted. A hidden key can stay behind the email/password login.

**Downside, as a documented fact.** Every trial sign-up depends on Polar (a $0 checkout or a grant API). Polar keys cannot express “4 channels” by themselves; the app still enforces the cap. A $0 checkout is an extra step compared with an account-only sign-up. Manual grants that should expire need a later revoke; Polar’s automatic day/month/year expiry applies to one-time License Keys, not to a Feature Flag on its own.

### C. A time-limited full trial, then it drops (to 4 channels or to read-only)

**How it works.** For a limited time the account can use the full product (all channels, save and export). When the time is up, access falls back. Two end-states appear in official audio-product pages, and both can be described without picking one:

- **Read-only after the clock:** the user can still open saved projects but cannot save or export. This is the official Ableton Live 30-day trial and the official Bitwig Studio 30-day trial (Bitwig: “demo mode,” save and export disabled).
- **Drop to a reduced but still working free tier:** the user keeps an account that can still save and export, but only with the free limits (in Santoyi’s notes, 4 channels). Forever-free tiers such as Waveform Free and Sonar Free are documented as starting limited, not as a full period that later shrinks. Official pages opened for this research did not show a current major DAW whose documented policy is “full access for N days, then automatically become a limited free edition.” That drop-to-4-channels end-state is therefore a combination of a timed full trial (Ableton/Bitwig/Polar) with a lasting free tier (Waveform/Sonar), not a single named vendor’s published policy.

**What Polar documents that can create a time limit:**

- Polar’s official **Trials** feature: only on a **subscription** product. Benefits are granted while `trialing` and revoked when the trial ends (card-less: status `trial_ended`, benefits already lost; subscription revoked 14 days later if no payment). That would take access away unless a separate lasting free benefit (a $0 product or a lasting flag) is also held, which is how a “drop to 4 channels” could be built from Polar’s documented parts. Santoyi’s settled price is a one-time purchase, not a subscription; using this Polar feature would mean adding a recurring product, which is a pricing-model change relative to the notes, not a hidden switch on the $45 one-time item.
- A time limit **without** a subscription: a one-time License Keys benefit with Expires set (including on a $0 product), or a manual grant later revoked. After expiry or revoke, the app applies read-only or the 4-channel fallback.

**Who uses a similar shape.** Ableton Live (30 days full, including save and export; then open-but-no-save-or-export; files stay on disk; purchase is a separate install/authorize; unsaved work cannot be saved after expiry). Bitwig Studio (same 30-day then demo/read-only pattern; also offers an immediate no-save demo). iZotope (10-day full plugin trial, then periodic silence; standalone apps already cannot save or export during the trial). Plugin Alliance (14-day full trial license). Polar subscription trials (benefits revoked at the end unless the customer pays). REAPER is a timed full evaluation in the EULA, but official pages opened do not document a feature drop or a read-only mode after day 60.

**What happens when the trial ends.**

- **If the end-state is read-only (Ableton / Bitwig):** official behavior is that existing projects can still be opened, but save and export stop. Files are not deleted. In Ableton, unsaved work cannot be saved after expiry, even after a later purchase; already-saved Trial sets can be opened in a paid edition. Mapped factually to Santoyi: Polar would not delete the cloud copy; whether the website or the desktop app would still allow saving that cloud copy is not decided in the notes and would be application behavior following this pattern.
- **If the end-state is a 4-channel free tier:** official forever-free DAWs keep save and export. A project that used more than 4 channels during a full trial is a case those products do not document for Santoyi. Ableton does document a related case: a Trial set that used Suite-only features can open in a smaller paid edition, but saving and exporting stay off until those features are removed or a matching license is used. Polar would revoke or expire the “full” benefit and, if a free 4-channel benefit still exists, leave that grant in place. Project files would remain unless the app deletes them; Polar does not.

**Upside, as a documented fact.** The user can try the full 16-channel product before paying, which is the stated purpose of Ableton’s and Bitwig’s trials (“try out the full version… without limitations”). Official products in this shape leave already-saved files on the computer after the clock runs out, rather than erasing them. Polar can host the clock (subscription trial, or an expiring one-time key).

**Downside, as a documented fact.** Polar’s first-party Trials feature is for subscriptions, and Santoyi’s settled price is one-time. A read-only ending, as officially used by Ableton and Bitwig, means the user cannot keep working on or exporting the song until they pay (and, in Ableton, unsaved work is lost). A drop to 4 channels for a project that already used more than 4 is not documented as a standard DAW policy on the pages opened. A timed full trial also has to be limited per person if repeat trials are a concern; Polar documents that abuse check on subscriptions, not on one-time $0 keys.

---

## 5. Side-by-side (facts only)

| | A. Account is the trial | B. Polar issues a free key | C. Timed full trial, then drop |
| --- | --- | --- | --- |
| Polar key during trial | None, until $45 purchase | Yes: $0 product or manual grant | Yes, if Polar hosts the clock; or an app-side clock plus a later revoke |
| 4-channel cap | App flag on the Auth.js account | App logic from `benefit_id` or feature-flag metadata (Polar has no channel field) | During the clock: no cap. After: either 4-channel flag remains, or save/export are turned off |
| Does the trial end? | No, in this shape | Only if the key expires or the grant is revoked | Yes, after the set period |
| Saved projects / cloud copies at “end” | Still editable, 4 channels; Polar is not in the path | Polar does not delete files; the app applies stay-limited, read-only, or lock | Ableton/Bitwig: files remain, save and export stop. A 4-channel fallback would keep save/export if the app leaves a free benefit in place |
| Polar official Trials feature | Not used | Not required | Documented only for subscription products |
| Closest official examples | Waveform Free; Cakewalk Sonar Free Tier | Plugin Alliance 14-day trial license; Polar free products and manual grants; Ableton/iZotope account-authorized trials | Ableton Live 30-day then no save/export; Bitwig 30-day then demo mode; Polar subscription trials revoke benefits |

---

## 6. Sources opened for this research

Polar:

- https://polar.sh/docs/features/benefits/license-keys
- https://polar.sh/docs/features/benefits/validate-license-keys
- https://polar.sh/docs/concepts/benefits
- https://polar.sh/docs/features/benefits/introduction
- https://polar.sh/docs/features/benefits/feature-flags
- https://polar.sh/docs/features/pricing-models
- https://polar.sh/docs/features/fixed-pricing
- https://polar.sh/docs/features/subscriptions/trials
- https://polar.sh/docs/integrate/customer-state

Audio products:

- https://www.reaper.fm/download.php
- https://www.reaper.fm/license.txt
- https://www.ableton.com/en/trial/
- https://help.ableton.com/hc/en-us/articles/115001085364-Buying-Live-after-using-the-free-Trial
- https://www.ableton.com/en/eula/
- https://www.bitwig.com/support/shop_license_activation/bitwig-studio-trial-48/
- https://www.bitwig.com/support/shop_license_activation/how-can-i-try-bitwig-studio-20/
- https://www.image-line.com/fl-studio/download
- https://support.image-line.com/action/knowledgebase?ans=879
- https://www.tracktion.com/products/waveform-free
- https://www.tracktion.com/products/waveform-free-features
- https://support.harrisonaudio.com/hc/en-gb/articles/18268719120541-What-are-the-Demo-limitations-when-evaluating-Mixbus
- https://support.izotope.com/hc/en-us/articles/47669616688781-How-to-Demo-iZotope-Software
- https://support.plugin-alliance.com/hc/en-us/articles/52323590977684-Plugin-Alliance-Activation-Manual
- https://help.cakewalk.com/hc/en-us/articles/62569737652889-Sonar-Free-Tier-vs-Membership-Tier

Related project files: `notes.md` (trial, Polar, Auth.js, no-subscription price); `research-auth-payments.md` (trial-key gap; account entitlement vs license key).

---

**No pick.** This file records findings only. Luis decides how the 4-channel trial works without a paid Polar key.
