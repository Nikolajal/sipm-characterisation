#include "../source/database.C"
#include "../utils/breakdown_voltage.h"

void plot_IV();
void plot_DCR();
void plot_gain();
void plot_ThScan();
void plot_test(int);
void TIFPA_2023_pre_ann_iv(std::string outfile_name = "out.root");
void TIFPA_2023_online_ann_iv(std::string outfile_name = "out.root");
void TIFPA_2023_pre_ann_ct(std::string outfile_name = "out.root");
void TIFPA_2023_online_ann_ct(std::string outfile_name = "out.root");
void temp_dep_iv();
void temp_dep_vbias();
void act_en();
void plot_temp();

void IV_plots_for_paper(std::string data_dir = "./Data/", std::string outfile = "out.root", std::string channel = "A1")
{
  gROOT->SetBatch();

  //  Load database
  database::basedir = data_dir;
  database::read_database(database::basedir + "/database.txt");
  temp_dep_vbias();
  /*
    plot_IV();
    plot_DCR();
    plot_gain();
    plot_ThScan();
    TIFPA_2023_pre_ann_iv();
    TIFPA_2023_online_ann_iv();
    TIFPA_2023_pre_ann_ct();
    plot_temp();
    */
  gROOT->SetBatch(false);
  plot_temp();
}

std::array<std::array<float, 2>, 3> get_normalisations(TF1 *target)
{
  std::array<std::array<float, 2>, 3> result;

  auto c0_val = target->GetParameter(0);
  auto c0_err = target->GetParError(0);
  auto c1_val = target->GetParameter(1);
  auto c1_err = target->GetParError(1);
  auto c2_val = target->GetParameter(2);
  auto c2_err = target->GetParError(2);
  auto den_val = c0_val + c1_val + c2_val;
  auto den_err = sqrt(c0_err * c0_err + c1_err * c1_err + c2_err * c2_err);

  result[0][0] = c0_val / den_val;
  result[0][1] = sqrt(c0_err * c0_err + den_err * den_err);
  result[1][0] = c1_val / den_val;
  result[1][1] = sqrt(c1_err * c1_err + den_err * den_err);
  result[2][0] = c2_val / den_val;
  result[2][1] = sqrt(c2_err * c2_err + den_err * den_err);

  return result;
}

void plot_gain()
{
  //  States required
  std::vector<std::string> list_of_tifpa_states = {"NEW", "TIFPA-IRR1", "OANN-150-150h"};
  std::vector<std::string> list_of_lnl_states = {"NEW", "LNL-IRR1", "OANN-150-150h"};
  std::map<std::string, std::string> state_to_legend = {{"NEW", "New"}, {"TIFPA-IRR1", "#it{p}-irradiated at 10^{9} 1-MeV n_{eq}"}, {"LNL-IRR1", "#it{n}-irradiated at 10^{9} 1-MeV n_{eq}"}, {"OANN-150-150h", "Annealed 150h at 150C in oven"}};

  //  Output requested
  auto cDrawResults = new TCanvas("cDrawResults", "cDrawResults", 2500, 1000);
  cDrawResults->Divide(2, 1);

  //  TIFPA results
  cDrawResults->cd(1);
  gPad->SetLeftMargin(0.15);
  cDrawResults->cd(1)->DrawFrame(45, 5.e5, 65, 5.e8, ";bias voltage (V);Gain (a.u.)");
  cDrawResults->cd(1)->SetLogy();

  //  Legend
  auto lDrawResults_tifpa = new TLegend(0.42, 0.75, 0.85, 0.9);
  lDrawResults_tifpa->SetFillColorAlpha(0., 0.);
  lDrawResults_tifpa->SetLineColorAlpha(0., 0.);

  //  Loop to plot
  auto iTer = -1;
  for (auto current_state : list_of_tifpa_states)
  {
    iTer++;
    auto current_graph = database::get_gain("2", "A1", current_state, 20, database::status_to_color[current_state]);
    current_graph->SetLineWidth(2);
    current_graph->Draw("samelp");
    lDrawResults_tifpa->AddEntry(current_graph, state_to_legend[current_state].c_str(), "P");
  }
  lDrawResults_tifpa->Draw("same");

  //  LNL results
  cDrawResults->cd(2);
  gPad->SetLeftMargin(0.15);
  cDrawResults->cd(2)->DrawFrame(45, 5.e5, 65, 5.e8, ";bias voltage (V);Gain (a.u.)");
  cDrawResults->cd(2)->SetLogy();

  //  Legend
  auto lDrawResults_lnl = new TLegend(0.42, 0.75, 0.85, 0.9);
  lDrawResults_lnl->SetFillColorAlpha(0., 0.);
  lDrawResults_lnl->SetLineColorAlpha(0., 0.);

  //  Loop to plot
  iTer = -1;
  for (auto current_state : list_of_lnl_states)
  {
    iTer++;
    auto current_graph = database::get_gain("25", "A1", current_state, 20, database::status_to_color[current_state]);
    current_graph->SetLineWidth(2);
    current_graph->Draw("samelp");
    lDrawResults_lnl->AddEntry(current_graph, state_to_legend[current_state].c_str(), "P");
  }
  lDrawResults_lnl->Draw("same");

  //  Save canvas
  cDrawResults->SaveAs("figures/plot_Gain.pdf");
  cDrawResults->SaveAs("figures/plot_Gain.png");
}

void plot_DCR()
{
  //  States required
  std::vector<std::string> list_of_tifpa_states = {"NEW", "TIFPA-IRR1", "OANN-150-150h"};
  std::vector<std::string> list_of_lnl_states = {"NEW", "LNL-IRR1", "OANN-150-150h"};
  std::map<std::string, std::string> state_to_legend = {{"NEW", "New"}, {"TIFPA-IRR1", "#it{p}-irradiated at 10^{9} 1-MeV n_{eq}"}, {"LNL-IRR1", "#it{n}-irradiated at 10^{9} 1-MeV n_{eq}"}, {"OANN-150-150h", "Annealed 150h at 150C in oven"}};

  //  Output requested
  auto cDrawResults = new TCanvas("cDrawResults", "cDrawResults", 2500, 1000);
  cDrawResults->Divide(2, 1);

  //  TIFPA results
  cDrawResults->cd(1);
  gPad->SetLeftMargin(0.15);
  cDrawResults->cd(1)->DrawFrame(45, 1.e2, 65, 1.e8, ";bias voltage (V);DCR (Hz)");
  cDrawResults->cd(1)->SetLogy();

  //  Legend
  auto lDrawResults_tifpa = new TLegend(0.17, 0.75, 0.6, 0.9);
  lDrawResults_tifpa->SetFillColorAlpha(0., 0.);
  lDrawResults_tifpa->SetLineColorAlpha(0., 0.);

  //  Loop to plot
  auto iTer = -1;
  for (auto current_state : list_of_tifpa_states)
  {
    iTer++;
    auto current_graph = database::get_dcr_vbias_scan("2", "A1", current_state, 20, database::status_to_color[current_state]);
    current_graph->SetLineWidth(2);
    current_graph->Draw("samelp");
    lDrawResults_tifpa->AddEntry(current_graph, state_to_legend[current_state].c_str(), "P");
  }
  lDrawResults_tifpa->Draw("same");

  //  LNL results
  cDrawResults->cd(2);
  gPad->SetLeftMargin(0.15);
  cDrawResults->cd(2)->DrawFrame(45, 1.e2, 65, 1.e8, ";bias voltage (V);DCR (Hz)");
  cDrawResults->cd(2)->SetLogy();

  //  Legend
  auto lDrawResults_lnl = new TLegend(0.17, 0.75, 0.6, 0.9);
  lDrawResults_lnl->SetFillColorAlpha(0., 0.);
  lDrawResults_lnl->SetLineColorAlpha(0., 0.);

  //  Loop to plot
  iTer = -1;
  for (auto current_state : list_of_lnl_states)
  {
    iTer++;
    auto current_graph = database::get_dcr_vbias_scan("25", "A1", current_state, 20, database::status_to_color[current_state]);
    current_graph->SetLineWidth(2);
    current_graph->Draw("samelp");
    lDrawResults_lnl->AddEntry(current_graph, state_to_legend[current_state].c_str(), "P");
  }
  lDrawResults_lnl->Draw("same");

  //  Save canvas
  cDrawResults->SaveAs("figures/plot_DCR.pdf");
  cDrawResults->SaveAs("figures/plot_DCR.png");
}

void plot_IV()
{
  //  States required
  std::vector<std::string> list_of_tifpa_states = {"NEW", "TIFPA-IRR1", "OANN-150-150h"};
  std::vector<std::string> list_of_lnl_states = {"NEW", "LNL-IRR1", "OANN-150-150h"};
  std::map<std::string, std::string> state_to_legend = {{"NEW", "New"}, {"TIFPA-IRR1", "#it{p}-irradiated at 10^{9} 1-MeV n_{eq}"}, {"LNL-IRR1", "#it{n}-irradiated at 10^{9} 1-MeV n_{eq}"}, {"OANN-150-150h", "Annealed 150h at 150C in oven"}};

  //  Output requested
  auto cDrawResults = new TCanvas("cDrawResults", "cDrawResults", 2500, 1000);
  cDrawResults->Divide(2, 1);

  //  TIFPA results
  cDrawResults->cd(1);
  gPad->SetLeftMargin(0.15);
  cDrawResults->cd(1)->DrawFrame(45, 2.e-11, 65, 2.e-4, ";bias voltage (V);current (A)");
  cDrawResults->cd(1)->SetLogy();

  //  Legend
  auto lDrawResults_tifpa = new TLegend(0.17, 0.75, 0.6, 0.9);
  lDrawResults_tifpa->SetFillColorAlpha(0., 0.);
  lDrawResults_tifpa->SetLineColorAlpha(0., 0.);

  //  Loop to plot
  auto iTer = -1;
  for (auto current_state : list_of_tifpa_states)
  {
    iTer++;
    auto current_graph = database::get_iv_scan("2", "A1", current_state, 20, database::status_to_color[current_state]);
    current_graph->SetLineWidth(2);
    current_graph->Draw("samelp");
    lDrawResults_tifpa->AddEntry(current_graph, state_to_legend[current_state].c_str(), "P");
  }
  lDrawResults_tifpa->Draw("same");

  //  LNL results
  cDrawResults->cd(2);
  gPad->SetLeftMargin(0.15);
  cDrawResults->cd(2)->DrawFrame(45, 2.e-11, 65, 2.e-4, ";bias voltage (V);current (A)");
  cDrawResults->cd(2)->SetLogy();

  //  Legend
  auto lDrawResults_lnl = new TLegend(0.17, 0.75, 0.6, 0.9);
  lDrawResults_lnl->SetFillColorAlpha(0., 0.);
  lDrawResults_lnl->SetLineColorAlpha(0., 0.);

  //  Loop to plot
  iTer = -1;
  for (auto current_state : list_of_lnl_states)
  {
    iTer++;
    auto current_graph = database::get_iv_scan("25", "A1", current_state, 20, database::status_to_color[current_state]);
    current_graph->SetLineWidth(2);
    current_graph->Draw("samelp");
    lDrawResults_lnl->AddEntry(current_graph, state_to_legend[current_state].c_str(), "P");
  }
  lDrawResults_lnl->Draw("same");

  //  Save canvas
  cDrawResults->SaveAs("figures/plot_IV.pdf");
  cDrawResults->SaveAs("figures/plot_IV.png");
}

