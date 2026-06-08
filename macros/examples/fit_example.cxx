/// @file fit_example.cxx
/// @brief Minimal example: build the SiPM fit functions and a toy graph, then
/// interpolate it with error propagation. Links libsipm (which inherits mist /
/// mist-hep). Run: `./fit_example`.
#include <sipm/sipm.h>

#include <mist/logger/logger.h>
#include <TGraphErrors.h>

int main()
{
    mist::logger::info("sipm fit_example — building fit functions");

    auto gauss = sipm::fit::make_gauss("g", -5., 5.);
    auto qgauss = sipm::fit::make_qgauss("qg", -5., 5.);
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
    const auto [y, ey] = sipm::graph::eval_with_errors(g, 51.3);
    mist::logger::info("interpolated I(51.3 V) = " + std::to_string(y) +
                       " +/- " + std::to_string(ey));

    return 0;
}
