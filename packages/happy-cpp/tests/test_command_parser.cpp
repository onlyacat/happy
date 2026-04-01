#include "command_parser.h"
#include <gtest/gtest.h>

namespace happy {

TEST(CommandParserTest, ParseClaudeCommand) {
    const char* argv[] = {"happy", "claude", "--no-sandbox"};
    int argc = 3;
    
    CommandOptions options = CommandParser::parse(argc, const_cast<char**>(argv));
    
    EXPECT_EQ(options.command_type, CommandType::CLAUDE);
    EXPECT_TRUE(options.no_sandbox);
    EXPECT_EQ(options.args.size(), 0);
}

TEST(CommandParserTest, ParseCodexCommand) {
    const char* argv[] = {"happy", "codex", "--chrome"};
    int argc = 3;
    
    CommandOptions options = CommandParser::parse(argc, const_cast<char**>(argv));
    
    EXPECT_EQ(options.command_type, CommandType::CODEX);
    EXPECT_TRUE(options.chrome_mode);
    EXPECT_EQ(options.args.size(), 0);
}

TEST(CommandParserTest, ParseGeminiCommand) {
    const char* argv[] = {"happy", "gemini"};
    int argc = 2;
    
    CommandOptions options = CommandParser::parse(argc, const_cast<char**>(argv));
    
    EXPECT_EQ(options.command_type, CommandType::GEMINI);
    EXPECT_EQ(options.args.size(), 0);
}

TEST(CommandParserTest, ParseDefaultCommand) {
    const char* argv[] = {"happy"};
    int argc = 1;
    
    CommandOptions options = CommandParser::parse(argc, const_cast<char**>(argv));
    
    EXPECT_EQ(options.command_type, CommandType::CLAUDE);
    EXPECT_EQ(options.args.size(), 0);
}

TEST(CommandParserTest, ParseWithStartingMode) {
    const char* argv[] = {"happy", "claude", "--happy-starting-mode", "remote"};
    int argc = 4;
    
    CommandOptions options = CommandParser::parse(argc, const_cast<char**>(argv));
    
    EXPECT_EQ(options.command_type, CommandType::CLAUDE);
    EXPECT_EQ(options.starting_mode.value(), SessionMode::REMOTE);
}

TEST(CommandParserTest, ParseWithClaudeEnv) {
    const char* argv[] = {"happy", "claude", "--claude-env", "ANTHROPIC_BASE_URL=http://127.0.0.1:3456"};
    int argc = 4;
    
    CommandOptions options = CommandParser::parse(argc, const_cast<char**>(argv));
    
    EXPECT_EQ(options.command_type, CommandType::CLAUDE);
    EXPECT_EQ(options.claude_env_vars["ANTHROPIC_BASE_URL"], "http://127.0.0.1:3456");
}

TEST(CommandParserTest, ParseWithYolo) {
    const char* argv[] = {"happy", "claude", "--yolo"};
    int argc = 3;
    
    CommandOptions options = CommandParser::parse(argc, const_cast<char**>(argv));
    
    EXPECT_EQ(options.command_type, CommandType::CLAUDE);
    EXPECT_EQ(options.args.size(), 1);
    EXPECT_EQ(options.args[0], "--dangerously-skip-permissions");
}

} // namespace happy

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}