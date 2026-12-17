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

        if (!repository.deleteStudent("TEST003")) {
            std::cerr << "Test 1 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 1 passed: Student deleted."
                  << std::endl;

        if (repository.findStudent("TEST003").has_value()) {
            std::cerr << "Test 2 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 2 passed: Deleted student not found."
                  << std::endl;

        if (repository.deleteStudent("TEST999")) {
            std::cerr << "Test 3 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 3 passed: Non-existing student handled."
                  << std::endl;

        auto student = repository.findStudent("TEST002");

        if (!student ||
            student->id != "TEST002" ||
            student->name != "Ayse" ||
            student->surname != "Kaya" ||
            student->department != "Software Engineering" ||
            student->email != "test002@example.com") {
            std::cerr << "Test 4 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 4 passed: Other student unaffected."
                  << std::endl;

        std::cout << "All delete tests passed!" << std::endl;

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}