/// @file fit.h
/// @brief SiPM-specific fit-function factories.
///
/// Returns an owning `std::unique_ptr<TF1>` with parameter names and sensible
/// initial values set — the caller decides lifetime, nothing leaks at
/// translation-unit scope.
///
/// @note The generic factories (gauss, q-gauss, exp-modified-gauss, and the
///       `q_exp` primitive) used to live here; they now ship upstream as
///       `mist::hep::fit::{make_gauss,make_qgauss,make_exgauss,q_exp}`
///       (mist-hep v1.0.0) and have been removed. Call those directly. Only the
///       SiPM-specific IV-curve factory remains below.
#ifndef SIPM_FIT_H
#define SIPM_FIT_H

#include <memory>
#include <TF1.h>

namespace sipm::fit
{

/// @brief SiPM reverse-bias IV curve: below-breakdown exponential leakage
/// plus an error-function turn-on at the breakdown voltage.
/// Parameters: 0,1 leakage amplitudes, 2 leakage slope, 3 V_breakdown,
/// 4 turn-on width, 5,6 above-breakdown growth. SiPM-specific; no upstream
/// equivalent.
/// @param v_breakdown initial guess for the breakdown voltage [V]
std::unique_ptr<TF1> make_iv_curve(const char *name, double x_min, double x_max,
                                   double v_breakdown);

} // namespace sipm::fit

#endif // SIPM_FIT_H
