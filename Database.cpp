#include "Database.h"
#include "Password.h"
#include <iostream>

Database::Database()
{
}

// Close the database when the object is destroyed
Database::~Database()
{
    closeDatabase();
}

// Open or create the database file
bool Database::openDatabase(const std::string& filename)
{
    closeDatabase();

    if (sqlite3_open(filename.c_str(), &db) != SQLITE_OK)
    {
        std::cerr << "Failed to open database: "
                  << sqlite3_errmsg(db) << std::endl;

        closeDatabase();
        return false;
    }

    std::cout << "Database opened successfully." << std::endl;
    return true;
}

// Create the clients table
bool Database::createTable()
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "CREATE TABLE IF NOT EXISTS clients ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "firstName TEXT NOT NULL,"
        "lastName TEXT NOT NULL,"
        "phone TEXT,"
        "address TEXT,"
        "service TEXT"
        ");";

    char* errorMessage = nullptr;

    if (sqlite3_exec(db, sql, nullptr, nullptr,
                     &errorMessage) != SQLITE_OK)
    {
        std::cerr << "Database error: "
                  << errorMessage << std::endl;

        sqlite3_free(errorMessage);
        return false;
    }

    std::cout << "Clients table created successfully."
              << std::endl;

    return true;
}

// Upgrade the existing clients table with membership fields
bool Database::migrateMembersTable()
{
    if (db == nullptr)
    {
        return false;
    }

    auto execute = [this](const char* sql) -> bool
    {
        char* errorMessage = nullptr;

        if (sqlite3_exec(db, sql, nullptr, nullptr,
                         &errorMessage) != SQLITE_OK)
        {
            std::cerr << "Migration error: "
                      << (errorMessage ? errorMessage : "Unknown error")
                      << std::endl;

            sqlite3_free(errorMessage);
            return false;
        }

        return true;
    };

    auto addColumn = [this, &execute](
        const std::string& columnName,
        const char* sql) -> bool
    {
        sqlite3_stmt* stmt = nullptr;

        if (sqlite3_prepare_v2(db,
                "PRAGMA table_info(clients);",
                -1, &stmt, nullptr) != SQLITE_OK)
        {
            return false;
        }

        bool exists = false;
        int result;

        while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
        {
            const unsigned char* name =
                sqlite3_column_text(stmt, 1);

            if (name && columnName ==
                reinterpret_cast<const char*>(name))
            {
                exists = true;
            }
        }

        sqlite3_finalize(stmt);

        if (result != SQLITE_DONE)
        {
            return false;
        }

        if (exists)
        {
            return true;
        }

        return execute(sql);
    };

    if (!execute("BEGIN IMMEDIATE TRANSACTION;"))
    {
        return false;
    }

    bool success =
        addColumn("registrationDate",
            "ALTER TABLE clients ADD COLUMN "
            "registrationDate TEXT;") &&

        addColumn("membershipStatus",
            "ALTER TABLE clients ADD COLUMN "
            "membershipStatus TEXT NOT NULL "
            "DEFAULT 'Active' "
            "CHECK(membershipStatus IN "
            "('Active', 'Inactive'));") &&

        addColumn("preferredLanguage",
            "ALTER TABLE clients ADD COLUMN "
            "preferredLanguage TEXT;") &&

        addColumn("householdSize",
            "ALTER TABLE clients ADD COLUMN "
            "householdSize INTEGER "
            "CHECK(householdSize >= 1);");

    if (!success || !execute("COMMIT;"))
    {
        execute("ROLLBACK;");
        return false;
    }

    std::cout << "Member database migration completed."
              << std::endl;

    return true;
}
// Create the users table
bool Database::createUsersTable()
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "username TEXT NOT NULL UNIQUE,"
        "passwordHash TEXT NOT NULL,"
        "role TEXT NOT NULL DEFAULT 'staff' "
        "CHECK(role IN ('admin', 'staff'))"
        ");";

    char* errorMessage = nullptr;

    if (sqlite3_exec(db, sql, nullptr, nullptr,
                     &errorMessage) != SQLITE_OK)
    {
        std::cerr << "Users table error: "
                  << errorMessage << std::endl;

        sqlite3_free(errorMessage);
        return false;
    }

    std::cout << "Users table created successfully."
              << std::endl;

    return true;
}

