#include "processor.h"
#include <thread>
#include <chrono>
#include <sstream>

namespace simbase {

Processor::Processor(const APIConfig& config, bool dry_run)
    : config_(config), dry_run_(dry_run) {
}

void Processor::setProgressCallback(ProgressCallback callback) {
    progress_callback_ = callback;
}

void Processor::log(const std::string& message) {
    if (progress_callback_) {
        progress_callback_(message);
    }
}

std::vector<ProcessResult> Processor::processRows(const std::vector<CSVRow>& rows) {
    last_results_.clear();

    if (rows.empty()) {
        log("Aucune ligne à traiter.");
        return last_results_;
    }

    if (!dry_run_ && (config_.api_token.empty() || config_.api_token.length() < 8)) {
        log("ERREUR: Clé API invalide");
        return last_results_;
    }

    APIClient client(config_);

    for (size_t i = 0; i < rows.size(); ++i) {
        const auto& row = rows[i];
        ProcessResult result;
        result.iccid = row.iccid;

        if (row.iccid.empty()) {
            result.status = "skipped";
            result.message = "ICCID manquant";
            last_results_.push_back(result);
            log("Ligne " + std::to_string(i+1) + ": ICCID manquant");
            continue;
        }

        try {
            if (dry_run_) {
                std::ostringstream oss;
                oss << "(Simulation) " << row.iccid;
                if (!row.device_name.empty()) {
                    oss << " -> " << row.device_name;
                }
                log(oss.str());
                result.status = "simulated";
                result.message = "OK";
            } else {
                auto response = client.updateSIM(row.iccid, row.device_name);

                if (response.success) {
                    std::ostringstream oss;
                    oss << "OK (" << config_.api_version << ") " << row.iccid
                        << ": HTTP " << response.status_code;
                    log(oss.str());
                    result.status = "ok";
                    result.message = "HTTP " + std::to_string(response.status_code);
                    result.http_code = response.status_code;
                } else {
                    std::ostringstream oss;
                    oss << "Erreur API (" << config_.api_version << ") " << row.iccid;
                    if (!response.error_message.empty()) {
                        oss << ": " << response.error_message;
                    } else {
                        oss << ": HTTP " << response.status_code;
                    }
                    log(oss.str());
                    result.status = "error";
                    result.message = response.error_message.empty() ?
                        "HTTP " + std::to_string(response.status_code) :
                        response.error_message;
                    result.http_code = response.status_code;
                }

                // Petit délai pour éviter le throttling
                std::this_thread::sleep_for(std::chrono::milliseconds(80));
            }
        } catch (const std::exception& e) {
            std::string error_msg = std::string("Erreur ") + row.iccid + ": " + e.what();
            log(error_msg);
            result.status = "error";
            result.message = e.what();
        }

        last_results_.push_back(result);
    }

    // Résumé
    int success_count = 0, error_count = 0;
    for (const auto& r : last_results_) {
        if (r.status == "ok" || r.status == "simulated") ++success_count;
        else if (r.status == "error") ++error_count;
    }

    std::ostringstream summary;
    summary << "Terminé. Succès: " << success_count << " | Erreurs: " << error_count;
    log(summary.str());

    return last_results_;
}

} // namespace simbase
