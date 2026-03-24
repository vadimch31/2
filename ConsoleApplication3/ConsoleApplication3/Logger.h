#pragma once
#include <string>

class Logger {
public:
    static void log(const std::string& operation, bool success);
    static void log(const std::string& operation, const std::string& details, bool success);
};