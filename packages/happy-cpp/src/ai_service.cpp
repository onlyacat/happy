#include "ai_service.h"
#include <nlohmann/json.hpp>

namespace happy {

using json = nlohmann::json;

AIService AIService::create(AIServiceType service_type, const std::string& api_key) {
    return AIService(service_type, api_key);
}

AIService::AIService(AIServiceType service_type, const std::string& api_key) 
    : service_type(service_type), api_key(api_key) {
}

Result<void> AIService::start_session(const std::string& session_id, const std::map<std::string, std::string>& options) {
    try {
        std::string endpoint = get_api_endpoint();
        std::map<std::string, std::string> headers = prepare_headers();
        headers["Content-Type"] = "application/json";
        
        // Create session request
        json request_body;
        request_body["session_id"] = session_id;
        request_body["options"] = options;
        
        Result<ApiResponse> response = network_client.post(endpoint + "/sessions", request_body.dump(), headers);
        
        if (response.is_err()) {
            return Result<void>{std::nullopt, response.error};
        }
        
        if (response.value->status_code != 200) {
            return Result<void>{std::nullopt, Error{std::string("Failed to start session: ") + response.value->body}};
        }
        
        return Result<void>{std::nullopt, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<void>{std::nullopt, Error{std::string("Error starting session: ") + e.what()}};
    }
}

Result<std::string> AIService::send_message(const std::string& session_id, const std::string& message) {
    try {
        std::string endpoint = get_api_endpoint();
        std::map<std::string, std::string> headers = prepare_headers();
        headers["Content-Type"] = "application/json";
        
        // Create message request
        json request_body;
        request_body["session_id"] = session_id;
        request_body["message"] = message;
        
        Result<ApiResponse> response = network_client.post(endpoint + "/messages", request_body.dump(), headers);
        
        if (response.is_err()) {
            return Result<std::string>{std::nullopt, response.error};
        }
        
        if (response.value->status_code != 200) {
            return Result<std::string>{std::nullopt, Error{std::string("Failed to send message: ") + response.value->body}};
        }
        
        // Parse response
        json response_body = json::parse(response.value->body);
        std::string reply = response_body["reply"];
        
        return Result<std::string>{reply, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<std::string>{std::nullopt, Error{std::string("Error sending message: ") + e.what()}};
    }
}

Result<void> AIService::end_session(const std::string& session_id) {
    try {
        std::string endpoint = get_api_endpoint();
        std::map<std::string, std::string> headers = prepare_headers();
        
        Result<ApiResponse> response = network_client.del(endpoint + "/sessions/" + session_id, headers);
        
        if (response.is_err()) {
            return Result<void>{std::nullopt, response.error};
        }
        
        if (response.value->status_code != 200) {
            return Result<void>{std::nullopt, Error{std::string("Failed to end session: ") + response.value->body}};
        }
        
        return Result<void>{std::nullopt, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<void>{std::nullopt, Error{std::string("Error ending session: ") + e.what()}};
    }
}

AIServiceType AIService::get_service_type() const {
    return service_type;
}

std::string AIService::get_api_endpoint() const {
    switch (service_type) {
        case AIServiceType::CLAUDE:
            return "https://api.anthropic.com/v1";
        case AIServiceType::CODEX:
            return "https://api.openai.com/v1";
        case AIServiceType::GEMINI:
            return "https://generativelanguage.googleapis.com/v1";
        default:
            return "";
    }
}

std::map<std::string, std::string> AIService::prepare_headers() const {
    std::map<std::string, std::string> headers;
    
    switch (service_type) {
        case AIServiceType::CLAUDE:
            headers["x-api-key"] = api_key;
            headers["anthropic-version"] = "2023-06-01";
            break;
        case AIServiceType::CODEX:
            headers["Authorization"] = "Bearer " + api_key;
            break;
        case AIServiceType::GEMINI:
            headers["Authorization"] = "Bearer " + api_key;
            break;
    }
    
    return headers;
}

} // namespace happy