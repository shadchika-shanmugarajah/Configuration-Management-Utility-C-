#include "ConfigManager.h"
#include <iostream>
#include <cassert>

/**
 * Unit test style validation program for ConfigManager
 * Demonstrates all functionality including error handling
 */
void testBasicFunctionality() {
    std::cout << "\n=== Test 1: Basic Functionality ===" << std::endl;
    
    try {
        ConfigManager config("config.txt");
        
        // Test string retrieval
        std::string host = config.getString("server_host");
        assert(host == "localhost");
        std::cout << "✓ String retrieval: server_host = " << host << std::endl;
        
        // Test integer retrieval
        int port = config.getInt("server_port");
        assert(port == 8080);
        std::cout << "✓ Integer retrieval: server_port = " << port << std::endl;
        
        // Test boolean retrieval
        bool debug = config.getBool("app_debug_mode");
        assert(debug == false);
        std::cout << "✓ Boolean retrieval: app_debug_mode = " << (debug ? "true" : "false") << std::endl;
        
        // Test hasKey
        assert(config.hasKey("server_host") == true);
        assert(config.hasKey("nonexistent_key") == false);
        std::cout << "✓ Key existence check: hasKey works correctly" << std::endl;
        
        // Test size
        std::cout << "✓ Configuration size: " << config.size() << " entries" << std::endl;
        
    } catch (const ConfigException& e) {
        std::cerr << "✗ Test failed: " << e.what() << std::endl;
        assert(false);
    }
}

void testDefaultValues() {
    std::cout << "\n=== Test 2: Default Values ===" << std::endl;
    
    try {
        ConfigManager config("config.txt");
        
        // Test default string
        std::string value = config.getString("nonexistent_key", "default_value");
        assert(value == "default_value");
        std::cout << "✓ Default string value: " << value << std::endl;
        
        // Test default integer
        int valueInt = config.getInt("nonexistent_key", 9999);
        assert(valueInt == 9999);
        std::cout << "✓ Default integer value: " << valueInt << std::endl;
        
        // Test default boolean
        bool valueBool = config.getBool("nonexistent_key", true);
        assert(valueBool == true);
        std::cout << "✓ Default boolean value: " << (valueBool ? "true" : "false") << std::endl;
        
    } catch (const ConfigException& e) {
        std::cerr << "✗ Test failed: " << e.what() << std::endl;
        assert(false);
    }
}

void testBooleanVariations() {
    std::cout << "\n=== Test 3: Boolean Value Variations ===" << std::endl;
    
    try {
        ConfigManager config("config.txt");
        
        // Test various true values
        bool dbSsl = config.getBool("db_use_ssl");
        assert(dbSsl == true);
        std::cout << "✓ Boolean 'true': " << dbSsl << std::endl;
        
        bool featureEnabled = config.getBool("feature_enabled");
        assert(featureEnabled == true);
        std::cout << "✓ Boolean 'yes': " << featureEnabled << std::endl;
        
        bool autoSave = config.getBool("feature_auto_save");
        assert(autoSave == true);
        std::cout << "✓ Boolean 'on': " << autoSave << std::endl;
        
        bool debugMode = config.getBool("app_debug_mode");
        assert(debugMode == false);
        std::cout << "✓ Boolean 'false': " << debugMode << std::endl;
        
    } catch (const ConfigException& e) {
        std::cerr << "✗ Test failed: " << e.what() << std::endl;
        assert(false);
    }
}

void testErrorHandling() {
    std::cout << "\n=== Test 4: Error Handling ===" << std::endl;
    
    // Test missing file
    try {
        ConfigManager config("nonexistent_file.txt");
        std::cerr << "✗ Should have thrown exception for missing file" << std::endl;
        assert(false);
    } catch (const ConfigException& e) {
        std::cout << "✓ Missing file error handled: " << e.what() << std::endl;
    }
    
    // Test missing key
    try {
        ConfigManager config("config.txt");
        std::string value = config.getString("nonexistent_key");
        std::cerr << "✗ Should have thrown exception for missing key" << std::endl;
        assert(false);
    } catch (const ConfigException& e) {
        std::cout << "✓ Missing key error handled: " << e.what() << std::endl;
    }
    
    // Test invalid integer conversion
    try {
        ConfigManager config("config.txt");
        // Try to get an integer from a non-numeric value
        int value = config.getInt("server_host");
        std::cerr << "✗ Should have thrown exception for invalid integer" << std::endl;
        assert(false);
    } catch (const ConfigException& e) {
        std::cout << "✓ Invalid integer conversion error handled: " << e.what() << std::endl;
    }
}