void plot_ThScan()
{
  //  States required
  std::vector<std::string> list_of_tifpa_states = {"NEW", "TIFPA-IRR1", "OANN-150-150h"};
  std::vector<std::string> list_of_lnl_states = {"NEW", "LNL-IRR1", "OANN-150-150h"};
  std::map<std::string, std::string> state_to_legend = {{"NEW", "New"}, {"TIFPA-IRR1", "#it{p}-irradiated at 10^{9} 1-MeV n_{eq}"}, {"LNL-IRR1", "#it{n}-irradiated at 10^{9} 1-MeV n_{eq}"}, {"OANN-150-150h", "Annealed 150h at 150C in oven"}};

  //  Output requested
  auto cDrawResults = new TCanvas("cDrawResults", "cDrawResults", 2500, 1000);
  cDrawResults->Divide(2, 1);

  //  TIFPA results
  cDrawResults->cd(1);
  gPad->SetLeftMargin(0.15);
  cDrawResults->cd(1)->DrawFrame(0, 1.e0, 65, 1.e8, ";Threshold (a.u.);DCR (Hz)");
  cDrawResults->cd(1)->SetLogy();

  //  Legend
  auto lDrawResults_tifpa = new TLegend(0.17, 0.75, 0.6, 0.9);
  lDrawResults_tifpa->SetFillColorAlpha(0., 0.);
  lDrawResults_tifpa->SetLineColorAlpha(0., 0.);

  //  Loop to plot
  auto iTer = -1;
  for (auto current_state : list_of_tifpa_states)
  {
    iTer++;
    auto current_graph = database::get_dcr_threshold_scan("2", "A1", current_state, 20, database::status_to_color[current_state]);
    current_graph->SetLineWidth(2);
    current_graph->Draw("samelp");
    lDrawResults_tifpa->AddEntry(current_graph, state_to_legend[current_state].c_str(), "P");
  }
  lDrawResults_tifpa->Draw("same");

  //  LNL results
  cDrawResults->cd(2);
  gPad->SetLeftMargin(0.15);
  cDrawResults->cd(2)->DrawFrame(0, 1.e0, 65, 1.e8, ";Threshold (a.u.);DCR (Hz)");
  cDrawResults->cd(2)->SetLogy();

  //  Legend
  auto lDrawResults_lnl = new TLegend(0.17, 0.75, 0.6, 0.9);
  lDrawResults_lnl->SetFillColorAlpha(0., 0.);
  lDrawResults_lnl->SetLineColorAlpha(0., 0.);

  //  Loop to plot
  iTer = -1;
  for (auto current_state : list_of_lnl_states)
  {
    iTer++;
    auto current_graph = database::get_dcr_threshold_scan("25", "A1", current_state, 20, database::status_to_color[current_state]);
    current_graph->SetLineWidth(2);
    current_graph->Draw("samelp");
    lDrawResults_lnl->AddEntry(current_graph, state_to_legend[current_state].c_str(), "P");
  }
  lDrawResults_lnl->Draw("same");

  //  Save canvas
  cDrawResults->SaveAs("figures/plot_ThScan.pdf");
  cDrawResults->SaveAs("figures/plot_ThScan.png");

  for (auto current_state : list_of_tifpa_states)
    database::get_cross_talk("2", "A1", current_state, Form("figures/plot_ThScan_check_%i_%s", 2, current_state.c_str()));
  for (auto current_state : list_of_lnl_states)
    database::get_cross_talk("25", "A1", current_state, Form("figures/plot_ThScan_check_%i_%s", 25, current_state.c_str()));
  for (auto current_state : list_of_tifpa_states)
    database::get_sig_amp("2", "A1", current_state, Form("figures/plot_ThScanSigAmp_check_%i_%s", 2, current_state.c_str()));
}

