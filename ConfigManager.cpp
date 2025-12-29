#include "ConfigManager.h"
#include <algorithm>
#include <cctype>
#include <locale>

ConfigManager::ConfigManager(const std::string& configFilePath) 
    : configFilePath_(configFilePath) {
    loadConfig();
}

void ConfigManager::loadConfig() {
    std::ifstream file(configFilePath_);
    
    if (!file.is_open()) {
        throw ConfigException("Failed to open configuration file: " + configFilePath_);
    }

    configMap_.clear();
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        
        // Skip blank lines and comments
        if (isIgnoredLine(line)) {
            continue;
        }

        // Parse the line
        parseLine(line);
    }

    file.close();
}

void ConfigManager::parseLine(const std::string& line) {
    // Find the '=' separator
    size_t equalPos = line.find('=');
    
    if (equalPos == std::string::npos) {
        // No '=' found, skip this line (could be malformed)
        return;
    }

    // Extract key and value
    std::string key = line.substr(0, equalPos);
    std::string value = line.substr(equalPos + 1);

    // Trim whitespace
    key = trim(key);
    value = trim(value);

    // Skip if key is empty
    if (key.empty()) {
        return;
    }

    // Store in map (overwrites if key already exists)
    configMap_[key] = value;
}

std::string ConfigManager::trim(const std::string& str) {
    if (str.empty()) {
        return str;
    }

    size_t start = 0;
    size_t end = str.length() - 1;

    // Find first non-whitespace character
    while (start < str.length() && std::isspace(static_cast<unsigned char>(str[start]))) {
        start++;
    }

    // Find last non-whitespace character
    while (end > start && std::isspace(static_cast<unsigned char>(str[end]))) {
        end--;
    }

    if (start > end) {
        return "";
    }

    return str.substr(start, end - start + 1);
}

bool ConfigManager::isIgnoredLine(const std::string& line) {
    std::string trimmed = trim(line);
    return trimmed.empty() || trimmed[0] == '#';
}

std::string ConfigManager::getString(const std::string& key) const {
    auto it = configMap_.find(key);
    if (it == configMap_.end()) {
        throw ConfigException("Configuration key not found: " + key);
    }
    return it->second;
}

std::string ConfigManager::getString(const std::string& key, const std::string& defaultValue) const {
    auto it = configMap_.find(key);
    if (it == configMap_.end()) {
        return defaultValue;
    }
    return it->second;
}

int ConfigManager::getInt(const std::string& key) const {
    std::string value = getString(key);
    
    try {
        // Use std::stoi for conversion with proper error handling
        std::size_t pos = 0;
        int result = std::stoi(value, &pos);
        
        // Check if entire string was consumed (allowing for trailing whitespace)
        std::string remaining = value.substr(pos);
        remaining = trim(remaining);
        if (!remaining.empty()) {
            throw ConfigException("Invalid integer value for key '" + key + "': " + value);
        }
        
        return result;
    } catch (const ConfigException&) {
        throw;
    } catch (const std::invalid_argument&) {
        throw ConfigException("Invalid integer value for key '" + key + "': " + value);
    } catch (const std::out_of_range&) {
        throw ConfigException("Integer value out of range for key '" + key + "': " + value);
    } catch (...) {
        throw ConfigException("Failed to convert value to integer for key '" + key + "': " + value);
    }
}

int ConfigManager::getInt(const std::string& key, int defaultValue) const {
    if (!hasKey(key)) {
        return defaultValue;
    }
    
    try {
        return getInt(key);
    } catch (const ConfigException&) {
        return defaultValue;
    }
}

bool ConfigManager::getBool(const std::string& key) const {
    std::string value = getString(key);
    std::string lowerValue = value;
    
    // Convert to lowercase for case-insensitive comparison
    std::transform(lowerValue.begin(), lowerValue.end(), lowerValue.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    // Check for true values
    if (lowerValue == "true" || lowerValue == "1" || 
        lowerValue == "yes" || lowerValue == "on") {
        return true;
    }
    
    // Check for false values
    if (lowerValue == "false" || lowerValue == "0" || 
        lowerValue == "no" || lowerValue == "off") {
        return false;
    }
    
    throw ConfigException("Invalid boolean value for key '" + key + "': " + value + 
                         ". Valid values: true/false, 1/0, yes/no, on/off");
}

bool ConfigManager::getBool(const std::string& key, bool defaultValue) const {
    if (!hasKey(key)) {
        return defaultValue;
    }
    
    try {
        return getBool(key);
    } catch (const ConfigException&) {
        return defaultValue;
    }
}

bool ConfigManager::hasKey(const std::string& key) const {
    return configMap_.find(key) != configMap_.end();
}

void ConfigManager::reload() {
    loadConfig();
}

size_t ConfigManager::size() const {
    return configMap_.size();
}

