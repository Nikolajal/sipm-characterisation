//
//  Proton scan analysis
//  Author: Nicola Rubini
//  mail: nicola.rubini@bo.infn.it
//
#include "../source/database.h"
#include "../utils/clibs/analysis_utils.h"
#include "../utils/graphutils.C"
//
//  Fix, load from outside
//  --- Fluxes
const int proton_flux_145 = 97600;
const int proton_flux_075 = 91144;
const int proton_flux_045 = 85383;
const int proton_flux_025 = 77578;
const int proton_flux_018 = 44693;
//  --- Efficiencies
const float proton_eff_145 = 1. * proton_flux_145 / proton_flux_145;
const float proton_eff_075 = 1. * proton_flux_075 / proton_flux_145;
const float proton_eff_045 = 1. * proton_flux_045 / proton_flux_145;
const float proton_eff_025 = 1. * proton_flux_025 / proton_flux_145;
const float proton_eff_018 = 1. * proton_flux_018 / proton_flux_145;
//
std::pair<float, float> get_dcr_at_overvoltage(std::string board, std::string channel = "A1", std::string state = "NEW", float voltage = 0)
{
  auto target_curve = database::get_dcr_vbias_scan(board, channel, state);
  if (!target_curve)
    return {-1., -1.};
  return eval_with_errors(target_curve, voltage);
}
//
std::vector<std::pair<float, float>> measure_dcr_at_overvoltage(std::string board, std::string channel_of_sensor = "A", std::string state = "NEW", float voltage = 0)
{
  std::vector<std::pair<float, float>> result;
  for (int ich = 1; ich <= 4; ich++)
  {
    auto current_dcr = get_dcr_at_overvoltage(board, channel_of_sensor + std::to_string(ich), state, voltage);
    if (current_dcr.first < 1)
      continue;
    result.push_back(current_dcr);
  }
  return result;
}
//
std::vector<std::pair<float, float>> measure_dcr_at_overvoltage(std::vector<std::string> list_of_boards, std::string channel_of_sensor = "A", std::string state = "NEW", float voltage = 0)
{
  std::vector<std::pair<float, float>> result;
  for (auto current_board : list_of_boards)
  {
    auto current_measurements = measure_dcr_at_overvoltage(current_board, channel_of_sensor, state, voltage);
    result.insert(result.end(), current_measurements.begin(), current_measurements.end());
  }
  return result;
}
//
std::pair<float, float> get_gain_at_overvoltage(std::string board, std::string channel = "A1", std::string state = "NEW", float voltage = 0)
{
  auto target_curve = database::get_gain(board, channel, state);
  if (!target_curve)
    return {-1., -1.};
  return eval_with_errors(target_curve, voltage);
}
//
std::vector<std::pair<float, float>> measure_gain_at_overvoltage(std::string board, std::string channel_of_sensor = "A", std::string state = "NEW", float voltage = 0)
{
  std::vector<std::pair<float, float>> result;
  for (int ich = 1; ich <= 4; ich++)
  {
    auto current_dcr = get_gain_at_overvoltage(board, channel_of_sensor + std::to_string(ich), state, voltage);
    if (current_dcr.first < 1)
      continue;
    result.push_back(current_dcr);
  }
  return result;
}
//
std::vector<std::pair<float, float>> measure_gain_at_overvoltage(std::vector<std::string> list_of_boards, std::string channel_of_sensor = "A", std::string state = "NEW", float voltage = 0)
{
  std::vector<std::pair<float, float>> result;
  for (auto current_board : list_of_boards)
  {
    auto current_measurements = measure_gain_at_overvoltage(current_board, channel_of_sensor, state, voltage);
    result.insert(result.end(), current_measurements.begin(), current_measurements.end());
  }
  return result;
}
//
std::pair<float, float> get_iv_at_overvoltage(std::string board, std::string channel = "A1", std::string state = "NEW", float voltage = 0)
{
  auto target_curve = database::get_iv_scan(board, channel, state);
  if (!target_curve)
    return {-1., -1.};
  eval_with_errors(target_curve, voltage);
  return eval_with_errors(target_curve, voltage);
}