void plot_test(int sensor)
{
  //  New x-axis
  std::vector<std::array<float, 2>> x_axis_lnl_irr = {{0, 0.}, {10. * 60., 0.}, {20. * 60., 0.}, {30. * 60., 0.}, {60. * 60., 0.}, {90 * 60, 0}, {120 * 60, 0}, {150 * 60, 0}, {180 * 60, 0}, {180 * 60 + 1.5 * 60 * 60, 0}, {180 * 60 + 3 * 60 * 60, 0}, {180 * 60 + 4.5 * 60 * 60, 0}, {180 * 60 + 9 * 60 * 60, 0}, {180 * 60 + 13.5 * 60 * 60, 0}, {180 * 60 + 18 * 60 * 60, 0}, {180 * 60 + 33 * 60 * 60, 0}, {180 * 60 + 48 * 60 * 60, 0}, {180 * 60 + 63 * 60 * 60, 0}, {180 * 60 + 108 * 60 * 60, 0}, {180 * 60 + 153 * 60 * 60, 0}, {180 * 60 + 198 * 60 * 60, 0}, {180 * 60 + 348 * 60 * 60, 0}, {180 * 60 + 498 * 60 * 60, 0}};

  std::vector<std::array<float, 2>> x_axis_tifpa_irr = {{0, 0.}, {30. * 60., 0.}, {2.5 * 60 * 60., 0.}, {24. * 60 * 60., 0.}};

  std::vector<std::array<float, 2>> x_axis_custom = {{2700., 0.}};

  //  Ref utility
  auto graphs_of_ref_utility = database::get_general_TGraphs_iv(database::sensors_full[sensor], {{"NEW", {"13"}}, {"NEW", {"21"}}, {"NEW", {"22"}}, {"NEW", {"11"}}, {"TIFPA-IRR1", {"13"}}, {"NEW", {"23"}}}, 4);

  //  Self annealing at 100C
  auto graphs_of_sann_100_lnl_irr = database::get_general_TGraphs_iv(database::sensors_full[sensor],
                                                                     {{"TIFPA-IRR1", {"13"}}, {"SANN-100-30m", {"13"}}, {"SANN-100-2.5h", {"13"}}, {"SANN-100-24h", {"13"}}},
                                                                     4., database::status_to_marker["LNL-IRR1"], database::status_to_color["LNL-IRR1"]);

  for (auto &current_graph : graphs_of_sann_100_lnl_irr)
  {
    //  Reassign the x-axis to reflect actual time
    graphutils::reassign_x_values(current_graph, x_axis_tifpa_irr);

    //  Scale to the lnl-irr1 point
    current_graph = graphutils::add(current_graph, {-graphs_of_ref_utility[0]->GetPointY(0), graphs_of_ref_utility[0]->GetErrorY(0)});
    current_graph = graphutils::scale(current_graph, {graphs_of_sann_100_lnl_irr[0]->GetPointY(0), graphs_of_sann_100_lnl_irr[0]->GetErrorY(0)});

    //  Define graphics
    current_graph->SetMarkerStyle(database::status_to_marker["TIFPA-IRR1"]);
    current_graph->SetMarkerColor(kYellow - 2);
    current_graph->SetLineColor(kYellow - 2);
  }

  /*
    //  Self annealing at 125C
    auto graphs_of_sann_125_lnl_irr = database::get_general_TGraphs_iv(database::sensors_full[0],
                                                                       {{"SANN-100-24h", {"13"}}, {"SANN-125-30m", {"13"}}, {"SANN-125-2.5h", {"13"}}, {"SANN-125-24h", {"13"}}},
                                                                       4., database::status_to_marker["LNL-IRR1"], database::status_to_color["LNL-IRR1"]);

    for (auto &current_graph : graphs_of_sann_125_lnl_irr)
    {
      //  Reassign the x-axis to reflect actual time
      graphutils::reassign_x_values(current_graph, x_axis_tifpa_irr);

      //  Scale to the lnl-irr1 point
      current_graph = graphutils::add(current_graph, {-graphs_of_ref_utility[0]->GetPointY(0), graphs_of_ref_utility[0]->GetErrorY(0)});
      current_graph = graphutils::scale(current_graph, {graphs_of_sann_125_lnl_irr[0]->GetPointY(0), graphs_of_sann_125_lnl_irr[0]->GetErrorY(0)});

      //  Define graphics
      current_graph->SetMarkerStyle(database::status_to_marker["TIFPA-IRR1"]);
      current_graph->SetMarkerColor(database::status_to_color["TIFPA-IRR1"]);
      current_graph->SetLineColor(database::status_to_color["TIFPA-IRR1"]);
    }
    */

  //  Oven annealing at 150C
  auto graphs_of_oann_150_lnl_irr = database::get_general_TGraphs_iv(database::sensors_full[sensor],
                                                                     {{"LNL-IRR1", {"23"}}, {"OANN-150-10m", {"23"}}, {"OANN-150-10m-2", {"23"}}, {"OANN-150-10m-3", {"23"}}, {"OANN-150-30m", {"23"}}, {"OANN-150-30m-2", {"23"}}, {"OANN-150-30m-3", {"23"}}, {"OANN-150-30m-4", {"23"}}, {"OANN-150-30m-5", {"23"}}, {"OANN-150-1.5h", {"23"}}, {"OANN-150-1.5h-2", {"23"}}, {"OANN-150-1.5h-3", {"23"}}, /*{"OANN-150-4.5h", {"23"}},*/ {"OANN-150-4.5h-2", {"23"}}, {"OANN-150-4.5h-3", {"23"}}, {"OANN-150-15h", {"23"}}, {"OANN-150-15h-2", {"23"}}, {"OANN-150-15h-3", {"23"}}, {"OANN-150-45h", {"23"}}, {"OANN-150-45h-2", {"23"}}, {"OANN-150-45h-3", {"23"}}, {"OANN-150-150h", {"23"}}, {"OANN-150-150h-2", {"23"}}},
                                                                     4., database::status_to_marker["LNL-IRR1"], database::status_to_color["LNL-IRR1"]);

  for (auto &current_graph : graphs_of_oann_150_lnl_irr)
  {
    //  Reassign the x-axis to reflect actual time
    graphutils::reassign_x_values(current_graph, x_axis_lnl_irr);

    //  Scale to the lnl-irr1 point
    current_graph = graphutils::add(current_graph, {-graphs_of_ref_utility[0]->GetPointY(5), graphs_of_ref_utility[0]->GetErrorY(5)});
    current_graph = graphutils::scale(current_graph, {graphs_of_oann_150_lnl_irr[0]->GetPointY(0), graphs_of_oann_150_lnl_irr[0]->GetErrorY(0)});

    //  Define graphics
    current_graph->SetMarkerStyle(database::status_to_marker["LNL-IRR1"]);
    current_graph->SetMarkerColor(database::status_to_color["LNL-IRR1"]);
    current_graph->SetLineColor(database::status_to_color["LNL-IRR1"]);
  }

  //  Self annealing at 150C
  auto graphs_of_sann_150_lnl_irr = database::get_general_TGraphs_iv(database::sensors_full[sensor],
                                                                     {{"LNL-IRR1", {"21"}}, {"SANN-150-10m", {"21"}}, {"SANN-150-10m-2", {"21"}}, {"SANN-150-10m-3", {"21"}}, {"SANN-150-30m", {"21"}}, {"SANN-150-30m-2", {"21"}}, {"SANN-150-30m-3", {"21"}}, {"SANN-150-30m-4", {"21"}}, {"SANN-150-30m-5", {"21"}}, {"SANN-150-1.5h", {"21"}}, {"SANN-150-1.5h-2", {"21"}}, {"SANN-150-1.5h-3", {"21"}}, {"SANN-150-4.5h", {"21"}}, {"SANN-150-4.5h-2", {"21"}}, {"SANN-150-4.5h-3", {"21"}}, {"SANN-150-15h", {"21"}}, {"SANN-150-15h-2", {"21"}}, {"SANN-150-15h-3", {"21"}}, {"SANN-150-45h", {"21"}}, {"SANN-150-45h-2", {"21"}}, {"SANN-150-45h-3", {"21"}}, {"SANN-150-150h", {"21"}}, {"SANN-150-150h-2", {"21"}}},
                                                                     4., database::status_to_marker["LNL-IRR1"], database::status_to_color["LNL-IRR1"]);

  for (auto &current_graph : graphs_of_sann_150_lnl_irr)
  {
    //  Reassign the x-axis to reflect actual time
    graphutils::reassign_x_values(current_graph, x_axis_lnl_irr);

    //  Scale to the lnl-irr1 point
    current_graph = graphutils::add(current_graph, {-graphs_of_ref_utility[0]->GetPointY(1), graphs_of_ref_utility[0]->GetErrorY(1)});
    current_graph = graphutils::scale(current_graph, {graphs_of_sann_150_lnl_irr[0]->GetPointY(0), graphs_of_sann_150_lnl_irr[0]->GetErrorY(0)});

    //  Define graphics
    current_graph->SetMarkerStyle(database::status_to_marker["LNL-IRR1"]);
    current_graph->SetMarkerColor(database::status_to_color["LNL-IRR1"]);
    current_graph->SetLineColor(database::status_to_color["LNL-IRR1"]);
  }

  //  Self annealing at 175C
  auto graphs_of_sann_175_lnl_irr = database::get_general_TGraphs_iv(database::sensors_full[sensor],
                                                                     {{"LNL-IRR1", {"22"}}, {"SANN-175-10m", {"22"}}, {"SANN-175-10m-2", {"22"}}, {"SANN-175-10m-3", {"22"}}, {"SANN-175-30m", {"22"}}, {"SANN-175-30m-2", {"22"}}, {"SANN-175-30m-3", {"22"}}, {"SANN-175-30m-4", {"22"}}, {"SANN-175-30m-5", {"22"}}, {"SANN-175-1.5h", {"22"}}, {"SANN-175-1.5h-2", {"22"}}, {"SANN-175-1.5h-3", {"22"}}, {"SANN-175-4.5h", {"22"}}, {"SANN-175-4.5h-2", {"22"}}, {"SANN-175-4.5h-3", {"22"}}, {"SANN-175-15h", {"22"}}, {"SANN-175-15h-2", {"22"}}, {"SANN-175-15h-3", {"22"}}, {"SANN-175-45h", {"22"}}, {"SANN-175-45h-2", {"22"}}, {"SANN-175-45h-3", {"22"}}, {"SANN-175-150h", {"22"}}, {"SANN-175-150h-2", {"22"}}},
                                                                     4., database::status_to_marker["LNL-IRR1"], database::status_to_color["LNL-IRR1"]);

  for (auto &current_graph : graphs_of_sann_175_lnl_irr)
  {
    //  Reassign the x-axis to reflect actual time
    graphutils::reassign_x_values(current_graph, x_axis_lnl_irr);

    //  Scale to the lnl-irr1 point
    current_graph = graphutils::add(current_graph, {-graphs_of_ref_utility[0]->GetPointY(2), graphs_of_ref_utility[0]->GetErrorY(2)});
    current_graph = graphutils::scale(current_graph, {graphs_of_sann_175_lnl_irr[0]->GetPointY(0), graphs_of_sann_175_lnl_irr[0]->GetErrorY(0)});

    //  Define graphics
    current_graph->SetMarkerStyle(database::status_to_marker["LNL-IRR1"]);
    current_graph->SetMarkerColor(database::status_to_color["LNL-IRR1"]);
    current_graph->SetLineColor(database::status_to_color["LNL-IRR1"]);
  }

  //  Online self annealing at 175C
  auto graphs_of_online_sann_175_lnl_irr = database::get_general_TGraphs_iv(database::sensors_full[sensor],
                                                                            {{"TIFPA-IRR1", {"11"}}},
                                                                            4., database::status_to_marker["TIFPA-IRR1"], database::status_to_color["TIFPA-IRR1"]);

  //  Define the fit function and initalise
  TF1 *double_component_decay = new TF1("double_component_decay", "[0]+TMath::Power([1]*x+[2],[3])");
  double_component_decay->FixParameter(0, 0.025);
  // double_component_decay->SetParLimits(1, -1000000, 1000000);
  // double_component_decay->SetParLimits(2, 0, 1000000);
  // double_component_decay->SetParLimits(3, 0, 1000000);

  /*
    TF1 *double_component_decay = new TF1("double_component_decay", "([0])/([0]+[1]+[2])+([1])/([0]+[1]+[2])*TMath::Exp(-x/[3])+([2])/([0]+[1]+[2])*TMath::Exp(-x/[4])");
    double_component_decay->SetParLimits(0, 0, 1);
    double_component_decay->SetParLimits(1, 0, 1);
    double_component_decay->SetParLimits(2, 0, 1);
    double_component_decay->SetParLimits(3, 0, 1000000);
    double_component_decay->SetParLimits(4, 0, 1000000);
    */

  //  Plot the results

  // graphs_of_sann_100_lnl_irr[0]->Fit(double_component_decay);
  // graphs_of_sann_100_lnl_irr[0]->Fit(double_component_decay);
  // graphs_of_sann_100_lnl_irr[0]->Draw("SAME LEP");
  //  graphs_of_sann_125_lnl_irr[0]->Fit(double_component_decay);
  //  graphs_of_sann_125_lnl_irr[0]->Draw("SAME LEP");

  TLatex *llatex = new TLatex();

  TCanvas *cPlot_self_ann_1 = new TCanvas();
  gStyle->SetOptFit(11111);
  gPad->DrawFrame(100, 0.001, 10000000, 1.1, ";time of annealing (s);Fraction of damage");
  gPad->SetLogx();
  gPad->SetLogy();
  // double_component_decay->SetParameters(0.01, 0.14, 0.85, 100., 1000.);
  double_component_decay->SetParameters(0.025, 0.0001, 4, -1);
  double_component_decay->SetParLimits(0, 0.01, 0.05);
  graphs_of_sann_150_lnl_irr[0]->Draw("SAME LEP");
  llatex->DrawLatexNDC(0.13, 0.15, database::sensors_full[sensor].c_str());
  llatex->DrawLatexNDC(0.13, 0.20, "150C");

  auto norms = get_normalisations(double_component_decay);
  llatex->DrawLatexNDC(0.13, 0.25, Form("res. %.2f exp1 %.2f exp2 %.2f", norms[0][0], norms[1][0], norms[2][0]));

  TCanvas *cPlot_self_ann_2 = new TCanvas();
  gStyle->SetOptFit(11111);
  gPad->DrawFrame(100, 0.001, 10000000, 1.1, ";time of annealing (s);Fraction of damage");
  gPad->SetLogx();
  gPad->SetLogy();
  double_component_decay->SetParameters(0.025, 0.0001, 4, -1);
  graphs_of_sann_175_lnl_irr[0]->Fit(double_component_decay);
  graphs_of_sann_175_lnl_irr[0]->Fit(double_component_decay);
  graphs_of_sann_175_lnl_irr[0]->Draw("SAME LEP");
  llatex->DrawLatexNDC(0.13, 0.15, database::sensors_full[sensor].c_str());
  llatex->DrawLatexNDC(0.13, 0.20, "175C");

  norms = get_normalisations(double_component_decay);
  llatex->DrawLatexNDC(0.13, 0.25, Form("res. %.2f exp1 %.2f exp2 %.2f", norms[0][0], norms[1][0], norms[2][0]));

  TCanvas *cPlot_self_ann_3 = new TCanvas();
  gStyle->SetOptFit(11111);
  gPad->DrawFrame(100, 0.001, 10000000, 1.1, ";time of annealing (s);Fraction of damage");
  gPad->SetLogx();
  gPad->SetLogy();
  double_component_decay->SetParameters(0.025, 0.0001, 4, -1);
  graphs_of_oann_150_lnl_irr[0]->Fit(double_component_decay);
  graphs_of_oann_150_lnl_irr[0]->Fit(double_component_decay);
  graphs_of_oann_150_lnl_irr[0]->Draw("SAME LEP");
  graphs_of_oann_150_lnl_irr[1]->Draw("SAME PE2");
  llatex->DrawLatexNDC(0.13, 0.15, database::sensors_full[sensor].c_str());
  llatex->DrawLatexNDC(0.13, 0.20, "150C ovn");

  norms = get_normalisations(double_component_decay);
  llatex->DrawLatexNDC(0.13, 0.25, Form("res. %.2f exp1 %.2f exp2 %.2f", norms[0][0], norms[1][0], norms[2][0]));

  for (auto &current_graph : graphs_of_online_sann_175_lnl_irr)
  {
    //  Reassign the x-axis to reflect actual time
    graphutils::reassign_x_values(current_graph, x_axis_custom);

    //  Scale to the lnl-irr1 point
    current_graph = graphutils::add(current_graph, {-graphs_of_ref_utility[0]->GetPointY(3), graphs_of_ref_utility[0]->GetErrorY(3)});
    current_graph = graphutils::scale(current_graph, {graphs_of_ref_utility[0]->GetPointY(4), graphs_of_ref_utility[0]->GetErrorY(4)});

    //  Define graphics
    current_graph->SetMarkerStyle(24);
    current_graph->SetMarkerColor(database::status_to_color["LNL-IRR1"]);
    current_graph->SetLineColor(database::status_to_color["LNL-IRR1"]);
  }
  graphs_of_online_sann_175_lnl_irr[0]->Draw("SAME LEP");

  double damage_prediction = 0;
  for (auto i_ter = 0; i_ter < 5; i_ter++)
    damage_prediction += (1. / 5.) * double_component_decay->Eval(900 * (1 + i_ter));

  TGraphErrors *test = new TGraphErrors();
  test->SetPoint(0, 2700, damage_prediction);
  test->SetPointError(0, 0, 0);
  test->SetMarkerStyle(database::status_to_marker["LNL-IRR1"]);
  test->SetMarkerColor(kRed);
  test->SetLineColor(kRed);
  test->Draw("SAME LEP");
}

