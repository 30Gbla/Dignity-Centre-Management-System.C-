#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

class Person {
private:
    int id = 0;
    string firstName;
    string lastName;
    string phone;
    string address;
    string service;

public:
    Person();

    Person(string fn, string ln, string ph, string addr, string serv);

    int getId() const { return id; }
    void setId(int value) { id = value; }
    bool setData();
    void displayData() const;

    string getFirstName() const;
    string getLastName() const;
    string getPhone() const;
    string getAddress() const;
    string getService() const;
    string toFileString() const;
};

#endif
