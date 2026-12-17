#include "Database.h"

Database::Database(const std::string& connectionString)
    : connection(connectionString) {
}

bool Database::isConnected() const {
    return connection.is_open();
}

pqxx::connection& Database::getConnection() {
    return connection;
}