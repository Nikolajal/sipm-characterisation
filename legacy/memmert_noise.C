// graphutils
#include "../utils/graphutils.C"

TGraphErrors *avg_point(TGraph *target)
{
  auto pivscan = new TProfile("pivscan", "", 10001, -0.005, 100.005);
  for (int i = 0; i < target->GetN(); ++i)
    pivscan->Fill(target->GetX()[i], target->GetY()[i]);

  /** make TGraphErrors **/
  auto hivscan = new TH1F("hivscan", "", 10001, -0.005, 100.005);
  auto gout = new TGraphErrors;
  auto npoints = 0;
  for (int i = 0; i < pivscan->GetNbinsX(); ++i)
  {
    if (pivscan->GetBinError(i + 1) == 0.)
      continue;
    auto cen = pivscan->GetBinCenter(i + 1);
    auto val = pivscan->GetBinContent(i + 1);
    auto eval = pivscan->GetBinError(i + 1);
    gout->SetPoint(npoints, cen, val);
    gout->SetPointError(npoints, 0., eval);
    hivscan->SetBinContent(i + 1, val);
    hivscan->SetBinError(i + 1, eval);
    npoints++;
  }
  return gout;
}

void memmert_noise()
{
  //  Ref plot
  const std::string zero_ref = "/Users/nrubini/Desktop/HAMA3_sn0_243K_OPEN-A1.ivscan.yesterday.csv";
  auto gzero_ref = new TGraph(zero_ref.c_str(), "%*lg %lg %lg");
  gzero_ref = avg_point(graphutils::invertY(graphutils::invertX(gzero_ref)));
  gzero_ref->SetMarkerStyle(20);
  gzero_ref->SetMarkerColor(kBlue);
  //  Yesterday
  const std::string zero_ref_yst = "/Users/nrubini/Desktop/HAMA3_sn0_243K_OPEN-A1.ivscan.today.csv";
  auto gzero_ref_yst = new TGraph(zero_ref_yst.c_str(), "%*lg %lg %lg");
  gzero_ref_yst = avg_point(graphutils::invertY(graphutils::invertX(gzero_ref_yst)));
  gzero_ref_yst->SetMarkerStyle(20);
  gzero_ref_yst->SetMarkerColor(kRed);
  //  No board
  /*
  const std::string zero_ref_tdy = "/Users/nrubini/Desktop/HAMA3_sn0_243K_OPEN-A1.ivscan.today.csv";
  auto gzero_ref_tdy = new TGraph(zero_ref_tdy.c_str(), "%*lg %lg %lg");
  gzero_ref_tdy = avg_point(graphutils::invertY(graphutils::invertX(gzero_ref_tdy)));
  gzero_ref_tdy->SetMarkerStyle(20);
  gzero_ref_tdy->SetMarkerColor(kGreen - 1);
  */

  //  Frame TH1F
  TH1F *hframe = new TH1F("", ";voltage (V);current (A)", 100, 45, 65);
  hframe->SetMinimum(1e-10);
  hframe->SetMaximum(5e-8);
  hframe->GetYaxis()->SetTitleOffset(1);

  //  Canvas
  TCanvas *c1 = new TCanvas("", "", 750, 750);
  gStyle->SetOptStat(0);
  gPad->SetLogy();
  hframe->Draw();
  TLatex *llatex = new TLatex();
  llatex->DrawLatexNDC(0.11, 0.92, "channel A1, mux1");

  gzero_ref->Draw("SAME PE");
  gzero_ref->Fit("pol1");
  auto pol1 = gzero_ref->GetFunction("pol1");
  llatex->SetTextColor(kBlue);
  llatex->DrawLatexNDC(0.11, 0.85, Form("20241129-123105"));
  llatex->DrawLatexNDC(0.11, 0.81, Form("m = %.2f#pm%.2f, q = %.2f#pm%.2f (#times 10^{11})", 1.e11 * pol1->GetParameter(1), 1.e11 * pol1->GetParError(1), 1.e11 * pol1->GetParameter(0), 1.e11 * pol1->GetParError(0)));

  cout << 1. / pol1->GetParameter(1) << " +- " << (1. / pol1->GetParameter(1)) * pol1->GetParError(1) / pol1->GetParError(1) << endl;

  gzero_ref_yst->Draw("SAME PE");
  gzero_ref_yst->Fit("pol1");
  pol1 = gzero_ref_yst->GetFunction("pol1");
  llatex->SetTextColor(kRed);
  llatex->DrawLatexNDC(0.11, 0.75, Form("20250303-095528"));
  llatex->DrawLatexNDC(0.11, 0.71, Form("m = %.2f#pm%.2f, q = %.2f#pm%.2f (#times 10^{11})", 1.e11 * pol1->GetParameter(1), 1.e11 * pol1->GetParError(1), 1.e11 * pol1->GetParameter(0), 1.e11 * pol1->GetParError(0)));

  cout << 1. / pol1->GetParameter(1) << " +- " << (1. / pol1->GetParameter(1)) * pol1->GetParError(1) / pol1->GetParError(1) << endl;

  /*
  gzero_ref_tdy->Draw("SAME PE");
  gzero_ref_tdy->Fit("pol1");
  pol1 = gzero_ref_tdy->GetFunction("pol1");
  llatex->SetTextColor(kGreen - 1);
  llatex->DrawLatexNDC(0.11, 0.68, Form("20250304-120000 m = %.2f#pm%.2f, q = %.2f#pm%.2f (#times 10^{11})", 1.e11 * pol1->GetParameter(1), 1.e11 * pol1->GetParError(1), 1.e11 * pol1->GetParameter(0), 1.e11 * pol1->GetParError(0)));
*/
}
