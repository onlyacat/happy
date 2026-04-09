#include "session.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include <random>
#include <sstream>
#include <iomanip>
#include <chrono>

namespace happy {

namespace fs = std::filesystem;
using json = nlohmann::json;

SessionManager& SessionManager::get_instance() {
    static SessionManager instance;
    return instance;
}

Result<SessionMetadata> SessionManager::create_session(AIServiceType service_type, SessionMode mode) {
    try {
        // Generate session ID
        std::string session_id = generate_session_id();
        
        // Create session metadata
        SessionMetadata session;
        session.id = session_id;
        session.service_type = service_type;
        session.mode = mode;
        
        // Set session name based on service type
        switch (service_type) {
            case AIServiceType::CLAUDE:
                session.name = "Claude Session";
                break;
            case AIServiceType::CODEX:
                session.name = "Codex Session";
                break;
            case AIServiceType::GEMINI:
                session.name = "Gemini Session";
                break;
        }
        
        // Set timestamps
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&now_time), "%Y-%m-%d %H:%M:%S");
        session.started_at = ss.str();
        
        // Save session metadata
        save_session_metadata(session);
        
        // Add to sessions map
        sessions[session_id] = session;
        
        return Result<SessionMetadata>{session, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<SessionMetadata>{std::nullopt, Error{std::string("Error creating session: ") + e.what()}};
    }
}

Result<SessionMetadata> SessionManager::resume_session(const std::string& session_id) {
    try {
        // Check if session exists in memory
        auto it = sessions.find(session_id);
        if (it != sessions.end()) {
            // Update resumed timestamp
            auto now = std::chrono::system_clock::now();
            std::time_t now_time = std::chrono::system_clock::to_time_t(now);
            std::stringstream ss;
            ss << std::put_time(std::localtime(&now_time), "%Y-%m-%d %H:%M:%S");
            it->second.resumed_at = ss.str();
            
            // Save updated metadata
            save_session_metadata(it->second);
            
            return Result<SessionMetadata>{it->second, std::nullopt};
        }
        
        // Try to load from disk
        Result<SessionMetadata> session_result = load_session_metadata(session_id);
        if (session_result.is_err()) {
            return session_result;
        }
        
        // Update resumed timestamp
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&now_time), "%Y-%m-%d %H:%M:%S");
        session_result.value->resumed_at = ss.str();
        
        // Save updated metadata
        save_session_metadata(*session_result.value);
        
        // Add to sessions map
        sessions[session_id] = *session_result.value;
        
        return session_result;
        
    } catch (const std::exception& e) {
        return Result<SessionMetadata>{std::nullopt, Error{std::string("Error resuming session: ") + e.what()}};
    }
}

