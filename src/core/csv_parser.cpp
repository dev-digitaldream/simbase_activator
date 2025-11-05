#include "csv_parser.h"
#include <sstream>
#include <algorithm>

namespace simbase {

std::string CSVParser::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

std::vector<std::string> CSVParser::splitLine(const std::string& line, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(trim(token));
    }
    return tokens;
}

std::vector<CSVRow> CSVParser::parse(const std::string& csv_content) {
    std::vector<CSVRow> rows;
    std::istringstream stream(csv_content);
    std::string line;

    // Lire la première ligne (header)
    if (!std::getline(stream, line)) {
        return rows;
    }

    auto headers = splitLine(line);
    int iccid_idx = -1, name_idx = -1;

    // Trouver les index des colonnes
    for (size_t i = 0; i < headers.size(); ++i) {
        if (headers[i] == "iccid") iccid_idx = i;
        else if (headers[i] == "device_name" || headers[i] == "name") name_idx = i;
    }

    if (iccid_idx == -1) {
        return rows; // Pas de colonne iccid
    }

    // Lire les données
    while (std::getline(stream, line)) {
        line = trim(line);
        if (line.empty()) continue;

        auto cols = splitLine(line);
        if (cols.size() <= static_cast<size_t>(iccid_idx)) continue;

        CSVRow row;
        row.iccid = cols[iccid_idx];
        if (name_idx >= 0 && cols.size() > static_cast<size_t>(name_idx)) {
            row.device_name = cols[name_idx];
        }

        if (!row.iccid.empty()) {
            rows.push_back(row);
        }
    }

    return rows;
}

std::string CSVParser::toCSV(const std::vector<std::map<std::string, std::string>>& rows) {
    if (rows.empty()) return "";

    std::ostringstream oss;

    // Header
    auto& first = rows[0];
    bool first_col = true;
    for (const auto& [key, _] : first) {
        if (!first_col) oss << ",";
        oss << key;
        first_col = false;
    }
    oss << "\n";

    // Données
    for (const auto& row : rows) {
        first_col = true;
        for (const auto& [key, value] : row) {
            if (!first_col) oss << ",";
            oss << value;
            first_col = false;
        }
        oss << "\n";
    }

    return oss.str();
}

} // namespace simbase
