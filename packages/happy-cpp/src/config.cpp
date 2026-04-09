#include "config.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include <random>
#include <sstream>
#include <iomanip>

namespace happy {

namespace fs = std::filesystem;
using json = nlohmann::json;

ConfigManager& ConfigManager::get_instance() {
    static ConfigManager instance;
    return instance;
}

Result<Config> ConfigManager::load(const std::string& path) {
    Config config;
    
    try {
        // Check if config file exists
        if (!fs::exists(path)) {
            return Result<Config>{std::nullopt, Error{"Config file not found"}};
        }
        
        // Read config file
        std::ifstream file(path);
        if (!file.is_open()) {
            return Result<Config>{std::nullopt, Error{"Failed to open config file"}};
        }
        
        // Parse JSON
        json j;
        file >> j;
        
        // Extract values
        if (j.contains("happy_token")) {
            config.happy_token = j["happy_token"];
        }
        
        if (j.contains("machine_id")) {
            config.machine_id = j["machine_id"];
        } else {
            config.machine_id = generate_machine_id();
        }
        
        if (j.contains("chrome_mode")) {
            config.chrome_mode = j["chrome_mode"];
        }
        
        if (j.contains("ai_service_tokens")) {
            for (auto& [key, value] : j["ai_service_tokens"].items()) {
                config.ai_service_tokens[key] = value;
            }
        }
        
        return Result<Config>{config, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<Config>{std::nullopt, Error{std::string("Error loading config: ") + e.what()}};
    }
}

Result<void> ConfigManager::save(const Config& config, const std::string& path) {
    try {
        // Create directory if it doesn't exist
        fs::create_directories(fs::path(path).parent_path());
        
        // Create JSON object
        json j;
        j["happy_token"] = config.happy_token;
        j["machine_id"] = config.machine_id;
        j["chrome_mode"] = config.chrome_mode;
        j["ai_service_tokens"] = config.ai_service_tokens;
        
        // Write to file
        std::ofstream file(path);
        if (!file.is_open()) {
            return Result<void>{std::nullopt, Error{"Failed to open config file for writing"}};
        }
        
        file << std::setw(4) << j << std::endl;
        
        return Result<void>{std::nullopt, std::nullopt};
        
    } catch (const std::exception& e) {
        return Result<void>{std::nullopt, Error{std::string("Error saving config: ") + e.what()}};
    }
}

std::string ConfigManager::get_default_config_path() {
    // Get home directory
    std::string home_dir;
    #ifdef _WIN32
        home_dir = getenv("USERPROFILE");
    #else
        home_dir = getenv("HOME");
    #endif
    
    // Create config directory path
    fs::path config_path = fs::path(home_dir) / ".happy" / "config.json";
    return config_path.string();
}

std::string ConfigManager::get_machine_id() {
    // Load config to get machine ID
    std::string config_path = get_default_config_path();
    Result<Config> config_result = load(config_path);
    
    if (config_result.is_ok() && !config_result.value->machine_id.empty()) {
        return config_result.value->machine_id;
    }
    
    // Generate new machine ID if not found
    std::string machine_id = generate_machine_id();
    
    // Save machine ID to config
    Config config;
    if (config_result.is_ok()) {
        config = *config_result.value;
    }
    config.machine_id = machine_id;
    save(config, config_path);
    
    return machine_id;
}

std::string ConfigManager::generate_machine_id() {
    // Generate random machine ID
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

} // namespace happy