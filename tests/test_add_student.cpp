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

        Student student{
            "TEST001",
            "Test",
            "Student",
            "Computer Engineering",
            "test001@example.com"
        };

        repository.addStudent(student);

        auto saved = repository.findStudent(student.id);

        if (!saved ||
            saved->name != student.name ||
            saved->surname != student.surname ||
            saved->department != student.department ||
            saved->email != student.email) {
            std::cerr << "Saved student verification failed!" << std::endl;
            return 1;
        }

        bool rejected = false;

        try {
            repository.addStudent(student);
        } catch (const pqxx::unique_violation&) {
            rejected = true;
        }

        if (!rejected || repository.listStudents().size() != 3) {
            std::cerr << "Duplicate ID test failed!" << std::endl;
            return 1;
        }

        std::cout << "[PASS] Student insertion and duplicate ID rollback." << std::endl;

        std::cout << "Student added successfully!" << std::endl;
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}