void plot_test_2()
{
}

void TIFPA_2023_pre_ann_iv(std::string outfile_name = "out.root")
{
  //  Load database
  database::basedir = "/Users/nrubini/Analysis/ePIC/memory/sipm4eic-2023-characterisation/Data/";
  database::read_database(database::basedir + "database.txt");

  //  General set-up
  TLatex *l_latex = new TLatex();

  //  --- --- --- OV current
  //  --- --- --- --- OV current @4V pre annealing
  //  Canvas set-up
  TCanvas *ov_current_pre_annealing = new TCanvas("", "", 800, 800);
  gStyle->SetOptStat(0);
  gPad->SetGridy();
  gPad->SetMargin(0.15, 0.05, 0.15, 0.05);
  //  Frame
  TH1F *h_frame_pre_ann = new TH1F("h_frame_pre_ann", ";;Ratio of damage current @ 4 ov.", 3, 0, 3);
  h_frame_pre_ann->SetMinimum(0.65);
  h_frame_pre_ann->SetMaximum(1.35);
  h_frame_pre_ann->GetXaxis()->SetBinLabel(1, "#it{p}-irradiated");
  h_frame_pre_ann->GetXaxis()->SetBinLabel(2, "150h 150C prev. ann.");
  h_frame_pre_ann->GetXaxis()->SetBinLabel(3, "470h 150C prev. ann.");
  h_frame_pre_ann->GetXaxis()->SetLabelSize(0.04);
  h_frame_pre_ann->Draw();

  //  Generate TGraphErrors
  auto graphs_tifpa_pre_ann_sens1 = database::get_general_TGraphs_iv("HPK S13360-3050VS", {{"TIFPA-IRR1", {"1", "2", "13", "14", "15", "16"}}, {"TIFPA-IRR1", {"3"}}, {"TIFPA-IRR1", {"4"}}}, 4., 20, kBlue - 2);
  auto graphs_tifpa_pre_ann_baseline_sens1 = database::get_general_TGraphs_iv("HPK S13360-3050VS", {{"NEW", {"1", "2", "13", "14", "15", "16"}}, {"NEW", {"3"}}, {"NEW", {"4"}}}, 4., database::status_to_marker["TIFPA-IRR1"], kBlue - 2);
  std::vector<TGraphErrors *> graphs_tifpa_pre_ann_norm_sens1 = {graphutils::diff(graphs_tifpa_pre_ann_sens1[0], graphs_tifpa_pre_ann_baseline_sens1[0]), graphutils::diff(graphs_tifpa_pre_ann_sens1[1], graphs_tifpa_pre_ann_baseline_sens1[1])};
  auto norm_val = graphs_tifpa_pre_ann_norm_sens1[0]->GetPointY(0);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens1[0], 1. / norm_val);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens1[1], 1. / norm_val);
  graphs_tifpa_pre_ann_norm_sens1[0]->SetMarkerSize(2);
  graphs_tifpa_pre_ann_norm_sens1[1]->SetMarkerSize(2);
  graphs_tifpa_pre_ann_norm_sens1[0]->Draw("SAME EP");

  auto graphs_tifpa_pre_ann_sens2 = database::get_general_TGraphs_iv("HPK S13360-3075VS", {{"TIFPA-IRR1", {"1", "2", "13", "14", "15", "16"}}, {"TIFPA-IRR1", {"3"}}, {"TIFPA-IRR1", {"4"}}}, 4., 21, kAzure - 2);
  auto graphs_tifpa_pre_ann_baseline_sens2 = database::get_general_TGraphs_iv("HPK S13360-3075VS", {{"NEW", {"1", "2", "13", "14", "15", "16"}}, {"NEW", {"3"}}, {"NEW", {"4"}}}, 4., database::status_to_marker["TIFPA-IRR1"], kBlue - 2);
  std::vector<TGraphErrors *> graphs_tifpa_pre_ann_norm_sens2 = {graphutils::diff(graphs_tifpa_pre_ann_sens2[0], graphs_tifpa_pre_ann_baseline_sens2[0]), graphutils::diff(graphs_tifpa_pre_ann_sens2[1], graphs_tifpa_pre_ann_baseline_sens2[1])};
  norm_val = graphs_tifpa_pre_ann_norm_sens2[0]->GetPointY(0);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens2[0], 1. / norm_val);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens2[1], 1. / norm_val);
  graphs_tifpa_pre_ann_norm_sens2[0]->SetMarkerSize(2);
  graphs_tifpa_pre_ann_norm_sens2[1]->SetMarkerSize(2);
  graphs_tifpa_pre_ann_norm_sens2[0]->Draw("SAME EP");
  graphs_tifpa_pre_ann_norm_sens2[1]->Draw("SAME E[]P");

  auto graphs_tifpa_pre_ann_sens3 = database::get_general_TGraphs_iv("HPK S14161-3050HS", {{"TIFPA-IRR1", {"1", "2", "13", "14", "15", "16"}}, {"TIFPA-IRR1", {"3"}}, {"TIFPA-IRR1", {"4"}}}, 4., 33, kAzure - 4);
  auto graphs_tifpa_pre_ann_baseline_sens3 = database::get_general_TGraphs_iv("HPK S14161-3050HS", {{"NEW", {"1", "2", "13", "14", "15", "16"}}, {"NEW", {"3"}}, {"NEW", {"4"}}}, 4., database::status_to_marker["TIFPA-IRR1"], kBlue - 2);
  std::vector<TGraphErrors *> graphs_tifpa_pre_ann_norm_sens3 = {graphutils::diff(graphs_tifpa_pre_ann_sens3[0], graphs_tifpa_pre_ann_baseline_sens3[0]), graphutils::diff(graphs_tifpa_pre_ann_sens3[1], graphs_tifpa_pre_ann_baseline_sens3[1])};
  norm_val = graphs_tifpa_pre_ann_norm_sens3[0]->GetPointY(0);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens3[0], 1. / norm_val);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens3[1], 1. / norm_val);
  graphs_tifpa_pre_ann_norm_sens3[0]->SetMarkerSize(2);
  graphs_tifpa_pre_ann_norm_sens3[1]->SetMarkerSize(2);
  graphs_tifpa_pre_ann_norm_sens3[0]->Draw("SAME EP");
  graphs_tifpa_pre_ann_norm_sens3[1]->Draw("SAME E[]P");

  //  TLegend
  TLegend *l_ov_current_pre_annealing = new TLegend(0.175, 0.825, 0.500, 0.925);
  l_ov_current_pre_annealing->SetLineColorAlpha(0., 0.);
  l_ov_current_pre_annealing->SetFillStyle(0.);
  l_ov_current_pre_annealing->AddEntry(graphs_tifpa_pre_ann_norm_sens1[0], "HPK S13360-3050VS", "P");
  l_ov_current_pre_annealing->AddEntry(graphs_tifpa_pre_ann_norm_sens2[0], "HPK S13360-3075VS", "P");
  l_ov_current_pre_annealing->AddEntry(graphs_tifpa_pre_ann_norm_sens3[0], "HPK S14161-3050HS", "P");
  l_ov_current_pre_annealing->Draw("SAME");

  //  Save canvas
  l_latex->SetTextFont(42);
  l_latex->SetTextSize(0.025);
  l_latex->DrawLatexNDC(0.620, 0.915, "normalised to #it{p}-irradiated eq.");
  l_latex->DrawLatexNDC(0.620, 0.885, "all irradiations at 10^{9} 1-MeV n_{eq}");
  ov_current_pre_annealing->SaveAs("./figures/TIFPA_2023_ov_current_pre_annealing.png");
}