Result<void> SessionManager::end_session(const std::string& session_id) {
    try {
        // Remove from sessions map
        sessions.erase(session_id);
        
        // Delete session files
        std::string session_dir = get_sessions_directory() + "/" + session_id;
        if (fs::exists(session_dir)) {
            fs::remove_all(session_dir);
        }
        
        return Result<void>{std::nullopt, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<void>{std::nullopt, Error{std::string("Error ending session: ") + e.what()}};
    }
}

Result<SessionMetadata> SessionManager::get_session_metadata(const std::string& session_id) {
    try {
        // Check if session exists in memory
        auto it = sessions.find(session_id);
        if (it != sessions.end()) {
            return Result<SessionMetadata>{it->second, std::nullopt};
        }
        
        // Try to load from disk
        return load_session_metadata(session_id);
        
    } catch (const std::exception& e) {
        return Result<SessionMetadata>{std::nullopt, Error{std::string("Error getting session metadata: ") + e.what()}};
    }
}

std::vector<SessionMetadata> SessionManager::list_sessions() {
    try {
        std::vector<SessionMetadata> session_list;
        
        // Get sessions directory
        std::string sessions_dir = get_sessions_directory();
        
        // Check if directory exists
        if (!fs::exists(sessions_dir)) {
            return session_list;
        }
        
        // Iterate through session directories
        for (const auto& entry : fs::directory_iterator(sessions_dir)) {
            if (entry.is_directory()) {
                std::string session_id = entry.path().filename().string();
                Result<SessionMetadata> session_result = load_session_metadata(session_id);
                if (session_result.is_ok()) {
                    session_list.push_back(*session_result.value);
                }
            }
        }
        
        return session_list;
        
    } catch (const std::exception& e) {
        // Return empty list on error
        return std::vector<SessionMetadata>();
    }
}

Result<void> SessionManager::save_session_state(const std::string& session_id, const std::string& state) {
    try {
        // Get session directory
        std::string session_dir = get_sessions_directory() + "/" + session_id;
        fs::create_directories(session_dir);
        
        // Save state to file
        std::string state_path = session_dir + "/state.json";
        std::ofstream file(state_path);
        if (!file.is_open()) {
            return Result<void>{std::nullopt, Error{"Failed to open state file for writing"}};
        }
        
        file << state << std::endl;
        file.close();
        
        return Result<void>{std::nullopt, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<void>{std::nullopt, Error{std::string("Error saving session state: ") + e.what()}};
    }
}

Result<std::string> SessionManager::load_session_state(const std::string& session_id) {
    try {
        // Get session directory
        std::string session_dir = get_sessions_directory() + "/" + session_id;
        std::string state_path = session_dir + "/state.json";
        
        // Check if state file exists
        if (!fs::exists(state_path)) {
            return Result<std::string>{std::nullopt, Error{"Session state file not found"}};
        }
        
        // Read state from file
        std::ifstream file(state_path);
        if (!file.is_open()) {
            return Result<std::string>{std::nullopt, Error{"Failed to open state file for reading"}};
        }
        
        std::string state((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        file.close();
        
        return Result<std::string>{state, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<std::string>{std::nullopt, Error{std::string("Error loading session state: ") + e.what()}};
    }
}

std::string SessionManager::get_sessions_directory() {
    // Get home directory
    std::string home_dir;
    #ifdef _WIN32
        home_dir = getenv("USERPROFILE");
    #else
        home_dir = getenv("HOME");
    #endif
    
    // Create sessions directory path
    fs::path sessions_path = fs::path(home_dir) / ".happy" / "sessions";
    return sessions_path.string();
}

std::string SessionManager::generate_session_id() {
    // Generate random session ID
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 255);
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    
    for (int i = 0; i < 16; i++) {
        ss << std::setw(2) << dis(gen);
        if (i < 15) {
            ss << "-";
        }
    }
    
    return ss.str();
}

void SessionManager::save_session_metadata(const SessionMetadata& session) {
    try {
        // Get session directory
        std::string session_dir = get_sessions_directory() + "/" + session.id;
        fs::create_directories(session_dir);
        
        // Create metadata JSON
        json j;
        j["id"] = session.id;
        j["name"] = session.name;
        j["service_type"] = static_cast<int>(session.service_type);
        j["mode"] = static_cast<int>(session.mode);
        j["started_at"] = session.started_at;
        if (session.resumed_at) {
            j["resumed_at"] = *session.resumed_at;
        }
        
        // Save to file
        std::string metadata_path = session_dir + "/metadata.json";
        std::ofstream file(metadata_path);
        if (file.is_open()) {
            file << std::setw(4) << j << std::endl;
            file.close();
        }
        
    } catch (...) {
        // Ignore errors when saving metadata
    }
}

Result<SessionMetadata> SessionManager::load_session_metadata(const std::string& session_id) {
    try {
        // Get session directory
        std::string session_dir = get_sessions_directory() + "/" + session_id;
        std::string metadata_path = session_dir + "/metadata.json";
        
        // Check if metadata file exists
        if (!fs::exists(metadata_path)) {
            return Result<SessionMetadata>{std::nullopt, Error{"Session metadata file not found"}};
        }
        
        // Read metadata from file
        std::ifstream file(metadata_path);
        if (!file.is_open()) {
            return Result<SessionMetadata>{std::nullopt, Error{"Failed to open metadata file for reading"}};
        }
        
        json j;
        file >> j;
        file.close();
        
        // Parse metadata
        SessionMetadata session;
        session.id = j["id"];
        session.name = j["name"];
        session.service_type = static_cast<AIServiceType>(j["service_type"]);
        session.mode = static_cast<SessionMode>(j["mode"]);
        session.started_at = j["started_at"];
        if (j.contains("resumed_at")) {
            session.resumed_at = j["resumed_at"];
        }
        
        return Result<SessionMetadata>{session, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<SessionMetadata>{std::nullopt, Error{std::string("Error loading session metadata: ") + e.what()}};
    }
}

} // namespace happy