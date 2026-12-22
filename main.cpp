#include "System.h"
#include "Database.h"
#include "Password.h"
#include <iostream>

std::string readPassword();

int main()
{
    Database database;

    // Open the SQLite database
    if (!database.openDatabase("dignity_centre.db"))
    {
        return 1;
    }

   // Create the clients table
if (!database.createTable())
{
    return 1;
}

// Upgrade the database with membership fields
if (!database.migrateMembersTable())
{
    std::cerr << "Failed to upgrade member database."
              << std::endl;
    return 1;
}

    // Create the users table
    if (!database.createUsersTable())
    {
        return 1;
    }

       // Check if an administrator account exists
    bool administratorExists = false;

    if (!database.adminExists(administratorExists))
    {
        std::cerr << "Unable to check administrator account.\n";
        return 1;
    }

    // Set up the first administrator account
     if (!administratorExists)
      {
        std::string username, password, confirmPassword;

        std::cout << "\n===== ADMINISTRATOR SETUP =====\n";

        std::cout << "Enter administrator username: ";
        std::getline(std::cin, username);

        std::cout << "Enter administrator password: ";
        password = readPassword();

        std::cout << "Confirm password: ";
        confirmPassword = readPassword();

         if (username.empty())
      {
        std::cout << "Username cannot be empty.\n";
          return 1;
      }

         if (password.length() < 15)
      {
         std::cout << "Password must contain at least 15 characters.\n";
         return 1;
       }

        if (password != confirmPassword)
        {
           std::cout << "Passwords do not match.\n";
          return 1;
         }

        std::string passwordHash = hashPassword(password);

        if (passwordHash.empty())
        {
            std::cout << "Failed to secure administrator password.\n";
            return 1;
        }

        if (!database.registerAccount(username, passwordHash, "admin"))
        {
            std::cout << "Administrator creation failed.\n";
            return 1;
        }

        std::cout << "Administrator created successfully.\n";
       }

    std::cout << "Database connected successfully."
              << std::endl;

   System system(database);

system.menu();

return 0;
 }
