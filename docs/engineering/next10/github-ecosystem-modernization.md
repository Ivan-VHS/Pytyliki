# NEXT-10: GitHub ecosystem modernization

**Task:** evidence-led CI and repository baseline, beginning with the confirmed Pytyliki structure gate mismatch.  
**Updated:** 2026-12-13  
**State:** implementation in progress.

| # | Stage / outcome | Dependency and evidence gate | Risk / contingency | Confidence | Status |
|---|---|---|---|---|---|
| 1 | Inventory connected repositories, default branches, README blobs, open PR lower bounds, and representative PR CI results | GitHub account response and run IDs; record exact SHAs and sources | PR search caps results at 100 per repository; report lower bounds | High | Verified |
| 2 | Correct Pytyliki structure gate to reflect its documented source/header layout | Repo hierarchy doc says not to invent root `include/`; CI script currently requires it; corrected bash validator passes | Other missing paths may remain; no placeholder directories were added | High | Verified |
| 3 | Align Pytyliki structure profile with the corrected repository layout | Confirm `src/*.h`, install destinations in CMake, current tests and fixture paths; profile now documents this | Do not reorganize source or create placeholder directories | High | Verified |
| 4 | Add focused checks for structure profile and localization claims | Existing scripts and current CI logs; verify on main and PR merge | README translation shape validator may reject valid translated prose; inspect intended contract | Medium | Predicted |
| 5 | Re-run Pytyliki structural, markdown-link and targeted native checks | Git Bash structure check and `git diff --check` pass; locale link check remains failing on main and requires separate correction | Full native build may be costly; run narrow and record unavailable tools | Medium | In progress |
| 6 | Diagnose first-party failing CI jobs across remaining eight repositories | Current main runs, failing job summaries and logs | Many failures may be branch-specific or stale; separate baseline failures from PR regressions | Medium | Predicted |
| 7 | Inventory complete PR sets beyond search caps and classify eligibility | Paginated GitHub API results, exact current refs, review and check metadata | Connector search caps; use API pagination or mark incomplete | Low | Predicted |
| 8 | Prepare focused fix branches/PRs for confirmed shared CI or contract defects | Reproduction and local regression evidence | Avoid altering maintainer branch or bypassing rules; use separate branches | Medium | Predicted |
| 9 | Audit security, workflow permissions, protections, docs, dependencies and inter-repo contracts | Per-repository configs, GitHub rulesets and local checks | Connector may lack protection/ruleset read access | Low | Predicted |
| 10 | Publish a truthful per-repository status and next work queue | Verified commits, CI URLs, merge results and blockers | Scope may exceed one implementation pass; distinguish PARTIAL/BLOCKED | High | Predicted |

## Known / Inferred / Unknown

- **Known:** nine `Ivan-VHS` repositories are visible to the connected GitHub account. README files have explicit maturity boundaries. At least 617 open PRs are visible, with three repositories capped at 100 results. Several sampled PRs have failing checks.
- **Known:** Pytyliki's existing project hierarchy documentation explicitly says not to invent a root `include/` directory. CMake installs public headers from `src/`; the structure workflow nonetheless requires root `include/`.
- **Inferred:** the structural gate failure is caused by stale repository-layout expectations, independent of the change in Pytyliki #557. The same missing-root-`include/` rule is present on `main`.
- **Unknown:** the complete set of open PRs; current branch protection/rulesets; root cause of most CI failures; whether all README locale shape mismatches violate the intended translation contract.