void TIFPA_2023_pre_ann_ct(std::string outfile_name = "out.root")
{
  //  Load database
  database::basedir = "/Users/nrubini/Analysis/ePIC/memory/sipm4eic-2023-characterisation/Data/";
  database::read_database(database::basedir + "database.txt");

  //  General set-up
  TLatex *l_latex = new TLatex();

  //  --- --- --- OV current
  //  --- --- --- --- OV current @4V pre annealing
  //  Canvas set-up
  TCanvas *ov_ct_pre_annealing = new TCanvas("", "", 800, 800);
  gStyle->SetOptStat(0);
  gPad->SetGridy();
  gPad->SetMargin(0.15, 0.05, 0.15, 0.05);
  //  Frame
  TH1F *h_frame_pre_ann = new TH1F("h_frame_pre_ann", ";;Ratio of cross-talk probability @ -- ov.", 3, 0, 3);
  h_frame_pre_ann->SetMinimum(-1.0);
  h_frame_pre_ann->SetMaximum(3.0);
  h_frame_pre_ann->SetBinContent(1, -10);
  h_frame_pre_ann->SetBinContent(2, -10);
  h_frame_pre_ann->SetBinContent(3, -10);
  h_frame_pre_ann->GetXaxis()->SetBinLabel(1, "#it{p}-irradiated");
  h_frame_pre_ann->GetXaxis()->SetBinLabel(2, "150h 150C prev. ann.");
  h_frame_pre_ann->GetXaxis()->SetBinLabel(3, "470h 150C prev. ann.");
  h_frame_pre_ann->GetXaxis()->SetLabelSize(0.04);
  h_frame_pre_ann->Draw();

  //  Generate TGraphErrors
  auto graphs_tifpa_pre_ann_sens1 = database::get_general_TGraphs_ct("HPK S13360-3050VS", {{"TIFPA-IRR1", {"1", "2", "13", "14", "15", "16"}}, {"TIFPA-IRR1", {"3"}}, {"TIFPA-IRR1", {"4"}}}, "./figures/test", 20, kBlue - 2);
  auto graphs_tifpa_pre_ann_baseline_sens1 = database::get_general_TGraphs_ct("HPK S13360-3050VS", {{"NEW", {"1", "2", "13", "14", "15", "16"}}, {"NEW", {"3"}}, {"NEW", {"4"}}}, "./figures/test", database::status_to_marker["TIFPA-IRR1"], kBlue - 2);
  std::vector<TGraphErrors *> graphs_tifpa_pre_ann_norm_sens1 = {graphutils::diff(graphs_tifpa_pre_ann_sens1[0], graphs_tifpa_pre_ann_baseline_sens1[0]), graphutils::diff(graphs_tifpa_pre_ann_sens1[1], graphs_tifpa_pre_ann_baseline_sens1[1])};
  auto norm_val = graphs_tifpa_pre_ann_norm_sens1[0]->GetPointY(0);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens1[0], 1. / norm_val);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens1[1], 1. / norm_val);
  graphs_tifpa_pre_ann_norm_sens1[0]->SetMarkerSize(2);
  graphs_tifpa_pre_ann_norm_sens1[1]->SetMarkerSize(2);
  ov_ct_pre_annealing->cd();
  graphs_tifpa_pre_ann_norm_sens1[0]->Draw("SAME EP");
  graphs_tifpa_pre_ann_norm_sens1[1]->Draw("SAME E[]P");

  auto graphs_tifpa_pre_ann_sens2 = database::get_general_TGraphs_ct("HPK S13360-3075VS", {{"TIFPA-IRR1", {"1", "2", "13", "14", "15", "16"}}, {"TIFPA-IRR1", {"3"}}, {"TIFPA-IRR1", {"4"}}}, "./figures/test", 21, kAzure - 2);
  auto graphs_tifpa_pre_ann_baseline_sens2 = database::get_general_TGraphs_ct("HPK S13360-3075VS", {{"NEW", {"1", "2", "13", "14", "15", "16"}}, {"NEW", {"3"}}, {"NEW", {"4"}}}, "./figures/test", database::status_to_marker["TIFPA-IRR1"], kBlue - 2);
  std::vector<TGraphErrors *> graphs_tifpa_pre_ann_norm_sens2 = {graphutils::diff(graphs_tifpa_pre_ann_sens2[0], graphs_tifpa_pre_ann_baseline_sens2[0]), graphutils::diff(graphs_tifpa_pre_ann_sens2[1], graphs_tifpa_pre_ann_baseline_sens2[1])};
  norm_val = graphs_tifpa_pre_ann_norm_sens2[0]->GetPointY(0);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens2[0], 1. / norm_val);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens2[1], 1. / norm_val);
  graphs_tifpa_pre_ann_norm_sens2[0]->SetMarkerSize(2);
  graphs_tifpa_pre_ann_norm_sens2[1]->SetMarkerSize(2);
  ov_ct_pre_annealing->cd();
  graphs_tifpa_pre_ann_norm_sens2[0]->Draw("SAME EP");
  graphs_tifpa_pre_ann_norm_sens2[1]->Draw("SAME E[]P");

  auto graphs_tifpa_pre_ann_sens3 = database::get_general_TGraphs_ct("HPK S14161-3050HS", {{"TIFPA-IRR1", {"1", "2", "13", "14", "15", "16"}}, {"TIFPA-IRR1", {"3"}}, {"TIFPA-IRR1", {"4"}}}, "./figures/test", 33, kAzure - 4);
  auto graphs_tifpa_pre_ann_baseline_sens3 = database::get_general_TGraphs_ct("HPK S14161-3050HS", {{"NEW", {"1", "2", "13", "14", "15", "16"}}, {"NEW", {"3"}}, {"NEW", {"4"}}}, "./figures/test", database::status_to_marker["TIFPA-IRR1"], kBlue - 2);
  std::vector<TGraphErrors *> graphs_tifpa_pre_ann_norm_sens3 = {graphutils::diff(graphs_tifpa_pre_ann_sens3[0], graphs_tifpa_pre_ann_baseline_sens3[0]), graphutils::diff(graphs_tifpa_pre_ann_sens3[1], graphs_tifpa_pre_ann_baseline_sens3[1])};
  norm_val = graphs_tifpa_pre_ann_norm_sens3[0]->GetPointY(0);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens3[0], 1. / norm_val);
  graphutils::y_scale(graphs_tifpa_pre_ann_norm_sens3[1], 1. / norm_val);
  graphs_tifpa_pre_ann_norm_sens3[0]->SetMarkerSize(2);
  graphs_tifpa_pre_ann_norm_sens3[1]->SetMarkerSize(2);
  ov_ct_pre_annealing->cd();
  graphs_tifpa_pre_ann_norm_sens3[0]->Draw("SAME EP");
  graphs_tifpa_pre_ann_norm_sens2[1]->Draw("SAME E[]P");

  //  TLegend
  TLegend *l_ov_ct_pre_annealing = new TLegend(0.175, 0.825, 0.500, 0.925);
  l_ov_ct_pre_annealing->SetLineColorAlpha(0., 0.);
  l_ov_ct_pre_annealing->SetFillStyle(0.);
  l_ov_ct_pre_annealing->AddEntry(graphs_tifpa_pre_ann_norm_sens1[0], "HPK S13360-3050VS", "P");
  l_ov_ct_pre_annealing->AddEntry(graphs_tifpa_pre_ann_norm_sens2[0], "HPK S13360-3075VS", "P");
  l_ov_ct_pre_annealing->AddEntry(graphs_tifpa_pre_ann_norm_sens3[0], "HPK S14161-3050HS", "P");
  l_ov_ct_pre_annealing->Draw("SAME");

  //  Save canvas
  l_latex->SetTextFont(42);
  l_latex->SetTextSize(0.025);
  l_latex->DrawLatexNDC(0.620, 0.915, "normalised to #it{p}-irradiated eq.");
  l_latex->DrawLatexNDC(0.620, 0.885, "all irradiations at 10^{9} 1-MeV n_{eq}");
  ov_ct_pre_annealing->SaveAs("./figures/TIFPA_2023_ov_ct_pre_annealing.png");
}

