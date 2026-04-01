#include "session.h"
#include <gtest/gtest.h>
#include <filesystem>

namespace happy {

TEST(SessionManagerTest, CreateSession) {
    SessionManager& session_manager = SessionManager::get_instance();
    
    // Create a session
    Result<SessionMetadata> session_result = session_manager.create_session(AIServiceType::CLAUDE, SessionMode::LOCAL);
    EXPECT_TRUE(session_result.is_ok());
    
    // Check session metadata
    SessionMetadata session = session_result.value.value();
    EXPECT_FALSE(session.id.empty());
    EXPECT_EQ(session.service_type, AIServiceType::CLAUDE);
    EXPECT_EQ(session.mode, SessionMode::LOCAL);
    EXPECT_FALSE(session.started_at.empty());
    EXPECT_FALSE(session.resumed_at.has_value());
    
    // End the session
    Result<void> end_result = session_manager.end_session(session.id);
    EXPECT_TRUE(end_result.is_ok());
}

TEST(SessionManagerTest, ResumeSession) {
    SessionManager& session_manager = SessionManager::get_instance();
    
    // Create a session
    Result<SessionMetadata> create_result = session_manager.create_session(AIServiceType::CODEX, SessionMode::LOCAL);
    EXPECT_TRUE(create_result.is_ok());
    
    SessionMetadata created_session = create_result.value.value();
    std::string session_id = created_session.id;
    
    // Resume the session
    Result<SessionMetadata> resume_result = session_manager.resume_session(session_id);
    EXPECT_TRUE(resume_result.is_ok());
    
    // Check if resumed timestamp is set
    SessionMetadata resumed_session = resume_result.value.value();
    EXPECT_TRUE(resumed_session.resumed_at.has_value());
    
    // End the session
    Result<void> end_result = session_manager.end_session(session_id);
    EXPECT_TRUE(end_result.is_ok());
}

TEST(SessionManagerTest, GetSessionMetadata) {
    SessionManager& session_manager = SessionManager::get_instance();
    
    // Create a session
    Result<SessionMetadata> create_result = session_manager.create_session(AIServiceType::GEMINI, SessionMode::LOCAL);
    EXPECT_TRUE(create_result.is_ok());
    
    SessionMetadata created_session = create_result.value.value();
    std::string session_id = created_session.id;
    
    // Get session metadata
    Result<SessionMetadata> get_result = session_manager.get_session_metadata(session_id);
    EXPECT_TRUE(get_result.is_ok());
    
    // Check if metadata matches
    SessionMetadata retrieved_session = get_result.value.value();
    EXPECT_EQ(retrieved_session.id, created_session.id);
    EXPECT_EQ(retrieved_session.service_type, created_session.service_type);
    EXPECT_EQ(retrieved_session.mode, created_session.mode);
    
    // End the session
    Result<void> end_result = session_manager.end_session(session_id);
    EXPECT_TRUE(end_result.is_ok());
}

TEST(SessionManagerTest, ListSessions) {
    SessionManager& session_manager = SessionManager::get_instance();
    
    // Create multiple sessions
    Result<SessionMetadata> session1_result = session_manager.create_session(AIServiceType::CLAUDE, SessionMode::LOCAL);
    EXPECT_TRUE(session1_result.is_ok());
    
    Result<SessionMetadata> session2_result = session_manager.create_session(AIServiceType::CODEX, SessionMode::LOCAL);
    EXPECT_TRUE(session2_result.is_ok());
    
    // List sessions
    std::vector<SessionMetadata> sessions = session_manager.list_sessions();
    EXPECT_GE(sessions.size(), 2);
    
    // End the sessions
    Result<void> end_result1 = session_manager.end_session(session1_result.value.value().id);
    EXPECT_TRUE(end_result1.is_ok());
    
    Result<void> end_result2 = session_manager.end_session(session2_result.value.value().id);
    EXPECT_TRUE(end_result2.is_ok());
}

TEST(SessionManagerTest, SaveAndLoadSessionState) {
    SessionManager& session_manager = SessionManager::get_instance();
    
    // Create a session
    Result<SessionMetadata> create_result = session_manager.create_session(AIServiceType::CLAUDE, SessionMode::LOCAL);
    EXPECT_TRUE(create_result.is_ok());
    
    std::string session_id = create_result.value.value().id;
    
    // Save session state
    std::string test_state = "{\"test\": \"state\"}";
    Result<void> save_result = session_manager.save_session_state(session_id, test_state);
    EXPECT_TRUE(save_result.is_ok());
    
    // Load session state
    Result<std::string> load_result = session_manager.load_session_state(session_id);
    EXPECT_TRUE(load_result.is_ok());
    EXPECT_EQ(load_result.value.value(), test_state);
    
    // End the session
    Result<void> end_result = session_manager.end_session(session_id);
    EXPECT_TRUE(end_result.is_ok());
}

} // namespace happy

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}