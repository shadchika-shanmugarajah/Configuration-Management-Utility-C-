#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include <string>
#include <unordered_map>
#include <stdexcept>
#include <fstream>
#include <sstream>

/**
 * Exception class for configuration-related errors
 */
class ConfigException : public std::runtime_error {
public:
    explicit ConfigException(const std::string& message) 
        : std::runtime_error(message) {}
};

/**
 * Configuration Management Utility
 * 
 * Reads, validates, and provides type-safe access to configuration values
 * from a text file containing key-value pairs.
 */
class ConfigManager {
public:
    /**
     * Constructor - loads configuration from file
     * @param configFilePath Path to the configuration file
     * @throws ConfigException if file cannot be opened
     */
    explicit ConfigManager(const std::string& configFilePath);

    /**
     * Destructor
     */
    ~ConfigManager() = default;

    // Prevent copying
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    // Allow moving
    ConfigManager(ConfigManager&&) noexcept = default;
    ConfigManager& operator=(ConfigManager&&) noexcept = default;

    /**
     * Get configuration value as string
     * @param key Configuration key
     * @return Configuration value as string
     * @throws ConfigException if key is not found
     */
    std::string getString(const std::string& key) const;

    /**
     * Get configuration value as integer
     * @param key Configuration key
     * @return Configuration value as integer
     * @throws ConfigException if key is not found or conversion fails
     */
    int getInt(const std::string& key) const;

    /**
     * Get configuration value as boolean
     * Accepts: "true", "1", "yes", "on" (case-insensitive) for true
     *          "false", "0", "no", "off" (case-insensitive) for false
     * @param key Configuration key
     * @return Configuration value as boolean
     * @throws ConfigException if key is not found or value is invalid
     */
    bool getBool(const std::string& key) const;

    /**
     * Check if a configuration key exists
     * @param key Configuration key
     * @return true if key exists, false otherwise
     */
    bool hasKey(const std::string& key) const;

    /**
     * Get configuration value as string with default value
     * @param key Configuration key
     * @param defaultValue Default value to return if key is not found
     * @return Configuration value or default value
     */
    std::string getString(const std::string& key, const std::string& defaultValue) const;

    /**
     * Get configuration value as integer with default value
     * @param key Configuration key
     * @param defaultValue Default value to return if key is not found
     * @return Configuration value or default value
     */
    int getInt(const std::string& key, int defaultValue) const;

    /**
     * Get configuration value as boolean with default value
     * @param key Configuration key
     * @param defaultValue Default value to return if key is not found
     * @return Configuration value or default value
     */
    bool getBool(const std::string& key, bool defaultValue) const;

    /**
     * Reload configuration from file
     * @throws ConfigException if file cannot be opened
     */
    void reload();

    /**
     * Get the number of configuration entries
     * @return Number of key-value pairs
     */
    size_t size() const;

private:
    std::string configFilePath_;
    std::unordered_map<std::string, std::string> configMap_;

    /**
     * Load configuration from file
     * @throws ConfigException if file cannot be opened
     */
    void loadConfig();

    /**
     * Parse a single line from configuration file
     * @param line Line to parse
     */
    void parseLine(const std::string& line);

    /**
     * Trim leading and trailing whitespace from string
     * @param str String to trim
     * @return Trimmed string
     */
    static std::string trim(const std::string& str);

    /**
     * Check if a line is a comment or blank
     * @param line Line to check
     * @return true if line should be ignored
     */
    static bool isIgnoredLine(const std::string& line);
};

#endif // CONFIG_MANAGER_H