void TIFPA_2023_online_ann_iv(std::string outfile_name = "out.root")
{
  //  Load database
  database::basedir = "/Users/nrubini/Analysis/ePIC/memory/sipm4eic-2023-characterisation/Data/";
  database::read_database(database::basedir + "database.txt");

  //  General set-up
  TLatex *l_latex = new TLatex();
  //  --- --- --- --- OV current @4V online annealing
  //  Canvas set-up
  TCanvas *ov_current_online_annealing = new TCanvas("", "", 800, 800);
  gStyle->SetOptStat(0);
  gPad->SetLogy();
  gPad->SetGridy();
  gPad->SetMargin(0.15, 0.05, 0.15, 0.05);
  //  Frame
  TH1F *h_frame_online_ann = new TH1F("h_frame", ";;Ratio of damage current @ 4 ov.", 4, 0, 4);
  h_frame_online_ann->SetMinimum(0.005);
  h_frame_online_ann->SetMaximum(5.);
  h_frame_online_ann->GetXaxis()->SetBinLabel(1, "#it{p}-irradiated");
  h_frame_online_ann->GetXaxis()->SetBinLabel(2, "#splitline{150h 150C}{oven ann.}");
  h_frame_online_ann->GetXaxis()->SetBinLabel(3, "#splitline{30m x9 175C}{on. fwd. ann.}");
  h_frame_online_ann->GetXaxis()->SetBinLabel(4, "#splitline{30m x9 175C}{on. rev. ann.}");
  h_frame_online_ann->GetXaxis()->SetLabelSize(0.04);
  h_frame_online_ann->Draw();

  //  Generate TGraphErrors
  auto graphs_tifpa_online_ann_sens1 = database::get_general_TGraphs_iv("HPK S13360-3050VS", {{"TIFPA-IRR1", {"1", "2", "13", "14", "15", "16"}}, {"OANN-150-150h", {"2"}}, {"TIFPA-IRR1", {"11"}}, {"TIFPA-IRR1", {"12"}}}, 4., 20, kBlue - 2);
  auto graphs_tifpa_online_ann_baseline_sens1 = database::get_general_TGraphs_iv("HPK S13360-3050VS", {{"NEW", {"1", "2", "13", "14", "15", "16"}}, {"NEW", {"2"}}, {"NEW", {"11"}}, {"NEW", {"12"}}}, 4., database::status_to_marker["TIFPA-IRR1"], kBlue - 2);
  std::vector<TGraphErrors *> graphs_tifpa_online_ann_norm_sens1 = {graphutils::diff(graphs_tifpa_online_ann_sens1[0], graphs_tifpa_online_ann_baseline_sens1[0]), graphutils::diff(graphs_tifpa_online_ann_sens1[1], graphs_tifpa_online_ann_baseline_sens1[1])};
  auto norm_val = graphs_tifpa_online_ann_norm_sens1[0]->GetPointY(0);
  graphutils::y_scale(graphs_tifpa_online_ann_norm_sens1[0], 1. / norm_val);
  graphutils::y_scale(graphs_tifpa_online_ann_norm_sens1[1], 1. / norm_val);
  graphs_tifpa_online_ann_norm_sens1[0]->SetMarkerSize(2);
  graphs_tifpa_online_ann_norm_sens1[1]->SetMarkerSize(2);
  graphs_tifpa_online_ann_norm_sens1[0]->Draw("SAME EP");

  auto graphs_tifpa_online_ann_sens2 = database::get_general_TGraphs_iv("HPK S13360-3075VS", {{"TIFPA-IRR1", {"1", "2", "13", "14", "15", "16"}}, {"OANN-150-150h", {"2"}}, {"TIFPA-IRR1", {"11"}}, {"TIFPA-IRR1", {"12"}}}, 4., 21, kAzure - 2);
  auto graphs_tifpa_online_ann_baseline_sens2 = database::get_general_TGraphs_iv("HPK S13360-3075VS", {{"NEW", {"1", "2", "13", "14", "15", "16"}}, {"NEW", {"2"}}, {"NEW", {"11"}}, {"NEW", {"12"}}}, 4., database::status_to_marker["TIFPA-IRR1"], kBlue - 2);
  std::vector<TGraphErrors *> graphs_tifpa_online_ann_norm_sens2 = {graphutils::diff(graphs_tifpa_online_ann_sens2[0], graphs_tifpa_online_ann_baseline_sens2[0]), graphutils::diff(graphs_tifpa_online_ann_sens2[1], graphs_tifpa_online_ann_baseline_sens2[1])};
  norm_val = graphs_tifpa_online_ann_norm_sens2[0]->GetPointY(0);
  graphutils::y_scale(graphs_tifpa_online_ann_norm_sens2[0], 1. / norm_val);
  graphutils::y_scale(graphs_tifpa_online_ann_norm_sens2[1], 1. / norm_val);
  graphs_tifpa_online_ann_norm_sens2[0]->SetMarkerSize(2);
  graphs_tifpa_online_ann_norm_sens2[1]->SetMarkerSize(2);
  graphs_tifpa_online_ann_norm_sens2[0]->Draw("SAME EP");
  graphs_tifpa_online_ann_norm_sens2[1]->Draw("SAME E[]P");

  auto graphs_tifpa_online_ann_sens3 = database::get_general_TGraphs_iv("HPK S14161-3050HS", {{"TIFPA-IRR1", {"1", "2", "13", "14", "15", "16"}}, {"OANN-150-150h", {"2"}}, {"TIFPA-IRR1", {"11"}}, {"TIFPA-IRR1", {"12"}}}, 4., 33, kAzure - 4);
  auto graphs_tifpa_online_ann_baseline_sens3 = database::get_general_TGraphs_iv("HPK S14161-3050HS", {{"NEW", {"1", "2", "13", "14", "15", "16"}}, {"NEW", {"2"}}, {"NEW", {"11"}}, {"NEW", {"12"}}}, 4., database::status_to_marker["TIFPA-IRR1"], kBlue - 2);
  std::vector<TGraphErrors *> graphs_tifpa_online_ann_norm_sens3 = {graphutils::diff(graphs_tifpa_online_ann_sens3[0], graphs_tifpa_online_ann_baseline_sens3[0]), graphutils::diff(graphs_tifpa_online_ann_sens3[1], graphs_tifpa_online_ann_baseline_sens3[1])};
  norm_val = graphs_tifpa_online_ann_norm_sens3[0]->GetPointY(0);
  graphutils::y_scale(graphs_tifpa_online_ann_norm_sens3[0], 1. / norm_val);
  graphutils::y_scale(graphs_tifpa_online_ann_norm_sens3[1], 1. / norm_val);
  graphs_tifpa_online_ann_norm_sens3[0]->SetMarkerSize(2);
  graphs_tifpa_online_ann_norm_sens3[1]->SetMarkerSize(2);
  graphs_tifpa_online_ann_norm_sens3[0]->Draw("SAME EP");
  graphs_tifpa_online_ann_norm_sens3[1]->Draw("SAME E[]P");

  //  TLegend
  TLegend *l_ov_current_online_annealing = new TLegend(0.175, 0.825, 0.500, 0.925);
  l_ov_current_online_annealing->SetLineColorAlpha(0., 0.);
  l_ov_current_online_annealing->SetFillStyle(0.);
  l_ov_current_online_annealing->AddEntry(graphs_tifpa_online_ann_norm_sens1[0], "HPK S13360-3050VS", "P");
  l_ov_current_online_annealing->AddEntry(graphs_tifpa_online_ann_norm_sens2[0], "HPK S13360-3075VS", "P");
  l_ov_current_online_annealing->AddEntry(graphs_tifpa_online_ann_norm_sens3[0], "HPK S14161-3050HS", "P");
  l_ov_current_online_annealing->Draw("SAME");

  //  Save canvas
  l_latex->SetTextFont(42);
  l_latex->SetTextSize(0.025);
  l_latex->DrawLatexNDC(0.620, 0.915, "normalised to #it{p}-irradiated eq.");
  l_latex->DrawLatexNDC(0.620, 0.885, "all irradiations at 10^{9} 1-MeV n_{eq}");
  ov_current_online_annealing->SaveAs("./figures/TIFPA_2023_ov_current_online_annealing.png");

  /*
    //  --- --- --- --- OV damage current @4V offline direct annealing
    //  Canvas set-up
    TCanvas *ov_current_online_annealing = new TCanvas("", "", 800, 800);
    gStyle->SetOptStat(0);
    gPad->SetLogy();
    gPad->SetGridy();
    gPad->SetMargin(0.15, 0.05, 0.15, 0.05);
    //  Frame
    TH1F *h_frame_online_ann = new TH1F("h_frame", ";;Ratio of damage current @ 4 ov.", 4, 0, 4);
    h_frame_online_ann->SetMinimum(0.005);
    h_frame_online_ann->SetMaximum(5.);
    h_frame_online_ann->GetXaxis()->SetBinLabel(1, "#it{p}-irradiated");
    h_frame_online_ann->GetXaxis()->SetBinLabel(2, "#splitline{150h 150C}{oven ann.}");
    h_frame_online_ann->GetXaxis()->SetBinLabel(3, "#splitline{30m x9 175C}{on. fwd. ann.}");
    h_frame_online_ann->GetXaxis()->SetBinLabel(4, "#splitline{30m x9 175C}{on. rev. ann.}");
    h_frame_online_ann->GetXaxis()->SetLabelSize(0.04);
    h_frame_online_ann->Draw();

    //
    */
}

