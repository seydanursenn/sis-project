#include "Database.h"
#include "StudentRepository.h"
#include <iostream>
#include <exception>

int main() {
    try {
        Database db("");
        StudentRepository repository(db);

        std::vector<Student> students = repository.listStudents();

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