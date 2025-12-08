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

using namespace boost::asio;
using namespace boost::asio::ip;

//Try for connections
io_context io; 
tcp::endpoint endpoint = { tcp::v4(), 4844 }; // port are finite but the chat server can have infinite users
tcp::acceptor acceptor = { io, endpoint };
std::list<tcp::socket> tcpSockets;


void writeOnSocket(tcp::socket& s, yield_context yield) {

    std::string str = "Connection Established with Server! \n";
    s.async_write_some(buffer(str), yield);
    s.shutdown(tcp::socket::shutdown_send);
}


void listenForConnections(yield_context yield) {

    for (int x = 0; x < 100; x++) {
        tcpSockets.emplace_back(io);
        acceptor.async_accept(tcpSockets.back(), yield);
        spawn(io, [](yield_context yield) {writeOnSocket(tcpSockets.back(), yield); });
    }


}


int main()
{
    quill::Backend::start();
    auto* logger2 = quill::simple_logger("ChatLogs.log");
    quill::info(logger2, "Chat Server has started");


    // read all the session in a queue
    // assuming only 2 session as a start
    User a("1234", "Alice"), b("2134", "Bob");
    std::unordered_map<std::string,Session> sessions = {a, b};    

    spawn(io, listenForConnections);


    io.run();

    // Now WHat ? Chat time ; >

    // I need 1 Big buffer storing my messages [- - - - -- - - - - - -- - -- - - - - -]
    // but wait, we need two way, communication !
    // maybe a SPSC queue will do the job
    // Each connection should have a dedicated producer queue
    // let us start by first reading the data into a raw buffer


}

