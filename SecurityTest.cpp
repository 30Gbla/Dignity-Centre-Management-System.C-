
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
        std::cout << "FAIL: Database could not open.\n";
        return 1;
    }

    if (!database.createTable() ||
        !database.createUsersTable())
    {
        std::cout << "FAIL: Database tables could not be created.\n";
        return 1;
    }

    System system(database);

    std::cout << "\n===== INDEPENDENT SECURITY TEST =====\n";

    std::cout << "\nTest 1: Unauthorised member registration\n";
    system.addPerson();

    std::cout << "\nTest 2: Unauthorised member search\n";
    system.searchPerson();

    std::cout << "\nTest 3: Unauthorised member display\n";
    system.displayAll();

    std::cout << "\nTest 4: Unauthorised member update\n";
    system.updatePerson();

    std::cout << "\nTest 5: Unauthorised member deactivation\n";
    system.deactivateMember();

    std::cout << "\nTest 6: Unauthorised member reactivation\n";
    system.reactivateMember();

    std::cout << "\nTest 7: Unauthorised user registration\n";
    system.registerUser();

    std::cout << "\nTest 8: Unauthorised password change\n";
    system.changePassword();

    std::cout << "\nTest 9: Unauthorised database loading\n";

    if (system.loadFromDatabase())
    {
        std::cout << "FAIL: Unauthorised database loading allowed.\n";
        return 1;
    }

    std::cout << "PASS: Unauthorised database loading blocked.\n";

    std::cout << "\n===== STAFF SECURITY TEST =====\n";

    std::string testHash =
        hashPassword("TestStaff2026!Secure");

    if (testHash.empty())
    {
        std::cout << "FAIL: Password hashing failed.\n";
        return 1;
    }

    if (!database.registerAccount(
            "teststaff", testHash, "staff"))
    {
        std::cout << "FAIL: Staff account creation failed.\n";
        return 1;
    }

    std::cout << "\nLog in using the temporary staff account.\n";
    std::cout << "Username: teststaff\n";
    std::cout << "Password: TestStaff2026!Secure\n";

    if (!system.loginUser())
    {
        std::cout << "FAIL: Staff login failed.\n";
        return 1;
    }

    std::cout << "\nTest 10: Staff attempting member update\n";
    system.updatePerson();

    std::cout << "\nTest 11: Staff attempting member deactivation\n";
    system.deactivateMember();

    std::cout << "\nTest 12: Staff attempting member reactivation\n";
    system.reactivateMember();

    std::cout << "\nTest 13: Staff attempting user registration\n";
    system.registerUser();

    system.logout();

    std::cout << "\n===== SECURITY TEST FINISHED =====\n";

    return 0;
}
