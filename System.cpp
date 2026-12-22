#include "System.h"
#include "Password.h"
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <functional>
#include <conio.h>
#include <thread>
#include <chrono>

static string lower(string value)
{
    for (char& c : value) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return value;
}
// Read password without displaying the actual characters
 string readPassword()
{
    string password;
    int ch;

    while ((ch = _getch()) != 13)
    {
        if (ch == 0 || ch == 224)
        {
            _getch();
            continue;
        }

        if (ch == 8)
        {
            if (!password.empty())
            {
                password.pop_back();
                cout << "\b \b";
            }
        }
        else if (ch >= 32 && ch <= 126)
        {
            password += static_cast<char>(ch);
            cout << "*";
        }
    }

    cout << "\n";
    return password;
}


void System::addPerson()
{
    // Only authorised users can register members
    if (!loggedIn ||
        (currentRole != "admin" && currentRole != "staff"))
    {
        cout << "\nAccess denied. Please log in first.\n";
        return;
    }

    cout << "\n===== MEMBER REGISTRATION =====\n\n";

    Person p;

    if (!p.setData())
        return;

    // Save the new member into the database
    if (!database.insertClient(p))
    {
        cout << "\nFailed to register member.\n";
        return;
    }

    cout << "\nMember registered successfully. ID: "
         << p.getId() << "\n";

    // Reload records to retrieve the registration date
    if (!loadFromDatabase())
    {
        records.clear();

        cout << "Member saved, but records could not "
             << "be refreshed.\n";
        return;
    }

    for (const auto& person : records)
    {
        if (person.getId() == p.getId())
        {
            person.displayData();
            break;
        }
    }
}

void System::displayAll()
{
    // Only authorised users can display client records
    if (!loggedIn ||
        (currentRole != "admin" && currentRole != "staff"))
    {
        cout << "\nAccess denied. Please log in first.\n";
        return;
    }

    if (!loadFromDatabase())
    {
        cout << "\nFailed to retrieve client records.\n";
        return;
    }


    if (records.empty())
    {
        cout << "\nNo records available.\n";
        return;
    }

    for (const auto& person : records)
    {
        person.displayData();
    }
}



void System::searchPerson()
{
    // Only authorised users can search client records
    if (!loggedIn ||
        (currentRole != "admin" && currentRole != "staff"))
    {
        cout << "\nAccess denied. Please log in first.\n";
        return;
    }

    if (!loadFromDatabase())
    {
        cout << "Failed to load client records.\n";
        return;
    }


    string keyword;
    bool found = false;

    // Remove extra spaces from the beginning and end
    auto trim = [](string value)
    {
        size_t first = value.find_first_not_of(" \t\r\n");

        if (first == string::npos)
            return string("");

        size_t last = value.find_last_not_of(" \t\r\n");

        return value.substr(first, last - first + 1);
    };

    cout << "Enter first name, last name, phone number, or ID: ";

    if (!getline(cin, keyword)) return;

    keyword = lower(trim(keyword));

    if (keyword.empty())
    {
        cout << "\nSearch cannot be empty.\n";
        return;
    }

    for (const auto& person : records)
    {
        if (lower(trim(person.getFirstName())) == keyword ||
            lower(trim(person.getLastName())) == keyword ||
            lower(trim(person.getFirstName()) + " " +
                  trim(person.getLastName())) == keyword ||
            trim(person.getPhone()) == keyword ||
            to_string(person.getId()) == keyword)
        {
            person.displayData();
            found = true;
        }
    }

    if (!found)
    {
        cout << "\nNo matching record found.\n";
    }
}


int System::readId()
{
    cout << "Enter client ID: ";
    string input;
    int id;
    char extra;

    if (!getline(cin, input)) return 0;

    istringstream parser(input);

    if (!(parser >> id) || id <= 0 || (parser >> extra))
    {
        cout << "Invalid client ID.\n";
        return 0;
    }

    return id;
}


void System::updatePerson()
{
    // Only administrators can update member records
    if (!loggedIn || currentRole != "admin")
    {
        cout << "\nAccess denied. Administrator permission required.\n";
        return;
    }

    if (!loadFromDatabase())
    {
        cout << "Failed to load member records.\n";
        return;
    }

    int id = readId();

    if (!id)
        return;

    for (auto& person : records)
    {
        if (person.getId() == id)
        {
            cout << "\n===== CURRENT MEMBER DETAILS =====\n";

            person.displayData();

            cout << "\n===== UPDATE MEMBER DETAILS =====\n";
            cout << "Enter replacement details for editable fields.\n";

            // Preserve existing membership information
            Person replacement = person;

            if (!replacement.setData())
                return;

            if (!database.updateClient(replacement))
            {
                cout << "Failed to update member in database.\n";
                return;
            }

            person = replacement;

            cout << "\nMember updated successfully.\n";

            person.displayData();

            return;
        }
    }

    cout << "Member ID not found.\n";
}

