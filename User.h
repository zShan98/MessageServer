#pragma once
#include <iostream>

class User {
    std::string phoneNum; // primary key
    std::string name;
    std::string desc;
    static int totalUsers;

public:


    User(std::string phoneNum = "", std::string name = "", std::string desc = "") {
        this->phoneNum = phoneNum;
        this->name = name;
        this->desc = desc;
    }


};
    
int User::totalUsers = 0;