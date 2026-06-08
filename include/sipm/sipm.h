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

#include "sipm/io.h"  ///< text-table readers (run database input)
#include "sipm/fit.h" ///< SiPM-specific IV-curve factory
// Generic fit/graph helpers now live upstream — include them directly:
//   <mist/hep/fit/functions.h>  make_gauss / make_qgauss / make_exgauss / q_exp
//   <mist/hep/graph/algebra.h>  eval_with_errors / power / average_rms

#endif // SIPM_SIPM_H
