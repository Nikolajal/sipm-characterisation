/// @file sipm.h
/// @brief Umbrella header for libsipm — pulls in every public subsystem.
///
/// libsipm is the SiPM-characterisation analysis library for ePIC. It is built
/// on top of the mist bundle:
///   - `mist`     — ROOT-free primitives (logger, algorithms).
///   - `mist::hep`— ROOT-backed helpers (graph transforms, fit factories, stats).
///
/// Prefer the upstream mist / mist-hep facilities where they exist; this
/// library adds only what is SiPM-specific. Gaps in the mist bundle that this
/// library currently works around are tracked in DISCUSSION.md.
#ifndef SIPM_SIPM_H
#define SIPM_SIPM_H

#include "sipm/io.h"    ///< text-table readers (run database input)
#include "sipm/fit.h"   ///< fit-function factories (gauss, q-gauss, IV curve, …)
#include "sipm/graph.h" ///< SiPM-specific TGraph helpers

#endif // SIPM_SIPM_H
