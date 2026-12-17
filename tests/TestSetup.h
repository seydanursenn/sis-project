#ifndef TEST_SETUP_H
#define TEST_SETUP_H

#include "Database.h"
#include <stdexcept>

inline void prepareTestData(Database& db) {
    pqxx::work transaction(db.getConnection());

    if (transaction.exec("SELECT current_database()")[0][0]
            .as<std::string>() != "sis_test_db") {
        throw std::runtime_error("Tests require sis_test_db.");
    }

    transaction.exec("DELETE FROM students");

    transaction.exec(
        "INSERT INTO students VALUES "
        "('TEST002', 'Ayse', 'Kaya', "
        "'Software Engineering', 'test002@example.com'), "
        "('TEST003', 'Ali', 'Yilmaz', "
        "'Computer Engineering', 'test003@example.com')"
    );

    transaction.commit();
}

#endif
