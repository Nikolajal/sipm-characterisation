#include <string>
#include <iostream>
#include <filesystem>
#include "maketxt_to_tgraphs.C"

std::vector<int> measured_voltages = {51, 52, 53, 55, 57};

void maketxt_to_tgraphs_ALL()
{
    std::string folder = "/Users/nrubini/Analysis/ePIC/sipm4eic-2023-laser-characterisation/Data/HAMA3-sn1/";
    for (auto voltage : measured_voltages)
    {
        maketxt_to_tgraphs(folder + "NEW/" + std::to_string(voltage) + "V/", "C3", "C2", "--Trace--", folder + "NEW/" + std::to_string(voltage) + "V/" + std::to_string(voltage) + "_graphs.root");
        maketxt_to_tgraphs(folder + "TIFPA-IRR1/" + std::to_string(voltage) + "V/", "C3", "C2", "--Jitter2023-11--", folder + "TIFPA-IRR1/" + std::to_string(voltage) + "V/" + std::to_string(voltage) + "_graphs.root");
    }
}