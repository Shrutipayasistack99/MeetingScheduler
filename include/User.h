#pragma once
#include <string>
#include "Calendar.h"

struct User
{
    std::string id;
    std::string name;
    std::string email;
    Calendar calendar;
    User() = default;
    User(const std::string &i, const std::string &n, const std::string &e);
    void notify(const std::string &msg) const;
};