#pragma once

#include <string>
#include <map>
#include <memory>

namespace simbase {

enum class AuthType {
    Bearer,
    XApiKey
};

struct APIConfig {
    std::string base_url = "https://api.simbase.com";
    std::string api_token;
    std::string api_version = "v1";
    AuthType auth_type = AuthType::Bearer;
    std::string path_template = "/{version}/sims/{iccid}";
};

struct APIResponse {
    int status_code;
    std::string body;
    bool success;
    std::string error_message;
};

class APIClient {
public:
    APIClient(const APIConfig& config);
    ~APIClient();

    // PATCH request pour activer/renommer une SIM
    APIResponse updateSIM(const std::string& iccid, const std::string& device_name);

private:
    APIConfig config_;
    void* curl_handle_; // CURL*

    static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp);
    std::string buildURL(const std::string& iccid) const;
    std::map<std::string, std::string> buildHeaders() const;
};

} // namespace simbase
