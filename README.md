# sipm-characterisation

Unified codebase for SiPM characterisation for ePIC, consolidating the work that
was previously scattered across several divergent repositories — one per
measurement type — into a single, versioned tree organised by measurement.

## Layout

| Path | Origin repo | Measurement / purpose |
|---|---|---|
| `macros/`, `source/`, `utils/`, `scripts/` | `Nikolajal/sipm4eic-2023-characterisation` | **Electrical / dark** characterisation: IV, DCR, gain, breakdown voltage, threshold scans |
| `laser/waveform/` | `Nikolajal/sipm4eic-laser-analysis` | **Laser** characterisation: LeCroy waveform fitting, time-walk, signal analysis |
| `laser/tgraphs/` | `Nikolajal/sipm4eic-2023-laser-characterisation` | **Laser** characterisation: TGraph/TTree pipeline (txt → graphs → tree → analysis) |
| `readout/` | `Nikolajal/sipm4eic-analysis` | **ALCOR µreadout** decoding: fine-tune calibration, noise analysis, mini-frame |
| `daq/` | `preghenella/sipm4eic` (`characterisation/`) | **Acquisition**: Keithley IV / forward-scan DAQ scripts (Python) + acquisition macros |
| `irradiation/` | `sipm4all/irradSiPM` | **Irradiation**: Geant4 NIEL simulation (source, CMake, GPS macros, NIEL damage tables) |
| `slewrate/` | `Nikolajal/2025-slewrate` | TDC calibration, laser-coincidence, slew-rate macros |
| `legacy/` | `sipm4all/SiPM-characterisation` + older `…-characterisation` snapshot | Salvaged unique macros not in the main line (`proton_scan`, `annealing_scan`, `get_board_history`, `check_overvoltage_noise`, `temp_scan_test_fit`, `memmert_noise`, `finetune.h`) |
| `Data/` | consolidated original | input data, 4.6 GB / 351 runs (**gitignored**) |
| `Archive/` | local-only | raw `data_2021/` irradiation dataset, kept on disk but out of git (**gitignored**) |

Generated outputs (`*.pdf`, `*.png`, `*.eps`) are **gitignored** — they live on
disk (e.g. `figures/`, `plots/`) but are regenerated from the macros, so they are
not versioned.

## What was consolidated

All of these were pre-v1 R&D repos covering different stages of the same
characterisation effort. Code (only) was merged into the structure above; raw
data, build artifacts, ROOT/PDF/PNG outputs and git histories were left out of
the tracked tree.

- `sipm4eic-2023-characterisation` — main electrical/dark line, used as the base.
- `sipm4eic-laser-analysis`, `sipm4eic-2023-laser-characterisation` — laser-based
  characterisation (a different measurement of the same sensors).
- `sipm4eic-analysis` — ALCOR µreadout decoding / fine-tune / noise.
- `preghenella/sipm4eic` — upstream acquisition scripts (`characterisation/`).
- `irradSiPM` — Geant4 irradiation (NIEL) simulation.
- `2025-slewrate` — TDC / slew-rate.
- `SiPM-characterisation` and an older `…-characterisation` snapshot — stale
  forks; only genuinely-unique files were salvaged into `legacy/`.

The original repos' raw data and (where present) git histories remain on disk
under `Archive/` (gitignored) and are not connected to this repo.

## Remote

`origin` → https://github.com/Nikolajal/sipm-characterisation (public).
