void fit_gamma(std::string outfile_name = "out.root")
{
  TGraphErrors *gPlot = new TGraphErrors();
  gPlot->SetPoint(0, 0.45, 1.25 * 1000);
  gPlot->SetPointError(0, 0.02, 0.2 * 1.25 * 1000);
  gPlot->SetPoint(1, 1.57, 0.11 * 1000);
  gPlot->SetPointError(1, 0.02, 0.2 * 0.11 * 1000);

  TF1 *fDec = new TF1("fDec", "[0]*(1/(x*x))");

  gPlot->Fit(fDec);
  gPlot->Draw("ALP");
}

void fit()
{
  TCanvas *cDrawResults = new TCanvas("cDrawResults", "cDrawResults", 1000, 1000);
  gPad->SetMargin(0.15, 0.05, 0.15, 0.05);
  gPad->SetLogy();

  auto test = gPad->DrawFrame(220, 1.e-11, 320, 5.e-5, ";T (K);current at 3 ov.");

  cout << "gPad->GetUxmin():" << test->GetXaxis()->GetLabelFont() << endl;
  cout << "gPad->GetUxmin():" << test->GetXaxis()->GetLabelSize() << endl;
  cout << "gPad->GetUxmin():" << test->GetXaxis()->GetTitleFont() << endl;
  cout << "gPad->GetUxmin():" << test->GetXaxis()->GetTitleSize() << endl;

  return;
  TGraphErrors *gPlot_A = new TGraphErrors();
  gPlot_A->SetMarkerStyle(20);
  gPlot_A->SetMarkerColor(kBlack);

  TGraphErrors *gPlot_B = new TGraphErrors();
  gPlot_B->SetMarkerStyle(24);
  gPlot_B->SetMarkerColor(kBlack);

  TGraphErrors *gPlot_C = new TGraphErrors();
  gPlot_C->SetMarkerStyle(25);
  gPlot_C->SetMarkerColor(kBlack);

  TGraphErrors *gPlot_LM73 = new TGraphErrors();
  gPlot_LM73->SetMarkerStyle(27);
  gPlot_LM73->SetMarkerColor(kBlue);

  gPlot_A->SetPoint(0, 0.5, 93.75);
  gPlot_B->SetPoint(0, 0.5, 93.50);
  gPlot_C->SetPoint(0, 0.5, 93.00);
  gPlot_LM73->SetPoint(0, 0.5, 93.00);

  gPlot_A->SetPoint(1, 1.0, 93.75);
  gPlot_B->SetPoint(1, 1.0, 93.50);
  gPlot_C->SetPoint(1, 1.0, 93.00);
  gPlot_LM73->SetPoint(1, 1.0, 93.00);

  gPlot_A->SetPoint(2, 1.5, 94.75);
  gPlot_B->SetPoint(2, 1.5, 93.50);
  gPlot_C->SetPoint(2, 1.5, 93.00);
  gPlot_LM73->SetPoint(0, 0.5, 93.00);

  TCanvas *c_result = new TCanvas();
  gPlot_A->Draw("ALP");
  gPlot_B->Draw("SAME LP");
  gPlot_C->Draw("SAME LP");
}