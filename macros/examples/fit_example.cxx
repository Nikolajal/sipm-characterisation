/// @file fit_example.cxx
/// @brief Minimal example: build the SiPM fit functions and a toy graph, then
/// interpolate it with error propagation. Links libsipm (which inherits mist /
/// mist-hep). Run: `./fit_example`.
#include <sipm/sipm.h>

#include <mist/logger/logger.h>
#include <mist/hep/fit/functions.h>   // make_gauss / make_qgauss (upstream)
#include <mist/hep/graph/algebra.h>   // eval_with_errors (upstream)
#include <TGraphErrors.h>

int main()
{
    mist::logger::info("sipm fit_example — building fit functions");

    // Generic factories come from mist-hep; only the IV curve is SiPM-specific.
    auto gauss = mist::hep::fit::make_gauss("g", -5., 5.);
    auto qgauss = mist::hep::fit::make_qgauss("qg", -5., 5.);
    auto iv = sipm::fit::make_iv_curve("iv", 0., 60., 51.5);

    mist::logger::info("gauss params: " + std::to_string(gauss->GetNpar()) +
                       ", qgauss params: " + std::to_string(qgauss->GetNpar()) +
                       ", iv params: " + std::to_string(iv->GetNpar()));

    // Toy IV-like graph, then interpolate at an intermediate voltage.
    TGraphErrors g;
    for (int i = 0; i <= 10; ++i)
    {
        const double v = 45. + i;
        g.SetPoint(i, v, iv->Eval(v));
        g.SetPointError(i, 0., 0.01);
    }
    const auto [y, ey] = mist::hep::graph::eval_with_errors(g, 51.3);
    mist::logger::info("interpolated I(51.3 V) = " + std::to_string(y) +
                       " +/- " + std::to_string(ey));

    return 0;
}