// Deactivate an existing member
void System::deactivateMember()
{
    changeMembershipStatus("Inactive");
}

// Reactivate an existing member
void System::reactivateMember()
{
    changeMembershipStatus("Active");
}

// Manage membership status
void System::changeMembershipStatus(const string& status)
{
    // Only administrators can change membership status
    if (!loggedIn || currentRole != "admin")
    {
        cout << "\nAccess denied. Administrator permission required.\n";
        return;
    }

    if (status != "Active" && status != "Inactive")
    {
        cout << "Invalid membership status.\n";
        return;
    }

    if (!loadFromDatabase())
    {
        cout << "Failed to load member records.\n";
        return;
    }

    int id = readId();

    if (!id)
        return;

    for (auto& person : records)
    {
        if (person.getId() == id)
        {
            person.displayData();

            if (person.getMembershipStatus() == status)
            {
                cout << "\nMember is already "
                     << status << ".\n";
                return;
            }

            string action;

            if (status == "Inactive")
                action = "Deactivate";
            else
                action = "Reactivate";

            cout << "\n" << action
                 << " this member? (y/n): ";

            string answer;

            if (!getline(cin, answer) ||
                lower(answer) != "y")
            {
                cout << "Operation cancelled.\n";
                return;
            }

            if (!database.updateMembershipStatus(id, status))
            {
                cout << "Failed to update membership status.\n";
                return;
            }

            person.setMembershipStatus(status);

            cout << "\nMembership status updated successfully.\n";
            cout << "New status: " << status << "\n";

            person.displayData();

            return;
        }
    }

    cout << "Member ID not found.\n";
}


bool System::loadFromDatabase()
{
    // Only authorised users can load client records
    if (!loggedIn ||
        (currentRole != "admin" && currentRole != "staff"))
    {
        cout << "\nAccess denied. Please log in first.\n";
        return false;
    }

    if (!database.loadClients(records))
    {
        cerr << "Failed to load client records.\n";
        return false;
    }

    cout << "Client records loaded successfully.\n";

    return true;
}

bool System::registerUser()
{
    // Only administrators can register new users
    if (!loggedIn || currentRole != "admin")
    {
        cout << "\nAccess denied. Administrator permission required.\n";
        return false;
    }

    string username, password, confirmPassword;
    string role = "staff";

    cout << "\n===== USER REGISTRATION =====\n";

    cout << "Enter username: ";
    if (!getline(cin, username)) return false;

    cout << "Enter password: ";
    password = readPassword();

    cout << "Confirm password: ";
    confirmPassword = readPassword();

    if (username.empty())
    {
        cout << "Username cannot be empty.\n";
        return false;
    }

    if (password.length() < 15)
    {
        cout << "Password must contain at least 15 characters.\n";
        return false;
    }

    if (password != confirmPassword)
    {
        cout << "Passwords do not match.\n";
        return false;
    }

    string passwordHash = hashPassword(password);

    if (passwordHash.empty())
    {
        cout << "Failed to secure password.\n";
        return false;
    }

    if (database.registerAccount(username, passwordHash, role))
    {
        cout << "\nRegistration successful.\n";
        return true;
    }

    cout << "\nRegistration failed. Username may already exist.\n";
    return false;
}

// Check user login details
bool System::loginUser()
{
    string username, password, role;

    cout << "\n===== USER LOGIN =====\n";

    cout << "Enter username: ";
    if (!getline(cin, username)) return false;

    cout << "Enter password: ";
    password = readPassword();

    if (database.verifyAccount(username, password, role))
    {
        currentUsername = username;
        currentRole = role;
        loggedIn = true;
        failedLoginAttempts = 0;

        cout << "\nLogin successful.\n";
        cout << "Welcome, " << currentUsername << "\n";
        cout << "Role: " << currentRole << "\n";

        return true;
    }

    failedLoginAttempts++;

    cout << "\nInvalid username or password.\n";

    if (failedLoginAttempts >= 5)
    {
        cout << "Too many failed login attempts.\n";
        cout << "Please wait 30 seconds before trying again.\n";
        cout << flush;

        std::this_thread::sleep_for(
            std::chrono::seconds(30));

        failedLoginAttempts = 0;

        cout << "\nYou can now try again.\n";
    }
    else
    {
        cout << "Attempts remaining: "
             << 5 - failedLoginAttempts << "\n";
    }

    return false;
}


