# Configuration Management Utility

A robust, type-safe C++ utility for reading and managing application configuration values from text files. This utility provides a clean API for accessing configuration data with support for multiple data types and comprehensive error handling.

## Features

- **Type-Safe Access**: Retrieve configuration values as `std::string`, `int`, or `bool`
- **Flexible Format**: Supports key-value pairs with `key = value` syntax
- **Comment Support**: Ignores lines starting with `#` and blank lines
- **Whitespace Handling**: Automatically trims leading and trailing whitespace
- **Default Values**: Optional default values for all accessor methods
- **Error Handling**: Comprehensive exception handling for missing files, missing keys, and invalid conversions
- **RAII**: Safe resource management using modern C++ principles
- **Cross-Platform**: Uses only standard C++ libraries (STL), compatible with Linux and Windows
- **Modular Design**: Clean, object-oriented API suitable for integration into larger projects

## Requirements

- C++11 or later compiler (GCC, Clang, MSVC)
- Standard C++ library (STL)

## Building

### Linux/macOS

```bash
# Compile the source files
g++ -std=c++11 -Wall -Wextra -o test_config ConfigManager.cpp test_config.cpp

# Run the test program
./test_config
```

### Windows (MSVC)

```cmd
# Compile using MSVC
cl /EHsc /std:c++11 ConfigManager.cpp test_config.cpp /Fe:test_config.exe

# Run the test program
test_config.exe
```

### Windows (MinGW/GCC)

```cmd
# Compile using MinGW
g++ -std=c++11 -Wall -Wextra -o test_config.exe ConfigManager.cpp test_config.cpp

# Run the test program
test_config.exe
```

## Configuration File Format

The configuration file uses a simple key-value format:

```
# This is a comment line
# Blank lines are ignored

# Server Configuration
server_host = localhost
server_port = 8080
server_timeout = 30

# Database Configuration
db_host = 192.168.1.100
db_port = 5432
db_name = myapp_db
db_use_ssl = true

# Application Settings
app_name = My Application
app_debug_mode = false
app_max_connections = 100

# Feature Flags
feature_enabled = yes
feature_auto_save = on

# Numeric Settings
cache_size = 1024
retry_count = 3
```

### Format Rules

- **Key-Value Pairs**: Format is `key = value` (spaces around `=` are optional but recommended)
- **Comments**: Lines starting with `#` are ignored
- **Blank Lines**: Empty lines are ignored
- **Whitespace**: Leading and trailing whitespace is automatically trimmed from both keys and values
- **Case Sensitivity**: Keys are case-sensitive

### Boolean Values

Boolean values accept the following (case-insensitive):
- **True**: `true`, `1`, `yes`, `on`
- **False**: `false`, `0`, `no`, `off`

## Usage

### Basic Usage

```cpp
#include "ConfigManager.h"
#include <iostream>

int main() {
    try {
        // Load configuration from file
        ConfigManager config("config.txt");
        
        // Retrieve values as different types
        std::string host = config.getString("server_host");
        int port = config.getInt("server_port");
        bool debug = config.getBool("app_debug_mode");
        
        std::cout << "Host: " << host << std::endl;
        std::cout << "Port: " << port << std::endl;
        std::cout << "Debug: " << (debug ? "ON" : "OFF") << std::endl;
        
    } catch (const ConfigException& e) {
        std::cerr << "Configuration error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
```

### Using Default Values

```cpp
ConfigManager config("config.txt");

// Provide default values if key doesn't exist
std::string logLevel = config.getString("log_level", "INFO");
int threadCount = config.getInt("thread_count", 4);
bool verbose = config.getBool("verbose_logging", false);
```

### Checking Key Existence

```cpp
ConfigManager config("config.txt");

if (config.hasKey("optional_setting")) {
    // Use the setting
    int value = config.getInt("optional_setting");
} else {
    // Use default behavior
    std::cout << "Using default value" << std::endl;
}
```

### Reloading Configuration

```cpp
ConfigManager config("config.txt");

// ... use configuration ...

// Reload from file (useful if file was modified)
config.reload();
```

### Error Handling

