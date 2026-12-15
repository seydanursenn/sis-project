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
std::optional<Student> StudentRepository::findStudent(const std::string& id) {
    pqxx::work transaction(database.getConnection());

    pqxx::result result = transaction.exec_params(
        "SELECT id, name, surname, department, email "
        "FROM students WHERE id = $1",
        id
    );

    if (result.empty()) {
        transaction.commit();
        return std::nullopt;
    }

    const auto& row = result[0];

    Student student{
        row["id"].as<std::string>(),
        row["name"].as<std::string>(),
        row["surname"].as<std::string>(),
        row["department"].as<std::string>(),
        row["email"].as<std::string>()
    };

    transaction.commit();

    return student;
}
bool StudentRepository::updateStudent(const Student& student) {
    pqxx::work transaction(database.getConnection());

    pqxx::result result = transaction.exec_params(
        "UPDATE students "
        "SET name = $1, surname = $2, department = $3, email = $4 "
        "WHERE id = $5",
        student.name,
        student.surname,
        student.department,
        student.email,
        student.id
    );

    bool updated = result.affected_rows() > 0;

    transaction.commit();

    return updated;
}
bool StudentRepository::deleteStudent(const std::string& id) {
    pqxx::work transaction(database.getConnection());

    pqxx::result result = transaction.exec_params(
        "DELETE FROM students WHERE id = $1",
        id
    );

    bool deleted = result.affected_rows() > 0;

    transaction.commit();

    return deleted;
}