// Allow the current user to change their password
void System::changePassword()
{
    if (!loggedIn || currentUsername.empty())
    {
        cout << "\nAccess denied. Please log in first.\n";
        return;
    }

    string currentPassword, newPassword, confirmPassword;
    string role;

    cout << "\n===== CHANGE PASSWORD =====\n";

    cout << "Enter current password: ";
    currentPassword = readPassword();

    if (!database.verifyAccount(currentUsername,
                                currentPassword, role) ||
        role != currentRole)
    {
        cout << "Current password is incorrect.\n";
        return;
    }

    cout << "Enter new password: ";
    newPassword = readPassword();

    cout << "Confirm new password: ";
    confirmPassword = readPassword();

    if (newPassword.length() < 15)
    {
        cout << "Password must contain at least 15 characters.\n";
        return;
    }

    if (newPassword != confirmPassword)
    {
        cout << "Passwords do not match.\n";
        return;
    }

    if (newPassword == currentPassword)
    {
        cout << "New password must be different from current password.\n";
        return;
    }

    string passwordHash = hashPassword(newPassword);

    if (passwordHash.empty())
    {
        cout << "Failed to secure password.\n";
        return;
    }

    if (database.updateAccountPassword(currentUsername,
                                       passwordHash))
    {
        cout << "\nPassword changed successfully.\n";
    }
    else
    {
        cout << "\nPassword change failed.\n";
    }
}

// Log out the current user
void System::logout()
{
    currentUsername.clear();
    currentRole.clear();
    loggedIn = false;

    // Clear cached client records
    records.clear();

    cout << "\nLogged out successfully.\n";
}
void System::menu()
{
    int choice;

    while (true)
    {
        cout << "\n========================================\n";
        cout << " DIGNITY CENTRE MANAGEMENT SYSTEM V2.0\n";
        cout << "========================================\n";

        if (!loggedIn)
        {
            cout << "1. Login\n";
            cout << "2. Exit\n";
        }
        else
        {
            cout << "Logged in as: " << currentUsername << "\n";
            cout << "Role: " << currentRole << "\n\n";

            cout << "1. Register Member\n";
            cout << "2. Search Member\n";
            cout << "3. Display All Members\n";

            if (currentRole == "admin")
            {
                cout << "4. Update Member\n";
                cout << "5. Deactivate Member\n";
            }

            cout << "6. Logout\n";
            cout << "7. Exit\n";

            if (currentRole == "admin")
            {
                cout << "8. Register User\n";
            }

            cout << "9. Change Password\n";

            if (currentRole == "admin")
            {
                cout << "10. Reactivate Member\n";
            }
        }

        cout << "\nChoose Option: ";

        string input;

        if (!getline(cin, input))
            return;

        istringstream parser(input);
        char extra;

        if (!(parser >> choice) || (parser >> extra))
        {
            cout << "Invalid option. Try again.\n";
            continue;
        }

        if (!loggedIn)
        {
            switch (choice)
            {
                case 1:
                    loginUser();
                    break;

                case 2:
                    cout << "\nExiting system...\n";
                    return;

                default:
                    cout << "\nInvalid option. Try again.\n";
            }
        }
        else
        {
            switch (choice)
            {
                case 1:
                    addPerson();
                    break;

                case 2:
                    searchPerson();
                    break;

                case 3:
                    displayAll();
                    break;

                case 4:
                    if (currentRole == "admin")
                        updatePerson();
                    else
                        cout << "\nAccess denied.\n";
                    break;

                case 5:
                    if (currentRole == "admin")
                        deactivateMember();
                    else
                        cout << "\nAccess denied.\n";
                    break;

                case 6:
                    logout();
                    break;

                case 7:
                    cout << "\nExiting system...\n";
                    return;

                case 8:
                    if (currentRole == "admin")
                        registerUser();
                    else
                        cout << "\nAccess denied.\n";
                    break;

                case 9:
                    changePassword();
                    break;

                case 10:
                    if (currentRole == "admin")
                        reactivateMember();
                    else
                        cout << "\nAccess denied.\n";
                    break;

                default:
                    cout << "\nInvalid option. Try again.\n";
            }
        }
    }
}
