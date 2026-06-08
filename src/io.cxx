/// @file io.cxx
/// @brief Implementations of the text-table readers (see io.h).
#include "sipm/io.h"

#include <filesystem>
#include <fstream>
#include <sstream>

#include <mist/logger/logger.h>

namespace sipm::io
{
namespace
{
// Read a delimited table: first non-empty line is the header, each subsequent
// line contributes one cell per column. `split` extracts the fields of a line.
table read_delimited(const std::string &filename,
                     std::vector<std::string> (*split)(const std::string &))
{
    table out;
    std::ifstream file(filename);
    if (!file.is_open())
    {
        mist::logger::error("sipm::io: cannot open '" + filename + "'");
        return out;
    }

    std::string line;
    if (!std::getline(file, line))
    {
        mist::logger::warning("sipm::io: empty file '" + filename + "'");
        return out;
    }

    const std::vector<std::string> headers = split(line);
    for (const auto &h : headers)
        out[h]; // create the column in header order

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        const std::vector<std::string> fields = split(line);
        for (std::size_t i = 0; i < headers.size() && i < fields.size(); ++i)
            out[headers[i]].push_back(fields[i]);
    }
    return out;
}

std::vector<std::string> split_comma(const std::string &line)
{
    std::vector<std::string> fields;
    std::istringstream ss(line);
    std::string field;
    while (std::getline(ss, field, ','))
        fields.push_back(field);
    return fields;
}

std::vector<std::string> split_ws(const std::string &line)
{
    std::vector<std::string> fields;
    std::istringstream ss(line);
    std::string field;
    while (ss >> field)
        fields.push_back(field);
    return fields;
}
} // namespace

std::vector<std::string> list_folders(const std::string &dir_path)
{
    namespace fs = std::filesystem;
    std::vector<std::string> folders;
    std::error_code ec;
    for (const auto &entry : fs::directory_iterator(dir_path, ec))
        if (entry.is_directory())
            folders.push_back(entry.path().filename().string());
    if (ec)
        mist::logger::warning("sipm::io: cannot list '" + dir_path + "': " + ec.message());
    return folders;
}

table read_csv(const std::string &filename) { return read_delimited(filename, split_comma); }
table read_txt(const std::string &filename) { return read_delimited(filename, split_ws); }

table read_table(const std::string &filename)
{
    if (filename.size() >= 4)
    {
        const std::string ext = filename.substr(filename.size() - 4);
        if (ext == ".csv")
            return read_csv(filename);
        if (ext == ".txt")
            return read_txt(filename);
    }
    mist::logger::warning("sipm::io: unknown extension for '" + filename + "'");
    return {};
}

} // namespace sipm::io
