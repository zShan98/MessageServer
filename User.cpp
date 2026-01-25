#pragma once
#include <iostream>
#include "User.h"

User::User(std::string phoneNum, std::string name, std::string desc) {
    this->phoneNum = phoneNum;
    this->name = name;
    this->desc = desc;
}

int User::totalUsers = 0;