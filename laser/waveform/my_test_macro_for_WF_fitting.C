#include "../lib/wavedesc.h"
#include "../lib/waveutils.h"
#include "../lib/utility.h"

float delay = 87.7;    // [ns]
float threshold = 30.; // [mV]

void set_waveform_function(TF1 *fTarget, std::array<float, 3> signal_peak)
{
  fTarget->SetParName(0, "x_0");
  fTarget->SetParName(1, "sigma_0");
  fTarget->SetParName(2, "A_1");
  fTarget->SetParName(3, "x_1");
  fTarget->SetParName(4, "t_1");
  fTarget->SetParName(5, "A_2");
  fTarget->SetParName(6, "t_2");
  fTarget->SetParameter(0, signal_peak[0]);
  fTarget->SetParameter(1, 0.1);
  fTarget->SetParameter(2, signal_peak[1]);
  fTarget->SetParameter(3, 0);
  fTarget->SetParameter(4, 4);
  fTarget->SetParLimits(4, 0., 10.);
  fTarget->SetParameter(5, 50);
  fTarget->SetParameter(6, 28);
  fTarget->SetParLimits(6, 10., 50.);
  fTarget->SetNpx(1.e5);
}

int set_timing_function(TF1 *fTarget, TGraph *gTarget)
{
  auto left_bound = (utility::find_first_above<true>(gTarget, -400)).first;
  auto right_bound = (utility::find_last_above<true>(gTarget, -400)).first;
  if (fabs(left_bound - right_bound) > 100)
    return -1;
  fTarget->SetParName(0, "Amplitude");
  fTarget->SetParName(1, "x_0");
  fTarget->SetParName(2, "sigma_0");
  fTarget->SetParName(3, "x_1");
  fTarget->SetParName(4, "sigma_1");
  fTarget->SetParameter(0, -800);
  fTarget->SetParameter(1, left_bound);
  fTarget->SetParameter(2, 1);
  fTarget->SetParLimits(2, 0., 10.);
  fTarget->SetParameter(3, right_bound);
  fTarget->SetParameter(4, 1);
  fTarget->SetParLimits(4, 0., 10.);
  fTarget->SetNpx(1.e5);
  return 0;
}

// ./Data/20231122-092935/

void my_test_macro_for_WF_fitting(std::string dirname = "./38.5v.on/", std::string outfilename = "WF_fitting.root", float vbias = 38.5, int nev = 1500 /*kMaxInt*/)
{
  //  Recovering waveforms
  waveform signal_wf(dirname + "/C3.dat");
  waveform timing_wf(dirname + "/C2.dat");
  //  Output structure
  std::map<std::string, TH1F *> _TH1F;
  std::map<std::string, TH2F *> _TH2F;
  std::map<std::string, TProfile *> _TProfile;
  std::map<std::string, TGraph *> _TGraph;
  std::map<std::string, TGraph *> _TGraphErrors;
  _TH1F["hPromptDecay"] = new TH1F("hPromptDecay", "hPromptDecay", 5000, 0, 50);
  _TH1F["hLateDecay"] = new TH1F("hLateDecay", "hLateDecay", 5000, 0, 50);
  _TH2F["hSignalPersistance"] = new TH2F("hSignalPersistance", "Persistance of selected signals", 5000, -150, 350, 200, -20, 80);
  _TH2F["hTimingPersistance"] = new TH2F("hTimingPersistance", "Persistance of selected timing", 5000, -150, 350, 2000, -900, +100);
  //  Function
  TF1 *waveform_prototype = new TF1("waveform_prototype", "0.5*(1+TMath::Erf((x-[0])/[1]))*([2]*TMath::Exp(-(x-[3])/[4])+[5]*TMath::Exp(-(x-[3])/[6]))");
  TF1 *timing_prototype = new TF1("timing_prototype", "[0]*(1/(1+(TMath::Exp(-(x-[1])/([2])))))*(1/(1+(TMath::Exp(-([3]-x)/([4])))))");
  //  Loop on waveforms
  int iev = 0;
  int skip_first_n = 90;
  nev = 91;
  while (timing_wf.next() && signal_wf.next() && iev < nev)
  {
    //  Event counting, info and debug skip
    ++iev;
    if (iev <= skip_first_n)
      continue;
    if (iev % 10 == 0)
      cout << "[INFO] Processing waveform : " << iev << endl;

    //  Get graphs for waveforms
    auto current_signal_wf = new TGraph(signal_wf.get_graph());
    auto current_timing_wf = new TGraph(timing_wf.get_graph());

    //  Reject double peak
    auto all_peaks = utility::find_peaks(current_signal_wf);
    if (all_peaks.size() > 1)
      continue;

    //  Fit waveforms & reject halved timing curve
    if (set_timing_function(timing_prototype, current_timing_wf))
      continue;
    set_waveform_function(waveform_prototype, all_peaks[0]);
    current_signal_wf->Fit(waveform_prototype, "Q");
    current_timing_wf->Fit(timing_prototype, "Q");
    //  Extract useful informations
    _TH1F["hPromptDecay"]->Fill(waveform_prototype->GetParameter("t_1"));
    _TH1F["hLateDecay"]->Fill(waveform_prototype->GetParameter("t_2"));

    TCanvas *c1 = new TCanvas();
    current_signal_wf->Draw("");
    waveform_prototype->Draw("SAME");

    if ((fabs(waveform_prototype->GetParameter("t_1") - 3.5) > 1.5) || (fabs(waveform_prototype->GetParameter("t_2") - 28) > 4))
      c1->SaveAs(Form("%i.pdf", iev));

    //  Fill persistance check
    utility::fill_persistance(_TH2F["hSignalPersistance"], waveform_prototype);
    utility::fill_persistance(_TH2F["hTimingPersistance"], timing_prototype);
    //  Delete waveforms after use
    //delete current_timing_wf;
    //delete current_signal_wf;
    //delete c1;
    // break;
  }
  //  Store in root file
  auto fout = TFile::Open(outfilename.c_str(), "RECREATE");
  for (auto [label, object] : _TH1F)
    object->Write(label.c_str());
  for (auto [label, object] : _TH2F)
    object->Write(label.c_str());
  for (auto [label, object] : _TProfile)
    object->Write(label.c_str());
  for (auto [label, object] : _TGraph)
    object->Write(label.c_str());
  for (auto [label, object] : _TGraphErrors)
    object->Write(label.c_str());
  fout->Close();
}