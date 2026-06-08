/**
    this example plots a IV and a DCR scan for one channel
    the data and the database file are assumed to be located in
    "/home/preghenella/EIC/sipm4eic-2023-characterisation/data"
**/

#include "../source/database.C"

void plot_gain();
void plot_iv();
void plot_dcr();
void plot_dcr_threshold();

void example(std::string data_dir = "./Data/")
{
  gStyle->SetPadLeftMargin(0.15);
  gStyle->SetPadRightMargin(0.05);
  gStyle->SetPadTopMargin(0.05);
  gStyle->SetPadBottomMargin(0.15);

  database::basedir = data_dir;
  database::read_database(database::basedir + "/database.txt");

  auto c = new TCanvas("c", "c", 1200, 600);
  c->Divide(3, 1);
  c->cd(1)->DrawFrame(25, 1.e-11, 45, 1.e-3, ";bias voltage (V);current (A)");
  c->cd(1)->SetLogy();
  database::get_iv_scan("1", "C1", "NEW", 20, kAzure - 3)->Draw("samelp");
  database::get_iv_scan("1", "C1", "TIFPA-IRR1", 25, kRed + 1)->Draw("samelp");
  c->cd(2)->DrawFrame(45, 1., 65, 1.e7, ";bias voltage (V);dark count rate (Hz)");
  c->cd(2)->SetLogy();
  database::get_dcr_vbias_scan("1", "A1", "NEW", 20, kAzure - 3)->Draw("samelp");
  // database::get_dcr_vbias_scan("1", "C2", "NEW", 20, kAzure - 3)->Draw("samelp");
  // database::get_dcr_vbias_scan("1", "C3", "NEW", 20, kAzure - 3)->Draw("samelp");
  // database::get_dcr_vbias_scan("1", "C4", "NEW", 20, kAzure - 3)->Draw("samelp");
  database::get_dcr_vbias_scan("1", "A1", "TIFPA-IRR1", 25, kRed + 1)->Draw("samelp");
  c->cd(3)->DrawFrame(0., 1., 65, 1.e6, ";threshold voltage (a.u.);dark count rate (Hz)");
  c->cd(3)->SetLogy();
  database::get_dcr_threshold_scan("2", "C1", "NEW", 20, kAzure - 3)->Draw("samelp");
  database::get_dcr_threshold_scan("2", "C1", "TIFPA-IRR1", 25, kGreen + 2)->Draw("samelp");
  database::get_dcr_threshold_scan("2", "C1", "OANN-175-150h", 25, kRed)->Draw("samelp");

  plot_gain();
  plot_iv();
  plot_dcr();
  plot_dcr_threshold();
}

void plot_gain()
{
  TCanvas *cTest = new TCanvas("cTest", "cTest", 600, 600);
  cTest->DrawFrame(1.75, 1.e6, 7.25, 1.e8, ";bias voltage (V);current (A)");
  cTest->SetLogy();
  auto test = database::get_average_gain_at_overvoltage(database::all_boards, database::sensors_full[0], "NEW", database::standard_overvoltage_points, 20, kBlue - 2);
  test->Draw("SAME P");
  auto test2 = database::get_average_gain_at_overvoltage(database::all_boards, database::sensors_full[1], "NEW", database::standard_overvoltage_points, 21, kAzure - 2);
  test2->Draw("SAME P");
  auto test3 = database::get_average_gain_at_overvoltage(database::all_boards, database::sensors_full[2], "NEW", database::standard_overvoltage_points, 33, kAzure - 4);
  test3->Draw("SAME P");

  TLegend *test_legend = new TLegend(0.175, 0.825, 0.500, 0.925);
  test_legend->SetLineColorAlpha(0., 0.);
  test_legend->SetFillStyle(0.);
  test_legend->AddEntry(test, database::sensors_full[0].c_str(), "P");
  test_legend->AddEntry(test2, database::sensors_full[1].c_str(), "P");
  test_legend->AddEntry(test3, database::sensors_full[2].c_str(), "P");
  test_legend->Draw();

  cTest->SaveAs("gain_example.png");
  cTest->SaveAs("gain_example.pdf");
}

