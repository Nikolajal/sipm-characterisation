#include <string>
#include <iostream>
#include <filesystem>
#include "tgraphs_to_ttree.C"

std::vector<int> measured_voltages = {51, 52, 53, 55, 57};

float FWHM(TH1F *hTarget)
{
    auto maximum = hTarget->GetBinContent(hTarget->GetMaximumBin());
    auto min = hTarget->GetBinLowEdge(hTarget->FindFirstBinAbove(maximum * 0.5));
    auto max = hTarget->GetBinLowEdge(hTarget->FindLastBinAbove(maximum * 0.5) + 1);
    return max - min;
}

float FWHM_exGaus(TF1 *fTarget, float pace = 1.e-3)
{
    auto max_x = fTarget->GetParameter("Mean")+1./(fTarget->GetParameter("Lambda"));
    auto max_y = fTarget->Eval(max_x);
    auto step = 0;
    auto stop_search = 1;
    cout << "max_x: " << max_x << " max_y: " << max_y << endl;
    std::pair<float, float> min_max_bounds = {-1., -1.};
    while (true)
    {
        step++;
        auto left_bound = fTarget->Eval(max_x - step * pace);
        auto right_bound = fTarget->Eval(max_x + step * pace);
    cout << "left_bound: " << left_bound << " right_bound: " << right_bound << endl;
        if ((max_y * 0.5 <= left_bound) && (min_max_bounds.first != -1))
            min_max_bounds.first = max_x - step * pace;
        if ((max_y * 0.5 <= right_bound) && (min_max_bounds.second != -1))
            min_max_bounds.second = max_x + step * pace;
        if ((min_max_bounds.first != -1) && (min_max_bounds.second != -1))
            break;
        if (step >= stop_search)
            break;
    }

    cout << "min_max_bounds.second: " << min_max_bounds.second << " min_max_bounds.first: " << min_max_bounds.first << endl;
    return min_max_bounds.second - min_max_bounds.first;
}

double
_exGaus(Double_t *_x, Double_t *_p)
{
    double variable = _x[0];
    double mean = _p[0];
    double sigma = _p[1];
    double lambda = _p[2];
    double norm = _p[3];
    return norm * (lambda / 2) * TMath::Exp((lambda / 2) * (2 * mean + lambda * sigma * sigma - 2 * variable)) * TMath::Erfc((mean + lambda * sigma * sigma - variable) / (sqrt(2) * sigma));
}

TF1 *get_exGaus(double mean, double sigma, double lambda, double norm)
{
    TF1 *exGaus = new TF1("exGaus", _exGaus, -1000., 1000., 4);
    exGaus->SetParName(0, "Mean");
    exGaus->SetParameter(0, mean);
    exGaus->SetParLimits(0, mean - 1.5, mean + 1.5);
    exGaus->SetParName(1, "Sigma");
    exGaus->SetParameter(1, sigma);
    exGaus->SetParLimits(1, sigma - 0.1, sigma + 0.1);
    exGaus->SetParName(2, "Lambda");
    exGaus->SetParameter(2, lambda);
    exGaus->SetParLimits(2, lambda - 20, lambda + 20);
    exGaus->SetParName(3, "Normalisation");
    exGaus->SetParameter(3, norm);
    exGaus->SetParLimits(3, 0., 1.e6);
    return exGaus;
}

Double_t
qExp(Double_t x, Double_t q)
{
    if (q == 1.)
        return TMath::Exp(x);
    if ((1. + (1. - q) * x) > 0.)
        return TMath::Power(1. + (1. - q) * x, 1. / (1. - q));
    return TMath::Power(0., 1. / (1. - q));
}

Double_t
qGaus(Double_t *_x, Double_t *_par)
{
    Double_t norm = _par[0];
    Double_t mean = _par[1];
    Double_t sigma = _par[2];
    //
    Double_t x = _x[0] - mean;
    Double_t beta = 1. / (2. * sigma * sigma);
    Double_t q = _par[3];
    //
    return _par[4] + norm * qExp(-beta * x * x, q);
}

