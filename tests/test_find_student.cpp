#include "Database.h"
#include "TestSetup.h"
#include "StudentRepository.h"
#include <iostream>
#include <exception>

int main() {
    try {
        Database db("");
        prepareTestData(db);
        StudentRepository repository(db);

        auto student = repository.findStudent("TEST002");

        if (!student ||
            student->id != "TEST002" ||
            student->name != "Ayse" ||
            student->surname != "Kaya" ||
            student->department != "Software Engineering" ||
            student->email != "test002@example.com") {
            std::cerr << "Test 1 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 1 passed: Existing student found."
                  << std::endl;

        if (repository.findStudent("TEST999").has_value()) {
            std::cerr << "Test 2 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 2 passed: Non-existing student not found."
                  << std::endl;

        if (repository.findStudent("' OR '1'='1").has_value()) {
            std::cerr << "Test 3 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 3 passed: SQL injection input handled safely."
                  << std::endl;

        std::cout << "All search tests passed!" << std::endl;

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}