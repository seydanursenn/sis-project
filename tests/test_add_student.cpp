#include "Database.h"
#include "StudentRepository.h"
#include <iostream>
#include <exception>

int main() {
    try {
        Database db("");
        StudentRepository repository(db);

        Student student{
            "TEST001",
            "Test",
            "Student",
            "Computer Engineering",
            "test001@example.com"
        };

        repository.addStudent(student);

        std::cout << "Student added successfully!" << std::endl;
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}