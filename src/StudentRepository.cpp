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