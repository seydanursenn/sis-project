#include "StudentRepository.h"

StudentRepository::StudentRepository(Database& db)
    : database(db) {
}

void StudentRepository::addStudent(const Student& student) {
    pqxx::work transaction(database.getConnection());

    transaction.exec_params(
        "INSERT INTO students (id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id,
        student.name,
        student.surname,
        student.department,
        student.email
    );

    transaction.commit();
}
std::vector<Student> StudentRepository::listStudents() {
    pqxx::work transaction(database.getConnection());

    pqxx::result result = transaction.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id"
    );

    std::vector<Student> students;

    for (const auto& row : result) {
        Student student{
            row["id"].as<std::string>(),
            row["name"].as<std::string>(),
            row["surname"].as<std::string>(),
            row["department"].as<std::string>(),
            row["email"].as<std::string>()
        };

        students.push_back(student);
    }

    transaction.commit();

    return students;
}