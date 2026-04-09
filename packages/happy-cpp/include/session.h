#ifndef HAPPY_SESSION_H
#define HAPPY_SESSION_H

#include "types.h"
#include <string>
#include <map>

namespace happy {

class SessionManager {
public:
    /**
     * Get singleton instance
     * @return SessionManager instance
     */
    static SessionManager& get_instance();
    
    /**
     * Create new session
     * @param service_type AI service type
     * @param mode Session mode
     * @return Result with SessionMetadata or error
     */
    Result<SessionMetadata> create_session(AIServiceType service_type, SessionMode mode);
    
    /**
     * Resume existing session
     * @param session_id Session ID
     * @return Result with SessionMetadata or error
     */
    Result<SessionMetadata> resume_session(const std::string& session_id);
    
    /**
     * End session
     * @param session_id Session ID
     * @return Result with success or error
     */
    Result<void> end_session(const std::string& session_id);
    
    /**
     * Get session metadata
     * @param session_id Session ID
     * @return Result with SessionMetadata or error
     */
    Result<SessionMetadata> get_session_metadata(const std::string& session_id);
    
    /**
     * List all sessions
     * @return List of session metadata
     */
    std::vector<SessionMetadata> list_sessions();
    
    /**
     * Save session state
     * @param session_id Session ID
     * @param state Session state
     * @return Result with success or error
     */
    Result<void> save_session_state(const std::string& session_id, const std::string& state);
    
    /**
     * Load session state
     * @param session_id Session ID
     * @return Result with session state or error
     */
    Result<std::string> load_session_state(const std::string& session_id);
    
private:
    SessionManager() = default;
    ~SessionManager() = default;
    
    // Singleton pattern
    SessionManager(const SessionManager&) = delete;
    SessionManager& operator=(const SessionManager&) = delete;
    
    /**
     * Get sessions directory
     * @return Sessions directory path
     */
    std::string get_sessions_directory();
    
    /**
     * Generate session ID
     * @return Generated session ID
     */
    std::string generate_session_id();
    
    // Sessions storage
    std::map<std::string, SessionMetadata> sessions;
};

} // namespace happy

#endif // HAPPY_SESSION_H