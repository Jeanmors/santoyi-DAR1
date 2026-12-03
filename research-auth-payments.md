# TOP-TWO SHORTLIST (added 2026-12-02 at Luis's request; he asked for a ranked pick)

Criteria: fit for a solo, self-taught developer building a web DAW at santoyi.com/DAR1 with email/password trial (4-channel) and full accounts unlocked by a one-time $45 payment.

1. **Login/auth: Supabase Auth.** Hosted and open source (MIT), with email/password sign-up, verification, and password reset built in, a free tier of 50,000 monthly users, and the same login session usable by the desktop app.
2. **Payments: Polar.** Merchant of record that supports one-time purchases and issues license keys out of the box (covering both the web unlock and the downloadable ZIP), handles sales tax/VAT for you, and costs nothing monthly on Starter ($2.75 fee on a $45 sale).

Known caveats from the findings: Supabase Free pauses projects after 1 week of inactivity (Pro is $25/mo); Polar Starter takes 5% + 50 cents per sale, plus 1.5% on non-US cards.

---

# RESEARCH FINDINGS (full detail below the shortlist)

**Document type:** labeled research findings (neutral facts, published tradeoffs, costs/fees, licenses).  
**Not included:** recommendations, “best choice,” “you should,” or architectural picks.  
**Date compiled:** 2026-12-02 (America/Los_Angeles). Figures are as published on the official pages opened on that date; vendors change prices.  
**Product context (from project notes, not a decision):** Santoyi is the company (santoyi.com). DAR1 is the first product, at santoyi.com/DAR1. Dual delivery: a $45 one-time ZIP download for macOS and Windows, plus a login-based online web version. Email/password accounts for a 4-channel trial and for full users. A $45 one-time card payment unlocks full access. Preference stated in the notes: open source where possible; Luis makes the final architectural decisions.

Every number and product claim below is taken from a page actually opened for this research. Sources are linked inline. Where a public page left a detail unclear, that gap is stated instead of filled in.

---

## Contents