void plot_temp()
{
  //  Load database
  database::basedir = "./Data";
  database::read_database(database::basedir + "/database.txt");

  // List of Target boards
  std::unordered_map<std::string, std::vector<std::string>> selected_boards = {
      {"NEW", {"31", "32"}} /*,
       {"TIFPA-IRR1", {"15", "16"}},
       {"LNL-IRR1", {"24"}},
       {"LNL-ANN", {"25"}}*/
  };
  std::unordered_map<std::string, int> state_to_marker = {
      {"NEW", 20},
      {"TIFPA-IRR1", 20},
      {"LNL-IRR1", 20},
      {"LNL-ANN", 20}};
  std::unordered_map<std::string, int> status_to_color = {
      {"NEW", kAzure - 3},
      {"TIFPA-IRR1", kGreen + 2},
      {"LNL-IRR1", kSpring - 7},
      {"LNL-IRR2", kGreen - 5},
      {"GIF-IRR1", kOrange},
      {"OANN-150-150h", kRed - 3},
      {"LNL-ANN", kRed - 3}};
  std::unordered_map<std::string, std::string> status_to_legend = {
      {"NEW", "New"},
      {"TIFPA-IRR1", "#it{p}-irradiated"},
      {"LNL-IRR1", "#it{n}-irradiated"},
      {"LNL-ANN", "#it{n}-irr. and ann."}};

  //  Creat output
  TObjects outputObjects;
  for (auto [current_type, current_boards] : selected_boards)
  {
    for (auto current_sensor : database::all_sensors)
    {
      auto current_graph_name = Form("%s_%s", current_type.c_str(), current_sensor.c_str());
      outputObjects._TGraphErrors[current_graph_name] = new TGraphErrors();
    }
  }

  TCanvas *c1 = new TCanvas();
  gStyle->SetOptStat(0);
  gPad->SetGridy();
  gPad->SetLogy();
  gPad->SetMargin(0.15, 0.05, 0.15, 0.05);
  //  Frame
  TH1F *h_frame_pre_ann = new TH1F("h_frame_pre_ann", ";overvoltage (V);current (A)", 130, -3, 15);
  h_frame_pre_ann->SetMinimum(5.e-11);
  h_frame_pre_ann->SetMaximum(1.e-4);
  h_frame_pre_ann->Draw();

  std::vector<float> ov_points;
  for (auto i_pnt = 0; i_pnt <= 70; i_pnt++)
    ov_points.push_back(-2 + i_pnt * 0.2);

  gStyle->SetPalette(kLightTemperature);
  auto cols = TColor::GetPalette();

  auto step_color = cols.GetSize() / database::TScan_statuses.size();

  //  TLegend
  TLegend *l_ov_ct_pre_annealing = new TLegend(0.175, 0.525, 0.500, 0.925);
  l_ov_ct_pre_annealing->SetLineColorAlpha(0., 0.);
  l_ov_ct_pre_annealing->SetFillStyle(0.);

  //  Loop on the states of the T Scan
  for (auto [current_type, current_boards] : selected_boards)
  {
    // for (auto current_sensor : database::all_sensors)
    //{
    auto iBin = -1;
    for (auto current_status : database::TScan_statuses)
    {
      iBin++;
      auto current_graph = database::get_average_iv_at_overvoltage(current_boards, database::all_sensors[0], current_status, ov_points);
      current_graph->SetMarkerStyle(kFullCircle);
      current_graph->SetMarkerColor(cols.At(cols.GetSize() - 1 - iBin * step_color));
      l_ov_ct_pre_annealing->AddEntry(current_graph, Form("%.0fC", std::stof(database::get_database_info(current_boards[0], current_status, "temp")) - 273), "EP");
      current_graph->Draw("SAME PE");
    }
    //}
    break;
  }
  l_ov_ct_pre_annealing->Draw("SAME");
  c1->SaveAs("./figures/TIFPA_2023_ov_iv_Tdep.png");
}

void temp_dep_iv()
{
  //  Load database
  database::basedir = "./Data";
  database::read_database(database::basedir + "/database.txt");

  // List of Target boards
  std::unordered_map<std::string, std::vector<std::string>> selected_boards = {
      {"NEW", {"31", "32"}},
      {"TIFPA-IRR1", {"15", "16"}},
      {"LNL-IRR1", {"24"}},
      {"LNL-ANN", {"25"}}};
  std::unordered_map<std::string, int> state_to_marker = {
      {"NEW", 20},
      {"TIFPA-IRR1", 20},
      {"LNL-IRR1", 20},
      {"LNL-ANN", 20}};
  std::unordered_map<std::string, int> status_to_color = {
      {"NEW", kAzure - 3},
      {"TIFPA-IRR1", kGreen + 2},
      {"LNL-IRR1", kSpring - 7},
      {"LNL-IRR2", kGreen - 5},
      {"GIF-IRR1", kOrange},
      {"OANN-150-150h", kRed - 3},
      {"LNL-ANN", kRed - 3}};
  std::unordered_map<std::string, std::string> status_to_legend = {
      {"NEW", "New"},
      {"TIFPA-IRR1", "#it{p}-irradiated"},
      {"LNL-IRR1", "#it{n}-irradiated"},
      {"LNL-ANN", "#it{n}-irr. and ann."}};

  //  Creat output
  TObjects outputObjects;
  for (auto [current_type, current_boards] : selected_boards)
  {
    for (auto current_sensor : database::all_sensors)
    {
      auto current_graph_name = Form("%s_%s", current_type.c_str(), current_sensor.c_str());
      outputObjects._TGraphErrors[current_graph_name] = new TGraphErrors();
    }
  }

  //  Loop on the states of the T Scan
  for (auto [current_type, current_boards] : selected_boards)
  {
    for (auto current_sensor : database::all_sensors)
    {
      auto iBin = -1;
      for (auto current_status : database::TScan_statuses)
      {
        iBin++;
        auto current_graph_name = Form("%s_%s", current_type.c_str(), current_sensor.c_str());
        auto current_graph = database::get_average_iv_at_overvoltage(current_boards, current_sensor, current_status, {3});
        auto current_val = current_graph->GetPointY(0);
        auto current_err = current_graph->GetErrorY(0);
        auto current_Temp = std::stof(database::get_database_info(current_boards[0], current_status, "temp"));
        outputObjects._TGraphErrors[current_graph_name]->SetPoint(iBin, current_Temp, current_val);
        outputObjects._TGraphErrors[current_graph_name]->SetPointError(iBin, 0, current_err);
      }
    }
  }

  //  Canvas with results
  TF1 *pol_1_1 = new TF1("pol_1_1", "TMath::Power(2.,[0]+x/[1])");

  TCanvas *cDrawResults = new TCanvas("cDrawResults", "cDrawResults", 1000, 1000);
  gPad->SetMargin(0.15, 0.05, 0.10, 0.10);
  gPad->DrawFrame(240, 1.e-10, 310, 5.e-5, ";T (K);current at 3 ov. (A)");
  gPad->SetLogy();

  TGaxis *axis = new TGaxis(gPad->GetUxmin(), 5.e-5, gPad->GetUxmax(), 5.e-5, 240 - 273, 310 - 273, 510, "-L");
  axis->SetLabelFont(42);
  axis->SetLabelSize(0.035);
  axis->SetTitleFont(42);
  axis->SetTitleSize(0.035);
  axis->SetTitle("T (#circC)");
  axis->Draw();

  TLatex *latex = new TLatex();
  latex->SetTextSize(0.025);
  latex->DrawLatexNDC(0.72, 0.15 + 4 * 0.03, "Halving temperature");
  auto iTer = -1;
  for (auto [current_type, current_boards] : selected_boards)
  {
    iTer++;
    latex->SetTextColor(status_to_color[current_type]);
    latex->DrawLatexNDC(0.52, 0.15 + iTer * 0.03, Form("%s", status_to_legend[current_type].c_str()));
  }
  iTer = -1;
  for (auto [current_type, current_boards] : selected_boards)
  {
    iTer++;
    auto current_graph_name = Form("%s_%s", current_type.c_str(), database::all_sensors[0].c_str());
    outputObjects._TGraphErrors[current_graph_name]->SetMarkerStyle(state_to_marker[current_type]);
    outputObjects._TGraphErrors[current_graph_name]->SetMarkerColor(status_to_color[current_type]);
    outputObjects._TGraphErrors[current_graph_name]->SetMarkerSize(2);
    outputObjects._TGraphErrors[current_graph_name]->Draw("SAME PE");

    pol_1_1->SetLineColor(status_to_color[current_type]);
    pol_1_1->SetLineStyle(kDashed);
    pol_1_1->SetParameters(-40., 15.);

    outputObjects._TGraphErrors[current_graph_name]->Fit(pol_1_1, "IMESQ", "", 240, 310);

    pol_1_1->DrawCopy("SAME");

    latex->SetTextColor(status_to_color[current_type]);
    latex->DrawLatexNDC(0.72, 0.15 + iTer * 0.03, Form("%2.3f#pm%1.3f K", pol_1_1->GetParameter(1), pol_1_1->GetParError(1)));
  }

  cDrawResults->SaveAs("figures/cDrawResults.png");

  //  Write to file
  TFile *output_file = new TFile("out.root", "RECREATE");
  write_all(outputObjects);
  output_file->Close();
}

