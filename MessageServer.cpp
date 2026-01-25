#pragma once
#include <iostream>
#include <chrono>
#include "quill/Backend.h"
#include "quill/SimpleSetup.h"
#include "quill/LogMacros.h"
#include <quill/Logger.h>
#include "quill/LogFunctions.h"
#include "boost/asio.hpp"
#include "boost/asio/io_context.hpp"
#include "boost/asio/spawn.hpp"
#include "Session.h"
#include "User.h"
#include "unordered_map"
#include <boost/asio/ip/tcp.hpp>
#include "Server.h"
using namespace boost::asio;
using namespace boost::asio::ip;


int main()
{

    quill::Backend::start();
    auto* logger2 = quill::simple_logger("ChatLogs.log");
    quill::info(logger2, "Chat Server has started");


    // read all the session in a queue
    // assuming only 2 session as a start
    Session a({ "1234", "Alice" }), b({ "2134", "Bob" });

    std::unordered_map<std::string,Session> sessions;    

    sessions.emplace("1", a);
    sessions.emplace("2", b);

    io_context io;
    ChatServer chad(4844);

    io.run();
    

    // Now WHat ? Chat time ; >

    // I need 1 Big buffer storing my messages [- - - - -- - - - - - -- - -- - - - - -]
    // but wait, we need two way, communication !
    // maybe a SPSC queue will do the job
    // Each connection should have a dedicated producer queue
    // let us start by first reading the data into a raw buffer


}