1. [How a login + payment system typically fits together](#1-how-a-login--payment-system-typically-fits-together)
2. [Auth options](#2-auth-options)
3. [Payment options](#3-payment-options)
4. [Plain-language primers](#4-plain-language-primers)
5. [Example minimal stacks (examples, not recommendations)](#5-example-minimal-stacks-examples-not-recommendations)
6. [Glossary](#6-glossary)
7. [Source list](#7-source-list)

---

## 1. How a login + payment system typically fits together

These are three separate jobs. Most of the products below handle one of them, not all three.

| Job | What it does in this product shape |
| --- | --- |
| **Authentication (login)** | Create an account with email and password, verify email, reset password, keep a session so the same person can use the web app and (if designed that way) the desktop app. |
| **Entitlements (what the account is allowed to do)** | A flag or record on the account: “trial, 4 channels” vs “full, paid.” Auth products generally store users and sessions; they do not, by themselves, know that $45 was paid. That flag is usually written by the seller’s own code after a payment event. |
| **Payments** | Take a card (or other method) for a one-time $45 charge, and notify the seller’s system when the payment succeeds, fails, is refunded, or is disputed. |

**Gating a downloadable desktop app** is not a built-in feature of most auth servers. Two patterns appear in the official docs of the payment and license products reviewed here:

- **Account activation.** The desktop app signs the user into the same auth system as the website. The seller’s server looks up the account’s entitlement (trial vs paid) and allows or limits features. The ZIP can still be downloaded; the running app checks the account (or a cached license) rather than relying only on “whoever has the file.”
- **License key.** After a successful payment, a key is created and shown or emailed to the buyer. The desktop app sends that key to a license API (the seller’s own, or a vendor’s). [Polar documents a built-in License Keys benefit](https://polar.sh/docs/features/benefits/license-keys) with prefix, expiry, activation limits, usage quotas, validation, rotation, and revocation. [Stripe](https://docs.stripe.com/webhooks) and [Paddle](https://www.paddle.com/pricing) document payment webhooks/notifications; those events are commonly used to issue a key from the seller’s own code. This research did not find a first-party “license keys” product on the official Stripe or Paddle pages opened.

Both patterns can coexist (an account that also holds a key). Trial users can have an account with a “trial” entitlement and no key, or a key that only unlocks 4 channels — that choice is application logic, not something the auth or payment vendor decides.

---

## 2. Auth options

### 2.1 Supabase Auth

- **What it is:** The authentication component of [Supabase](https://supabase.com/docs/guides/auth), a hosted (or self-hosted) backend that also includes Postgres, storage, and other services. Auth can be used on its own inside a Supabase project; unused products are described as costing nothing.
- **License:** The Auth service source is [MIT](https://raw.githubusercontent.com/supabase/auth/master/LICENSE).
- **Self-host vs hosted:** Both. [Supabase’s pricing FAQ](https://supabase.com/pricing) states you can self-host with the Docker setup or the Supabase CLI. Hosted plans are Free, Pro, Team, and Enterprise.
- **Language / runtime:** The Auth service is a standalone API used from official client libraries (JavaScript and others are documented). It is not a library you drop into your app’s process in the same way Better Auth or Auth.js are.
- **Email/password:** [Documented and enabled by default](https://supabase.com/docs/guides/auth/passwords). Sign-up (`signUp`), sign-in (`signInWithPassword`), and password reset (`resetPasswordForEmail`) are provided. On hosted projects, email verification before sign-in is true by default; on self-hosted / local it is false by default and configurable.
- **Email verification / password reset:** Both are part of the password-auth flow. Reset is documented as not revealing whether an account exists (anti-enumeration). Signup confirmation and password reset require an SMTP server to send mail. Custom SMTP is listed as included on Free, Pro, Team, and Enterprise.
- **Password storage:** [Supabase Auth stores bcrypt hashes](https://supabase.com/docs/guides/auth/password-security) with a random salt in `auth.users.encrypted_password`. Only hashes are stored. Leaked-password protection (HaveIBeenPwned) is listed as included on Pro and above, not on Free.
- **Hosted pricing (as of 2026-12-02, [supabase.com/pricing](https://supabase.com/pricing) and [MAU billing docs](https://supabase.com/docs/guides/platform/manage-your-usage/monthly-active-users)):**
  - **Free:** $0/month. 50,000 monthly active users (MAUs) included. Free projects are paused after 1 week of inactivity. Limit of 2 active projects. 500 MB database, 5 GB egress, community support. Cannot remove Supabase branding from emails. Auth audit logs: 24 hours.
  - **Pro:** from $25/month. 100,000 MAUs included, then $0.00325 per MAU. Pro and Team include $10/month in compute credits covering one Micro instance; additional projects add compute (Micro listed at $10/month). Email support, 7-day auth audit logs, leaked password protection, customizable session features. Advanced MFA (phone): $75/month for the first project, then $10/month per additional project. SAML SSO: 50 included, then $0.015 per MAU.
  - **Team:** from $599/month; same MAU overage as Pro, plus SOC2 and ISO 27001, HIPAA as a paid add-on, priority support.
  - **Enterprise:** custom.
  - A MAU is a distinct user who signs in or refreshes a token during the billing cycle, counted once per cycle.
- **Desktop / license-key gating:** No first-party license-key product was found on the pages opened. The same Auth session/JWT can be checked by a desktop app against the Supabase project; paid vs trial would be a record in the database (or similar) that the seller’s code updates after payment.

### 2.2 Better Auth

- **What it is:** A [framework-agnostic TypeScript authentication and authorization framework](https://better-auth.com/docs/introduction) that runs in the seller’s own application. Built-in email/password, social login, and a plugin ecosystem (2FA, passkeys, SSO, and others are listed).
- **License:** [MIT](https://github.com/better-auth/better-auth/blob/main/LICENSE.md).
- **Self-host vs hosted:** Self-hosted in the sense that it is a library in your app (or can run as a standalone auth server, per [their comparison page](https://better-auth.com/docs/comparison)). There is no vendor-hosted “Better Auth Cloud” pricing page in the materials opened. User data is stored in a database you configure (SQLite, PostgreSQL, MySQL, and others are documented).
- **Language / runtime:** TypeScript / JavaScript (Node and similar JS runtimes).
- **Email/password:** [Built in](https://better-auth.com/docs/authentication/email-password); must be enabled with `emailAndPassword.enabled: true`. Default password length: at least 8 characters, max 128.
- **Email verification / password reset:** [Both documented](https://better-auth.com/docs/concepts/email). Verification and reset emails are sent by a function *you* provide (any transactional email provider). Options include send-on-signup, require verification before login, and `sendResetPassword`.
- **Password storage:** Default hasher is **scrypt** (natively supported by Node.js). The docs cite OWASP guidance that scrypt is an option if Argon2id is not available, and show how to plug in Argon2id via custom `hash` / `verify` functions.
- **Hosted pricing:** None found; software cost is $0 under MIT. Operating cost is whatever it costs to run the app, database, and email sending.
- **Desktop / license-key gating:** Same as other libraries: the app can issue sessions/tokens your desktop client validates. No first-party license-key product was found on the pages opened.

### 2.3 Casdoor

- **What it is:** An open-source identity and access management (IAM) / SSO server supporting OAuth 2.0, OIDC, SAML, CAS, LDAP, RADIUS, and SCIM. [Official positioning](https://www.casdoor.com/pricing): login, SSO, MFA, permissions. Self-host as a single Go binary plus a database, or use Casdoor Cloud (a dedicated managed instance).
- **License:** [Apache License 2.0](https://raw.githubusercontent.com/casdoor/casdoor/master/LICENSE) for the open-source edition. [GitHub / pricing pages](https://www.casdoor.com/pricing/self-hosted) state that directories named `ee` hold commercial/enterprise features under a separate Casdoor Enterprise License; without a license key those features stay off and Casdoor runs as the open-source edition.
- **Self-host vs hosted:** Both. Open-source self-host is described as free, including production use, with no license key required. Optional self-hosted Commercial license: **$799/year** per production deployment. Enterprise license: **$1,799/year** per production deployment. License is checked offline; when the term ends, paid features stop and the open-source edition keeps running with its data.
- **Language / runtime:** Go backend plus a React frontend, as described in the [GitHub project](https://github.com/casdoor/casdoor). Databases mentioned: MySQL, PostgreSQL, and others; all-in-one Docker uses SQLite (described as not for production).
- **Email/password:** [Casdoor Cloud plan table](https://www.casdoor.com/pricing) lists “Passwords, magic links and one-time codes” on every Cloud plan, plus passkeys, MFA (TOTP, SMS, or email), and 75+ social providers.
- **Email verification / password reset:** Cloud plans include hosted login and sign-up pages and the ability to use your own email provider. Detailed self-host SMTP/reset steps were not fully opened in this pass; the product clearly treats email as a first-class sign-in factor.
- **Hosted pricing — Casdoor Cloud (dedicated instance, no per-MAU fees), [casdoor.com/pricing](https://www.casdoor.com/pricing):**
  - Free trial credit: **$4 for 30 days**.
  - **Basic:** $9/month, or **$6.67/month billed yearly ($80/year)**, or $0.018/hour pay-as-you-go. Regions: Singapore or Japan. 1 organization, 10 applications, 7-day audit logs. Suggested size (guidance, “never throttled”): up to 10,000 MAU.
  - **Premium:** $25/month, or **$16.67/month billed yearly ($200/year)**. Custom domain, remove branding, 10 organizations, 90-day logs, all 23 regions, 8x5 support.
  - **Enterprise:** $59/month, or **$37.50/month billed yearly ($450/year)**. Unlimited organizations, 5 custom domains, 1-year logs, a staging instance, priority 8x5 support.
  - **Enterprise HA:** custom, annual contract, 99.9% monthly uptime SLA.
  - MAU: unlimited, no per-user fees on all listed Cloud plans. Cloud is HTTPS-only; built-in LDAP and RADIUS servers (own ports) need a self-hosted deployment, per the pricing page.
- **Desktop / license-key gating:** Casdoor is an IdP (OIDC/OAuth/SAML). A desktop app can be a confidential or public OAuth/OIDC client and then check entitlements in the seller’s API. No first-party software-license-key feature was found on the pages opened.

### 2.4 Keycloak

- **What it is:** An [open-source identity and access management server](https://www.keycloak.org/) providing login, single sign-on, identity brokering, social login, user federation (LDAP/Active Directory), an admin console, and an account console. Protocols: OpenID Connect, OAuth 2.0, and SAML 2.0. Latest docs set opened: **26.8.2**.
- **License:** [Apache License 2.0](https://raw.githubusercontent.com/keycloak/keycloak/main/LICENSE.txt) for upstream Keycloak.
- **Self-host vs hosted:** Upstream Keycloak is self-hosted (no Keycloak-operated public cloud was found on keycloak.org). You pay for your own infrastructure and operations. A commercial distribution, **Red Hat build of Keycloak**, is documented as included in certain Red Hat subscriptions (Runtimes, OpenShift, Application Foundations, and bundles that include those) and is [not sold as a standalone product](https://access.redhat.com/kb/7044244). There is no Red Hat-managed Keycloak-as-a-service offering in that article.
- **Language / runtime:** Java (server distribution / container image documented on keycloak.org).
- **Email/password:** Built-in user accounts with passwords; users can change passwords in the account console.
- **Email verification / password reset:** The [Server Administration Guide](https://www.keycloak.org/docs/latest/server_admin/index.html) documents SMTP settings for a realm (used to verify email addresses and for forgotten passwords) and a “Forgot password” switch on the Login tab. Host and From must be set for reset mail to send.
- **Hosted pricing:** None for upstream Keycloak. Optional paid path is a Red Hat subscription that includes the Red Hat build, priced by Red Hat (not listed as a simple public per-user fee on the pages opened).
- **Desktop / license-key gating:** Same IdP pattern as Casdoor (OIDC/SAML client in the desktop app, entitlement checked separately). No first-party license-key product was found.

### 2.5 Ory Kratos (and Ory Network)

- **What it is:** [Ory Kratos](https://www.ory.com/kratos) is a headless, API-first identity and user management system: self-service login and registration (username/email + password, social login, passwordless, TOTP, and more), MFA (FIDO2, WebAuthn, TOTP), account recovery, and custom identity schemas. It does not ship a mandatory login UI (you bring a UI or use Ory Elements). Related Ory components (Hydra for OAuth2/OIDC, Keto for permissions) are separate services.
- **License:** Open-source Kratos is [Apache 2.0](https://www.ory.com/kratos) (stated on the official product page). A commercial **Ory Enterprise License (OEL)** is a separate, custom-priced, self-hosted edition with additional features and support.
- **Self-host vs hosted:** Both. Self-host OSS at no license fee. OEL and an “Ory Continuous Security License” are listed as custom quote on [ory.com/pricing](https://www.ory.com/pricing). Hosted service: **Ory Network**.
- **Language / runtime:** Go services (cloud-native / container deployment is the official model). Headless API; your UI can be any stack.
- **Email/password:** Documented as a built-in self-service method, along with recovery (account recovery / reset) and verification flows.
- **Email verification / password reset:** Part of Kratos’s self-service flows (registration, verification, recovery). You configure an email courier / SMTP (or the managed Network equivalent).
- **Hosted pricing — Ory Network ([ory.com/pricing](https://www.ory.com/pricing), [usage billing docs](https://www.ory.com/docs/console/usage-billing)):**
  - Billing meter is **average Daily Active Users (aDAU)**, not MAU: total active users per day in the month, divided by days in the month. A user active every day is about 1 aDAU; a user active once a month is about 0.03 aDAU.
  - **Developer:** Free, described as for testing / proof of concept (the product page invites developers to run test and integration systems).
  - **Production:** **$770/year**. 1 production environment and 3 staging environments. **$0.14 per aDAU per month.** Included monthly usage credit: **$21.00**. M2M tokens: $0.007 each. Permission checks: $0.000090 each.
  - **Growth:** **$9,350/year**. 2 production and 5 staging environments. **$0.12 per aDAU per month.** Included monthly credit: **$255.00**. M2M tokens $0.006; permission checks $0.000085. B2B SSO (OIDC only) is listed on Growth.
  - **Enterprise:** custom, 99.99% uptime SLA, multi-region, and related items listed on the pricing page.
  - Usage invoices are monthly even if the plan is paid annually. Unused usage credits do not carry over.
- **Desktop / license-key gating:** Sessions are native (Kratos is described as handling authentication directly, with OAuth added if needed via Hydra). Entitlements/license keys would live in the seller’s application or a payment vendor.

### 2.6 authentik

- **What it is:** An open-source identity provider supporting OIDC, SAML, LDAP, SCIM, RADIUS, Kerberos, and a proxy. [Official pricing page](https://goauthentik.io/pricing/) also lists OpenID Certification, web-based RDP/SSH access, and B2B/B2C use cases.
- **License:** The main project is [MIT](https://raw.githubusercontent.com/goauthentik/authentik/main/LICENSE), with an important split: content under `authentik/enterprise/` is under a separate enterprise license; the website directory is CC BY-SA 4.0. The FAQ states that existing open-source features will not be moved to enterprise-only.
- **Self-host vs hosted:** Self-host only for now. Official FAQ: “We do not currently provide a hosted version of authentik.” Installation is described via containers or an AWS CloudFormation template.
- **Language / runtime:** Official docs describe running it as containers (or a CloudFormation template). This research did not re-open a separate language page beyond the license and pricing materials.
- **Email/password:** Core IdP functionality (passwords plus MFA and standard protocols). Customer/workforce account types are defined in the pricing FAQ.
- **Email verification / password reset:** Standard IdP email flows apply when SMTP is configured (same category as Keycloak/Casdoor; the full SMTP guide was not re-copied here).
- **Pricing ([goauthentik.io/pricing](https://goauthentik.io/pricing/)):**
  - **Open Source:** Free. Community Discord, no vendor support.
  - **Enterprise:** billed **annually**. **$5 per workforce/internal user per month** and **$0.02 per customer/external user per month**. Agent and service accounts included. Ticket-based support for subscriptions over $1,000. Billing is based on **total registered accounts, not MAUs**. Disabled users, service accounts, and agent accounts do not count toward the limits. Unused workforce capacity does not cover customer seats, and vice versa.
  - **Enterprise Plus:** custom contracts, invoice billing, SLAs, volume discounts, multi-instance, FIPS/FedRAMP-oriented compliance as listed.
- **Desktop / license-key gating:** IdP pattern (OIDC/SAML). No first-party software license-key product was found on the pages opened.

### 2.7 Lucia (status)

- **What it is / was:** A TypeScript auth library. The official site, [lucia-auth.com](https://lucia-auth.com/), states: **“Lucia was deprecated in March 2025.”** The site was updated in July 2026. The project now points to a single-file session implementation, `code/auth_session.ts`, as a replacement for the npm package, plus an “Auth Book.” It is no longer a maintained drop-in auth framework. This is recorded as a status finding, not a suggestion to use or avoid it.

### 2.8 Auth.js (formerly NextAuth.js)

- **What it is:** An open-source authentication library for JavaScript frameworks (Next.js and others), documented at [authjs.dev](https://authjs.dev/getting-started/authentication/credentials).
- **License:** [ISC](https://raw.githubusercontent.com/nextauthjs/next-auth/main/LICENSE).
- **Self-host vs hosted:** A library in your app. No Auth.js-operated hosted IdP was found. Optional database adapters exist; the Credentials provider, by default, “does not persist data in the database.”
- **Language / runtime:** TypeScript / JavaScript.
- **Email/password:** Supported via the **Credentials** provider. You define the form fields and an `authorize()` function that checks the password and returns a user object or `null`. The official docs state that **you** provide password hashing, rate limiting, and password-reset logic; they are not built in the way they are in Supabase Auth or Better Auth. The docs also say the project considers OAuth, magic links, or WebAuthn more modern, but has no plans to remove Credentials.
- **Email verification / password reset:** Not bundled with Credentials. Magic-link / email providers exist separately and, per Auth.js docs, need a database to store verification tokens.
- **Hosted pricing:** None; ISC-licensed library. Operating cost is your app, database, and email.
- **Desktop / license-key gating:** You would issue whatever session/JWT your Auth.js config is set to, and check entitlements in your own API.

### 2.9 ZITADEL

- **What it is:** An identity platform (login, password, passkeys, OTP, OIDC, SAML, multi-organization / multi-tenant, APIs and a hosted login UI). Offered as [ZITADEL Cloud](https://zitadel.com/pricing) or [self-hosted](https://zitadel.com/docs/legal/service-description/cloud-service-description).
- **License:** The open-source project is [GNU Affero General Public License v3 (AGPLv3)](https://raw.githubusercontent.com/zitadel/zitadel/main/LICENSE). A commercial Enterprise license is described as replacing AGPL for self-hosted Enterprise customers.
- **Self-host vs hosted:** Both. Cloud is fully managed (hosting, backup, scaling). Self-host: you run infrastructure, SMTP/SMS, domains, and certificates; ZITADEL documents that Cloud trial SMTP/SMS/domain are limited and that production setups use your own providers.
- **Language / runtime:** Public project materials describe it as a self-hosted / cloud identity service; a separate language page was not re-opened in this pass.
- **Email/password:** Listed as a core authentication factor on Cloud Pro and Enterprise pages (password, passkeys, 2FA, device flow).
- **Email verification / password reset:** Part of the login platform; production email is via a provider you configure.
- **Hosted pricing (pages opened 2026-12-02):**
  - [zitadel.com/pricing](https://zitadel.com/pricing) lists a **US$ 0/month** Cloud entry with “all security features,” data residency options (EU, US, Switzerland, Australia), unlimited stored users and organizations, **100 Daily Active Users**, 3 identity providers, and custom workflows.
  - **Cloud Pro** is described as self-serve, pay-as-you-go, credit card, [month-to-month](https://help.zitadel.com/zitadel-cloud-pro-vs.-enterprise-which-plan-is-right-for-you). [The official calculator](https://zitadel.com/pricing/detail) shows a **$100/month base fee** paid upfront, **25,000 Daily Active Users (DAU) included**, then a **unit price of $50** for DAU usage above the included amount. Also listed: 1 custom domain included then $50; Extended Support and SLA $999; 3 external IDP connections included then $100; 500,000 Management API requests included then $100; 3 administrators included then $20. Usage items are billed at period end.
  - **Important gap:** the calculator labels DAU overage as “Unit Price $50” but the pages opened for this research **do not clearly state how many DAU make up one billed unit**. That figure is therefore not invented here. Official DAU definition is a “sum of DAUs” model: each unique user who logs in, refreshes a token, or performs service-user auth counts once per day; the monthly bill sums those daily counts ([ZITADEL help article, 30 April 2026](https://help.zitadel.com/how-is-daily-active-users-calculated)). That is different from both MAU and Ory’s *average* DAU.
  - **Cloud / self-hosted Enterprise:** custom, minimum annual contract, no DAU/MAU-based price in the base (unlimited users included in the Enterprise base, per the metrics article). Self-hosted Enterprise adds a commercial license, support SLAs, and a Technical Account Manager. Exact dollar minimums were not published on the pages opened.
- **Desktop / license-key gating:** IdP / API pattern. No first-party software license-key product was found.

### 2.10 Side-by-side (facts only)

| Option | License (core) | Hosted? | Self-host? | Typical runtime | Email/password built in? | Verification and reset built in? | Hosted cost shape (opened 2026-12-02) |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Supabase Auth | MIT | Yes | Yes (Docker/CLI) | Hosted API + client SDKs | Yes | Yes (SMTP required) | Free: 50k MAU; Pro from $25/mo, 100k MAU then $0.00325 |
| Better Auth | MIT | No vendor cloud found | Library in your app | TypeScript | Yes (must enable) | Yes, via your email sender | No product fee |
| Casdoor | Apache-2.0 (+ optional paid EE) | Yes (Cloud) | Yes | Go + React | Yes | Yes (email provider configurable) | Cloud from $6.67/mo yearly, no MAU fee; optional self-host licenses $799 / $1,799 per year |
| Keycloak | Apache-2.0 | No official public cloud found | Yes | Java | Yes | Yes (SMTP + “Forgot password”) | Infra only; optional Red Hat subscription |
| Ory Kratos | Apache-2.0 (+ custom OEL) | Yes (Ory Network) | Yes | Go, headless API | Yes | Yes (self-service flows) | Network: free Developer; Production $770/year + $0.14/aDAU/mo |
| authentik | MIT (+ separate enterprise dir) | No (official FAQ) | Yes | Containers | Yes | Yes when SMTP configured | OSS free; Enterprise $5 workforce + $0.02 customer, per user/month, billed annually |
| Lucia | n/a (deprecated Mar 2025) | n/a | n/a | n/a | n/a | n/a | Not a maintained product |
| Auth.js | ISC | No | Library in your app | TypeScript | Credentials: you implement checks | You implement reset/verify | No product fee |
| ZITADEL | AGPLv3 (+ commercial option) | Yes | Yes | Cloud or self-hosted service | Yes | Yes (configure email for production) | $0 entry with 100 DAU; Pro calculator: $100/mo base, 25,000 DAU included, $50/unit overage (unit size not clearly published) |

---

## 3. Payment options

**Merchant of record (MoR)** means the payment company is the legal seller to the customer: it typically calculates, collects, and remits sales tax / VAT / GST in supported places, and often handles more of fraud, disputes, and buyer billing support. **You as merchant of record** means you are the seller: the processor moves money, and tax registration, collection, filing, and audits generally remain yours (unless a separate tax product only *helps* you calculate and file).

### 3.1 Stripe (Checkout and fees)

- **What it is:** A payments platform. You (or your company) are the merchant of record unless you also turn on [Stripe Managed Payments](https://stripe.com/managed-payments) (see below). [Checkout](https://docs.stripe.com/payments/checkout) is a pre-built payment UI: a Stripe-hosted full page, an embedded form, or Elements. It supports one-time and subscription payments.
- **One-time purchases:** Yes. Checkout Sessions are documented for one-time payments.
- **License keys:** No first-party license-key product was found. [Webhooks](https://docs.stripe.com/webhooks) are the official way to hear about successful payment (checkout completed and related events are in Stripe’s event catalogs) and then grant access or issue a key in your own code. Endpoints must be public HTTPS; Stripe signs payloads; you verify the signature; Stripe documents a default 5-minute replay tolerance and asks the endpoint to return 2xx quickly.
- **Fees — standard US online card pricing, [stripe.com/pricing](https://stripe.com/pricing) as opened 2026-12-02:**
  - **2.9% + 30 cents** per successful transaction for **domestic cards**.
  - **+0.5%** for manually entered cards.
  - **+1.5%** for **international cards**.
  - The pricing page also mentions an additional fee **if currency conversion is required**; the exact percentage was not clearly extractable from the text version of that section, so it is not stated here.
  - **No setup fees, monthly fees, or hidden closure fees** are claimed for standard pricing.
  - **Refunds (standard pricing):** no Stripe fee for issuing refunds except possibly when bank transfers are used; **original processing, Connect, and currency-conversion fees are not returned**.
  - Custom / interchange-plus pricing exists for large volume.
- **Worked example (arithmetic only, US domestic card, $45.00, no tax, no currency conversion, standard pricing):** 2.9% x $45 = $1.305, plus $0.30 = **$1.605** Stripe fee; **$43.395** would be left before any other costs.
- **PCI:** Stripe states it is a PCI Level 1 Service Provider, and that using its libraries lets you collect payment information “without sensitive data ever hitting your servers.” See the primer below and [Stripe’s security guide](https://docs.stripe.com/security/guide).
- **Stripe Tax vs Managed Payments:** Official FAQ: with **Tax**, you remain merchant of record and keep tax liability; Tax automates calculation and helps with registration and filing; you remain responsible for remittance and audits. With **Managed Payments**, Stripe (via Link) becomes merchant of record for those transactions.

### 3.2 Stripe Managed Payments (merchant of record, on Stripe)

- **What it is:** Stripe’s merchant-of-record offering for digital goods and software, built on Stripe’s infrastructure. [Official page](https://stripe.com/managed-payments): tax collection and remittance in 80+ countries, fraud and dispute handling, 24/7 multilingual customer support via Link, and transaction-level control (it can be applied to some markets or products and not others).
- **Fee:** Official FAQ: **adds 3.5% per successful transaction to your standard Stripe processing fees.** That fee is described as including global indirect tax (sales, VAT, GST), fraud prevention, dispute responses, and transaction-level support through Link. Optional products like Billing and local payment methods are separate. No setup fees or monthly minimums.
- **Worked example (arithmetic only, US domestic card, $45.00, no tax):** standard 2.9% + 30 cents ($1.605) **plus** 3.5% x $45 ($1.575) = **$3.18** total fees; **$41.82** left before other costs. International cards and currency conversion would add more under standard Stripe rates.
- **Relevance to Lemon Squeezy:** Lemon Squeezy’s cofounder announced on **16 November 2026** that Lemon Squeezy is winding down and that Managed Payments is the product they are concentrating on ([announcement](https://www.lemonsqueezy.com/blog/saying-goodbye-to-lemon-squeezy)). See 3.4.

### 3.3 Paddle

- **What it is:** A payments, checkout, billing, and tax platform that acts as **merchant of record**. [Official pricing](https://www.paddle.com/pricing): “Start selling globally with Paddle as your Merchant of Record.” Includes checkout (embeddable), subscriptions, tax and regulatory compliance, fraud protection, chargebacks, and buyer support related to payments.
- **One-time purchases:** Yes; pricing is “per Checkout transaction,” and the site discusses selling software generally (not only subscriptions).
- **License keys:** Official pages opened (pricing and marketing) do not document a built-in license-key generator. Paddle documents notifications/webhooks for completed transactions; issuing keys would be the seller’s (or a third tool’s) job after that event.
- **Fees:** **5% + 50 cents per Checkout transaction.** No monthly fee, no migration fee, and “no hidden extras” as stated. Custom pricing is offered for high volume or for products under $10. No lock-in period is claimed; data is described as migratable.
- **Tax:** Official FAQ: Paddle collects the correct tax, tracks filing deadlines, prepares records, and submits sales tax returns and payments.
- **Worked example (arithmetic only, $45.00 checkout subtotal, assuming the published 5% + 50 cents applies to that amount and no tax is added):** 5% x $45 = $2.25, plus $0.50 = **$2.75**; **$42.25** left. If tax is added to the amount the customer pays, the fee base may differ; this research did not open a Paddle page that states whether the 5% is taken on pre-tax or tax-inclusive totals.

### 3.4 Lemon Squeezy — winding down (status finding)

- **Official status ([16 November 2026 announcement](https://www.lemonsqueezy.com/blog/saying-goodbye-to-lemon-squeezy)):** New store sign-ups **closed on 16 November 2026**. Lemon Squeezy **stops processing payments on 31 March 2027**. That deadline is described as firm. Existing stores can keep accepting payments until they migrate. Stripe Managed Payments is presented as the destination for businesses in supported countries; it is not described as a like-for-like replacement (digital fulfillment and storefronts need separate tools).
- **Historical / still-listed fees ([pricing](https://www.lemonsqueezy.com/pricing), [fee docs](https://docs.lemonsqueezy.com/help/getting-started/fees)), useful only for existing stores or comparison, not for a new signup:**
  - Platform fee **5% + 50 cents** per transaction, calculated on **total order value** (tax included in the documented example).
  - Additional: **+1.5%** international (outside the US); **+1.5%** PayPal; **+0.5%** subscriptions.
  - Marketing: +5% abandoned-cart recovery; +3% affiliate referrals (merchants).
  - Payouts: free to US bank accounts via Stripe; 1% to non-US banks; $0.50 per US PayPal payout; 3% capped at $30 for non-US PayPal.
- Because new sign-ups are closed, this is logged as a **status and historical-fee finding**, not as an option a new Santoyi store could open today.

### 3.5 PayPal (US commercial rates)

- **What it is:** A checkout and wallet/card processor. You are typically the merchant of record (PayPal is not marketed as MoR on the fee page opened). Official US merchant fees were last updated **4 November 2026** on [paypal.com/us/business/paypal-business-fees](https://www.paypal.com/us/business/paypal-business-fees).
- **One-time purchases:** Yes (commercial transactions).
- **License keys:** No first-party license-key product was found on the pages opened. Instant Payment Notification / webhooks can notify your server.
- **US domestic receiving fees (selected rows):**
  - **PayPal Checkout / Guest Checkout / Pay with Venmo / “All Other Commercial Transactions”:** **3.49% + fixed fee**.
  - **Standard Credit and Debit Card Payments:** **2.99% + fixed fee**.
  - **Fixed fee in USD:** **$0.49**.
  - **International commercial transactions:** add **1.50%** on top of the domestic rate.
  - QR code and some other products have different rates (2.29% + fixed fee, and similar rows on the same table).
- **Worked example (arithmetic only, US domestic PayPal Checkout, $45.00):** 3.49% x $45 = $1.5705, plus $0.49 = **$2.0605**; **$42.9395** left before other costs.
- **MoR / tax:** Not described as merchant of record on the fee page opened; sales tax/VAT handling would generally remain the seller’s unless a separate PayPal tax product (not opened here) applies.

### 3.6 Gumroad

- **What it is:** A storefront and checkout for digital products, courses, memberships, and similar. [Since 1 January 2025, Gumroad states it is the merchant of record](https://gumroad.com/pricing) and handles sales tax collection and remittance worldwide (with a documented exception for some physical-goods imports into the EU).
- **One-time purchases:** Yes (digital products and more).
- **License keys:** Not documented on the pricing and tax pages opened for this research; those pages focus on fees and tax.
- **Fees ([help article](https://gumroad.com/help/article/66-gumroads-fees) and [pricing](https://gumroad.com/pricing)):**
  - **No monthly fee.**
  - **Direct sales** (profile or direct links): **10% + $0.50**, **plus** credit card processing **2.9% + $0.30**, plus PayPal fees when PayPal is used. After **$20,000** in paid sales in a calendar month, new direct sales that month drop to **5% + $0.50** (processing unchanged); this resets on the 1st; a refund can push you back under the threshold.
  - **Discover marketplace** sales: a **flat 30%**, which includes processing fees.
- **Refunds:** Gumroad’s own fee on the refunded portion is returned; the underlying processing portion is retained.
- **Worked example (arithmetic only, $45.00 direct sale, card processing 2.9% + $0.30, under the $20k monthly threshold, ignoring tax):** Gumroad 10% + $0.50 = $5.00; processing $1.305 + $0.30 = $1.605; **total $6.605**; **$38.395** left.

### 3.7 Polar

- **What it is:** A [merchant-of-record platform](https://polar.sh/docs/merchant-of-record/fees) for software (and similar) products: payments, tax, fraud, refunds, chargebacks, payouts, and product “benefits,” including license keys.
- **One-time purchases:** Yes. License-key docs explicitly cover one-time products (optional expiry after a set number of days/months/years) and subscriptions (key stays valid while the subscription is active and is revoked when it ends).
- **License keys:** [First-party feature](https://polar.sh/docs/features/benefits/license-keys). Issues a unique key per customer per benefit; validation via Polar’s API (Polar hosts the license server). Options: key prefix, expiry, activation limits (for example device count), customer self-deactivation, usage quotas, rotation, disable/revoke. Customers see the key in the Customer Portal.
- **Fees ([official fee docs](https://polar.sh/docs/merchant-of-record/fees)), plans switchable at any time:**

  | Plan | Monthly fee | Per transaction | Notes |
  | --- | --- | --- | --- |
  | Starter | Free | 5% + 50 cents | Standard support |
  | Pro | $20/mo | 3.8% + 40 cents | Prioritized support |
  | Growth | $100/mo | 3.6% + 35 cents | Prioritized support |
  | Scale | $400/mo | 3.4% + 30 cents | Slack + prioritized support; SSO |

  Published breakeven vs Starter: Pro about $1,379/mo in sales; Growth about $5,634/mo; Scale about $19,048/mo.

  Additional fees (on top of plan rate), calculated on **the total the customer pays, tax included**:
  - **+1.5%** for cards issued outside the US (including cards saved in Link). Other payment methods do not incur it.
  - **+0.5%** subscription fee **on Early Member only** (organizations created before 27 May 2026). Starter/Pro/Growth/Scale have no subscription surcharge.
  - Polar may pass on new Stripe fees. Payout fees are Stripe’s, passed through without markup.
  - **Refunds:** original transaction fees are not returned.
  - **Disputes:** processor dispute fee, currently **$15**, deducted regardless of outcome; Polar may refund a purchase itself within 60 days to head off a likely dispute.
- **Worked example (arithmetic only, $45.00, no tax, US-issued card, Starter):** 5% x $45 = $2.25, plus $0.50 = **$2.75**; **$42.25** left. If 25% VAT were added ($11.25), the fee base would be $56.25; 5% + 50 cents = $3.3125, plus 1.5% international if the card were non-US.

### 3.8 Open-source billing layers (not card processors)

These calculate invoices, subscriptions, and sometimes taxes or credits. **They do not replace a card network or a checkout that takes a credit card.** A payment provider (Stripe, a gateway, or similar) still processes the card. For a single $45 one-time SKU they are optional infrastructure, recorded here because they were requested.

**Lago**

- Open-source metering and billing engine. [Cloud pricing](https://getlago.com/pricing).
- **License:** [AGPLv3](https://getlago.com/blog/open-source-licensing-and-why-lago-chose-agplv3). Lago’s post states that if you modify it and offer it as a network service, AGPL requires offering corresponding source, or you may buy a commercial license.
- **Self-host:** Yes, on your infrastructure. **Cloud:** US or EU regions.
  - **Launch:** no minimum commitment; first **$100,000** processed billings free (one-time), then **0.7%**; first **5 million** production events free (one-time), then **$20 per million**. Email support.
  - **Scale:** from **$12,000 per year**; processed billings from 0.6% decreasing with volume.
  - **Enterprise:** custom, including VPC or on-premises.
- Integrations listed include Stripe, Adyen, and GoCardless as payment connections.

**Kill Bill**

- Open-source subscription billing and payments platform, in production since 2010 per [killbill.io/pricing](https://www.killbill.io/pricing). Java; runs on Linux, macOS, or Windows.
- **License:** Apache 2.0 for Kill Bill open source. **Aviate** (enterprise edition) is a commercial license.
- **Fees:** Open source is **free** (no percentage of revenue, no per-transaction license fee). You host it; community help only, no vendor support or SLA. **Aviate:** **USD 9,999 per month, paid annually, 12-month minimum term**, including commercial license and Premium support. Neither offer charges a percentage of revenue. Infrastructure and payment-gateway costs are separate. Payment-agnostic: works with gateways you choose.

### 3.9 Side-by-side fees on a $45 one-time sale (illustrative arithmetic)

Assumptions, stated so they can be re-checked: US seller, US-issued domestic card, **$45.00** with **no sales tax/VAT added**, standard public rates as of 2026-12-02, no currency conversion, no subscriptions, under any volume discounts. Real checkout totals change if tax is added or if the fee is calculated on a tax-inclusive amount (Polar and Lemon Squeezy document tax-inclusive fee bases).

| Processor / platform | MoR? | Published rate used | Est. fee on $45 | Est. left from $45 |
| --- | --- | --- | --- | --- |
| Stripe Checkout (you are MoR) | No | 2.9% + 30 cents | $1.605 | $43.395 |
| Stripe Managed Payments | Yes (via Link) | 2.9% + 30 cents + 3.5% | $3.18 | $41.82 |
| Paddle | Yes | 5% + 50 cents | $2.75 | $42.25 |
| Polar Starter | Yes | 5% + 50 cents | $2.75 | $42.25 |
| PayPal Checkout (US domestic) | Not as documented here | 3.49% + $0.49 | $2.0605 | $42.9395 |
| PayPal “Standard Credit and Debit Card” | Not as documented here | 2.99% + $0.49 | $1.8355 | $43.1645 |
| Gumroad direct (under $20k/month) | Yes (since 2025-01-01) | 10% + $0.50 + 2.9% + $0.30 | $6.605 | $38.395 |
| Lemon Squeezy | Yes, but **new sign-ups closed**; processing ends 2027-03-31 | 5% + 50 cents (US, card) | $2.75 | $42.25 |

---

## 4. Plain-language primers

Written for a bright beginner. These describe how the machinery works, not what to choose.

### 4.1 How authentication works

**The basic idea.** A person proves they own an account (usually by email and password). After that, the app must *remember* them on later requests without asking for the password every time. That memory is a **session**.

**Password hashing (bcrypt, scrypt, Argon2id).** The server must never store the actual password. It stores a **hash**: a one-way scramble. [OWASP’s Password Storage Cheat Sheet](https://cheatsheetseries.owasp.org/cheatsheets/Password_Storage_Cheat_Sheet.html) states that passwords are not to be stored in plain text, and that a slow algorithm is used with a unique **salt** (random data added so two people with the same password do not get the same hash). Fast hashes like SHA-256 are not appropriate for passwords because attackers can try guesses too quickly. OWASP’s current published summary:

- Prefer **Argon2id** (they list a minimum configuration of 19 MiB memory, 2 iterations, parallelism 1).
- If Argon2id is not available, **scrypt** with stated minimum parameters.
- For legacy **bcrypt**, work factor 10 or more, and be aware of bcrypt’s 72-byte password limit.
- **PBKDF2** when FIPS-140 compliance is required, with a high work factor.

Among the products above: Supabase Auth uses **bcrypt**; Better Auth defaults to **scrypt** and documents swapping in Argon2id; Auth.js Credentials leaves hashing to you.

**Sessions vs JWT (plain language).**

- A **server session** is a random ID stored in a cookie (or similar). The server keeps a record: “this ID belongs to user 17, until this expiry.” If the user clicks log out, or you need to kick everyone out after a password reset, the server deletes or marks that record and the ID stops working. [OWASP](https://cheatsheetseries.owasp.org/cheatsheets/Authentication_Cheat_Sheet.html) describes session management as the server maintaining state with a session identifier that should be unique and hard to guess.
- A **JWT** (JSON Web Token) is a signed blob of data (who the user is, when it expires) that the client can send back. The server can verify the signature without looking up a session row. That is convenient and portable (web, desktop, and API). The tradeoff, discussed widely in security literature and noted in [OWASP’s forgot-password guidance](https://cheatsheetseries.owasp.org/cheatsheets/Forgot_Password_Cheat_Sheet.html) (which warns that JWTs can introduce additional vulnerabilities if used as reset tokens), is that a JWT usually stays valid until it expires unless you add extra machinery (a denylist, short lifetimes plus refresh tokens, or server-side session state anyway).

Many systems use a hybrid: a short-lived access token (sometimes a JWT) plus a refresh token or server session you can revoke. The important beginner point: **“logged in” is only as safe as your ability to expire that login when you need to** (password change, suspected theft, or the user clicks log out on all devices).

**Email verification.** After sign-up, the app emails a **single-use, time-limited, random link or code**. Clicking it proves the person can read that inbox, which reduces fake sign-ups and makes password reset possible later. Hosted auth products (Supabase, Casdoor Cloud, Ory, ZITADEL, Keycloak, Better Auth) all have a hook for this; you still need a working mail sender.

**Password reset.** [OWASP’s Forgot Password Cheat Sheet](https://cheatsheetseries.owasp.org/cheatsheets/Forgot_Password_Cheat_Sheet.html) is the standard beginner map:

- Same generic response whether or not the email exists, and similar timing, so attackers cannot fish for valid accounts.
- Send a **cryptographically random**, long enough, **single-use**, **expiring** token over a side channel (email), not a new password in the email.
- Do not change the account until a valid token is presented.
- After a successful reset, store the new password with a proper hash; notify the user; consider invalidating existing sessions; do not automatically log them in (OWASP flags auto-login after reset as extra complexity and risk).
- Rate-limit reset requests so an attacker cannot flood someone’s inbox.

**Rate limiting.** Login, sign-up, verification, and reset endpoints can be hammered (password guessing, inbox flooding, token guessing). Controls include limiting attempts per account and per IP, CAPTCHAs, and limiting *reset request volume* without locking the account itself out of login (OWASP warns that lockout-on-forgot-password can be used to lock real users out).

### 4.2 How payment processing works

**Who touches the card number.** Card numbers and related data are **cardholder data**. Anyone who stores, processes, or transmits them must follow the **Payment Card Industry Data Security Standard (PCI DSS)** — a global baseline described in [Stripe’s security guide](https://docs.stripe.com/security/guide) and maintained by the [PCI Security Standards Council](https://www.pcisecuritystandards.org/). Stripe is audited annually as a **PCI Level 1 Service Provider**. The merchant (the seller) must also attest to compliance each year.

**Why hosted checkout and tokenization keep cards off your server.** If your website never sees the raw card number — the customer types it on a page **hosted by a PCI-compliant processor**, or in a processor-hosted field that sends the number straight to the processor — your server only receives a **token** (a stand-in ID) and maybe the last four digits, brand, and expiry. Stripe says those non-sensitive return values are not subject to the same PCI storage rules and may be stored. The heavy PCI control set (hundreds of requirements, dedicated hardware, external auditors) applies when *your* systems handle untokenized primary account numbers.

**SAQ A.** Merchants prove PCI compliance with a **Self-Assessment Questionnaire (SAQ)** in many small-business cases. [PCI SSC](https://www.pcisecuritystandards.org/faqs/if-a-merchant-s-e-commerce-implementation-meets-the-criteria-that-all-elements-of-payment-pages-originate-from-a-pci-dss-compliant-service-provider-is-the-merchant-eligible-to-complete-saq-a-or-saq-a-ep/) states that **SAQ A** is for e-commerce where **all elements of the payment pages originate only from PCI DSS compliant service provider(s)** — no element of the payment page comes from the merchant’s own site — *and* the merchant meets every other SAQ A eligibility rule. **SAQ A-EP** is a different, larger questionnaire used when some payment-page elements come from the merchant’s site (still with a compliant provider involved). Eligibility is official and fact-specific; this primer only restates the Council’s distinction. A full-page redirect to Stripe Checkout or a MoR-hosted checkout is the shape that typically aims at the narrower questionnaire; an embedded form on your own page can change the analysis. A Qualified Security Assessor or the processor’s PCI documentation is the authority for a given setup.

**Webhooks: unlocking an account after payment.** Card networks often confirm a payment **asynchronously**. Your site should not grant “full DAR” only because the browser returned to a thank-you page (the user could spoof that). The processor **pushes an event** to an HTTPS URL you register — a **webhook**. Stripe’s docs: you register the endpoint, receive JSON, **verify the signature** with a signing secret, ignore replays, and return a 2xx quickly, then (in your own logic) mark the user paid, attach a license, or email a download link. Typical events include “checkout completed / paid,” “async payment succeeded,” “refunded,” and “disputed.” The same idea exists at Paddle (notifications such as a completed transaction), Polar, PayPal, and Gumroad. **Idempotency** matters: processors retry, so the same event ID must not issue two license keys.

**Refunds and chargebacks (disputes).** A **refund** is you (or the MoR) sending the money back. Processing fees are often kept by the processor (Stripe, Polar, and similar fee pages document this in various ways; Gumroad returns its own fee but keeps the processing portion). A **chargeback / dispute** is the cardholder asking their bank to reverse the charge. The processor or MoR may debit the amount plus a dispute fee (Polar documents a **$15** processor dispute fee as of the page opened, charged either way). High dispute rates can get an account reviewed or suspended; Polar notes card networks penalize sellers around a **0.7%** dispute rate and that, as MoR, it monitors that rate.

**Sales tax and VAT, basics.**

- In many US states, selling software or digital goods can create a duty to collect **sales tax** once you have a connection (“nexus”) to that state. Rules vary by state and product type.
- In the EU and UK, **VAT** on digital services often depends on the **buyer’s country**, not only the seller’s. Similar **GST** rules exist in other countries.
- If **you** are merchant of record, registrations, calculations, filings, remittance, and audits are generally your responsibility (Stripe Tax is documented as a helper that does **not** take that liability).
- If a **MoR** (Paddle, Polar, Gumroad, Stripe Managed Payments, historically Lemon Squeezy) is the legal seller, they typically calculate, collect, and remit in the countries they support. Official pages describe that transfer of tax responsibility; coverage, product categories, and residual seller obligations still come from each provider’s terms — those terms were not all opened in full here.
- Fees on MoR platforms are often taken on the **tax-inclusive** customer total (Polar and Lemon Squeezy document this explicitly), which makes the fee larger than “5% of $45” when VAT is added.

**PCI and HTTPS.** Payment and login pages need TLS 1.2 or newer. Stripe’s guide also covers verifying webhook signatures and not loading untrusted JavaScript on payment pages.

---

## 5. Example minimal stacks (examples, not recommendations)

These are **illustrative combinations** of components that could cover: email/password accounts, a 4-channel trial entitlement, a $45 one-time unlock, a web app login, and a way to gate the macOS/Windows ZIP. They are **not ranked and not advised**. Costs are rough, at **small scale** (early sales, well under hosted MAU/DAU included allowances), using public prices opened on 2026-12-02. Hosting, domain, and transactional email are extra unless noted. Tax work is extra unless the payment side is a MoR.

A common piece in every example: **your own small “entitlements” record** (trial vs paid) updated when a payment webhook arrives, plus an SMTP/email provider so verification and reset mail actually sends.

### Example A — Hosted auth + Stripe Checkout (seller is merchant of record)

- **Auth:** Hosted **Supabase Auth** (email/password, verification, reset).
- **Payments:** **Stripe Checkout** (hosted or embedded), one-time $45 price.
- **Unlock:** A webhook on payment success sets the user’s entitlement to “full” and may email a download link or enable the ZIP in an account dashboard.
- **Desktop:** The DAR app signs into the same Supabase project (or exchanges a session) and reads the entitlement; optionally you generate your own license key in that webhook.
- **What’s self-hosted:** The website and the desktop app. Auth and the database can stay on Supabase’s cloud (or you could self-host Supabase instead).
- **Rough monthly cost at small scale:**
  - Auth/backend: **$0** if a Free project stays within 2 active projects, 50k MAU, and is not paused (Free pauses after **1 week of inactivity** — a practical constraint for a production login service). **From $25/month** on Pro if you want a project that is not paused, 100k MAU included, $10 compute credits for one Micro instance, and branded/reset email features listed as Pro.
  - Stripe: **$0/month**; about **$1.605** per $45 US domestic card payment (standard rate). Tax filing remains the seller’s unless Stripe Tax or Managed Payments is added (Managed Payments would add **3.5%**, about **$1.575** more on $45).

### Example B — Auth library inside your app + Stripe Checkout (seller is merchant of record)

- **Auth:** **Better Auth** or **Auth.js** running in the same web application that serves santoyi.com/DAR1. Better Auth documents built-in email/password, verification, and reset (you plug in mail). Auth.js Credentials requires you to write hashing, verification, and reset yourself.
- **Payments / unlock / desktop:** Same Stripe Checkout + webhook + entitlement pattern as Example A.
- **What’s self-hosted:** The web app, its database, and the auth library (no separate auth vendor).
- **Rough monthly cost at small scale:**
  - Auth software: **$0** (MIT or ISC).
  - App hosting and database: whatever you already pay for the website (not quoted here; varies by host).
  - Email API: whatever your mail provider charges (not opened in this research).
  - Stripe: **$0/month** + about **$1.605** per $45 US domestic card payment.

### Example C — Self-hosted identity server + a merchant-of-record checkout

- **Auth:** A self-hosted open-source IdP such as **Keycloak** (Apache-2.0), **Casdoor** open-source edition (Apache-2.0), or **authentik** open-source edition (MIT). Email/password, verification, and reset run on a server you operate, with your SMTP.
- **Payments:** **Paddle** (5% + 50 cents, no monthly fee) or **Polar Starter** (5% + 50 cents, no monthly fee). Both are merchants of record and document tax collection/remittance in their supported model. Polar additionally documents built-in license keys.
- **Unlock:** MoR webhook/benefit grants “full” and, if Polar license keys are used, issues a key the desktop app validates against Polar’s API. Otherwise the desktop app uses OIDC login against the IdP and your entitlement flag.
- **What’s self-hosted:** The identity server and its database, plus the website. Payments are not self-hosted.
- **Rough monthly cost at small scale:**
  - IdP software: **$0** for the open-source editions named (optional Casdoor Commercial/Enterprise or authentik Enterprise licenses are extra and are listed in section 2).
  - Server/database: you pay a host; no single public “typical” figure is quoted here because it depends on the machine you rent.
  - Paddle or Polar Starter: **$0/month** + about **$2.75** per $45 sale if no tax is added (more if the fee is on a tax-inclusive total; Polar documents that).
  - Alternative hosted IdP in this shape: **Casdoor Cloud Basic** at **$6.67/month billed yearly** (or $9 month-to-month), no MAU fee, instead of running the IdP yourself.

### Example D — Auth library or hosted auth + Polar (MoR and license keys together)

- **Auth:** Same as Example A (Supabase Auth) or B (Better Auth / Auth.js) for website trial and full logins.
- **Payments and desktop licenses:** **Polar** as merchant of record. A License Keys benefit is attached to the $45 one-time product. After payment, Polar issues the key; the desktop app activates/validates it with Polar’s API. The same webhook/benefit can also flip the web-app entitlement from 4-channel trial to full.
- **What’s self-hosted:** The website and, if you use a library, its database. Polar hosts checkout, tax, and the license server. Auth may be hosted (Supabase) or in your app.
- **Rough monthly cost at small scale:**
  - Auth: **$0** (library, or Supabase Free with the pause/limits noted) or **from $25/month** (Supabase Pro).
  - Polar Starter: **$0/month** + **5% + 50 cents** (and +1.5% on non-US cards), on the tax-inclusive customer total. About **$2.75** on a $45 sale with no tax.
  - If monthly sales later exceed Polar’s published breakevens, their Pro/Growth/Scale monthly fees ($20 / $100 / $400) buy a lower percentage; that is a later arithmetic question, not a pick.

**Costs that appear in all four examples and were not fully priced here:** domain for santoyi.com, TLS certificates, the macOS/Windows download hosting, transactional email, and (if you are the merchant of record) sales-tax registrations and filings. Lago or Kill Bill could be inserted later as an invoicing layer in front of a processor; they are not required to take a single $45 payment.

---

## 6. Glossary

- **aDAU (average Daily Active Users):** Ory’s meter: the average number of unique users active per day in a month. A daily user counts as about 1; a once-a-month user counts as about 1/30.
- **AGPL (GNU Affero General Public License):** A copyleft open-source license. If you run a modified version as a network service, you must offer the corresponding source to its users, unless you have a separate commercial license (as discussed in Lago’s and ZITADEL’s materials).
- **Apache License 2.0:** A permissive open-source license (use, modify, distribute, including commercially) with patent grants and attribution conditions. Used by Keycloak, Casdoor’s OSS edition, Ory Kratos OSS, and Kill Bill OSS.
- **Auth / authentication:** Proving a person is the account holder (for example email and password).
- **Authorization / entitlement:** What that account is allowed to do (trial 4 channels vs full).
- **bcrypt / scrypt / Argon2id:** Slow password-hashing algorithms. The server stores the hash, not the password.
- **Chargeback / dispute:** The cardholder’s bank reverses a payment. Often includes a dispute fee, win or lose.
- **Checkout (hosted):** A payment page the processor hosts so raw card data does not pass through your server.
- **DAU (as ZITADEL bills it):** Sum of per-day unique authentications in the month (a user active 20 days counts 20), not an average and not a MAU.
- **IdP (identity provider):** A server that logs users in and issues standard tokens (OIDC, SAML) that many apps can trust.
- **ISC / MIT licenses:** Permissive open-source licenses with few conditions beyond copyright notice (Auth.js is ISC; Better Auth, Supabase Auth, and authentik’s core are MIT).
- **JWT (JSON Web Token):** A signed data package a client presents as proof of login. Valid until expiry unless extra revocation is built.
- **License key:** A unique string issued after purchase that a desktop app can validate (activations, expiry, revocation).
- **MAU (monthly active user):** A unique user who authenticates at least once in a billing month, usually counted once no matter how often they return.
- **Merchant of record (MoR):** The legal seller of record to the customer, often responsible for collecting and remitting tax in supported jurisdictions.
- **OAuth 2.0 / OpenID Connect (OIDC) / SAML:** Standard protocols so an app can “log in with” an identity server without storing the password itself.
- **PCI DSS:** Security standard for parties that handle card data.
- **Refund:** The seller or MoR voluntarily returns a payment.
- **SAQ A / SAQ A-EP:** PCI self-assessment questionnaires. SAQ A is the narrower one, only when every payment-page element comes from a PCI-compliant provider (and all other SAQ A rules are met).
- **Salt:** Random data mixed into a password before hashing so identical passwords do not look alike in the database.
- **Session:** Server-side (or hybrid) memory that a user is logged in, usually held by a hard-to-guess cookie ID.
- **SMTP / transactional email:** The mail-sending path used for verification and password-reset messages.
- **Tokenization:** Replacing a card number with a processor-issued token so your database never stores the card.
- **VAT / GST / sales tax:** Consumption taxes. VAT/GST often follow the buyer’s country for digital goods; US sales tax follows state rules and nexus.
- **Webhook:** An HTTPS callback the processor calls when something happens (paid, refunded, disputed). Signature verification is part of using it safely.

---

## 7. Source list

All of the following were opened for this document on 2026-12-02.

**Auth**

- https://supabase.com/pricing
- https://supabase.com/docs/guides/auth
- https://supabase.com/docs/guides/auth/passwords
- https://supabase.com/docs/guides/auth/password-security
- https://supabase.com/docs/guides/platform/manage-your-usage/monthly-active-users
- https://raw.githubusercontent.com/supabase/auth/master/LICENSE
- https://better-auth.com/docs/introduction
- https://better-auth.com/docs/installation
- https://better-auth.com/docs/authentication/email-password
- https://better-auth.com/docs/concepts/email
- https://better-auth.com/docs/comparison
- https://github.com/better-auth/better-auth/blob/main/LICENSE.md
- https://www.casdoor.com/pricing
- https://www.casdoor.com/pricing/self-hosted
- https://github.com/casdoor/casdoor
- https://raw.githubusercontent.com/casdoor/casdoor/master/LICENSE
- https://www.keycloak.org/
- https://www.keycloak.org/documentation
- https://www.keycloak.org/docs/latest/server_admin/index.html
- https://raw.githubusercontent.com/keycloak/keycloak/main/LICENSE.txt
- https://access.redhat.com/kb/7044244
- https://www.ory.com/kratos
- https://www.ory.com/pricing
- https://www.ory.com/docs/console/usage-billing
- https://www.ory.com/ory-enterprise-license
- https://goauthentik.io/pricing/
- https://raw.githubusercontent.com/goauthentik/authentik/main/LICENSE
- https://lucia-auth.com/
- https://authjs.dev/getting-started/authentication/credentials
- https://raw.githubusercontent.com/nextauthjs/next-auth/main/LICENSE
- https://zitadel.com/pricing
- https://zitadel.com/pricing/detail
- https://zitadel.com/docs/legal/service-description/cloud-service-description
- https://help.zitadel.com/pricing-and-billing-of-zitadel-services
- https://help.zitadel.com/how-is-daily-active-users-calculated
- https://help.zitadel.com/zitadel-cloud-pro-vs.-enterprise-which-plan-is-right-for-you
- https://help.zitadel.com/zitadel-enterprise-pricing-metrics
- https://raw.githubusercontent.com/zitadel/zitadel/main/LICENSE

**Payments**

- https://stripe.com/pricing
- https://stripe.com/managed-payments
- https://docs.stripe.com/payments/checkout
- https://docs.stripe.com/webhooks
- https://docs.stripe.com/security/guide
- https://www.paddle.com/pricing
- https://www.lemonsqueezy.com/pricing
- https://docs.lemonsqueezy.com/help/getting-started/fees
- https://www.lemonsqueezy.com/blog/saying-goodbye-to-lemon-squeezy
- https://www.paypal.com/us/business/paypal-business-fees
- https://gumroad.com/pricing
- https://gumroad.com/help/article/66-gumroads-fees
- https://gumroad.com/help/article/121-sales-tax-on-gumroad
- https://polar.sh/docs/merchant-of-record/fees
- https://polar.sh/docs/features/benefits/license-keys
- https://getlago.com/pricing
- https://getlago.com/blog/open-source-licensing-and-why-lago-chose-agplv3
- https://www.killbill.io/pricing

**Primers**

- https://cheatsheetseries.owasp.org/cheatsheets/Password_Storage_Cheat_Sheet.html
- https://cheatsheetseries.owasp.org/cheatsheets/Authentication_Cheat_Sheet.html
- https://cheatsheetseries.owasp.org/cheatsheets/Forgot_Password_Cheat_Sheet.html
- https://www.pcisecuritystandards.org/faqs/if-a-merchant-s-e-commerce-implementation-meets-the-criteria-that-all-elements-of-payment-pages-originate-from-a-pci-dss-compliant-service-provider-is-the-merchant-eligible-to-complete-saq-a-or-saq-a-ep/

---



---

# Follow-up (2026-12-02): self-hosted login + one Polar license key as the login

Scope: Luis's core requirements from the same day — (1) the login must be self-hosted (Luis runs it; hosted-only services appear only as contrast), (2) a real business flow where users log in and download their one license, (3) that same license/authorization code also works as the login at santoyi.com/DAR1, for both the downloaded app and the web version. Polar is already the settled payment provider. This section records how Polar's license-key API can connect to a self-hosted login, and how each self-hosted candidate could accept that key as a credential. Findings only. No option below is selected here.

## Polar license-key API (official, API version 2026-10)

Source: [Integrate License Keys](https://polar.sh/docs/features/benefits/validate-license-keys). Benefit setup (prefix, expiry, activation limits, rotation, revocation) is on [License Keys](https://polar.sh/docs/features/benefits/license-keys), already summarized earlier in this file.

The same three operations exist twice. The request body and response are the same; the difference is where the check runs:

| Where the check runs | Endpoints | Authentication |
| --- | --- | --- |
| Your server or backend | `POST /v1/license-keys/validate`, `/activate`, `/deactivate` | An access token with the `license_keys:write` scope |
| A desktop app, CLI, plugin, or mobile app shipped to customers | `POST /v1/customer-portal/license-keys/validate`, `/activate`, `/deactivate` | None |

Official rules on that page:

- Never ship a Polar access token inside an application you distribute. The customer-portal endpoints need no token and only accept the license key, so they are the ones documented for public clients (a desktop DAR build falls here).
- Every request needs the key and your `organization_id` (from Polar Settings under Identifiers, or `polar organizations list`). That stops a valid key from another Polar organization from unlocking the software.
- If the organization sells more than one product with license keys, also pass `benefit_id`, so a key for one product cannot unlock another. On a server, `customer_id` can also be passed so the key must belong to a given Polar customer.
- A successful `validate` is a `200`. Polar's docs describe that as the key being valid right now: `status` is `granted`, it has not expired, and everything passed in the request matched. The body includes `benefit_id`, `customer_id`, `expires_at`, `usage`, `limit_usage`, `validations`, and the matched `activation` when activations are in use.
- A `404` from `validate` is treated as no access (unknown key, or the key is `revoked`, `disabled`, or expired, or `activation_id` / `conditions` / `benefit_id` / `customer_id` did not match). Polar's docs say not to retry a `404`.
- A `400` from `validate` is documented when `increment_usage` exceeds the remaining usage quota.
- Activate is only used when the benefit has an activation limit. Activating a key with no such limit returns `403`. When activations are on, activate once per device, store the returned `id`, and send that `id` plus the same `conditions` on later validations. `conditions` are values that later validations must match (the docs' examples are a major version or a machine fingerprint). `meta` is recorded only. Deactivate frees a slot and returns `204` with no body. Customers can also deactivate in the Polar Customer Portal if that is enabled on the benefit.
- These calls are API-only (not in the Polar CLI or MCP server). Official TypeScript and Python SDKs expose `licenseKeys` / `license_keys` on the server client and `customerPortal.licenseKeys` / `customer_portal.license_keys` on the public client.

Production host in other Polar API docs is `https://api.polar.sh`. The integrate page's examples use the sandbox host `https://sandbox-api.polar.sh` and the header `Polar-Version: 2026-10`.

## Two connection patterns (how Polar can feed a self-hosted login)

Neither pattern is a built-in "sign in with Polar license key" product. Both are compositions of official Polar APIs with whatever login Luis runs.

1. **Live check at sign-in or unlock.** The website's server calls `POST /v1/license-keys/validate` with the key the user typed, plus `organization_id` (and `benefit_id` if needed). A `200` means the self-hosted login can create a website session. The downloaded app calls the unauthenticated `POST /v1/customer-portal/license-keys/validate` (and `/activate` if device limits are on) with the same key. One code, two places, Polar remains the source of truth for "is this key still valid?" A refund, revocation, expiry, or rotation is visible on the next validate. A downside recorded as a fact: a sign-in on the website depends on Polar's API being reachable at that moment.

2. **Webhook provisions a record, then the self-hosted login uses it.** Polar already documents `benefit_grant.created`, `benefit_grant.revoked`, `benefit_grant.updated`, plus `order.updated` / `subscription.updated` after a refund (`order.status` becoming `refunded`), on the License Keys page. A listener on Luis's server can create or update a local user (or a "licensed" flag) when a key is granted, and clear it when the grant is revoked. Website login can then start a session from that local record. The desktop app can still validate against Polar, or also check a local license file. A downside recorded as a fact: the local record can drift if a webhook is missed, unless validate is also used, or missed events are reconciled.

These two can be combined (provision on grant, and re-validate with Polar when the user signs in). That combination is a description, not a pick.

Polar does not, on the pages opened, offer a self-hosted login of its own. The Polar Customer Portal is Polar-hosted and is for Polar customer accounts (orders, license keys, seats). It is contrast only under the self-hosted requirement. The official `@polar-sh/better-auth` plugin (already summarized earlier) creates a Polar customer when a user signs up in Better Auth, and adds checkout, portal, and webhook helpers. It assumes a Better Auth user already exists. The plugin pages opened for this research do not document "the Polar license key is the sign-in field."

## The "one code for both" flow, stated as findings

A flow that matches the wording of the requirement, using only Polar's documented APIs:

1. The buyer pays $45 through Polar (already settled).
2. Polar issues a license key for that order (the License Keys benefit). The key is visible in the Polar Customer Portal and can be shown after checkout (Checkout Success URL with `checkoutId` was already noted earlier in this file).
3. That same key is what the buyer types to sign in at santoyi.com/DAR1, and what the downloaded app sends to Polar's customer-portal license endpoints to unlock the full version.
4. The self-hosted login on the website is the component that, after a successful Polar `validate`, issues the website session.

A gap, not a pick: the product also has a 4-channel trial. A trial user who has not paid $45 does not yet have that paid Polar license key, unless a separate Polar benefit or key is created for trials. This pass did not find a first-party Polar "trial license" feature on the pages opened. How trial users sign in (a different key, a temporary key, or a non-key login until purchase) is therefore unset.

## How each self-hosted candidate could accept a license key as a login

None of the candidates below, on the official pages opened, has a built-in "Polar license key" sign-in type. In every case the Polar check is custom code or a hook that calls the validate API above. What differs is how official and direct that custom-credential path is, and how much else the product already includes.

### Better Auth (MIT, TypeScript library, self-hosted in the website)

Already profiled earlier: you run it, there is no vendor inactivity pause, data lives in the database you attach, and `@polar-sh/better-auth` is Polar's official plugin for checkout, customer portal, and webhooks once a user exists.

Official Better Auth pages opened earlier document email/password, email verification, reset, sessions, passkeys, magic-link/OTP plugins, organization/admin plugins, and a Generic OAuth plugin for OIDC providers. They do not document a first-party "credentials: license key" sign-in.

A license-key login would be a custom plugin or hook you add, whose callback calls Polar `validate` and then creates a Better Auth session. Third-party credentials plugins exist in the community (examples found: `better-auth-credentials-plugin`, `better-auth-custom-credentials`). Those are not official Better Auth or Polar products; this file records that they exist, not that they are required.

The official Polar plugin can still sit beside that custom check: Polar issues the key at purchase; Better Auth holds the website session.

### Auth.js / Auth.js.js (ISC, TypeScript library, self-hosted in the website)

Already profiled earlier: you run it, there is no vendor inactivity pause, and official docs state that built-in credential flows such as hashing, verification, and reset are not included — those are left to the implementer.

The official [Credentials provider](https://authjs.dev/getting-started/authentication/credentials) is documented for "any external authentication mechanisms" and for forwarding "any credentials inserted into the login form (i.e. username/password, but not limited to)" to "your authentication service." The `credentials` object defines the form fields. The `authorize` function receives those values and must return a user object or `null` (or throw). Official docs also say the Credentials provider does not persist data in the database by default, and that any save, rate-limiting, or password-reset logic is yours to provide. They tell you to validate input server-side.

A license-key login on Auth.js would define a license-key field and, in `authorize`, call Polar `POST /v1/license-keys/validate` on the server. A `200` returns a user (for example keyed by Polar's `customer_id` or an email Polar already has); a `404` returns `null`. That is an official Auth.js hook, not a third-party plugin. Auth.js docs also contain their own wording that they prefer OAuth, email magic links, or passkeys when possible, and that Credentials remains supported with no plan to remove it. That is recorded as their wording, not as a pick.

Auth.js does not, on the pages opened, have Polar's first-party checkout/plugin pairing that Better Auth has. Polar does publish a separate Next.js adapter for checkout and webhooks (`@polar-sh/nextjs` is linked from Polar's integration docs). That adapter is not the same as a login provider.

### SuperTokens (self-hosted core is free; Apache 2.0 core)

Already profiled earlier. The pricing page lists "Overrides (hooks and custom actions)" among plan features. The self-hosted core has no advertised MAU cap. Official pages opened for this research do not document a Polar license-key login. A custom sign-in override could call Polar `validate` and then create a SuperTokens session. SuperTokens also offers hosted "Dev" / cloud tiers; those are contrast only under the self-hosted requirement.

### Keycloak (Apache 2.0, self-hosted)

Already profiled earlier: a full identity server (OIDC/SAML), no vendor inactivity pause, Java/in-process or container operations, and a Red Hat commercial build that is a different product. Official pages opened for this research do not document a Polar license-key login or a Polar plugin. A custom authenticator (Keycloak's documented extension point in its server developer material, not re-opened line-by-line in this pass) could call Polar `validate`. Heavier operations than a library inside the website.

### Casdoor (Apache 2.0, self-hosted; casdoor.org is hosted contrast only)

Already profiled earlier. Official pages opened do not document a Polar license-key login. A custom application or provider in front of Casdoor, or a hook that calls Polar `validate`, would be required. Hosted casdoor.org is out as the login under the self-hosted requirement.

### Ory Kratos (Apache 2.0, self-hosted; Ory Network is hosted contrast only)

Already profiled earlier: headless self-service flows, identity schemas, and hooks. Official pages opened do not document a Polar license-key login. A hook or a custom identity trait plus a check against Polar `validate` would be required. Ory Network's aDAU billing and any hosted inactivity or plan limits are contrast only.

### authentik (MIT, self-hosted only on the pricing page opened)

Already profiled earlier. Official pages opened do not document a Polar license-key login. A custom source, enrollment flow, or expression policy that calls Polar `validate` would be required. authentik's pricing for the commercial offering is per total registered account; the open-source self-hosted software has no vendor pause.

### ZITADEL (AGPLv3, self-hosted or hosted)

Already profiled earlier. Official pages opened do not document a Polar license-key login. Actions / login policy hooks could call Polar `validate`. Hosted ZITADEL Cloud is contrast only. AGPL obligations apply if the self-hosted server is a network service.

### Logto OSS (MPL-2.0, self-hosted)

Already profiled in the 2026-12-02 options expansion: self-hosted has no advertised MAU cap in the comparison that was opened. Official pages opened do not document a Polar license-key login. A custom connector or sign-in experience would be required. Logto Cloud (including Dev tenant inactivity / retention wording from earlier in this file) is hosted contrast only and is out as the login.

### PocketBase (MIT, self-hosted)

Already profiled earlier. Official auth is email/password, OAuth2, and OTP. Official pages opened do not document a Polar license-key login. A custom API hook, or simply calling Polar `validate` from your own code while using PocketBase as the database, would be required. Still a volunteer-run project with no maintenance promises on the page opened earlier, and still no first-party dashboard 2FA at the time of that earlier note.

### Hanko (AGPL-3.0 self-hosted; Cloud is contrast only)

Already profiled in the 2026-12-02 options expansion: passwords, passcodes, and passkeys. Official pages opened do not document a Polar license-key login. A custom flow around the Hanko API that also calls Polar `validate` would be required. Hanko Cloud is out as the login.

### Out, or contrast only, under the self-hosted requirement

- **Supabase Auth (hosted):** already rejected by Luis (free-tier pause). Self-hosted Supabase would not have that pause, but Luis directed a switch away from Supabase Auth as the login pick, so it is not a candidate here.
- **Lucia:** the maintainer's March 2025 deprecation still stands; it is not a product to run.
- **Clerk, Auth0, Firebase Authentication, Logto Cloud, Hanko Cloud, Casdoor Cloud, Ory Network, Polar Customer Portal, ZITADEL Cloud:** hosted (or hosted tiers). Recorded only as contrast. Auth0's documented free-plan deletion after 30 days of tenant inactivity plus 150 days of no logins remains a contrast fact from earlier in this file (a different inactivity problem than Supabase's pause).

## Side-by-side under today's constraints

| Candidate | Self-hosted with no vendor inactivity pause | Official first-party hook to treat "any credential" as login | Official Polar plugin / adapter for purchase | Polar license key as a built-in login type |
| --- | --- | --- | --- | --- |
| Better Auth | Yes (library you run) | Not on official pages opened; custom plugin or hook, or a third-party credentials plugin | Yes: `@polar-sh/better-auth` (checkout, portal, webhooks; user already exists) | No |
| Auth.js | Yes (library you run) | Yes: official Credentials `authorize` | No official Auth.js Polar login plugin; Polar has a separate Next.js checkout/webhook adapter | No (you would call Polar `validate` inside `authorize`) |
| SuperTokens (self-hosted) | Yes | Overrides / hooks (documented as a feature; Polar not mentioned) | No | No |
| Keycloak | Yes | Custom authenticator (extension point; Polar not mentioned) | No | No |
| Casdoor (self-hosted) | Yes | Custom provider / app (Polar not mentioned) | No | No |
| Ory Kratos (self-hosted) | Yes | Hooks / identity schema (Polar not mentioned) | No | No |
| authentik | Yes | Custom source or flow (Polar not mentioned) | No | No |
| ZITADEL (self-hosted) | Yes | Actions (Polar not mentioned) | No | No |
| Logto OSS | Yes | Custom connector (Polar not mentioned) | No | No |
| PocketBase | Yes | Custom hooks / your own API (Polar not mentioned) | No | No |
| Hanko (self-hosted) | Yes | Custom flow around its API (Polar not mentioned) | No | No |

## Decision under the research policy (no auto-pick)

Luis's rule: auto-pick only if the most commonly praised option is also clearly the best. A clearly better but less common option, or a close call, becomes one crossroads question.

In the current TypeScript / website + Polar stack, **Better Auth** is the more commonly praised library: official Polar plugin, MIT, email/password and session features included, widely discussed in 2025–2026 sources already cited in this file (State of Auth, Polar's own adapter page, git-history star counts from earlier).

It is **not clearly the best** for the new "the Polar license key is the login" requirement. Official Better Auth docs do not define a first-party license-key (or generic credentials) sign-in. That part would be custom, or a third-party plugin.

**Auth.js Credentials** is the official, first-party mechanism among the libraries surveyed that is documented to take an arbitrary form field and let your server decide, which is an exact fit for "call Polar `validate` and then start a session." It is less of a complete auth product (no built-in hashing, verification, or reset) and has no official Polar checkout plugin on the pages opened. Auth.js's own docs also prefer other sign-in types when they apply. So it is not clearly the best either.

The heavier self-hosted identity servers (Keycloak, Casdoor, Ory Kratos, authentik, ZITADEL) can all be extended to call Polar `validate`, and they are complete login systems you run yourself. This pass did not find a clearly superior result for this specific "one Polar key unlocks the download and signs in on the website" flow that would outweigh the extra operations burden for a solo developer. They are not auto-picked, and they are not the A/B for today's question.

**Result:** no auto-pick. Close call between Better Auth and Auth.js, both self-hosted, both with no vendor inactivity pause, both able to treat a Polar license key as the website login if the Polar `validate` call is wired in. The question is logged in `notes.md` as the next item after the already-open web-audio question (auth has priority once that open question is answered).

Sources added this pass:

- https://polar.sh/docs/features/benefits/validate-license-keys
- https://polar.sh/docs/features/benefits/license-keys
- https://polar.sh/docs/api-reference/2026-10/customer_portal/validate-license-key
- https://polar.sh/docs/api-reference/2026-10/customer_portal/activate-license-key
- https://polar.sh/docs/api-reference/2026-10/customer_portal/deactivate-license-key
- https://authjs.dev/getting-started/authentication/credentials
- https://better-auth.com/docs/plugins/generic-oauth (official Generic OAuth plugin; not a license-key login)
- https://polar.sh/docs/integrate/authentication (Better Auth + Polar plugin, from earlier)


*End of research findings. No option in this file is selected. Luis decides.*