void plot_iv()
{
  TCanvas *cTest = new TCanvas("cTestiv", "cTest", 600, 600);
  cTest->DrawFrame(-2.25, 1.e-10, 7.25, 1.e-7, ";bias voltage (V);current (A)");
  cTest->SetLogy();
  auto test = database::get_average_iv_at_overvoltage(database::all_boards, database::sensors_full[0], "NEW", {-2., -1.5, -1., -0.5, 0., 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5, 6.0, 6.5, 7.0}, 20, kBlue - 2);
  test->Draw("SAME P");
  auto test2 = database::get_average_iv_at_overvoltage(database::all_boards, database::sensors_full[1], "NEW", {-2., -1.5, -1., -0.5, 0., 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5, 6.0, 6.5, 7.0}, 21, kAzure - 2);
  test2->Draw("SAME P");
  auto test3 = database::get_average_iv_at_overvoltage(database::all_boards, database::sensors_full[2], "NEW", {-2., -1.5, -1., -0.5, 0., 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5, 6.0, 6.5, 7.0}, 33, kAzure - 4);
  test3->Draw("SAME P");

  TLegend *test_legend = new TLegend(0.175, 0.825, 0.500, 0.925);
  test_legend->SetLineColorAlpha(0., 0.);
  test_legend->SetFillStyle(0.);
  test_legend->AddEntry(test, database::sensors_full[0].c_str(), "P");
  test_legend->AddEntry(test2, database::sensors_full[1].c_str(), "P");
  test_legend->AddEntry(test3, database::sensors_full[2].c_str(), "P");
  test_legend->Draw();

  cTest->SaveAs("iv_example.png");
  cTest->SaveAs("iv_example.pdf");
}

void plot_dcr()
{
  TCanvas *cTest = new TCanvas("cTestiv", "cTest", 600, 600);
  cTest->DrawFrame(0.75, 1.e2, 7.25, 1.e5, ";bias voltage (V);current (A)");
  cTest->SetLogy();
  auto test = database::get_average_dcr_at_overvoltage(database::all_boards, database::sensors_full[0], "NEW", {1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5, 6.0, 6.5, 7.0}, 20, kBlue - 2);
  test->Draw("SAME P");
  auto test2 = database::get_average_dcr_at_overvoltage(database::all_boards, database::sensors_full[1], "NEW", {1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5, 6.0, 6.5, 7.0}, 21, kAzure - 2);
  test2->Draw("SAME P");
  auto test3 = database::get_average_dcr_at_overvoltage(database::all_boards, database::sensors_full[2], "NEW", {1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5, 6.0, 6.5, 7.0}, 33, kAzure - 4);
  test3->Draw("SAME P");

  TLegend *test_legend = new TLegend(0.175, 0.825, 0.500, 0.925);
  test_legend->SetLineColorAlpha(0., 0.);
  test_legend->SetFillStyle(0.);
  test_legend->AddEntry(test, database::sensors_full[0].c_str(), "P");
  test_legend->AddEntry(test2, database::sensors_full[1].c_str(), "P");
  test_legend->AddEntry(test3, database::sensors_full[2].c_str(), "P");
  test_legend->Draw();

  cTest->SaveAs("dcr_example.png");
  cTest->SaveAs("dcr_example.pdf");
}

void plot_dcr_threshold()
{
  std::vector<float> threshold_points;
  for (auto ithr = 0; ithr <= 64; ithr++)
    threshold_points.push_back(static_cast<float>(ithr));

  TCanvas *cTest = new TCanvas("cTestiv", "cTest", 600, 600);
  cTest->DrawFrame(-0.25, 1.e0, 64.25, 5.e4, ";bias voltage (V);current (A)");
  cTest->SetLogy();
  auto test = database::get_dcr_threshold_scan("1", "A1", "NEW", 20, kBlue - 2);
  test->SetMarkerStyle(20);
  test->SetMarkerColor(kBlue - 2);
  test->SetLineColor(kBlue - 2);
  test->Draw("SAME LP");
  auto test2 = database::get_dcr_threshold_scan("1", "B1", "NEW", 21, kAzure - 2);
  test2->SetMarkerStyle(21);
  test2->SetMarkerColor(kAzure - 2);
  test2->SetLineColor(kAzure - 2);
  test2->Draw("SAME LP");
  auto test3 = database::get_dcr_threshold_scan("1", "C1", "NEW", 33, kAzure - 4);
  test3->SetMarkerStyle(22);
  test3->SetMarkerColor(kAzure - 4);
  test3->SetLineColor(kAzure - 4);
  test3->Draw("SAME LP");

  TLegend *test_legend = new TLegend(0.175, 0.825, 0.500, 0.925);
  test_legend->SetLineColorAlpha(0., 0.);
  test_legend->SetFillStyle(0.);
  test_legend->AddEntry(test, database::sensors_full[0].c_str(), "P");
  test_legend->AddEntry(test2, database::sensors_full[1].c_str(), "P");
  test_legend->AddEntry(test3, database::sensors_full[2].c_str(), "P");
  test_legend->Draw();

  cTest->SaveAs("dcr_threshold_example.png");
  cTest->SaveAs("dcr_threshold_example.pdf");
}