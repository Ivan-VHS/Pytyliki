# Growth, SEO and search visibility — Pytyliki

**Status:** a practical optimisation and measurement plan. No traffic, revenue or ranking increase is claimed until real data confirms it.

## Product positioning
A focused processor diagnostics toolkit for understanding host capabilities and running bounded, repeatable measurements — without turning a benchmark into a guessing game.

**Audience:** systems programmers, C/C11 developers, embedded engineers and technical maintainers.

**Search intent:** understand processor capabilities, inspect host configuration, run bounded low-level measurements and reproduce a diagnostic result.

**Natural topic cluster:** C11 processor diagnostics; native system inspection; bounded processor measurements; embedded C workflows; reproducible host benchmarks. Use these phrases naturally in page copy and technical guides, not as repeated keyword lists.

## SEO and Google visibility
- Keep the public landing page at `site/index.html` aligned with the README, getting-started guide and real implementation status.
- Publish original, task-focused documentation: a setup walkthrough, measurement methodology, reproducibility notes, compatibility matrix, annotated results and troubleshooting.
- Use a unique title and concise description for each public page, semantic HTML, one clear H1, descriptive internal links and meaningful image alt text.
- Keep Open Graph and Twitter metadata consistent with visible page content. Use a social preview image only after a stable, public image URL is known.
- Add structured data only for facts visible on the page. Never invent download totals, ratings, reviews, prices, certifications or performance claims.
- Set canonical URLs and generate a sitemap only after the production domain, deployment base path and redirect rules are verified. Do not guess a GitHub Pages URL.
- Verify the deployed site in Google Search Console, submit the sitemap and monitor queries, impressions, clicks, CTR, index coverage and selected canonical URLs. Indexing and rankings are not guaranteed.

## Search bots and internal surfaces
Allow legitimate crawlers to access public product and documentation pages. Keep private dashboards, test artifacts, local workbench views, credentials and internal data out of public hosting. Use page-level `noindex` for an accidentally hosted internal interface; `robots.txt` controls crawling and is not a reliable de-indexing mechanism. Do not block CSS or JavaScript required to render public pages. Keep redirects, canonical links and sitemap entries consistent.

## AMP policy
AMP is not required for this engineering workbench and is not a ranking shortcut. Do not rebuild an interactive diagnostics UI in AMP. Consider it only for a future editorial article if the maintenance cost is justified; AMP content must preserve equivalent information and actions, use a correct canonical relationship and pass AMP validation.

## SERM and support reputation
Treat public issues, release notes and verified reports as the reputation source of truth. Acknowledge reproducible defects, publish the affected version and workaround, then link the fix or regression test. Separate measurements from hypotheses. Never fabricate reviews, testimonials, benchmark numbers or user sentiment.

Track public mentions, issue themes, response owner, response due date and resolution. Turn repeated questions into documentation improvements and test cases.

## SMM and distribution
Share real benchmark methodology, bounded measurement examples, compatibility notes and release demonstrations. Adapt a verified release note into a short demo, a technical thread, a screenshot walkthrough and a community update. Use a relevant page as the destination and add consistent UTM tags. Participate in systems and embedded communities without mass posting or unsolicited messages.

## CRM and lifecycle
Do not force an account for a local diagnostic tool. Record a lead only after explicit opt-in to a newsletter, beta, support or collaboration workflow. A practical lifecycle is visitor → opted-in lead → qualified developer → active adopter → contributor / sponsor.

Use pseudonymous IDs in the Sheets workbook. Keep names, email addresses, phone numbers and any sensitive attributes in an approved CRM only when necessary, with explicit purpose, consent, access control and retention rules.

## ROI and KPIs
For a free engineering tool, adoption and reduced troubleshooting time may be more meaningful than immediate sales. Measure them separately from revenue.

- CTR = clicks ÷ impressions.
- Lead rate = opted-in leads ÷ sessions.
- Qualified lead rate = qualified leads ÷ leads.
- CAC = attributable marketing and sales spend ÷ new customers.
- ROAS = attributed revenue ÷ ad spend.
- ROI = (attributed gross profit − attributable campaign cost) ÷ attributable campaign cost.

Use an agreed attribution window. Do not treat downloads or GitHub stars as revenue, and do not calculate ROI when the denominator or attribution is unknown.

