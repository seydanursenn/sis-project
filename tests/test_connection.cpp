#include "Database.h"
#include <iostream>
#include <exception>

int main() {
    try {
        Database db("");

        if (db.isConnected()) {
            std::cout << "Database connection successful!" << std::endl;
            return 0;
        }

        std::cerr << "Database connection failed!" << std::endl;
        return 1;

    } catch (const std::exception&) {
        std::cerr << "Database connection error!" << std::endl;
        return 1;
    }
}