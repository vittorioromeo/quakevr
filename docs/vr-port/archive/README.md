# Archive: finished or superseded, kept for reference, not updated

Moved here on 2026-11-30 (cleanup2) unless a line says otherwise. Links into and out of these files were updated; code
comments cite them as `archive/<name>.md`. The scripts that only these documents named were removed on 2026-11-30 (the
text gives the test's name; `git log --diff-filter=D -- <path>` finds the script).

## Round logs

| File | Round |
|---|---|
| [ROUND21.md](ROUND21.md), [ROUND21_2026-09.md](ROUND21_2026-09.md), [ROUND21_2026-10-01_03.md](ROUND21_2026-10-01_03.md) | Round 21, up to the 1.0.0 release (2026-09 to 2026-10-03): melee from recordings, fitted hands, the flashlight; the two dated files are its early sections |
| [ROUND22.md](ROUND22.md) | Round 22, after 1.0.0 (October 2026): the native Linux build, the source splits, Quest start, armed monsters begin |
| [ROUND23.md](ROUND23.md) | Round 23 (late October to early November 2026) |
| [ROUND24.md](ROUND24.md) | Round 24 (November 2026) |
| [ROUND25.md](ROUND25.md) | Round 25 (November 2026, to the 1.1 release and the 1.2 betas) |

The live round is [../ROUND26.md](../ROUND26.md).

## Release 1.1 and 1.1.1

[RELEASE_1_1.md](RELEASE_1_1.md), [RELEASE_1_1_READINESS.md](RELEASE_1_1_READINESS.md), [RELEASE_TODO.md](RELEASE_TODO.md),
[PATCH_NOTES_1.1.md](PATCH_NOTES_1.1.md) and [RELEASE_NOTES_1.1.md](RELEASE_NOTES_1.1.md) (frozen; 1.1.0 is out),
[PATCH_NOTES_1.1.1.md](PATCH_NOTES_1.1.1.md) (superseded by [../PATCH_NOTES_1.2.md](../PATCH_NOTES_1.2.md): the next release is 1.2),
[DEVLOG_1_2.md](DEVLOG_1_2.md) (a draft), [SHORTS_IDEAS.md](SHORTS_IDEAS.md).

## Reviews, reports, measurements

[PERF_1102.md](PERF_1102.md), [PERF_1_1.md](PERF_1_1.md), [REVIEW_MP_2026-11-18.md](REVIEW_MP_2026-11-18.md),
[REVIEW_NEXT_2026-11-18.md](REVIEW_NEXT_2026-11-18.md), [TECHDEBT_2026-10-09.md](TECHDEBT_2026-10-09.md),
[REPO_CLEANUP.md](REPO_CLEANUP.md), [DOCS_REVIEW.md](DOCS_REVIEW.md) (earlier cleanup passes),
[ZANCLE_CONCURRENCY_REVIEW_2026-10-04.md](ZANCLE_CONCURRENCY_REVIEW_2026-10-04.md) (its evidence links were to files outside the repo and are gone),
[MENU_REVIEW.md](MENU_REVIEW.md), [FLINCH_RETROSPECTIVE.md](FLINCH_RETROSPECTIVE.md) (a removed system, a record only).

## Plans and designs that were built or superseded

[STEALTH_PLAN.md](STEALTH_PLAN.md), [RELOAD_PLAN.md](RELOAD_PLAN.md), [MG3_PLAN.md](MG3_PLAN.md) (what was built is in
STEALTH.md, RELOAD.md, MG3.md), [MP_DESIGN.md](MP_DESIGN.md) (superseded by [../MP_PLAN.md](../MP_PLAN.md) where they differ),
[QC_JIT.md](QC_JIT.md) (the JIT idea; the plan is [../QC_TO_CPP.md](../QC_TO_CPP.md), the guide [../QUAKEC_MIGRATION.md](../QUAKEC_MIGRATION.md)),
[CHECKLIST_REORG.md](CHECKLIST_REORG.md) (the checklist reorganisation),
[CHECKLIST_DROPPED_1212.md](CHECKLIST_DROPPED_1212.md) (what became of each line at the 2026-12-12 tidy).

## Other

[TESTING_RECIPES.md](TESTING_RECIPES.md): the per-feature "how to retest feature X" recipes (grep-only). `data/`: the PBR
stock audit JSONs and the Tracy overhead CSVs that PBR_STOCK_AUDIT.md and TRACY.md cite.