## Google Sheets
Paste `growth/google_sheets_dashboard.gs` into **Extensions → Apps Script** in a new project spreadsheet and run `setupGrowthWorkbook()`. It creates Campaigns, CRM, Reputation, Content and Dashboard tabs, including formulas for CTR, lead rate, CAC, ROAS and ROI. It operates only on the active spreadsheet and does not transmit data to an external service. Use UTM fields `utm_source`, `utm_medium`, `utm_campaign` and optional `utm_content`. Keep personal contact data out of this workbook.

## Local audit and rollout
Run `python growth/search_visibility_audit.py` from the repository root. Use `--strict` in release checks. The script is offline and scans `site/` and `product-site/`; repositories without those public folders will safely skip the website audit.

Roll out in this order: improve the public entry page and technical guides → verify domain/canonicals/sitemap/Search Console → publish one evidence-led demo → start consent-aware campaign/CRM tracking → review the funnel monthly and improve the weakest step before increasing spend.

**Primary success action:** a qualified developer reaches the setup guide, runs a documented diagnostic and produces a reproducible report or a useful issue.


## 2027 market positioning, enterprise offer and competitive plan

### Market position
Position Pytyliki as a **reproducible processor-diagnostics and hardware-evidence workbench for engineering teams**. Do not position it as a generic PC monitor or as a universal benchmark suite. Its wedge is read-only host discovery, bounded workloads, explicit measurement conditions and inspectable native integration boundaries.

**Primary buyers:** workstation and hardware validation leads, embedded-system teams, systems-software maintainers, technical support organizations and independent hardware labs. **Daily users:** C/C11 engineers, QA engineers and field technicians.

### Competitive frame
The comparison set includes HWiNFO for broad hardware inventory/monitoring, CPU-Z for processor identification, and Geekbench/OCCT for benchmark and stress-test workflows. Pytyliki should not claim equivalent sensor coverage, long-duration stress testing or universal benchmarking. Win by making the run conditions, bounds, host facts and report evidence easy to reproduce and review. Reference points: [HWiNFO](https://www.hwinfo.com/), [CPU-Z](https://www.cpuid.com/softwares/cpu-z.html), [OCCT](https://www.ocbase.com/).

### Enterprise packaging
- **Community:** local CLI, Workbench, public schemas, reproducible examples and local reports.
- **Engineering Team (future commercial package):** signed releases, approved test profiles, shared report templates, retention/export controls and priority support.
- **Enterprise (gated roadmap):** centrally managed runners, private/on-prem report aggregation, role-based access, audit retention, offline deployment, vulnerability response, SBOM/provenance and a documented support SLA.

Do not sell fleet management, remote execution or certified hardware coverage until the agent, security controls, supported-device matrix and operating procedures exist and are tested.

### SaaS fit and revenue model
Keep the diagnostic engine **local-first and usable without an account**. A later SaaS or self-hosted control plane can distribute signed test profiles, collect opt-in evidence and compare fleet results; the measurement agent should remain usable offline. Validate buyer demand before implementing multi-tenancy. Initial monetization should be support, validated team workflows and enterprise deployment—not a forced cloud subscription.

### SEO and conversion architecture
Build a pillar page for *processor diagnostics for engineering teams*, supported by task pages for CPU feature discovery, bounded CPU/memory measurements, reproducible benchmark reports, embedded-system host checks and the native C ABI. Target phrases naturally: C11 processor diagnostics, CPU capability detection, reproducible CPU benchmark, hardware validation report, Linux processor diagnostics, Windows processor diagnostics. Every guide should include host, compiler, command, run bounds, expected output and limitations. Conversion action: download/build → run the first profile → export a report → submit a reproducible issue or request a team evaluation.

### Market activity: first 90 days
1. **Days 1–30:** publish one methodology guide, a verified Windows/Linux compatibility matrix and a real 90-second first-report demo. Add a sanitized example report to the repository.
2. **Days 31–60:** invite a small cohort of systems and embedded maintainers; publish two reproducible workload walkthroughs and respond to every actionable issue with a tested example.
3. **Days 61–90:** publish a release comparison based only on repeatable local measurements, run a technical community Q&A and interview qualified team evaluators before designing a hosted tier.

### Growth scorecard
Track successful first reports, time-to-first-report, repeat runs, report exports, issue reproduction rate, supported-host coverage, qualified team evaluations and support response time. Track stars and downloads as discovery signals only; never present them as active users or revenue.

### Proof gates
Before any enterprise or performance claim, retain the tested commit, host model, OS/kernel, compiler, exact command, raw result, repeat count and known variance. Mark every unavailable sensor, platform or privileged operation as unsupported.