/**
    this example plots a IV and a DCR scan for one channel
    the data and the database file are assumed to be located in
    "/home/preghenella/EIC/sipm4eic-2023-characterisation/data"
**/

#include "../source/database.C"

void playground_figures(std::string data_dir = "./Data/")
{
  gStyle->SetPadLeftMargin(0.15);
  gStyle->SetPadRightMargin(0.05);
  gStyle->SetPadTopMargin(0.05);
  gStyle->SetPadBottomMargin(0.15);

  database::basedir = data_dir;
  database::read_database(database::basedir + "/database.txt");

  TCanvas* cTest = new TCanvas("cTest", "cTest", 600, 600);
  auto frame = cTest->DrawFrame(0., 0., 10., 10., ";X axis;Y axis");

  TGraphErrors* gTest = new TGraphErrors();
  TGraphErrors* gTest2 = new TGraphErrors();

  for (int i = 0; i < 10; i++)
  {
    gTest->SetPoint(i, i, sqrt(2*i));
    gTest->SetPointError(i, 0., 0.2);

    gTest2->SetPoint(i, i, sqrt(2*i));
    gTest2->SetPointError(i, 0., 0.5);
  }

  gTest->SetMarkerStyle(20);
  gTest->SetMarkerColor(kRed);
  gTest->SetLineColor(kRed);
  gTest->SetFillColor(kRed);
  gTest2->SetMarkerStyle(20);
  gTest2->SetMarkerColor(kRed);
  gTest2->SetLineColor(kRed);

  gTest->Draw("SAME PE");
  gTest2->Draw("SAME []");
  
}
