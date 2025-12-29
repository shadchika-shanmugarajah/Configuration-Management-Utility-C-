@echo off
REM Build script for Windows (MSVC)
REM Usage: build.bat

echo Building ConfigManager test program...

REM Check if MSVC compiler is available
where cl >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo MSVC compiler not found. Trying MinGW/GCC...
    g++ -std=c++11 -Wall -Wextra -o test_config.exe ConfigManager.cpp test_config.cpp
    if %ERRORLEVEL% EQU 0 (
        echo Build successful!
        echo Run: test_config.exe
    ) else (
        echo Build failed. Please ensure GCC/MinGW is installed and in PATH.
    )
) else (
    cl /EHsc /std:c++11 /O2 ConfigManager.cpp test_config.cpp /Fe:test_config.exe
    if %ERRORLEVEL% EQU 0 (
        echo Build successful!
        echo Run: test_config.exe
    ) else (
        echo Build failed.
    )
)

