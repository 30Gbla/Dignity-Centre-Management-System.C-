
#ifndef SYSTEM_H
#define SYSTEM_H

#include "Person.h"
#include "Database.h"
#include <vector>

class System
{
private:
    Database& database;
    vector<Person> records;

    int readId();

    string currentUsername;
    string currentRole;
    bool loggedIn = false;
    int failedLoginAttempts = 0;

public:
    System(Database& db) : database(db) {}

    void addPerson();
    void displayAll();
    void searchPerson();
    void updatePerson();
    void deletePerson();
    bool registerUser();
    bool loginUser();
    void changePassword();
    void logout();
    bool loadFromDatabase();
    void menu();
};

#endif
