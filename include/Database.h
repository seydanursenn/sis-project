#ifndef DATABASE_H
#define DATABASE_H

#include <pqxx/pqxx>
#include <string>

class Database {
private:
    pqxx::connection connection;

public:
    explicit Database(const std::string& connectionString);

    bool isConnected() const;

    pqxx::connection& getConnection();
};

#endif