/// @file fit.cxx
/// @brief Implementation of the SiPM-specific IV-curve factory (see fit.h).
///
/// The generic factories (gauss / q-gauss / exp-modified-gauss / q_exp) were
/// removed when mist-hep v1.0.0 shipped them as
/// `mist::hep::fit::{make_gauss,make_qgauss,make_exgauss,q_exp}`; call those
/// directly.
#include "sipm/fit.h"

#include <cmath>

namespace sipm::fit
{

namespace
{
double eval_iv_curve(double *x, double *p)
{
    // below-breakdown leakage + error-function turn-on at p[3] (V_breakdown)
    const double below = p[0] * std::exp(p[2] * x[0]) + p[1] * std::exp(p[2] * x[0] * x[0]);
    const double transition = 0.5 * (std::erf((x[0] - p[3]) / p[4]) + 1.);
    const double dv = x[0] - p[3];
    const double above = p[5] * dv + p[6] * dv * dv;
    return below + transition * above;
}
} // namespace

std::unique_ptr<TF1> make_iv_curve(const char *name, double x_min, double x_max,
                                   double v_breakdown)
{
    auto f = std::make_unique<TF1>(name, eval_iv_curve, x_min, x_max, 7);
    f->SetParNames("leak_a", "leak_b", "leak_slope", "v_breakdown",
                   "turn_on_width", "growth_lin", "growth_quad");
    f->SetParameter(3, v_breakdown);
    f->SetParameter(4, 0.5);
    return f;
}

} // namespace sipm::fit
