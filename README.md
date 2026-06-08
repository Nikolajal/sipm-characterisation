# sipm-characterisation

Unified working tree for SiPM characterisation analysis for ePIC.
Consolidates three previously divergent repos into a single, versioned codebase.

## Layout

| Path | Origin | Purpose |
|---|---|---|
| `macros/`, `source/`, `utils/`, `scripts/` | `sipm4eic-2023-characterisation` (main line) | IV / DCR / gain / breakdown / threshold analysis |
| `figures/`, `plots/`, `test/`, `test2/`, root-level `*.pdf` / `*.png` | `sipm4eic-2023-characterisation` | working plots and paper figures |
| `slewrate/` | `2025-slewrate` | TDC calibration, laser-coincidence, slew-rate macros |
| `salvaged_from_old_fork/` | `SiPM-characterisation` (stale fork) | `memmert_noise.C`, `finetune.h` — only files unique to the fork |
| `Data/` | real folder (consolidated original) | input data, 4.6 GB / 351 runs (gitignored) |
| `Archive/` | local-only | legacy `.git` dirs, fork worktree, and 24 GB `data_2021/` parked under `Archive/_heavy_data/` (gitignored) |

## What was consolidated

Three previous repos, all pre-v1 R&D, were merged here:

1. **`sipm4eic-2023-characterisation`** (`Nikolajal/sipm4eic-2023-characterisation`, main line, 12 commits) — used as the base.
2. **`SiPM-characterisation`** (`sipm4all/SiPM-characterisation`, 8 commits) — stale fork; overlapping files diverged but the main line was newer for all but a couple of utils. Only the genuinely-unique files (`memmert_noise.C`, `finetune.h`) were salvaged; the rest of the fork is preserved under `Archive/_old_gits/`.
3. **`2025-slewrate`** (`Nikolajal/2025-slewrate`, 8 commits) — different scope, kept intact under `slewrate/`.

All three original `.git` directories were moved to `Archive/_old_gits/` so nothing is lost. They are not connected to this repo.

## Remotes

This repo has **no remote** yet by design. Decide the remote strategy (one of the three old GitHub repos, a fresh one, or sipm4all org) before pushing.
