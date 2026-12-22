#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>
#include "sqlite3.h"
#include "Person.h"

class Database
{
private:
    sqlite3* db = nullptr;

public:
    Database();
    ~Database();

    bool openDatabase(const std::string& filename);
    bool createTable();
    bool migrateMembersTable();
    bool createUsersTable();
    bool adminExists(bool& exists);

    bool insertClient(Person& client);
    bool updateClient(const Person& client);
    bool deleteClient(int id);
    bool loadClients(std::vector<Person>& clients);

    // Membership status management
    bool updateMembershipStatus(
        int id, const std::string& status);

    bool registerAccount(const std::string& username,
                         const std::string& passwordHash,
                         const std::string& role);

    bool updateAccountPassword(
        const std::string& username,
        const std::string& passwordHash);

    bool verifyAccount(const std::string& username,
                       const std::string& password,
                       std::string& role);

    void closeDatabase();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;
};

#endif
