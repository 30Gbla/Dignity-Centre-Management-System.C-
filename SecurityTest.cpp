#include "System.h"
#include "Database.h"
#include "Password.h"
#include <iostream>

int main()
{
    Database database;

    // Use a separate temporary database for testing
    if (!database.openDatabase(":memory:"))
    {
        return 1;
    }

    if (!database.createTable() ||
        !database.createUsersTable())
    {
        return 1;
    }

    System system(database);

    std::cout << "\n===== INDEPENDENT SECURITY TEST =====\n";

    std::cout << "\nTest 1: Unauthorised client registration\n";
    system.addPerson();

    std::cout << "\nTest 2: Unauthorised client search\n";
    system.searchPerson();

    std::cout << "\nTest 3: Unauthorised client display\n";
    system.displayAll();

    std::cout << "\nTest 4: Unauthorised client update\n";
    system.updatePerson();

    std::cout << "\nTest 5: Unauthorised client deletion\n";
    system.deletePerson();

    std::cout << "\nTest 6: Unauthorised user registration\n";
    system.registerUser();

    std::cout << "\nTest 7: Unauthorised password change\n";
    system.changePassword();

    std::cout << "\nTest 11: Unauthorised database loading\n";

if (system.loadFromDatabase())
{
    std::cout << "FAIL: Unauthorised database loading allowed.\n";
    return 1;
}

std::cout << "PASS: Unauthorised database loading blocked.\n";
std::cout << "\n===== STAFF SECURITY TEST =====\n";

std::string testHash = hashPassword("TestStaff2026!Secure");

if (testHash.empty())
{
    return 1;
}

if (!database.registerAccount("teststaff", testHash, "staff"))
{
    return 1;
}

std::cout << "\nLog in using the temporary staff account.\n";

if (!system.loginUser())
{
    std::cout << "Staff login test failed.\n";
    return 1;
}

std::cout << "\nTest 8: Staff attempting client update\n";
system.updatePerson();

std::cout << "\nTest 9: Staff attempting client deletion\n";
system.deletePerson();

std::cout << "\nTest 10: Staff attempting user registration\n";
system.registerUser();

system.logout();

    std::cout << "\n===== SECURITY TEST FINISHED =====\n";

    return 0;
}