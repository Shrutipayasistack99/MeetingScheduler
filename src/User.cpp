#include "User.h"
#include <iostream>

User::User(const std::string &i, const std::string &n, const std::string &e)
    : id(i), name(n), email(e) {}

void User::notify(const std::string &msg) const
{
    std::cout << "[Notify:" << name << "] " << msg << "";
}