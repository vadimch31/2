#define _CRT_SECURE_NO_WARNINGS

#include "Logger.h"
#include <fstream>
#include <ctime>
#include <cstring>

void Logger::log(const std::string& operation, bool success) {
    log(operation, "", success);
}

void Logger::log(const std::string& operation, const std::string& details, bool success) {
    std::ofstream logFile("data/history.log", std::ios::app);
    if (!logFile.is_open()) {
        return;
    }
    
    time_t t = time(nullptr);
    struct tm tm_buf;
    
#ifdef _WIN32
    localtime_s(&tm_buf, &t);
#else
    localtime_r(&t, &tm_buf);
#endif
    
    char timeStr[20];
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", &tm_buf);
    
    logFile << timeStr << " | "
            << operation << " | "
            << (success ? "ÓÑÏÅÕ" : "ÎØÈÁÊÀ");
    
    if (!details.empty()) {
        logFile << " | " << details;
    }
    
    logFile << std::endl;
    logFile.close();
}