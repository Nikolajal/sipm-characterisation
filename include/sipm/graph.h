/// @file graph.h
/// @brief TGraph helpers specific to SiPM scans.
///
/// Only the helpers that are **not** already provided by `mist::hep::graph`
/// live here. For point-wise transforms prefer the upstream versions:
///   - `mist::hep::graph::relative_diff`   (was graphutils `diff`)
///   - `mist::hep::graph::shift_x_to_origin` (was `fromZero`)
///   - `mist::hep::graph::negate_y` / `negate_x` / `scale` / `swap_xy`
///   - `mist::hep::graph::to_graph_errors`
///
/// The functions below have no upstream equivalent yet (see the "mist bundle
/// gaps" list in DISCUSSION.md): error-propagating interpolation, and a
/// TProfile-based mean/RMS over scattered (x,y) points.
#ifndef SIPM_GRAPH_H
#define SIPM_GRAPH_H

#include <array>
#include <memory>
#include <TGraphErrors.h>

namespace sipm::graph
{

/// @brief Linearly interpolate @p g at @p x_target, propagating point errors.
/// @return `{y, ey}` at @p x_target, or `{NaN, NaN}` if @p x_target lies
///         outside the graph's x-range. @p g is assumed sorted ascending in x.
std::array<double, 2> eval_with_errors(const TGraphErrors &g, double x_target);

/// @brief Raise every point of @p g to @p exponent, propagating errors.
/// @return a new owning graph; @p g is left unmodified.
std::unique_ptr<TGraphErrors> power(const TGraphErrors &g, double exponent);

/// @brief Mean and RMS of a scattered set of (x,y) points, binned in x.
///
/// Re-expresses graphutils `make_average_rms` using a `TProfile` with the
/// spread option. Returns one point per populated x-bin.
/// @param g       scattered input points (errors ignored)
/// @param n_bins  number of x-bins
/// @param x_min   lower x-edge
/// @param x_max   upper x-edge
/// @return graph of bin-mean y with bin-RMS as the y-error.
std::unique_ptr<TGraphErrors> average_rms(const TGraphErrors &g, int n_bins,
                                          double x_min, double x_max);

} // namespace sipm::graph

#endif // SIPM_GRAPH_H