TF1 *qGaus(Float_t norm, Float_t mean, Float_t sigma, Float_t q)
{

    TF1 *f = new TF1("qGaus", qGaus, -1000., 1000., 5);
    f->SetParameter(0, norm);
    f->SetParameter(1, mean);
    f->SetParameter(2, sigma);
    f->SetParameter(3, q);
    return f;
}

void analysis()
{
    set_thresholds();
    auto voltage = 52;
    // tgraphs_to_ttree("/Users/nrubini/Analysis/ePIC/sipm4eic-2023-laser-characterisation/Data/HAMA3-sn1/NEW/"+std::to_string(voltage)+"V/"+std::to_string(voltage)+"_graphs.root", voltage, "/Users/nrubini/Analysis/ePIC/sipm4eic-2023-laser-characterisation/Data/HAMA3-sn1/NEW/"+std::to_string(voltage)+"V/"+std::to_string(voltage)+"_ttree.root");
    // tgraphs_to_ttree("/Users/nrubini/Analysis/ePIC/sipm4eic-2023-laser-characterisation/Data/HAMA3-sn1/TIFPA-IRR1/"+std::to_string(voltage)+"V/"+std::to_string(voltage)+"_graphs.root", voltage, "/Users/nrubini/Analysis/ePIC/sipm4eic-2023-laser-characterisation/Data/HAMA3-sn1/TIFPA-IRR1/"+std::to_string(voltage)+"V/"+std::to_string(voltage)+"_ttree.root");
    TFile *f1 = new TFile(("/Users/nrubini/Analysis/ePIC/sipm4eic-2023-laser-characterisation/Data/HAMA3-sn1/NEW/" + std::to_string(voltage) + "V/" + std::to_string(voltage) + "_ttree.root").c_str());
    TFile *f2 = new TFile(("/Users/nrubini/Analysis/ePIC/sipm4eic-2023-laser-characterisation/Data/HAMA3-sn1/TIFPA-IRR1/" + std::to_string(voltage) + "V/" + std::to_string(voltage) + "_ttree.root").c_str());
    auto hDelta_NEW = (TH1F *)(f1->Get("hDelta"));
    auto hDelta_IRR = (TH1F *)(f2->Get("hDelta"));
    auto hDelta_1_NEW = (TH1F *)(f1->Get("hDelta_1"));
    auto hDelta_1_IRR = (TH1F *)(f2->Get("hDelta_1"));
    //
    TF1 *gfit = new TF1("gfit", "gaus(0)+pol0(3)");
    //
    TCanvas *c1 = new TCanvas();
    hDelta_IRR->SetLineColor(kBlue + 1);
    hDelta_NEW->SetLineColor(kRed + 1);
    hDelta_IRR->Draw("SAME");
    hDelta_NEW->Draw("SAME");
    auto fit = get_exGaus(82.5, 0.04, 8, 1000);
    hDelta_NEW->Fit(fit);
    cout << "FWHM NEW: " << FWHM_exGaus(fit) << endl;
    fit = get_exGaus(81, 0.04, 8, 1000);
    hDelta_IRR->Fit(fit);
    cout << "FWHM IRR: " << FWHM_exGaus(fit) << endl;
    //
    TCanvas *c2 = new TCanvas();
    hDelta_1_IRR->SetLineColor(kBlue + 1);
    hDelta_1_NEW->SetLineColor(kRed + 1);
    hDelta_1_IRR->Draw("SAME");
    hDelta_1_NEW->Draw("SAME");
    //
    TCanvas *c3 = new TCanvas();
    hDelta_NEW->Draw("SAME");
    hDelta_1_NEW->Draw("SAME");
    //
    TCanvas *c4 = new TCanvas();
    hDelta_IRR->Draw("SAME");
    hDelta_1_IRR->Draw("SAME");
}