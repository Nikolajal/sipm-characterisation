/// @file io.h
/// @brief Small filesystem / text-table readers used by the run database.
///
/// These replace the ad-hoc `utility::read*ToMap` helpers and route all
/// diagnostics through `mist::logger` instead of bare `std::cout`.
#ifndef SIPM_IO_H
#define SIPM_IO_H

#include <map>
#include <string>
#include <vector>

namespace sipm::io
{

/// @brief Column-keyed table: header name -> column values (row order preserved).
using table = std::map<std::string, std::vector<std::string>>;

/// @brief List immediate sub-directory names of @p dir_path (non-recursive).
std::vector<std::string> list_folders(const std::string &dir_path);

/// @brief Read a CSV file into a column-keyed @ref table. First row is the header.
table read_csv(const std::string &filename);

/// @brief Read a whitespace-separated TXT file into a column-keyed @ref table.
table read_txt(const std::string &filename);

/// @brief Read @p filename as CSV or TXT, dispatching on the `.csv` / `.txt`
/// extension. Logs a warning and returns empty on an unknown extension.
table read_table(const std::string &filename);

} // namespace sipm::io

#endif // SIPM_IO_H
