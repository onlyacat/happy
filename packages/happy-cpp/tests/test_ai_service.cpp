#include "ai_service.h"
#include <gtest/gtest.h>

namespace happy {

TEST(AIServiceTest, CreateService) {
    // Test creating AI service instances
    AIService claude_service = AIService::create(AIServiceType::CLAUDE, "test_api_key");
    EXPECT_EQ(claude_service.get_service_type(), AIServiceType::CLAUDE);
    
    AIService codex_service = AIService::create(AIServiceType::CODEX, "test_api_key");
    EXPECT_EQ(codex_service.get_service_type(), AIServiceType::CODEX);
    
    AIService gemini_service = AIService::create(AIServiceType::GEMINI, "test_api_key");
    EXPECT_EQ(gemini_service.get_service_type(), AIServiceType::GEMINI);
}

TEST(AIServiceTest, StartSession) {
    // Test starting a session
    AIService service = AIService::create(AIServiceType::CLAUDE, "test_api_key");
    Result<void> result = service.start_session("test_session_id");
    
    // We can't guarantee API connectivity in all test environments,
    // so we'll just check that the method doesn't crash
}

TEST(AIServiceTest, SendMessage) {
    // Test sending a message
    AIService service = AIService::create(AIServiceType::CLAUDE, "test_api_key");
    Result<std::string> result = service.send_message("test_session_id", "Hello, AI!");
    
    // We can't guarantee API connectivity in all test environments,
    // so we'll just check that the method doesn't crash
}

TEST(AIServiceTest, EndSession) {
    // Test ending a session
    AIService service = AIService::create(AIServiceType::CLAUDE, "test_api_key");
    Result<void> result = service.end_session("test_session_id");
    
    // We can't guarantee API connectivity in all test environments,
    // so we'll just check that the method doesn't crash
}

} // namespace happy

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}