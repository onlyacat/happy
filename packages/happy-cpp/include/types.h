#ifndef HAPPY_TYPES_H
#define HAPPY_TYPES_H

#include <string>
#include <vector>
#include <map>
#include <variant>
#include <optional>

namespace happy {

// Command types
enum class CommandType {
    CLAUDE,
    CODEX,
    GEMINI,
    AUTH,
    CONNECT,
    SANDBOX,
    DAEMON,
    DOCTOR,
    NOTIFY,
    ACP,
    LOGOUT,
    UNKNOWN
};

// Session mode
enum class SessionMode {
    LOCAL,
    REMOTE
};

// AI service type
enum class AIServiceType {
    CLAUDE,
    CODEX,
    GEMINI
};

// Configuration structure
struct Config {
    std::string happy_token;
    std::string machine_id;
    bool chrome_mode = false;
    std::map<std::string, std::string> ai_service_tokens;
};

// Session metadata
struct SessionMetadata {
    std::string id;
    std::string name;
    AIServiceType service_type;
    SessionMode mode;
    std::string started_at;
    std::optional<std::string> resumed_at;
};

// Command options
struct CommandOptions {
    CommandType command_type;
    std::vector<std::string> args;
    bool no_sandbox = false;
    bool chrome_mode = false;
    std::optional<SessionMode> starting_mode;
    std::optional<std::string> started_by;
    std::optional<std::string> js_runtime;
    std::map<std::string, std::string> claude_env_vars;
};

// API response
struct ApiResponse {
    int status_code;
    std::string body;
    std::map<std::string, std::string> headers;
};

// Error structure
struct Error {
    std::string message;
    int code = 0;
};

// Result type
template<typename T>
struct Result {
    std::optional<T> value;
    std::optional<Error> error;
    
    bool is_ok() const { return error.has_value() == false; }
    bool is_err() const { return error.has_value(); }
};

} // namespace happy

#endif // HAPPY_TYPES_H