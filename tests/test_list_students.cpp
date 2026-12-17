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

        std::vector<Student> students = repository.listStudents();

        if (students.size() != 2 ||
            students[0].id != "TEST002" ||
            students[1].id != "TEST003") {
            std::cerr << "Student listing test failed!" << std::endl;
            return 1;
        }

        repository.deleteStudent("TEST002");
        repository.deleteStudent("TEST003");

        if (!repository.listStudents().empty()) {
            std::cerr << "Empty list test failed!" << std::endl;
            return 1;
        }

        std::cout << "[PASS] Sorted listing and empty list." << std::endl;

        std::cout << "Total students: " << students.size() << std::endl;

        for (const auto& student : students) {
            std::cout << student.id << " | "
                      << student.name << " | "
                      << student.surname << " | "
                      << student.department << " | "
                      << student.email << std::endl;
        }

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}