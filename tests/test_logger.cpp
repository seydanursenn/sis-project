#include "Logger.h"
#include <iostream>

int main() {
    Logger::info("Application started");
    Logger::warning("Invalid student input");
    Logger::error("Database operation failed");

    std::cout << "Logging test completed." << std::endl;

    return 0;
}