// Check if an administrator account exists
bool Database::adminExists(bool& exists)
{
    exists = false;

    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "SELECT id FROM users WHERE role = 'admin' LIMIT 1;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
                           &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Failed to check administrator account.\n";
        return false;
    }

    int result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result == SQLITE_ROW)
    {
        exists = true;
        return true;
    }

    if (result == SQLITE_DONE)
    {
        exists = false;
        return true;
    }

    std::cerr << "Error checking administrator account.\n";

    return false;
}

// Close the database connection
void Database::closeDatabase()
{
    if (db != nullptr)
    {
        sqlite3_close_v2(db);
        db = nullptr;
    }
}

// Register a new member in the database
bool Database::insertClient(Person& client)
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "INSERT INTO clients "
        "(firstName, lastName, phone, address, service, "
        "registrationDate, membershipStatus, "
        "preferredLanguage, householdSize) "
        "VALUES (?, ?, ?, ?, ?, date('now', 'localtime'), "
        "'Active', ?, ?);";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
                           &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Failed to prepare registration: "
                  << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    bool success =
        sqlite3_bind_text(stmt, 1,
            client.getFirstName().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 2,
            client.getLastName().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 3,
            client.getPhone().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 4,
            client.getAddress().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 5,
            client.getService().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 6,
            client.getPreferredLanguage().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK;

    if (success)
    {
        if (client.getHouseholdSize() == 0)
        {
            success =
                sqlite3_bind_null(stmt, 7) == SQLITE_OK;
        }
        else
        {
            success = sqlite3_bind_int(stmt, 7,
                client.getHouseholdSize()) == SQLITE_OK;
        }
    }

    if (success)
    {
        success = sqlite3_step(stmt) == SQLITE_DONE;
    }

    if (success)
    {
        client.setId(
            static_cast<int>(sqlite3_last_insert_rowid(db)));

        client.setMembershipStatus("Active");
    }
    else
    {
        std::cerr << "Failed to register member: "
                  << sqlite3_errmsg(db) << std::endl;
    }

    sqlite3_finalize(stmt);

    return success;
}

// Update an existing member in the database
bool Database::updateClient(const Person& client)
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "UPDATE clients SET "
        "firstName = ?, lastName = ?, phone = ?, "
        "address = ?, service = ?, "
        "preferredLanguage = ?, householdSize = ? "
        "WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
                           &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Failed to prepare member update: "
                  << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    bool success =
        sqlite3_bind_text(stmt, 1,
            client.getFirstName().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 2,
            client.getLastName().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 3,
            client.getPhone().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 4,
            client.getAddress().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 5,
            client.getService().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_text(stmt, 6,
            client.getPreferredLanguage().c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK;

    if (success)
    {
        if (client.getHouseholdSize() == 0)
        {
            success =
                sqlite3_bind_null(stmt, 7) == SQLITE_OK;
        }
        else
        {
            success = sqlite3_bind_int(stmt, 7,
                client.getHouseholdSize()) == SQLITE_OK;
        }
    }

    if (success)
    {
        success = sqlite3_bind_int(stmt, 8,
            client.getId()) == SQLITE_OK;
    }

    if (success)
    {
        success = sqlite3_step(stmt) == SQLITE_DONE &&
                  sqlite3_changes(db) == 1;
    }

    if (!success)
    {
        std::cerr << "Failed to update member."
                  << std::endl;
    }

    sqlite3_finalize(stmt);

    return success;
}

// Change membership status without deleting the record
bool Database::updateMembershipStatus(
    int id, const std::string& status)
{
    if (db == nullptr || id <= 0)
    {
        return false;
    }

    // Only valid membership statuses are accepted
    if (status != "Active" && status != "Inactive")
    {
        std::cerr << "Invalid membership status."
                  << std::endl;
        return false;
    }

    const char* sql =
        "UPDATE clients SET membershipStatus = ? "
        "WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
                           &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Failed to prepare status update."
                  << std::endl;
        return false;
    }

    bool success =
        sqlite3_bind_text(stmt, 1, status.c_str(),
            -1, SQLITE_TRANSIENT) == SQLITE_OK &&

        sqlite3_bind_int(stmt, 2, id) == SQLITE_OK;

    if (success)
    {
        success = sqlite3_step(stmt) == SQLITE_DONE &&
                  sqlite3_changes(db) == 1;
    }

    if (!success)
    {
        std::cerr << "Failed to update membership status."
                  << std::endl;
    }

    sqlite3_finalize(stmt);

    return success;
}

