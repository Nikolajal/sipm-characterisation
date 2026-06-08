/// @file fit.cxx
/// @brief Implementations of the SiPM fit-function factories (see fit.h).
#include "sipm/fit.h"

#include <cmath>
#include <TMath.h>

namespace sipm::fit
{

double q_exp(double x, double q)
{
    if (q == 1.)
        return std::exp(x);
    const double base = 1. + (1. - q) * x;
    if (base > 0.)
        return std::pow(base, 1. / (1. - q));
    return 0.;
}

namespace
{
// --- raw TF1 evaluation callbacks (file-local) ---

double eval_gauss(double *x, double *p)
{
    const double z = (x[0] - p[1]) / p[2];
    return p[0] * std::exp(-0.5 * z * z);
}

double eval_qgauss(double *x, double *p)
{
    const double norm = p[0];
    const double dx = x[0] - p[1];
    const double beta = 1. / (2. * p[2] * p[2]);
    const double q = p[3];
    return p[4] + norm * q_exp(-beta * dx * dx, q);
}

double eval_exgauss(double *x, double *p)
{
    const double mean = p[0], sigma = p[1], lambda = p[2], norm = p[3];
    return norm * (lambda / 2.) *
           std::exp((lambda / 2.) * (2. * mean + lambda * sigma * sigma - 2. * x[0])) *
           std::erfc((mean + lambda * sigma * sigma - x[0]) / (std::sqrt(2.) * sigma));
}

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

std::unique_ptr<TF1> make_gauss(const char *name, double x_min, double x_max)
{
    auto f = std::make_unique<TF1>(name, eval_gauss, x_min, x_max, 3);
    f->SetParNames("norm", "mean", "sigma");
    f->SetParameters(1., 0.5 * (x_min + x_max), 0.1 * (x_max - x_min));
    return f;
}

std::unique_ptr<TF1> make_qgauss(const char *name, double x_min, double x_max)
{
    auto f = std::make_unique<TF1>(name, eval_qgauss, x_min, x_max, 5);
    f->SetParNames("norm", "mean", "sigma", "q", "baseline");
    f->SetParameters(1., 0.5 * (x_min + x_max), 0.1 * (x_max - x_min), 1.1, 0.);
    return f;
}

std::unique_ptr<TF1> make_exgauss(const char *name, double x_min, double x_max)
{
    auto f = std::make_unique<TF1>(name, eval_exgauss, x_min, x_max, 4);
    f->SetParNames("mean", "sigma", "lambda", "norm");
    f->SetParameters(0.5 * (x_min + x_max), 0.1 * (x_max - x_min), 1., 1.);
    return f;
}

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
