#include "command_parser.h"
#include "config.h"
#include "session.h"
#include "ai_service.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    try {
        // Parse command line arguments
        happy::CommandOptions options = happy::CommandParser::parse(argc, argv);
        
        // Load configuration
        happy::ConfigManager& config_manager = happy::ConfigManager::get_instance();
        std::string config_path = config_manager.get_default_config_path();
        happy::Result<happy::Config> config_result = config_manager.load(config_path);
        
        if (config_result.is_err()) {
            std::cerr << "Error loading config: " << config_result.error->message << std::endl;
            return 1;
        }
        
        happy::Config config = config_result.value.value();
        
        // Handle different commands
        switch (options.command_type) {
            case happy::CommandType::CLAUDE:
            case happy::CommandType::CODEX:
            case happy::CommandType::GEMINI: {
                // Create session
                happy::AIServiceType service_type;
                if (options.command_type == happy::CommandType::CLAUDE) {
                    service_type = happy::AIServiceType::CLAUDE;
                } else if (options.command_type == happy::CommandType::CODEX) {
                    service_type = happy::AIServiceType::CODEX;
                } else {
                    service_type = happy::AIServiceType::GEMINI;
                }
                
                happy::SessionMode mode = options.starting_mode.value_or(happy::SessionMode::LOCAL);
                happy::SessionManager& session_manager = happy::SessionManager::get_instance();
                happy::Result<happy::SessionMetadata> session_result = session_manager.create_session(service_type, mode);
                
                if (session_result.is_err()) {
                    std::cerr << "Error creating session: " << session_result.error->message << std::endl;
                    return 1;
                }
                
                happy::SessionMetadata session = session_result.value.value();
                std::cout << "Created session: " << session.id << std::endl;
                
                // Start AI service
                std::string api_key;
                if (service_type == happy::AIServiceType::CLAUDE) {
                    api_key = config.ai_service_tokens["claude"];
                } else if (service_type == happy::AIServiceType::CODEX) {
                    api_key = config.ai_service_tokens["codex"];
                } else {
                    api_key = config.ai_service_tokens["gemini"];
                }
                
                if (api_key.empty()) {
                    std::cerr << "Error: API key not found for service" << std::endl;
                    return 1;
                }
                
                happy::AIService service = happy::AIService::create(service_type, api_key);
                happy::Result<void> start_result = service.start_session(session.id);
                
                if (start_result.is_err()) {
                    std::cerr << "Error starting service session: " << start_result.error->message << std::endl;
                    return 1;
                }
                
                std::cout << "Started " << (service_type == happy::AIServiceType::CLAUDE ? "Claude" : (service_type == happy::AIServiceType::CODEX ? "Codex" : "Gemini")) << " session" << std::endl;
                
                // TODO: Implement interactive session
                std::cout << "Session started. Interactive mode not yet implemented." << std::endl;
                
                break;
            }
            case happy::CommandType::AUTH: {
                std::cout << "Auth command not yet implemented" << std::endl;
                break;
            }
            case happy::CommandType::CONNECT: {
                std::cout << "Connect command not yet implemented" << std::endl;
                break;
            }
            case happy::CommandType::SANDBOX: {
                std::cout << "Sandbox command not yet implemented" << std::endl;
                break;
            }
            case happy::CommandType::DAEMON: {
                std::cout << "Daemon command not yet implemented" << std::endl;
                break;
            }
            case happy::CommandType::DOCTOR: {
                std::cout << "Doctor command not yet implemented" << std::endl;
                break;
            }
            case happy::CommandType::NOTIFY: {
                std::cout << "Notify command not yet implemented" << std::endl;
                break;
            }
            case happy::CommandType::ACP: {
                std::cout << "ACP command not yet implemented" << std::endl;
                break;
            }
            case happy::CommandType::LOGOUT: {
                std::cout << "Logout command not yet implemented" << std::endl;
                break;
            }
            default:
                std::cout << "Unknown command" << std::endl;
                break;
        }
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}