```cpp
try {
    ConfigManager config("config.txt");
    
    // These will throw ConfigException if:
    // - File doesn't exist
    // - Key doesn't exist (without default)
    // - Type conversion fails
    
    std::string value = config.getString("missing_key");
    
} catch (const ConfigException& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    // Handle error appropriately
}
```

## API Reference

### ConfigManager Class

#### Constructor

```cpp
explicit ConfigManager(const std::string& configFilePath);
```

Loads configuration from the specified file. Throws `ConfigException` if the file cannot be opened.

#### String Accessors

```cpp
std::string getString(const std::string& key) const;
std::string getString(const std::string& key, const std::string& defaultValue) const;
```

Retrieves a configuration value as a string. The first version throws `ConfigException` if the key is not found. The second version returns the default value if the key is missing.

#### Integer Accessors

```cpp
int getInt(const std::string& key) const;
int getInt(const std::string& key, int defaultValue) const;
```

Retrieves a configuration value as an integer. Throws `ConfigException` if the key is not found or if the value cannot be converted to an integer. The second version returns the default value if the key is missing or conversion fails.

#### Boolean Accessors

```cpp
bool getBool(const std::string& key) const;
bool getBool(const std::string& key, bool defaultValue) const;
```

Retrieves a configuration value as a boolean. Accepts `true`, `1`, `yes`, `on` (case-insensitive) for true, and `false`, `0`, `no`, `off` for false. Throws `ConfigException` if the key is not found or if the value is invalid. The second version returns the default value if the key is missing or conversion fails.

#### Utility Methods

```cpp
bool hasKey(const std::string& key) const;
void reload();
size_t size() const;
```

- `hasKey()`: Returns `true` if the specified key exists in the configuration
- `reload()`: Reloads the configuration from the file
- `size()`: Returns the number of configuration entries

### ConfigException Class

Custom exception class derived from `std::runtime_error` for configuration-related errors.

```cpp
class ConfigException : public std::runtime_error {
public:
    explicit ConfigException(const std::string& message);
};
```

## Design Principles

- **RAII**: Automatic resource management through constructor/destructor
- **Type Safety**: Strong typing prevents common configuration errors
- **Exception Safety**: Uses exceptions for error reporting
- **No Global State**: All configuration is encapsulated within the `ConfigManager` object
- **Modularity**: Clean separation of concerns with private helper methods
- **Cross-Platform**: Uses only standard C++ libraries

## File Structure

```
.
├── ConfigManager.h          # Header file with class definition
├── ConfigManager.cpp        # Implementation file
├── test_config.cpp          # Unit test and demonstration program
├── config.txt               # Sample configuration file
└── README.md                # This file
```

## Testing

The included `test_config.cpp` file contains comprehensive unit tests that demonstrate:

- Basic functionality (string, int, bool retrieval)
- Default value handling
- Boolean value variations
- Error handling (missing files, missing keys, invalid conversions)
- Whitespace handling
- Comment and blank line handling
- Real-world usage examples

Run the test program to verify all functionality:

```bash
./test_config    # Linux/macOS
test_config.exe  # Windows
```

## Integration into Your Project

1. Copy `ConfigManager.h` and `ConfigManager.cpp` to your project
2. Include `ConfigManager.h` in your source files
3. Link `ConfigManager.cpp` when compiling your project
4. Create your configuration file(s) using the format described above
5. Instantiate `ConfigManager` objects as needed

## License

This utility is provided as-is for educational and project use. Feel free to modify and integrate into your projects.

## Example Output

When running the test program, you should see output similar to:

```
========================================
ConfigManager Unit Tests & Demonstration
========================================

=== Test 1: Basic Functionality ===
✓ String retrieval: server_host = localhost
✓ Integer retrieval: server_port = 8080
✓ Boolean retrieval: app_debug_mode = false
✓ Key existence check: hasKey works correctly
✓ Configuration size: 15 entries

=== Test 2: Default Values ===
✓ Default string value: default_value
✓ Default integer value: 9999
✓ Default boolean value: true

... (additional test output)

========================================
All tests passed successfully!
========================================
```