void testWhitespaceHandling() {
    std::cout << "\n=== Test 5: Whitespace Handling ===" << std::endl;
    
    try {
        ConfigManager config("config.txt");
        
        // Test that values with spaces are preserved correctly
        std::string appName = config.getString("app_name");
        assert(appName == "My Application");
        std::cout << "✓ Whitespace preserved in value: '" << appName << "'" << std::endl;
        
    } catch (const ConfigException& e) {
        std::cerr << "✗ Test failed: " << e.what() << std::endl;
        assert(false);
    }
}

void testCommentAndBlankLineHandling() {
    std::cout << "\n=== Test 6: Comment and Blank Line Handling ===" << std::endl;
    
    try {
        ConfigManager config("config.txt");
        
        // Verify that commented keys are not loaded
        assert(config.hasKey("# Application Configuration File") == false);
        std::cout << "✓ Comments are ignored" << std::endl;
        
        // Verify actual keys are loaded
        assert(config.hasKey("server_host") == true);
        assert(config.hasKey("db_host") == true);
        std::cout << "✓ Valid keys are loaded correctly" << std::endl;
        
    } catch (const ConfigException& e) {
        std::cerr << "✗ Test failed: " << e.what() << std::endl;
        assert(false);
    }
}

void demonstrateUsage() {
    std::cout << "\n=== Demonstration: Real-World Usage ===" << std::endl;
    
    try {
        ConfigManager config("config.txt");
        
        std::cout << "\nApplication Configuration:" << std::endl;
        std::cout << "  Name: " << config.getString("app_name") << std::endl;
        std::cout << "  Debug Mode: " << (config.getBool("app_debug_mode") ? "ON" : "OFF") << std::endl;
        std::cout << "  Max Connections: " << config.getInt("app_max_connections") << std::endl;
        
        std::cout << "\nServer Configuration:" << std::endl;
        std::cout << "  Host: " << config.getString("server_host") << std::endl;
        std::cout << "  Port: " << config.getInt("server_port") << std::endl;
        std::cout << "  Timeout: " << config.getInt("server_timeout") << " seconds" << std::endl;
        
        std::cout << "\nDatabase Configuration:" << std::endl;
        std::cout << "  Host: " << config.getString("db_host") << std::endl;
        std::cout << "  Port: " << config.getInt("db_port") << std::endl;
        std::cout << "  Database: " << config.getString("db_name") << std::endl;
        std::cout << "  SSL Enabled: " << (config.getBool("db_use_ssl") ? "YES" : "NO") << std::endl;
        
        std::cout << "\nFeature Flags:" << std::endl;
        std::cout << "  Feature Enabled: " << (config.getBool("feature_enabled") ? "YES" : "NO") << std::endl;
        std::cout << "  Auto Save: " << (config.getBool("feature_auto_save") ? "ON" : "OFF") << std::endl;
        
        std::cout << "\nPerformance Settings:" << std::endl;
        std::cout << "  Cache Size: " << config.getInt("cache_size") << " MB" << std::endl;
        std::cout << "  Retry Count: " << config.getInt("retry_count") << std::endl;
        
        // Demonstrate default values
        std::cout << "\nOptional Settings (with defaults):" << std::endl;
        std::cout << "  Log Level: " << config.getString("log_level", "INFO") << std::endl;
        std::cout << "  Thread Count: " << config.getInt("thread_count", 4) << std::endl;
        std::cout << "  Verbose Logging: " << (config.getBool("verbose_logging", false) ? "ON" : "OFF") << std::endl;
        
    } catch (const ConfigException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "ConfigManager Unit Tests & Demonstration" << std::endl;
    std::cout << "========================================" << std::endl;
    
    testBasicFunctionality();
    testDefaultValues();
    testBooleanVariations();
    testErrorHandling();
    testWhitespaceHandling();
    testCommentAndBlankLineHandling();
    demonstrateUsage();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "All tests passed successfully!" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}

