#include "api_client.h"
#include <curl/curl.h>
#include <sstream>
#include <algorithm>

namespace simbase {

APIClient::APIClient(const APIConfig& config) : config_(config) {
    curl_handle_ = curl_easy_init();
}

APIClient::~APIClient() {
    if (curl_handle_) {
        curl_easy_cleanup(static_cast<CURL*>(curl_handle_));
    }
}

size_t APIClient::writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t total_size = size * nmemb;
    std::string* str = static_cast<std::string*>(userp);
    str->append(static_cast<char*>(contents), total_size);
    return total_size;
}

std::string APIClient::buildURL(const std::string& iccid) const {
    std::string base = config_.base_url;
    // Enlever le slash final si présent
    if (!base.empty() && base.back() == '/') {
        base.pop_back();
    }

    std::string path = config_.path_template;

    // Remplacer {version}
    size_t pos = path.find("{version}");
    if (pos != std::string::npos) {
        path.replace(pos, 9, config_.api_version);
    }

    // Remplacer {iccid}
    pos = path.find("{iccid}");
    if (pos != std::string::npos) {
        path.replace(pos, 7, iccid);
    }

    return base + path;
}

std::map<std::string, std::string> APIClient::buildHeaders() const {
    std::map<std::string, std::string> headers;
    headers["Content-Type"] = "application/json";

    if (config_.auth_type == AuthType::Bearer) {
        headers["Authorization"] = "Bearer " + config_.api_token;
    } else if (config_.auth_type == AuthType::XApiKey) {
        headers["X-API-Key"] = config_.api_token;
    }

    return headers;
}

APIResponse APIClient::updateSIM(const std::string& iccid, const std::string& device_name) {
    APIResponse response;
    response.success = false;

    if (!curl_handle_) {
        response.error_message = "CURL not initialized";
        return response;
    }

    CURL* curl = static_cast<CURL*>(curl_handle_);
    std::string url = buildURL(iccid);
    std::string response_body;

    // Construire le payload JSON
    std::ostringstream json_payload;
    json_payload << "{\"state\":\"enabled\"";
    if (!device_name.empty()) {
        json_payload << ",\"name\":\"" << device_name << "\"";
    }
    json_payload << "}";
    std::string payload = json_payload.str();

    // Configurer CURL
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "PATCH");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_body);

    // Headers
    struct curl_slist* headers = nullptr;
    auto header_map = buildHeaders();
    for (const auto& [key, value] : header_map) {
        std::string header_line = key + ": " + value;
        headers = curl_slist_append(headers, header_line.c_str());
    }
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    // Effectuer la requête
    CURLcode res = curl_easy_perform(curl);

    if (res == CURLE_OK) {
        long http_code = 0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        response.status_code = static_cast<int>(http_code);
        response.body = response_body;
        response.success = (http_code >= 200 && http_code < 300);
    } else {
        response.error_message = curl_easy_strerror(res);
    }

    curl_slist_free_all(headers);
    return response;
}

} // namespace simbase
