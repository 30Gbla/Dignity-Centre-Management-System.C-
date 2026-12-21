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
// Insert a new client into the database
bool Database::insertClient(Person& client)
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "INSERT INTO clients "
        "(firstName, lastName, phone, address, service) "
        "VALUES (?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Failed to prepare statement." << std::endl;
        return false;
    }

    bool success =
        sqlite3_bind_text(stmt, 1, client.getFirstName().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 2, client.getLastName().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 3, client.getPhone().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 4, client.getAddress().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 5, client.getService().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK;

    if (success)
    {
        success = sqlite3_step(stmt) == SQLITE_DONE;
    }

    if (success)
    {
        client.setId(static_cast<int>(sqlite3_last_insert_rowid(db)));
    }
    else
    {
        std::cerr << "Failed to insert client: "
                  << sqlite3_errmsg(db) << std::endl;
    }

    sqlite3_finalize(stmt);

    return success;
}
// Update an existing client in the database
bool Database::updateClient(const Person& client)
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "UPDATE clients SET "
        "firstName = ?, lastName = ?, phone = ?, "
        "address = ?, service = ? WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Failed to prepare update statement."
                  << std::endl;
        return false;
    }

    bool success =
        sqlite3_bind_text(stmt, 1, client.getFirstName().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 2, client.getLastName().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 3, client.getPhone().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 4, client.getAddress().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_text(stmt, 5, client.getService().c_str(),
                         -1, SQLITE_TRANSIENT) == SQLITE_OK &&
        sqlite3_bind_int(stmt, 6, client.getId()) == SQLITE_OK;

    if (success)
    {
        success = sqlite3_step(stmt) == SQLITE_DONE &&
                  sqlite3_changes(db) == 1;
    }

    sqlite3_finalize(stmt);

    return success;
}
// Delete a client from the database
bool Database::deleteClient(int id)
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "DELETE FROM clients WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Failed to prepare delete statement."
                  << std::endl;
        return false;
    }

    bool success =
        sqlite3_bind_int(stmt, 1, id) == SQLITE_OK;

    if (success)
    {
        success = sqlite3_step(stmt) == SQLITE_DONE &&
                  sqlite3_changes(db) == 1;
    }

    sqlite3_finalize(stmt);

    return success;
}
// Load all clients from the database
bool Database::loadClients(std::vector<Person>& clients)
{
    if (db == nullptr)
    {
        return false;
    }

    const char* sql =
        "SELECT id, firstName, lastName, phone, "
        "address, service FROM clients ORDER BY id;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Failed to load clients." << std::endl;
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

        loadedClients.push_back(client);
    }

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE)
    {
        std::cerr << "Error reading clients." << std::endl;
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
