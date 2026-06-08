#include "../lib/wavedesc.h"
#include "../lib/waveutils.h"
#include "../lib/utility.h"

float delay = 87.7;    // [ns]
float threshold = 30.; // [mV]

std::map<float, std::map<int, std::pair<float, float>>> thresholds_for_npe = {
    {38.5, {{1, {46.71135, 81.00625}}, {2, {46.71135, 81.00625}}}}};

void process(std::string dirname, float vbias, int nev = kMaxInt)
{
  //  Recovering waveforms
  waveform signal_wf(dirname + "/C3.dat");
  waveform timing_wf(dirname + "/C2.dat");
  //  Output structure
  std::map<std::string, TH1F *> _TH1F;
  std::map<std::string, TH2F *> _TH2F;
  std::map<std::string, TProfile *> _TProfile;
  std::map<std::string, TGraph *> _TGraph;
  _TH1F["hSignalAmplitude"] = new TH1F("hSignalAmplitude", "hSignalAmplitude", 300, 0, 1000);
  _TH1F["hTimingAmplitude"] = new TH1F("hTimingAmplitude", "hTimingAmplitude", 300, 0, 1000);
  _TH2F["hNoisePower_Charge"] = new TH2F("hNoisePower_Charge", "hNoisePower_Charge", 1000, 0, 10000, 300, 0, 3000);
  _TH1F["hGain"] = new TH1F("hGain", "hGain", 1000, 0, 100.);
  _TH1F["hSignalJitter"] = new TH1F("hSignalJitter", "hSignalJitter", 2000, -20, 20);
  _TH1F["hTimingJitter"] = new TH1F("hTimingJitter", "hTimingJitter", 2000, -50, -10);
  //  Loop on waveforms
  int iev = 0;
  while (timing_wf.next() && signal_wf.next() && iev < nev)
  {
    ++iev;
    if (iev % 1000 == 0)
      cout << "[INFO] Processing waveform : " << iev << endl;
    //  Get graphs for waveforms
    auto current_signal_wf = new TGraph(signal_wf.get_graph());
    auto current_timing_wf = new TGraph(timing_wf.get_graph());
    //  Get current amplitudes
    auto current_signal_wf_amplitude = utility::get_graph_max<false>(current_signal_wf, -1, +1).second;
    auto current_signal_wf_second_amplitude = utility::get_graph_max<false>(current_signal_wf, +5, +500).second;
    auto current_timing_wf_amplitude = utility::get_graph_max<true>(current_timing_wf, -95, -85).second;
    //
    if ((current_signal_wf_amplitude < thresholds_for_npe[vbias][1].first) || (current_signal_wf_amplitude > thresholds_for_npe[vbias][1].second))
      continue;
    if (current_signal_wf_second_amplitude > current_signal_wf_amplitude * 0.95)
      continue;
    //
    auto current_noisepower = utility::measure_noisepower<1, 10>(current_signal_wf);
    //  --- --- QA
    _TH1F["hSignalAmplitude"]->Fill(current_signal_wf_amplitude);
    _TH1F["hTimingAmplitude"]->Fill(-current_timing_wf_amplitude);
    _TH2F["hNoisePower_Charge"]->Fill(current_noisepower.first, current_noisepower.second);
    _TH1F["hGain"]->Fill(current_noisepower.first / current_noisepower.second);
    //  Build profile to measure jitter
    if (!_TProfile["hAverageSignal"])
    {
      auto bin_size_signal = current_signal_wf->GetPointX(1) - current_signal_wf->GetPointX(0);
      auto bin_size_timing = current_timing_wf->GetPointX(1) - current_timing_wf->GetPointX(0);
      _TProfile["hAverageSignal"] = new TProfile("hAverageSignal", "hAverageSignal", current_signal_wf->GetN(), current_signal_wf->GetPointX(0) - 0.5 * bin_size_signal, current_signal_wf->GetPointX(current_signal_wf->GetN() - 1) + 0.5 * bin_size_signal);
      _TProfile["hAverageTiming"] = new TProfile("hAverageTiming", "hAverageTiming", current_timing_wf->GetN(), current_timing_wf->GetPointX(0) - 0.5 * bin_size_timing, current_timing_wf->GetPointX(current_timing_wf->GetN() - 1) + 0.5 * bin_size_timing);
    }
    utility::fill_profile(_TProfile["hAverageSignal"], current_signal_wf);
    utility::fill_profile(_TProfile["hAverageTiming"], current_timing_wf);
    //  Delete waveforms after use
    delete current_timing_wf;
    delete current_signal_wf;
  }
  //  Fill Jitter histogram
  utility::fill_from_interval(_TH1F["hSignalJitter"], _TProfile["hAverageSignal"], -150., -50.);
  utility::fill_from_interval(_TH1F["hTimingJitter"], _TProfile["hAverageTiming"], +200., +300.);
  //  Test
  cout << " --- TEST --- " << endl;
  auto used_derivative = utility::derivate(utility::TProfile_to_TGraphErorrs(_TProfile["hAverageSignal"]));
  TCanvas *c1 = new TCanvas();
  used_derivative->Draw("ALPE");
  used_derivative->GetXaxis()->SetRangeUser(-10., 100.);
  _TProfile["hAverageSignal"]->Draw("SAME");
  cout << utility::integrate<2>(used_derivative,-10.,80.) << endl;
  //  Store in root file
  std::string outfilename = dirname + "/signal.root";
  auto fout = TFile::Open(outfilename.c_str(), "RECREATE");
  for (auto [label, object] : _TH1F)
    object->Write(label.c_str());
  for (auto [label, object] : _TH2F)
    object->Write(label.c_str());
  for (auto [label, object] : _TProfile)
    object->Write(label.c_str());
  for (auto [label, object] : _TGraph)
    object->Write(label.c_str());
  fout->Close();
}

void test()
{
  std::map<std::string, TH1F *> _TH1F;
  std::map<std::string, TH2F *> _TH2F;
  std::map<std::string, TProfile *> _TProfile;
  std::map<std::string, TGraph *> _TGraph;
  std::map<std::string, TFile *> _TFile;
  std::string rundir = "/Users/nrubini/Analysis/ePIC/sipm4eic-laser-analysis/Data/actual/20231122-092935/";
  std::vector<std::string> voltages = {"38.5v.on/"}; //, "40.5v.on/", "42.5v.on/", "45.5v.on/"};
  for (auto current_voltage : voltages)
    process(rundir + current_voltage, 38.5, 5000);
  for (auto current_voltage : voltages)
  {
    _TFile[current_voltage] = new TFile((rundir + current_voltage + "/signal.root").c_str());
    _TH1F[current_voltage] = (TH1F *)(_TFile[current_voltage]->Get("hGain"));
  }
}