/// @file fit.h
/// @brief Fit-function factories for SiPM characterisation.
///
/// Each factory returns an owning `std::unique_ptr<TF1>` with parameter names
/// and sensible initial values set — the caller decides lifetime, nothing
/// leaks at translation-unit scope. This mirrors the `mist::hep::fit` pattern
/// (`make_levy_tsallis`).
///
/// @note Several of these (gauss, q-gauss, exp-modified-gauss) are generic
///       enough that they belong upstream in `mist::hep::fit`, which today only
///       ships Levy–Tsallis. They live here for now; see the "mist bundle gaps"
///       list in DISCUSSION.md (F-mist-*). When mist-hep grows them, these
///       become thin re-exports.
#ifndef SIPM_FIT_H
#define SIPM_FIT_H

#include <memory>
#include <TF1.h>

namespace sipm::fit
{

/// @brief q-exponential (Tsallis) primitive: \f$ \exp_q(x) \f$.
/// @param x argument
/// @param q entropic index (q = 1 reduces to the ordinary exponential)
double q_exp(double x, double q);

/// @brief Standard Gaussian, `[0]*exp(-0.5*((x-[1])/[2])^2)`.
/// Parameters: 0 norm, 1 mean, 2 sigma.
/// @note Belongs in `mist::hep::fit::make_gauss` (marked "to come" upstream).
std::unique_ptr<TF1> make_gauss(const char *name, double x_min, double x_max);

/// @brief q-Gaussian (Tsallis) plus constant baseline.
/// Parameters: 0 norm, 1 mean, 2 sigma, 3 q, 4 baseline.
/// Ported faithfully from the laser-analysis `qGaus`.
/// @note Belongs in `mist::hep::fit::make_qgauss`.
std::unique_ptr<TF1> make_qgauss(const char *name, double x_min, double x_max);

/// @brief Exponentially-modified Gaussian (EMG).
/// Parameters: 0 mean, 1 sigma, 2 lambda, 3 norm.
/// Ported faithfully from the laser-analysis `_exGaus`.
/// @note Belongs in `mist::hep::fit::make_exgauss`.
std::unique_ptr<TF1> make_exgauss(const char *name, double x_min, double x_max);

/// @brief SiPM reverse-bias IV curve: below-breakdown exponential leakage
/// plus an error-function turn-on at the breakdown voltage.
/// Parameters: 0,1 leakage amplitudes, 2 leakage slope, 3 V_breakdown,
/// 4 turn-on width, 5,6 above-breakdown growth. This is SiPM-specific and
/// stays in sipm.
/// @param v_breakdown initial guess for the breakdown voltage [V]
std::unique_ptr<TF1> make_iv_curve(const char *name, double x_min, double x_max,
                                   double v_breakdown);

} // namespace sipm::fit

#endif // SIPM_FIT_H
