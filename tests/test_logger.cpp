#include "Logger.h"
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

int main() {
    std::filesystem::path directory = "logger-test-output";
    std::filesystem::create_directories(directory);
    std::filesystem::current_path(directory);
    std::filesystem::remove("sis.log");

    Logger::info("Application started");
    Logger::warning("Invalid student input");
    Logger::error("Database operation failed");

    std::ifstream file("sis.log");

    if (!file) {
        std::cerr << "Log file was not created." << std::endl;
        return 1;
    }

    std::string info, warning, error;

    std::getline(file, info);
    std::getline(file, warning);
    std::getline(file, error);

    if (info.find("[INFO] Application started") == std::string::npos ||
        warning.find("[WARNING] Invalid student input") == std::string::npos ||
        error.find("[ERROR] Database operation failed") == std::string::npos) {
        std::cerr << "Log content verification failed." << std::endl;
        return 1;
    }

    std::cout << "[PASS] INFO, WARNING and ERROR logging." << std::endl;
    return 0;
}
