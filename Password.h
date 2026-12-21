#ifndef PASSWORD_H
#define PASSWORD_H

#include <string>

// Create a secure password hash
std::string hashPassword(const std::string& password);

// Check a password against the stored hash
bool verifyPassword(const std::string& password,
                    const std::string& storedHash);

#endif