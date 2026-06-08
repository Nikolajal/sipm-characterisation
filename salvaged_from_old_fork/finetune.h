#pragma once

//  Addition of fine tune class
namespace alcor
{
  //  Converter from integer to string w/ device name and reverse
  std::map<int, std::string> device_int2string = {
      {192, "kc705-192"},
      {193, "kc705-193"},
      {194, "kc705-194"},
      {195, "kc705-195"},
      {196, "kc705-196"},
      {197, "kc705-197"},
      {198, "kc705-198"},
      {207, "kc705-207"}};
  std::map<std::string, int> device_string2int = {
      {"kc705-192", 192},
      {"kc705-193", 193},
      {"kc705-194", 194},
      {"kc705-195", 195},
      {"kc705-196", 196},
      {"kc705-197", 197},
      {"kc705-198", 198},
      {"kc705-207", 207}};
  //  All possible devices from beam test in string and indeces
  std::vector<std::string> devices = {
      "kc705-192",
      "kc705-193",
      "kc705-194",
      "kc705-195",
      "kc705-196",
      "kc705-197",
      "kc705-198",
      "kc705-207"};
  std::vector<int> devices_indices = {
      192,
      193,
      194,
      195,
      196,
      197,
      198,
      207};
  //
  //  --- Constants
  const int maximum_TDC = 768;
  //
  //! --- Convertion
  //! ---    --- Coarse
  const double coarse_to_s = 3.1250000e-09;
  const double coarse_to_ms = 3.1250000e-06;
  const double coarse_to_us = 3.1250000e-03;
  const double coarse_to_ns = 3.1250000;
  //! --- --- Rollover
  const int rollover_to_coarse = 32768;
  const double rollover_to_s = 0.0001024;
  const double rollover_to_ms = 0.1024;
  const double rollover_to_us = 102.4;
  const double rollover_to_ns = 102400.;
  //
  //  [0] Slope,  [1] Intercept
  typedef std::array<float, 2> calibration_unit;

  //  Class for the fine calibration
  class finecalibration
  {
  public:
    //  --- Variables ---
    //  calibration_scheme[device][cindex]  [0] Intercept
    //                                      [1] Slope
    const std::vector<std::string> calibration_csv_fields = {"device", "cindex", "IF", "CUT", "Intercept", "Slope"};
    std::map<std::string, std::map<int, calibration_unit>> calibration_database;

    //  --- Generators ---
    finecalibration() {};
    finecalibration(std::string filename) { read_calibration(filename); };

    //  --- Methods ---
    //  --- Getters
    float get_intercept(std::string device, int cindex) { return calibration_database[device][cindex][0]; }
    float get_slope(std::string device, int cindex) { return calibration_database[device][cindex][1]; }
    //  --- Setters
    void set_intercept(std::string device, int cindex, float intercept) { calibration_database[device][cindex][0] = intercept; }
    void set_slope(std::string device, int cindex, float slope) { calibration_database[device][cindex][1] = slope; }
    //  --- Calculate phase
    float get_phase(std::string device, int cindex, float fine) { return fine * get_slope(device, cindex) + get_intercept(device, cindex) }
    //  --- I/O calibration scheme from file
    void read_calibration(std::string filename);
    void write_calibration(std::string filename);

  private:
  };
}

void sipm4eic::finecalibration::read_calibration(std::string filename)
{
  std::ifstream data_stream(filename);
  std::string current_line;
  while (std::getline(data_stream, current_line))
  {
    //  Skip comment characters
    if (current_line[0] == '#' || current_line[0] == ' ')
      continue;
    //  Read database
    std::stringstream string_in_stream(current_line);
    std::map<std::string, std::string> data_by_field;
    std::string current_data;
    for (auto current_field : sipm4eic::calibration_csv_fields)
    {
      string_in_stream >> current_data;
      data_by_field[current_field] = current_data;
    }
    this->set_intercept(data_by_field["device"], std::stoi(data_by_field["cindex"]), std::stof(data_by_field["Intercept"]));
    this->set_slope(data_by_field["device"], std::stoi(data_by_field["cindex"]), std::stof(data_by_field["Slope"]));
  }
};
void alcor::finecalibration::write_calibration(std::string filename)
{
  std::ofstream data_stream(filename);
  data_stream << "#\tCalibration file for Fine Tune\n";
  auto current_time = std::chrono::system_clock::now();
  std::time_t current_time_stamp = std::chrono::system_clock::to_time_t(current_time);
  data_stream << "#\tGenerated on " << std::ctime(&current_time_stamp);
  data_stream << "#\t## Device ## Calibration index ## Intercept ## Slope ##\n";
  for (auto [device, calibration_of_device] : calibration_database)
  {
    for (auto [cindex, current_calibration_unit] : calibration_of_device)
    {
      data_stream << device << "\t" << cindex << "\t" << current_calibration_unit[0] << "\t" << current_calibration_unit[1] << "\n";
    }
  }
};