void act_en()
{
  //  Load database
  database::basedir = "./Data";
  database::read_database(database::basedir + "/database.txt");

  // List of Target boards
  std::unordered_map<std::string, std::vector<std::string>> selected_boards = {
      {"NEW", {"31", "32"}},
      {"TIFPA-IRR1", {"15", "16"}},
      {"LNL-IRR1", {"24"}},
      {"LNL-ANN", {"25"}}};
  std::unordered_map<std::string, int> state_to_marker = {
      {"NEW", 20},
      {"TIFPA-IRR1", 20},
      {"LNL-IRR1", 20},
      {"LNL-ANN", 20}};
  std::unordered_map<std::string, int> status_to_color = {
      {"NEW", kAzure - 3},
      {"TIFPA-IRR1", kGreen + 2},
      {"LNL-IRR1", kSpring - 7},
      {"LNL-IRR2", kGreen - 5},
      {"GIF-IRR1", kOrange},
      {"OANN-150-150h", kRed - 3},
      {"LNL-ANN", kRed - 3}};
  std::unordered_map<std::string, std::string> status_to_legend = {
      {"NEW", "New"},
      {"TIFPA-IRR1", "#it{p}-irradiated"},
      {"LNL-IRR1", "#it{n}-irradiated"},
      {"LNL-ANN", "#it{n}-irr. and ann."}};

  //  Creat output
  TObjects outputObjects;
  for (auto [current_type, current_boards] : selected_boards)
  {
    for (auto current_sensor : database::all_sensors)
    {
      auto current_graph_name = Form("%s_%s", current_type.c_str(), current_sensor.c_str());
      outputObjects._TGraphErrors[current_graph_name] = new TGraphErrors();
    }
  }

  //  Loop on the states of the T Scan
  for (auto [current_type, current_boards] : selected_boards)
  {
    for (auto current_sensor : database::all_sensors)
    {
      auto iBin = -1;
      for (auto current_status : database::TScan_statuses)
      {
        iBin++;
        auto current_graph_name = Form("%s_%s", current_type.c_str(), current_sensor.c_str());
        auto current_graph = database::get_average_iv_at_overvoltage(current_boards, current_sensor, current_status, {3});
        auto current_val = TMath::Log(current_graph->GetPointY(0));
        //  Uncertainty on ln(I) is sigma_I / I (not log(I) * sigma_I / I).
        auto current_err = current_graph->GetErrorY(0) / current_graph->GetPointY(0);
        auto current_invT = 1. / (8.61733e-5 * std::stof(database::get_database_info(current_boards[0], current_status, "temp")));
        outputObjects._TGraphErrors[current_graph_name]->SetPoint(iBin, current_invT, current_val);
        outputObjects._TGraphErrors[current_graph_name]->SetPointError(iBin, 0, current_err);
      }
    }
  }

  //  Canvas with results
  TF1 *pol_1_1 = new TF1("pol_1_1", "[0]+x*[1]");
  TF1 *pol_1_2 = new TF1("pol_1_2", "[0]+x*[1]");
  TF1 *pol_1_full = new TF1("pol_1_full", "[0]+x*[1]+[2]+x*[3]");
  TCanvas *cDrawResults = new TCanvas("cDrawResults", "cDrawResults", 1000, 1000);
  gPad->SetMargin(0.15, 0.05, 0.15, 0.05);
  gPad->DrawFrame(35, -23, 50, -12);
  gPad->DrawFrame(37, -24, 49, -10, ";1/kT (eV^{-1});log of current at 4 ov.");
  TLatex *latex = new TLatex();
  latex->SetTextSize(0.025);
  latex->DrawLatexNDC(0.42, 0.20 + 4 * 0.03, "Thermal gen.");
  latex->DrawLatexNDC(0.58, 0.20 + 4 * 0.03, "Trap ass.");
  auto iTer = -1;
  for (auto [current_type, current_boards] : selected_boards)
  {
    iTer++;
    latex->SetTextColor(status_to_color[current_type]);
    latex->DrawLatexNDC(0.18, 0.20 + iTer * 0.03, Form("%s E_{act}", status_to_legend[current_type].c_str()));
  }
  iTer = -1;
  for (auto [current_type, current_boards] : selected_boards)
  {
    iTer++;
    auto current_graph_name = Form("%s_%s", current_type.c_str(), database::all_sensors[0].c_str());
    auto current_graph_name_2 = Form("%s_%s_2", current_type.c_str(), database::all_sensors[0].c_str());
    outputObjects._TGraphErrors[current_graph_name_2] = new TGraphErrors();
    outputObjects._TGraphErrors[current_graph_name]->SetMarkerStyle(state_to_marker[current_type]);
    outputObjects._TGraphErrors[current_graph_name]->SetMarkerColor(status_to_color[current_type]);
    outputObjects._TGraphErrors[current_graph_name]->SetMarkerSize(2);
    outputObjects._TGraphErrors[current_graph_name_2]->SetMarkerStyle(state_to_marker[current_type]);
    outputObjects._TGraphErrors[current_graph_name_2]->SetMarkerColor(status_to_color[current_type]);
    outputObjects._TGraphErrors[current_graph_name_2]->SetMarkerSize(2);
    outputObjects._TGraphErrors[current_graph_name]->Draw("SAME PE");
    pol_1_1->SetLineColor(status_to_color[current_type]);
    pol_1_1->SetLineStyle(kDashed);
    pol_1_1->SetParameter(0, 0);
    pol_1_1->SetRange(1, -0.5);
    pol_1_1->SetRange(30, 43);
    pol_1_2->SetLineColor(status_to_color[current_type]);
    pol_1_2->SetLineStyle(kDashed);
    pol_1_2->SetParameter(0, 0);
    pol_1_2->SetParameter(1, -0.5);
    pol_1_full->SetLineColor(status_to_color[current_type]);
    pol_1_full->SetRange(30, 49);

    outputObjects._TGraphErrors[current_graph_name]->Fit(pol_1_1, "IMRESQ0O", "", 30, 42);
    outputObjects._TGraphErrors[current_graph_name]->Fit(pol_1_2, "IMRESQ0O", "", 42, 60);

    pol_1_1->SetRange(30, 42.2);
    pol_1_1->DrawCopy("SAME");
    pol_1_2->SetRange(41.8, 60);
    pol_1_2->DrawCopy("SAME");

    latex->SetTextColor(status_to_color[current_type]);
    latex->DrawLatexNDC(0.42, 0.20 + iTer * 0.03, Form("%.2f#pm%.2f eV", -pol_1_1->GetParameter(1), pol_1_1->GetParError(1)));
    latex->DrawLatexNDC(0.58, 0.20 + iTer * 0.03, Form("%.2f#pm%.2f eV", -pol_1_2->GetParameter(1), pol_1_2->GetParError(1)));
  }

  cDrawResults->SaveAs("figures/cDrawResults.png");

  //  Write to file
  TFile *output_file = new TFile("out.root", "RECREATE");
  write_all(outputObjects);
  output_file->Close();
}

void temp_dep_vbias()
{
  //  Load database
  database::basedir = "./Data";
  database::read_database(database::basedir + "/database.txt");

  // List of Target boards
  std::unordered_map<std::string, std::vector<std::string>> selected_boards = {
      {"NEW", {"31", "32"}},
      {"TIFPA-IRR1", {"15", "16"}},
      {"LNL-IRR1", {"24"}},
      {"LNL-ANN", {"25"}}};
  std::unordered_map<std::string, int> state_to_marker = {
      {"NEW", 20},
      {"TIFPA-IRR1", 20},
      {"LNL-IRR1", 20},
      {"LNL-ANN", 20}};
  std::unordered_map<std::string, int> status_to_color = {
      {"NEW", kAzure - 3},
      {"TIFPA-IRR1", kGreen + 2},
      {"LNL-IRR1", kSpring - 7},
      {"LNL-IRR2", kGreen - 5},
      {"GIF-IRR1", kOrange},
      {"OANN-150-150h", kRed - 3},
      {"LNL-ANN", kRed - 3}};
  std::unordered_map<std::string, std::string> status_to_legend = {
      {"NEW", "New"},
      {"TIFPA-IRR1", "#it{p}-irradiated"},
      {"LNL-IRR1", "#it{n}-irradiated"},
      {"LNL-ANN", "#it{n}-irr. and ann."}};

  //  Creat output
  TObjects outputObjects;
  for (auto [current_type, current_boards] : selected_boards)
  {
    for (auto current_sensor : database::all_sensors)
    {
      auto current_graph_name = Form("%s_%s", current_type.c_str(), current_sensor.c_str());
      outputObjects._TGraphErrors[current_graph_name] = new TGraphErrors();
    }
  }

  //  Loop on the states of the T Scan
  for (auto [current_type, current_boards] : selected_boards)
  {
    for (auto current_sensor : database::all_sensors)
    {
      auto iBin = -1;
      for (auto current_status : database::TScan_statuses)
      {
        iBin++;
        auto current_graph_name = Form("%s_%s", current_type.c_str(), current_sensor.c_str());

        //  TODO: Write a simple extension to get avg vbd with err and RMS
        auto current_graph = database::get_iv_scan(current_boards[0], current_sensor, current_status);
        auto vbd_val = breakdown_voltage::measure_breakdown_4(current_graph);

        auto current_val = vbd_val[0];
        auto current_err = vbd_val[1];
        auto current_Temp = std::stof(database::get_database_info(current_boards[0], current_status, "temp"));
        outputObjects._TGraphErrors[current_graph_name]->SetPoint(iBin, current_Temp, current_val);
        outputObjects._TGraphErrors[current_graph_name]->SetPointError(iBin, 0, current_err);
      }
    }
  }

  //  Canvas with results
  TF1 *pol_1_1 = new TF1("pol_1_1", "TMath::Power(2.,[0]+x/[1])");

  TCanvas *cDrawResults = new TCanvas("cDrawResults", "cDrawResults", 1000, 1000);
  gPad->SetMargin(0.15, 0.05, 0.10, 0.10);
  gPad->DrawFrame(240, 1.e-10, 310, 5.e-5, ";T (K);current at 3 ov. (A)");
  gPad->SetLogy();

  TGaxis *axis = new TGaxis(gPad->GetUxmin(), 5.e-5, gPad->GetUxmax(), 5.e-5, 240 - 273, 310 - 273, 510, "-L");
  axis->SetLabelFont(42);
  axis->SetLabelSize(0.035);
  axis->SetTitleFont(42);
  axis->SetTitleSize(0.035);
  axis->SetTitle("T (#circC)");
  axis->Draw();

  TLatex *latex = new TLatex();
  latex->SetTextSize(0.025);
  latex->DrawLatexNDC(0.72, 0.15 + 4 * 0.03, "Halving temperature");
  auto iTer = -1;
  for (auto [current_type, current_boards] : selected_boards)
  {
    iTer++;
    latex->SetTextColor(status_to_color[current_type]);
    latex->DrawLatexNDC(0.52, 0.15 + iTer * 0.03, Form("%s", status_to_legend[current_type].c_str()));
  }
  iTer = -1;
  for (auto [current_type, current_boards] : selected_boards)
  {
    iTer++;
    auto current_graph_name = Form("%s_%s", current_type.c_str(), database::all_sensors[0].c_str());
    outputObjects._TGraphErrors[current_graph_name]->SetMarkerStyle(state_to_marker[current_type]);
    outputObjects._TGraphErrors[current_graph_name]->SetMarkerColor(status_to_color[current_type]);
    outputObjects._TGraphErrors[current_graph_name]->SetMarkerSize(2);
    outputObjects._TGraphErrors[current_graph_name]->Draw("SAME PE");

    pol_1_1->SetLineColor(status_to_color[current_type]);
    pol_1_1->SetLineStyle(kDashed);
    pol_1_1->SetParameters(-40., 15.);

    outputObjects._TGraphErrors[current_graph_name]->Fit(pol_1_1, "IMESQ", "", 240, 310);

    pol_1_1->DrawCopy("SAME");

    latex->SetTextColor(status_to_color[current_type]);
    latex->DrawLatexNDC(0.72, 0.15 + iTer * 0.03, Form("%2.3f#pm%1.3f K", pol_1_1->GetParameter(1), pol_1_1->GetParError(1)));
  }

  cDrawResults->SaveAs("figures/cDrawResults.png");

  //  Write to file
  TFile *output_file = new TFile("out.root", "RECREATE");
  write_all(outputObjects);
  output_file->Close();
}