// Load all members from the database
bool Database::loadClients(std::vector<Person>& clients)
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "SELECT id, firstName, lastName, phone, "
        "address, service, registrationDate, "
        "membershipStatus, preferredLanguage, "
        "householdSize FROM clients ORDER BY id;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
                           &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Failed to load members: "
                  << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    std::vector<Person> loadedClients;

    // Read text safely from the database
    auto readText = [stmt](int column) -> std::string
    {
        const unsigned char* value =
            sqlite3_column_text(stmt, column);

        if (value == nullptr)
        {
            return "";
        }

        return reinterpret_cast<const char*>(value);
    };

    int result;

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        Person client(
            readText(1),
            readText(2),
            readText(3),
            readText(4),
            readText(5)
        );

        client.setId(sqlite3_column_int(stmt, 0));

        // Load additional membership information
        client.setRegistrationDate(readText(6));
        client.setMembershipStatus(readText(7));
        client.setPreferredLanguage(readText(8));

        if (sqlite3_column_type(stmt, 9) == SQLITE_NULL)
        {
            client.setHouseholdSize(0);
        }
        else
        {
            client.setHouseholdSize(
                sqlite3_column_int(stmt, 9));
        }

        loadedClients.push_back(client);
    }

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE)
    {
        std::cerr << "Error reading members."
                  << std::endl;
        return false;
    }

    clients.swap(loadedClients);

    return true;
}

// Register a new user account
bool Database::registerAccount(const std::string& username,
                               const std::string& passwordHash,
                               const std::string& role)
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "INSERT INTO users (username, passwordHash, role) "
        "VALUES (?, ?, ?);";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return false;
    }

    bool success =
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 2, passwordHash.c_str(), -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 3, role.c_str(), -1, SQLITE_TRANSIENT) == SQLITE_OK;

    if (success)
    {
        success = sqlite3_step(stmt) == SQLITE_DONE;
    }

    sqlite3_finalize(stmt);

    return success;
}


// Update an existing user's password
bool Database::updateAccountPassword(
    const std::string& username,
    const std::string& passwordHash)
{
    if (db == nullptr || username.empty() ||
        passwordHash.empty())
    {
        return false;
    }

    const char* sql =
        "UPDATE users SET passwordHash = ? "
        "WHERE username = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
                           &stmt, nullptr) != SQLITE_OK)
    {
        return false;
    }

    bool success =
        sqlite3_bind_text(stmt, 1, passwordHash.c_str(),
                          -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 2, username.c_str(),
                          -1, SQLITE_TRANSIENT) == SQLITE_OK;

    if (success)
    {
        success = sqlite3_step(stmt) == SQLITE_DONE &&
                  sqlite3_changes(db) == 1;
    }

    sqlite3_finalize(stmt);

    return success;
}


// Verify user login details
bool Database::verifyAccount(const std::string& username,
                             const std::string& password,
                             std::string& role)
{
    role.clear();

    if (db == nullptr || username.empty() || password.empty())
    {
        return false;
    }

    const char* sql =
        "SELECT passwordHash, role FROM users WHERE username = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
                           &stmt, nullptr) != SQLITE_OK)
    {
        return false;
    }

    if (sqlite3_bind_text(stmt, 1, username.c_str(),
                          -1, SQLITE_TRANSIENT) != SQLITE_OK)
    {
        sqlite3_finalize(stmt);
        return false;
    }

    std::string storedHash;
    std::string storedRole;

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        const unsigned char* hashValue =
            sqlite3_column_text(stmt, 0);

        const unsigned char* roleValue =
            sqlite3_column_text(stmt, 1);

        if (hashValue && roleValue)
        {
            storedHash =
                reinterpret_cast<const char*>(hashValue);

            storedRole =
                reinterpret_cast<const char*>(roleValue);
        }
    }

    sqlite3_finalize(stmt);

    if (storedHash.empty() ||
        (storedRole != "admin" && storedRole != "staff"))
    {
        return false;
    }

    // Verify the stored PBKDF2 password
    if (!verifyPassword(password, storedHash))
    {
        return false;
    }

    role = storedRole;

    return true;
}
