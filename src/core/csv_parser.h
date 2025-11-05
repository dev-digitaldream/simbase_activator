#pragma once

#include <string>
#include <vector>
#include <map>

namespace simbase {

struct CSVRow {
    std::string iccid;
    std::string device_name;
};

class CSVParser {
public:
    static std::vector<CSVRow> parse(const std::string& csv_content);
    static std::string toCSV(const std::vector<std::map<std::string, std::string>>& rows);

private:
    static std::vector<std::string> splitLine(const std::string& line, char delimiter = ',');
    static std::string trim(const std::string& str);
};

} // namespace simbase
