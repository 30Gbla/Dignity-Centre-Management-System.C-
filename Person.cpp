#include "Person.h"
#include <iomanip>
#include <sstream>
#include <cctype>

// Check whether a field is empty
static bool isEmpty(const string& value)
{
    return value.find_first_not_of(" \t\r\n") == string::npos;
}

// Validate the member's name
static bool validName(const string& name)
{
    bool hasLetter = false;

    if (isEmpty(name))
        return false;

    for (unsigned char c : name)
    {
        if (isalpha(c) || c >= 128)
        {
            hasLetter = true;
        }
        else if (c != ' ' && c != '-' && c != '\'')
        {
            return false;
        }
    }

    return hasLetter;
}

// Accept local and international phone numbers
static bool validPhone(const string& phone)
{
    if (isEmpty(phone))
        return true;

    string number;

    for (unsigned char c : phone)
    {
        if (isdigit(c) || c == '+')
        {
            number += c;
        }
        else if (c != ' ' && c != '-' &&
                 c != '(' && c != ')')
        {
            return false;
        }
    }

    if (number.empty())
        return false;

    if (number[0] == '+')
    {
        number.erase(0, 1);

        if (number.length() < 7 ||
            number.length() > 15)
        {
            return false;
        }
    }
    else if (number.length() != 8)
    {
        return false;
    }

    for (unsigned char c : number)
    {
        if (!isdigit(c))
            return false;
    }

    return true;
}

Person::Person() {}

Person::Person(string fn, string ln, string ph,
               string addr, string serv)
{
    firstName = fn;
    lastName = ln;
    phone = ph;
    address = addr;
    service = serv;
}

// Collect member registration information
bool Person::setData()
{
    do
    {
        cout << "Enter First Name: ";
        if (!getline(cin, firstName))
            return false;

        if (!validName(firstName))
            cout << "[ERROR] Enter a valid first name.\n";

    } while (!validName(firstName));

    do
    {
        cout << "Enter Last Name: ";
        if (!getline(cin, lastName))
            return false;

        if (!validName(lastName))
            cout << "[ERROR] Enter a valid last name.\n";

    } while (!validName(lastName));

    do
    {
        cout << "Enter Phone Number (optional): ";
        if (!getline(cin, phone))
            return false;

        if (!validPhone(phone))
        {
            cout << "[ERROR] Enter a valid local or "
                 << "international phone number.\n";
        }

    } while (!validPhone(phone));

    if (isEmpty(phone))
        phone.clear();

    cout << "Enter Address (optional): ";
    if (!getline(cin, address))
        return false;

    if (isEmpty(address))
        address.clear();

    do
    {
        cout << "Enter Service Required: ";
        if (!getline(cin, service))
            return false;

        if (isEmpty(service))
            cout << "[ERROR] Service cannot be empty.\n";

    } while (isEmpty(service));

    cout << "Enter Preferred Language (optional): ";
    if (!getline(cin, preferredLanguage))
        return false;

    if (isEmpty(preferredLanguage))
        preferredLanguage.clear();

    string input;

    while (true)
    {
        cout << "Enter Household Size "
             << "(press Enter if unknown): ";

        if (!getline(cin, input))
            return false;

        if (isEmpty(input))
        {
            householdSize = 0;
            break;
        }

        stringstream ss(input);
        int size;
        char extra;

        if ((ss >> size) &&
            !(ss >> extra) &&
            size >= 1)
        {
            householdSize = size;
            break;
        }

        cout << "[ERROR] Enter a positive whole number.\n";
    }

    return true;
}

// Display member information
void Person::displayData() const
{
    cout << "\n====================================\n";
    cout << "MEMBER INFORMATION\n";
    cout << "====================================\n";

    cout << "Member ID: " << id << endl;
    cout << "Name: " << firstName << " "
         << lastName << endl;

    cout << "Phone: "
         << (phone.empty() ? "Not provided" : phone)
         << endl;

    cout << "Address: "
         << (address.empty() ? "Not provided" : address)
         << endl;

    cout << "Service: " << service << endl;

    cout << "Registration Date: "
         << (registrationDate.empty()
             ? "Unknown" : registrationDate)
         << endl;

    cout << "Membership Status: "
         << membershipStatus << endl;

    cout << "Preferred Language: "
         << (preferredLanguage.empty()
             ? "Not provided" : preferredLanguage)
         << endl;

    cout << "Household Size: ";

    if (householdSize == 0)
        cout << "Unknown" << endl;
    else
        cout << householdSize << endl;

    cout << "====================================\n";
}

string Person::getFirstName() const
{
    return firstName;
}

string Person::getLastName() const
{
    return lastName;
}

string Person::getPhone() const
{
    return phone;
}

string Person::getAddress() const
{
    return address;
}

string Person::getService() const
{
    return service;
}

// Membership getters
string Person::getRegistrationDate() const
{
    return registrationDate;
}

string Person::getMembershipStatus() const
{
    return membershipStatus;
}

string Person::getPreferredLanguage() const
{
    return preferredLanguage;
}

int Person::getHouseholdSize() const
{
    return householdSize;
}

// Membership setters
void Person::setRegistrationDate(const string& value)
{
    registrationDate = value;
}

void Person::setMembershipStatus(const string& value)
{
    membershipStatus = value;
}

void Person::setPreferredLanguage(const string& value)
{
    preferredLanguage = value;
}

void Person::setHouseholdSize(int value)
{
    householdSize = value;
}