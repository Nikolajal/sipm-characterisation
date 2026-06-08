/// @file graph.cxx
/// @brief Implementations of the SiPM-specific TGraph helpers (see graph.h).
#include "sipm/graph.h"

#include <cmath>
#include <limits>
#include <string>

#include <TProfile.h>
#include <mist/logger/logger.h>

namespace sipm::graph
{

std::array<double, 2> eval_with_errors(const TGraphErrors &g, double x_target)
{
    const int n = g.GetN();
    constexpr double nan = std::numeric_limits<double>::quiet_NaN();

    // Find the interval [i-1, i] bracketing x_target (covers the final
    // interval too — graphutils stopped one short, F-audit P-6).
    int i = 1;
    double x_lo = 0., x_hi = 0.;
    for (; i < n; ++i)
    {
        x_hi = g.GetPointX(i);
        x_lo = g.GetPointX(i - 1);
        if (x_hi >= x_target && x_lo <= x_target)
            break;
    }
    if (i == n)
        return {nan, nan}; // x_target out of range

    const double w_hi = (x_target - x_lo) / (x_hi - x_lo);
    const double w_lo = (x_hi - x_target) / (x_hi - x_lo);
    const double y = w_hi * g.GetPointY(i) + w_lo * g.GetPointY(i - 1);
    const double e_hi = w_hi * g.GetErrorY(i);
    const double e_lo = w_lo * g.GetErrorY(i - 1);
    return {y, std::sqrt(e_hi * e_hi + e_lo * e_lo)};
}

std::unique_ptr<TGraphErrors> power(const TGraphErrors &g, double exponent)
{
    auto out = std::make_unique<TGraphErrors>();
    for (int i = 0; i < g.GetN(); ++i)
    {
        const double x = g.GetPointX(i);
        const double y = g.GetPointY(i);
        const double ex = g.GetErrorX(i);
        const double ey = g.GetErrorY(i);
        const double yp = std::pow(y, exponent);
        // d(y^p) = p * y^(p-1) * dy
        const double eyp = (y != 0.) ? std::fabs(exponent * std::pow(y, exponent - 1.) * ey) : 0.;
        out->SetPoint(i, x, yp);
        out->SetPointError(i, ex, eyp);
    }
    return out;
}

std::unique_ptr<TGraphErrors> average_rms(const TGraphErrors &g, int n_bins,
                                          double x_min, double x_max)
{
    TProfile profile("sipm_average_rms", "", n_bins, x_min, x_max, "S");
    for (int i = 0; i < g.GetN(); ++i)
    {
        const double x = g.GetPointX(i);
        const int bin = profile.Fill(x, g.GetPointY(i));
        if (bin < 1) // under/overflow: Fill returns -1 (F-audit R-2 guard)
            mist::logger::warning("sipm::graph::average_rms: point x=" +
                                  std::to_string(x) + " outside [x_min,x_max]");
    }

    auto out = std::make_unique<TGraphErrors>();
    for (int bin = 1; bin <= profile.GetNbinsX(); ++bin)
    {
        if (profile.GetBinEntries(bin) == 0)
            continue;
        const int p = out->GetN();
        out->SetPoint(p, profile.GetBinCenter(bin), profile.GetBinContent(bin));
        out->SetPointError(p, 0., profile.GetBinError(bin));
    }
    return out;
}

} // namespace sipm::graph
