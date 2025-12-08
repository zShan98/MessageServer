#pragma once
#include "User.h"

class Session {
    User user;
    bool isConnected;

public:

    Session() {
        isConnected = false;
    }   

    Session(User user) {
        this->user = user;
    }


};