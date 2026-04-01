#include "config.h"
#include <gtest/gtest.h>
#include <filesystem>

namespace happy {

TEST(ConfigManagerTest, GetDefaultConfigPath) {
    ConfigManager& config_manager = ConfigManager::get_instance();
    std::string config_path = config_manager.get_default_config_path();
    
    // Check if config path is not empty
    EXPECT_FALSE(config_path.empty());
    
    // Check if config path ends with .happy/config.json
    EXPECT_TRUE(config_path.find(".happy/config.json") != std::string::npos);
}

TEST(ConfigManagerTest, GetMachineId) {
    ConfigManager& config_manager = ConfigManager::get_instance();
    std::string machine_id = config_manager.get_machine_id();
    
    // Check if machine ID is not empty
    EXPECT_FALSE(machine_id.empty());
    
    // Check if machine ID has the correct format (UUID)
    EXPECT_EQ(machine_id.length(), 36);
}

TEST(ConfigManagerTest, LoadAndSaveConfig) {
    ConfigManager& config_manager = ConfigManager::get_instance();
    
    // Create a temporary config file
    std::string temp_config_path = "./temp_config.json";
    
    // Create a test config
    Config test_config;
    test_config.happy_token = "test_token";
    test_config.machine_id = "test_machine_id";
    test_config.chrome_mode = true;
    test_config.ai_service_tokens["claude"] = "claude_test_token";
    test_config.ai_service_tokens["codex"] = "codex_test_token";
    test_config.ai_service_tokens["gemini"] = "gemini_test_token";
    
    // Save the config
    Result<void> save_result = config_manager.save(test_config, temp_config_path);
    EXPECT_TRUE(save_result.is_ok());
    
    // Load the config
    Result<Config> load_result = config_manager.load(temp_config_path);
    EXPECT_TRUE(load_result.is_ok());
    
    // Check if loaded config matches the original
    Config loaded_config = load_result.value.value();
    EXPECT_EQ(loaded_config.happy_token, test_config.happy_token);
    EXPECT_EQ(loaded_config.machine_id, test_config.machine_id);
    EXPECT_EQ(loaded_config.chrome_mode, test_config.chrome_mode);
    EXPECT_EQ(loaded_config.ai_service_tokens["claude"], test_config.ai_service_tokens["claude"]);
    EXPECT_EQ(loaded_config.ai_service_tokens["codex"], test_config.ai_service_tokens["codex"]);
    EXPECT_EQ(loaded_config.ai_service_tokens["gemini"], test_config.ai_service_tokens["gemini"]);
    
    // Clean up
    std::filesystem::remove(temp_config_path);
}

} // namespace happy

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}