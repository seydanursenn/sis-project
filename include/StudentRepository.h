#ifndef STUDENT_REPOSITORY_H
#define STUDENT_REPOSITORY_H

#include "Database.h"
#include "Student.h"
#include <vector>
#include <string>
#include <optional>

class StudentRepository {
private:
    Database& database;

public:
    explicit StudentRepository(Database& db);

    void addStudent(const Student& student);

    std::vector<Student> listStudents();

    std::optional<Student> findStudent(const std::string& id);

    bool updateStudent(const Student& student);

    bool deleteStudent(const std::string& id);
};

#endif