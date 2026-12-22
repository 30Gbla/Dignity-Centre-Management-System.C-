#include "Database.h"
#include <cassert>
#include <cstdio>
#include <iostream>
int main(int argc, char** argv) {
    assert(argc == 2);
    const char* file = argv[1];
    Database d;
    assert(d.openDatabase(file));
    assert(d.createTable());
    assert(d.migrateMembersTable());
    assert(d.migrateMembersTable());
    std::cout << "PASS: repeated schema migration\n";
    Person p("Demo", "Member", "", "", "Information");
    p.setPreferredLanguage("English");
    p.setHouseholdSize(4);
    assert(d.insertClient(p));
    int id=p.getId();
    assert(id>0);
    std::vector<Person> records;
    auto read=[&](){records.clear();assert(d.loadClients(records));assert(records.size()==1);assert(records[0].getId()==id);};
    read(); assert(records[0].getMembershipStatus()=="Active");
    assert(records[0].getPreferredLanguage()=="English" && records[0].getHouseholdSize()==4);
    auto date=records[0].getRegistrationDate(); assert(!date.empty());
    std::cout << "PASS: registration, generated ID, extra fields, default active status\n";
    assert(!d.updateMembershipStatus(id, "Invalid")); 
    assert(d.updateMembershipStatus(id,"Inactive"));
    d.closeDatabase(); assert(d.openDatabase(file)); read();
    assert(records[0].getMembershipStatus()=="Inactive");
    std::cout << "PASS: invalid status rejected; inactive persists after reopen\n";
    assert(d.updateMembershipStatus(id,"Active"));
    d.closeDatabase(); assert(d.openDatabase(file)); read();
    assert(records[0].getMembershipStatus()=="Active");
    assert(records[0].getRegistrationDate()==date);
    std::cout << "PASS: active persists after reopen with ID and registration date preserved\n";
}
