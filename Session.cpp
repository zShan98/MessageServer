#pragma once
#include "Session.h"

Session::Session() {
    isConnected = false;
}

Session::Session(User user) {
    isConnected = false;
    this->user = user;
}
