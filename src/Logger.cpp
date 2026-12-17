#include "Logger.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <iomanip>

void Logger::info(const std::string& message) {
    log("INFO", message);
}

void Logger::warning(const std::string& message) {
    log("WARNING", message);
}

void Logger::error(const std::string& message) {
    log("ERROR", message);
}

void Logger::log(const std::string& level,
                 const std::string& message) {
    std::ofstream logFile("sis.log", std::ios::app);

    if (!logFile.is_open()) {
        std::cerr << "Unable to open log file." << std::endl;
        return;
    }

    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);

    if (localTime == nullptr) {
        std::cerr << "Unable to get current time." << std::endl;
        return;
    }

    logFile << "["
            << std::put_time(localTime, "%Y-%m-%d %H:%M:%S")
            << "] [" << level << "] "
            << message << std::endl;
}