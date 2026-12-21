#include "Person.h"
#include <iomanip>
#include <sstream>
#include <cctype>

// Check whether a field is empty
static bool isEmpty(const string& value)
{
    return value.find_first_not_of(" \t\r\n") == string::npos;
}

// Check the client's name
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

// Check the client's Cyprus phone number
static bool validPhone(const string& phone)
{
    string number;

    for (unsigned char c : phone)
    {
        if (isdigit(c) || c == '+')
        {
            number += c;
        }
        else if (c != ' ' && c != '-')
        {
            return false;
        }
    }

    // Remove the Cyprus country code
    if (number.substr(0, 4) == "+357")
    {
        number = number.substr(4);
    }

    // Cyprus phone numbers must contain 8 digits
    if (number.length() != 8)
    {
        return false;
    }

    for (unsigned char c : number)
    {
        if (!isdigit(c))
        {
            return false;
        }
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

bool Person::setData()
{
    do
    {
        cout << "Enter First Name: ";
        if (!getline(cin, firstName)) return false;

        if (!validName(firstName))
            cout << "[ERROR] Enter a valid first name.\n";

    } while (!validName(firstName));

    do
    {
        cout << "Enter Last Name: ";
        if (!getline(cin, lastName)) return false;

        if (!validName(lastName))
            cout << "[ERROR] Enter a valid last name.\n";

    } while (!validName(lastName));

    do
    {
        cout << "Enter Phone Number: ";
        if (!getline(cin, phone)) return false;

       if (!validPhone(phone))
    cout << "[ERROR] Enter an 8-digit Cyprus phone "
         << "number, with or without +357.\n";

    } while (!validPhone(phone));

    do
    {
        cout << "Enter Address: ";
        if (!getline(cin, address)) return false;

        if (isEmpty(address))
            cout << "[ERROR] Address cannot be empty.\n";

    } while (isEmpty(address));

    do
    {
        cout << "Enter Service Provided: ";
        if (!getline(cin, service)) return false;

        if (isEmpty(service))
            cout << "[ERROR] Service cannot be empty.\n";

    } while (isEmpty(service));

    return true;
}

void Person::displayData() const
{
    cout << "\n==============================\n";
    cout << "Client ID: " << id << endl;
    cout << "Name: " << firstName << " " << lastName << endl;
    cout << "Phone: " << phone << endl;
    cout << "Address: " << address << endl;
    cout << "Service: " << service << endl;
    cout << "==============================\n";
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
