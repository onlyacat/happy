#ifndef HAPPY_CONFIG_H
#define HAPPY_CONFIG_H

#include "types.h"
#include <string>

namespace happy {

class ConfigManager {
public:
    /**
     * Get singleton instance
     * @return ConfigManager instance
     */
    static ConfigManager& get_instance();
    
    /**
     * Load configuration from file
     * @param path Path to config file
     * @return Result with Config or error
     */
    Result<Config> load(const std::string& path);
    
    /**
     * Save configuration to file
     * @param config Config to save
     * @param path Path to config file
     * @return Result with success or error
     */
    Result<void> save(const Config& config, const std::string& path);
    
    /**
     * Get default config file path
     * @return Default config file path
     */
    std::string get_default_config_path();
    
    /**
     * Get machine ID
     * @return Machine ID
     */
    std::string get_machine_id();
    
private:
    ConfigManager() = default;
    ~ConfigManager() = default;
    
    // Singleton pattern
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;
    
    /**
     * Generate machine ID
     * @return Generated machine ID
     */
    std::string generate_machine_id();
};

} // namespace happy

#endif // HAPPY_CONFIG_H