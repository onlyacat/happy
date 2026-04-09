#ifndef HAPPY_AI_SERVICE_H
#define HAPPY_AI_SERVICE_H

#include "types.h"
#include "network.h"
#include <string>
#include <map>

namespace happy {

class AIService {
public:
    /**
     * Create AI service instance
     * @param service_type AI service type
     * @param api_key API key
     * @return AIService instance
     */
    static AIService create(AIServiceType service_type, const std::string& api_key);
    
    /**
     * Start session
     * @param session_id Session ID
     * @param options Session options
     * @return Result with success or error
     */
    Result<void> start_session(const std::string& session_id, const std::map<std::string, std::string>& options = {});
    
    /**
     * Send message
     * @param session_id Session ID
     * @param message Message to send
     * @return Result with response or error
     */
    Result<std::string> send_message(const std::string& session_id, const std::string& message);
    
    /**
     * End session
     * @param session_id Session ID
     * @return Result with success or error
     */
    Result<void> end_session(const std::string& session_id);
    
    /**
     * Get service type
     * @return AI service type
     */
    AIServiceType get_service_type() const;
    
private:
    AIService(AIServiceType service_type, const std::string& api_key);
    
    AIServiceType service_type;
    std::string api_key;
    NetworkClient network_client;
    
    /**
     * Get API endpoint for service
     * @return API endpoint URL
     */
    std::string get_api_endpoint() const;
    
    /**
     * Prepare headers for API requests
     * @return HTTP headers
     */
    std::map<std::string, std::string> prepare_headers() const;
};

} // namespace happy

#endif // HAPPY_AI_SERVICE_H