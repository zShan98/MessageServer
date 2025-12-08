#pragma once
#include <iostream>
#include <chrono>
#include "Session.h"

class Message {

    Session	sender;
    Session	reciever;
    std::string	message;
    std::chrono::system_clock::time_point sendingTime;
    std::chrono::system_clock::time_point recievingTime;

};
