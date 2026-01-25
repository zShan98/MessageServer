#pragma once
#include "User.h"

class Session {
    User user;
    bool isConnected;

public:

    Session();
    Session(User user);
};