#pragma once

#include "csv_parser.h"
#include "api_client.h"
#include <functional>
#include <vector>
#include <map>
#include <string>

namespace simbase {

struct ProcessResult {
    std::string iccid;
    std::string status;  // "ok", "error", "skipped", "simulated"
    std::string message;
    int http_code = 0;
};

using ProgressCallback = std::function<void(const std::string& message)>;

class Processor {
public:
    Processor(const APIConfig& config, bool dry_run = false);

    void setProgressCallback(ProgressCallback callback);
    std::vector<ProcessResult> processRows(const std::vector<CSVRow>& rows);

    const std::vector<ProcessResult>& getLastResults() const { return last_results_; }

private:
    APIConfig config_;
    bool dry_run_;
    ProgressCallback progress_callback_;
    std::vector<ProcessResult> last_results_;

    void log(const std::string& message);
};

} // namespace simbase