std::vector<std::pair<float, float>> measure_iv_at_overvoltage(std::string board, std::string channel_of_sensor = "A", std::string state = "NEW", float voltage = 0)
{
  std::vector<std::pair<float, float>> result;
  for (int ich = 1; ich <= 4; ich++)
  {
    auto current_iv = get_iv_at_overvoltage(board, channel_of_sensor + std::to_string(ich), state, voltage);
    if (current_iv.first < 0.)
      continue;
    result.push_back(current_iv);
  }
  return result;
}
//
std::vector<std::pair<float, float>> measure_iv_at_overvoltage(std::vector<std::string> list_of_boards, std::string channel_of_sensor = "A", std::string state = "NEW", float voltage = 0)
{
  std::vector<std::pair<float, float>> result;
  for (auto current_board : list_of_boards)
  {
    auto current_measurements = measure_iv_at_overvoltage(current_board, channel_of_sensor, state, voltage);
    result.insert(result.end(), current_measurements.begin(), current_measurements.end());
  }
  return result;
}
//
std::pair<float, float> measure_average(std::vector<std::pair<float, float>> measurements, bool return_rms = false)
{
  std::pair<float, float> result = {0., 0.};
  for (auto current_measurement : measurements)
  {
    result.first += current_measurement.first;
    if (!return_rms)
      result.second += current_measurement.second * current_measurement.second;
  }
  result.first /= measurements.size();
  if (return_rms)
  {
    for (auto current_measurement : measurements)
    {
      result.second += (current_measurement.first - result.first) * (current_measurement.first - result.first);
    }
  }
  result.second /= measurements.size();
  result.second = sqrt(result.second);
  return result;
}
//
std::pair<float, float> measure_equivalent_damage(std::pair<float, float> reference_new, std::pair<float, float> reference_maximum, std::pair<float, float> reference_target, float efficiency, bool return_rms = false)
{
  std::pair<float, float> result;
  result.first = (reference_target.first - reference_new.first) / ((reference_maximum.first - reference_new.first) * efficiency);
  auto reference_new_error = reference_new.second * (reference_target.first - reference_maximum.first) / (efficiency * (reference_maximum.first - reference_new.first) * (reference_maximum.first - reference_new.first));
  auto reference_maximum_error = reference_maximum.second * (reference_new.first - reference_target.first) / (efficiency * (reference_maximum.first - reference_new.first) * (reference_maximum.first - reference_new.first));
  auto reference_target_error = reference_target.second / (efficiency * (reference_maximum.first - reference_new.first));
  result.second = sqrt(reference_new_error * reference_new_error + reference_maximum_error * reference_maximum_error + reference_target_error * reference_target_error);
  return result;
}
//
std::vector<TGraphErrors *> make_graph(std::map<std::pair<float, float>, std::vector<std::pair<float, float>>> data_structure)
{
  std::vector<TGraphErrors *> result;
  auto ix = -1;
  for (auto [x_coordinate, y_coordinate_array] : data_structure)
  {
    ix++;
    auto iy = -1;
    if (result.size() < 1)
      for (auto unused : y_coordinate_array)
        result.push_back(new TGraphErrors());
    for (auto y_coordinate : y_coordinate_array)
    {
      iy++;
      result[iy]->SetPoint(ix, x_coordinate.first, y_coordinate.first);
      result[iy]->SetPointError(ix, x_coordinate.second, y_coordinate.second);
    }
  }
  return result;
}
//
void set_multi_graph(std::vector<TGraphErrors *> &target_graphs, int target_color, int target_marker)
{
  for (auto current_graph : target_graphs)
  {
    current_graph->SetLineColor(target_color - 6);
    current_graph->SetLineStyle(kDashed);
    current_graph->SetMarkerColor(target_color - 6);
    current_graph->SetMarkerStyle(target_marker + 4);
  }
  target_graphs.at(0)->SetLineColor(target_color + 1);
  target_graphs.at(0)->SetLineStyle(kSolid);
  target_graphs.at(0)->SetLineWidth(2);
  target_graphs.at(0)->SetMarkerColor(target_color + 1);
  target_graphs.at(0)->SetMarkerStyle(target_marker);
  target_graphs.at(0)->SetMarkerSize(2);
  target_graphs.at(1)->SetLineColor(target_color + 1);
  target_graphs.at(1)->SetLineStyle(kSolid);
  target_graphs.at(1)->SetLineWidth(2);
  target_graphs.at(1)->SetMarkerColor(target_color + 1);
  target_graphs.at(1)->SetMarkerStyle(target_marker);
  target_graphs.at(1)->SetMarkerSize(2);
}
//
std::vector<std::pair<float, float>> measure_equivalent_damage(std::vector<std::pair<float, float>> target_excess, std::pair<float, float> maximum_reference, std::vector<std::pair<float, float>> new_reference, float efficiency)
{
  std::vector<std::pair<float, float>> result;
  auto iter = -1;
  for (auto current_excess : target_excess)
  {
    iter++;
    result.push_back(measure_equivalent_damage(new_reference.at(iter), maximum_reference, current_excess, efficiency));
  }
  return result;
}
//
std::vector<TGraphErrors *> energy_scan_graphs(std::string sensor = "A", std::string target_state = "TIFPA-IRR1", float voltage = 0)
{
  std::vector<TGraphErrors *> result;
  std::vector<std::string> boards_new;
  for (int ibd = 1; ibd <= 32; ibd++)
    boards_new.push_back(std::to_string(ibd));
  auto all_reference_new = measure_dcr_at_overvoltage(boards_new, sensor, "NEW", voltage);
  auto all_reference_145 = measure_dcr_at_overvoltage("5", sensor, target_state, voltage);
  auto all_reference_075 = measure_dcr_at_overvoltage("6", sensor, target_state, voltage);
  auto all_reference_045 = measure_dcr_at_overvoltage("8", sensor, target_state, voltage);
  auto all_reference_025 = measure_dcr_at_overvoltage("9", sensor, target_state, voltage);
  auto all_reference_018 = measure_dcr_at_overvoltage("10", sensor, target_state, voltage);
  auto reference_new = measure_average(all_reference_new);
  auto reference_145 = measure_average(all_reference_145);
  auto reference_075 = measure_average(all_reference_075);
  auto reference_045 = measure_average(all_reference_045);
  auto reference_025 = measure_average(all_reference_025);
  auto reference_018 = measure_average(all_reference_018);
  //  Output on average
  result.push_back(new TGraphErrors());
  auto equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_145, proton_eff_145);
  result.at(0)->SetPoint(0, 145, equivalent_damage.first);
  result.at(0)->SetPointError(0, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_075, proton_eff_075);
  result.at(0)->SetPoint(1, 75, equivalent_damage.first);
  result.at(0)->SetPointError(1, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_045, proton_eff_045);
  result.at(0)->SetPoint(2, 45, equivalent_damage.first);
  result.at(0)->SetPointError(2, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_025, proton_eff_025);
  result.at(0)->SetPoint(3, 25, equivalent_damage.first);
  result.at(0)->SetPointError(3, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_018, proton_eff_018);
  result.at(0)->SetPoint(4, 18, equivalent_damage.first);
  result.at(0)->SetPointError(4, 0, equivalent_damage.second);
  result.at(0)->GetXaxis()->SetTitle("E_{p} (MeV)");
  result.at(0)->GetYaxis()->SetTitle("Excess damage normalised to 145 MeV");
  //  Output on average w/ RMS
  auto reference_new_rms = measure_average(all_reference_new, true);
  auto reference_145_rms = measure_average(all_reference_145, true);
  auto reference_075_rms = measure_average(all_reference_075, true);
  auto reference_045_rms = measure_average(all_reference_045, true);
  auto reference_025_rms = measure_average(all_reference_025, true);
  auto reference_018_rms = measure_average(all_reference_018, true);
  result.push_back(new TGraphErrors());
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_145_rms, proton_eff_145);
  result.at(1)->SetPoint(0, 145, equivalent_damage.first);
  result.at(1)->SetPointError(0, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_075_rms, proton_eff_075);
  result.at(1)->SetPoint(1, 75, equivalent_damage.first);
  result.at(1)->SetPointError(1, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_045_rms, proton_eff_045);
  result.at(1)->SetPoint(2, 45, equivalent_damage.first);
  result.at(1)->SetPointError(2, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_025_rms, proton_eff_025);
  result.at(1)->SetPoint(3, 25, equivalent_damage.first);
  result.at(1)->SetPointError(3, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_018_rms, proton_eff_018);
  result.at(1)->SetPoint(4, 18, equivalent_damage.first);
  result.at(1)->SetPointError(4, 0, equivalent_damage.second);
  result.at(1)->GetXaxis()->SetTitle("E_{p} (MeV)");
  result.at(1)->GetYaxis()->SetTitle("Excess damage normalised to 145 MeV");
  //  Output separated
  auto all_equivalent_damage_145 = measure_equivalent_damage(all_reference_145, reference_145, all_reference_new, proton_eff_145);
  auto all_equivalent_damage_075 = measure_equivalent_damage(all_reference_075, reference_145, all_reference_new, proton_eff_075);
  auto all_equivalent_damage_045 = measure_equivalent_damage(all_reference_045, reference_145, all_reference_new, proton_eff_045);
  auto all_equivalent_damage_025 = measure_equivalent_damage(all_reference_025, reference_145, all_reference_new, proton_eff_025);
  auto all_equivalent_damage_018 = measure_equivalent_damage(all_reference_018, reference_145, all_reference_new, proton_eff_018);
  std::map<std::pair<float, float>, std::vector<std::pair<float, float>>> graph_map;
  graph_map[{145., 0.}] = all_equivalent_damage_145;
  graph_map[{75., 0.}] = all_equivalent_damage_075;
  graph_map[{45., 0.}] = all_equivalent_damage_045;
  graph_map[{25., 0.}] = all_equivalent_damage_025;
  graph_map[{18., 0.}] = all_equivalent_damage_018;
  auto separate_graphs = make_graph(graph_map);
  result.insert(result.end(), separate_graphs.begin(), separate_graphs.end());
  return result;
}
//
std::vector<TGraphErrors *> energy_scan_graphs_all_sensors(std::string target_state = "TIFPA-IRR1", float overvoltage = 0)
{
  std::vector<TGraphErrors *> result;
  std::vector<std::string> boards_new;
  for (int ibd = 1; ibd <= 32; ibd++)
    boards_new.push_back(std::to_string(ibd));
  std::vector<std::pair<float, float>> all_reference_new;
  std::vector<std::pair<float, float>> all_reference_145;
  std::vector<std::pair<float, float>> all_reference_075;
  std::vector<std::pair<float, float>> all_reference_045;
  std::vector<std::pair<float, float>> all_reference_025;
  std::vector<std::pair<float, float>> all_reference_018;
  for (int sensor_number = 0; sensor_number < 3; sensor_number++)
  {
    auto tmp_all_reference_new = measure_dcr_at_overvoltage(boards_new, database::sensors_letter[sensor_number], "NEW", database::sensors_vbd[sensor_number] + overvoltage);
    auto tmp_all_reference_145 = measure_dcr_at_overvoltage("5", database::sensors_letter[sensor_number], target_state, database::sensors_vbd[sensor_number] + overvoltage);
    auto tmp_all_reference_075 = measure_dcr_at_overvoltage("6", database::sensors_letter[sensor_number], target_state, database::sensors_vbd[sensor_number] + overvoltage);
    auto tmp_all_reference_045 = measure_dcr_at_overvoltage("8", database::sensors_letter[sensor_number], target_state, database::sensors_vbd[sensor_number] + overvoltage);
    auto tmp_all_reference_025 = measure_dcr_at_overvoltage("9", database::sensors_letter[sensor_number], target_state, database::sensors_vbd[sensor_number] + overvoltage);
    auto tmp_all_reference_018 = measure_dcr_at_overvoltage("10", database::sensors_letter[sensor_number], target_state, database::sensors_vbd[sensor_number] + overvoltage);
    all_reference_new.insert(all_reference_new.end(), tmp_all_reference_new.begin(), tmp_all_reference_new.end());
    all_reference_145.insert(all_reference_145.end(), tmp_all_reference_145.begin(), tmp_all_reference_145.end());
    all_reference_075.insert(all_reference_075.end(), tmp_all_reference_075.begin(), tmp_all_reference_075.end());
    all_reference_045.insert(all_reference_045.end(), tmp_all_reference_045.begin(), tmp_all_reference_045.end());
    all_reference_025.insert(all_reference_025.end(), tmp_all_reference_025.begin(), tmp_all_reference_025.end());
    all_reference_018.insert(all_reference_018.end(), tmp_all_reference_018.begin(), tmp_all_reference_018.end());
  }
  auto reference_new = measure_average(all_reference_new);
  auto reference_145 = measure_average(all_reference_145);
  auto reference_075 = measure_average(all_reference_075);
  auto reference_045 = measure_average(all_reference_045);
  auto reference_025 = measure_average(all_reference_025);
  auto reference_018 = measure_average(all_reference_018);
  //  Output on average
  result.push_back(new TGraphErrors());
  auto equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_145, proton_eff_145);
  result.at(0)->SetPoint(0, 145, equivalent_damage.first);
  result.at(0)->SetPointError(0, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_075, proton_eff_075);
  result.at(0)->SetPoint(1, 75, equivalent_damage.first);
  result.at(0)->SetPointError(1, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_045, proton_eff_045);
  result.at(0)->SetPoint(2, 45, equivalent_damage.first);
  result.at(0)->SetPointError(2, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_025, proton_eff_025);
  result.at(0)->SetPoint(3, 25, equivalent_damage.first);
  result.at(0)->SetPointError(3, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new, reference_145, reference_018, proton_eff_018);
  result.at(0)->SetPoint(4, 18, equivalent_damage.first);
  result.at(0)->SetPointError(4, 0, equivalent_damage.second);
  result.at(0)->GetXaxis()->SetTitle("E_{p} (MeV)");
  result.at(0)->GetYaxis()->SetTitle("Excess damage normalised to 145 MeV");
  //  Output on average w/ RMS
  auto reference_new_rms = measure_average(all_reference_new, true);
  auto reference_145_rms = measure_average(all_reference_145, true);
  auto reference_075_rms = measure_average(all_reference_075, true);
  auto reference_045_rms = measure_average(all_reference_045, true);
  auto reference_025_rms = measure_average(all_reference_025, true);
  auto reference_018_rms = measure_average(all_reference_018, true);
  result.push_back(new TGraphErrors());
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_145_rms, proton_eff_145);
  result.at(1)->SetPoint(0, 145, equivalent_damage.first);
  result.at(1)->SetPointError(0, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_075_rms, proton_eff_075);
  result.at(1)->SetPoint(1, 75, equivalent_damage.first);
  result.at(1)->SetPointError(1, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_045_rms, proton_eff_045);
  result.at(1)->SetPoint(2, 45, equivalent_damage.first);
  result.at(1)->SetPointError(2, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_025_rms, proton_eff_025);
  result.at(1)->SetPoint(3, 25, equivalent_damage.first);
  result.at(1)->SetPointError(3, 0, equivalent_damage.second);
  equivalent_damage = measure_equivalent_damage(reference_new_rms, reference_145_rms, reference_018_rms, proton_eff_018);
  result.at(1)->SetPoint(4, 18, equivalent_damage.first);
  result.at(1)->SetPointError(4, 0, equivalent_damage.second);
  result.at(1)->GetXaxis()->SetTitle("E_{p} (MeV)");
  result.at(1)->GetYaxis()->SetTitle("Excess damage normalised to 145 MeV");
  //  Output separated
  auto all_equivalent_damage_145 = measure_equivalent_damage(all_reference_145, reference_145, all_reference_new, proton_eff_145);
  auto all_equivalent_damage_075 = measure_equivalent_damage(all_reference_075, reference_145, all_reference_new, proton_eff_075);
  auto all_equivalent_damage_045 = measure_equivalent_damage(all_reference_045, reference_145, all_reference_new, proton_eff_045);
  auto all_equivalent_damage_025 = measure_equivalent_damage(all_reference_025, reference_145, all_reference_new, proton_eff_025);
  auto all_equivalent_damage_018 = measure_equivalent_damage(all_reference_018, reference_145, all_reference_new, proton_eff_018);
  std::map<std::pair<float, float>, std::vector<std::pair<float, float>>> graph_map;
  graph_map[{145., 0.}] = all_equivalent_damage_145;
  graph_map[{75., 0.}] = all_equivalent_damage_075;
  graph_map[{45., 0.}] = all_equivalent_damage_045;
  graph_map[{25., 0.}] = all_equivalent_damage_025;
  graph_map[{18., 0.}] = all_equivalent_damage_018;
  auto separate_graphs = make_graph(graph_map);
  result.insert(result.end(), separate_graphs.begin(), separate_graphs.end());
  return result;
}
//
void proton_scan_sensor(int sensor_number = 0, float overvoltage = 3)
{
  //  Set-up multigraph
  TMultiGraph *mg1 = new TMultiGraph();
  //  Set-up legend
  TLegend *legend = new TLegend(0.6, 0.7, 0.9, 0.9);
  legend->SetLineColorAlpha(0., 0.);
  legend->SetFillColorAlpha(0., 0.);
  //  Set-up latex
  TLatex *latex = new TLatex();
  latex->SetTextSize(0.04);
  //  Add Irradiated sensor
  auto irr1_graph = energy_scan_graphs(database::sensors_letter[sensor_number], "TIFPA-IRR1", database::sensors_vbd[sensor_number] + overvoltage);
  set_multi_graph(irr1_graph, kGreen, 20);
  auto iter = -1;
  for (auto current_graph : irr1_graph)
  {
    iter++;
    if (iter == 0)
    {
      mg1->Add(current_graph, "LEP");
      continue;
    }
    if (iter == 1)
    {
      mg1->Add(current_graph, "[]");
      continue;
    }
    mg1->Add(current_graph, "EP");
  }
  legend->AddEntry(irr1_graph.at(0), "Irradiated", "EP");
  //  Add Annealed sensor
  auto oan1_graph = energy_scan_graphs(database::sensors_letter[sensor_number], "OANN-150-150h", database::sensors_vbd[sensor_number] + overvoltage);
  set_multi_graph(oan1_graph, kRed, 21);
  iter = -1;
  for (auto current_graph : oan1_graph)
  {
    iter++;
    if (iter == 0)
    {
      mg1->Add(current_graph, "LEP");
      continue;
    }
    if (iter == 1)
    {
      mg1->Add(current_graph, "[]");
      continue;
    }
    mg1->Add(current_graph, "EP");
  }
  legend->AddEntry(oan1_graph.at(0), "Annealed", "EP");
  //  Add k reference
  TGraph *g = new TGraph("/Users/nrubini/Analysis/ePIC/sipm4eic-2023-characterisation_dev/niel.proton.dat");
  graphutils::y_scale(g, 1. / (g->Eval(145)));
  g->SetLineWidth(3);
  mg1->Add(g);
  legend->AddEntry(g, "k (Huhtinen)", "L");
  //  Plot
  TCanvas *c1 = new TCanvas("c1", "c1", 1000, 1000);
  mg1->Draw("ALP");
  legend->Draw("same");
  irr1_graph[1]->Draw("SAME []");
  oan1_graph[1]->Draw("SAME []");
  //  Set up multigraph
  mg1->GetXaxis()->SetRangeUser(10., 150.);
  mg1->GetXaxis()->SetTitle("E_{p} (MeV)");
  mg1->GetYaxis()->SetRangeUser(0., 7.);
  mg1->GetYaxis()->SetTitle("Normalised damage to 145 MeV");
  //  Write Sensor
  latex->DrawLatexNDC(0.1, 0.92, database::sensors_full[sensor_number].c_str());
  //  Save canvas
  c1->SaveAs(Form("cEscan_%s.pdf", database::sensors_legend[sensor_number].c_str()));
  delete c1;
}
//
void proton_scan_sensors(float overvoltage)
{
  //  Set-up multigraph
  TMultiGraph *mg1 = new TMultiGraph();
  //  Set-up legend
  TLegend *legend = new TLegend(0.6, 0.7, 0.9, 0.9);
  legend->SetLineColorAlpha(0., 0.);
  legend->SetFillColorAlpha(0., 0.);
  //  Set-up latex
  TLatex *latex = new TLatex();
  latex->SetTextSize(  0.04);
  //  Add Irradiated sensor 

  auto irr1_graph = energy_scan_graphs_all_sensors("TIFPA-IRR1", overvoltage);
  set_multi_graph(irr1_graph, kGreen, 20);
  auto iter = -1;
  for (auto current_graph : irr1_graph)
  {
    iter++;
    if (iter == 0)
    {
      mg1->Add(current_graph, "LEP");
      continue;
    }
    if (iter == 1)
    {
      mg1->Add(current_graph, "[]");
      continue;
    }
    mg1->Add(current_graph, "EP");
  }
  legend->AddEntry(irr1_graph.at(0), "Irradiated", "EP");
  //  Add Annealed sensor
  auto oan1_graph = energy_scan_graphs_all_sensors("OANN-150-150h", overvoltage);
  set_multi_graph(oan1_graph, kRed, 21);
  iter = -1;
  for (auto current_graph : oan1_graph)
  {
    iter++;
    if (iter == 0)
    {
      mg1->Add(current_graph, "LEP");
      continue;
    }
    if (iter == 1)
    {
      mg1->Add(current_graph, "[]");
      continue;
    }
    mg1->Add(current_graph, "EP");
  }
  legend->AddEntry(oan1_graph.at(0), "Annealed", "EP");
  //  Add k reference
  TGraph *g = new TGraph("/Users/nrubini/Analysis/ePIC/sipm4eic-2023-characterisation_dev/niel.proton.dat");
  graphutils::y_scale(g, 1. / (g->Eval(145)));
  g->SetLineWidth(3);
  mg1->Add(g);
  legend->AddEntry(g, "k (Huhtinen)", "L");
  //  Plot
  TCanvas *c1 = new TCanvas("c1", "c1", 1000, 1000);
  mg1->Draw("ALP");
  legend->Draw("same");
  irr1_graph[1]->Draw("SAME []");
  oan1_graph[1]->Draw("SAME []");
  //  Set up multigraph
  mg1->GetXaxis()->SetRangeUser(10., 150.);
  mg1->GetXaxis()->SetTitle("E_{p} (MeV)");
  mg1->GetYaxis()->SetRangeUser(0., 7.);
  mg1->GetYaxis()->SetTitle("Normalised damage to 145 MeV");
  //  Save canvas
  c1->SaveAs(Form("cEscan.pdf"));
  delete c1;
}
//
void proton_scan()
{
  database::basedir = "/Users/nrubini/Analysis/ePIC/sipm4eic-2023-characterisation_dev/Data";
  database::read_database(database::basedir + "/database.txt");
  proton_scan_sensor(0);
  proton_scan_sensor(1);
  proton_scan_sensor(2);
  proton_scan_sensors(3.);
}

//
void get_board_history()
{
  database::basedir = "/Users/nrubini/Analysis/ePIC/sipm4eic-2023-characterisation_dev/Data";
  database::read_database(database::basedir + "/database.txt");
  cout << database::get_database_info("1", "TIFPA-IRR1", "ann-time") << endl;
}