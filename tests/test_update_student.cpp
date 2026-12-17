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

        Student updatedStudent{
            "TEST003",
            "Ahmet",
            "Demir",
            "Electrical Engineering",
            "updated003@example.com"
        };

        if (!repository.updateStudent(updatedStudent)) {
            std::cerr << "Test 1 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 1 passed: Student updated."
                  << std::endl;

        auto student = repository.findStudent("TEST003");

        if (!student ||
            student->id != updatedStudent.id ||
            student->name != updatedStudent.name ||
            student->surname != updatedStudent.surname ||
            student->department != updatedStudent.department ||
            student->email != updatedStudent.email) {
            std::cerr << "Test 2 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 2 passed: Updated information verified."
                  << std::endl;

        Student missingStudent = updatedStudent;
        missingStudent.id = "TEST999";

        if (repository.updateStudent(missingStudent)) {
            std::cerr << "Test 3 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 3 passed: Non-existing student handled."
                  << std::endl;

        Student duplicateEmail = updatedStudent;
        duplicateEmail.name = "RollbackTest";
        duplicateEmail.email = "test002@example.com";

        bool rejected = false;

        try {
            repository.updateStudent(duplicateEmail);
        } catch (const pqxx::unique_violation&) {
            rejected = true;
        }

        auto afterRollback = repository.findStudent("TEST003");

        if (!rejected || !afterRollback ||
            afterRollback->name != updatedStudent.name ||
            afterRollback->surname != updatedStudent.surname ||
            afterRollback->department != updatedStudent.department ||
            afterRollback->email != updatedStudent.email) {
            std::cerr << "Test 4 failed!" << std::endl;
            return 1;
        }

        std::cout << "Test 4 passed: Transaction rolled back."
                  << std::endl;

        std::cout << "All update tests passed!" << std::endl;

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}