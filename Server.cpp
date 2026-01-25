#include <boost/asio/ip/tcp.hpp>
#include "boost/asio/io_context.hpp"
#include "boost/asio.hpp"
#include "boost/asio/spawn.hpp"
#include "Server.h"

ChatServer::ChatServer(uint16_t port): endpoint_(tcp::v4(), port), acceptor_{ io_, endpoint_ } {
    listenForConnections();
    
}

void ChatServer::listenForConnections() {
    std::cout << "listening for connections on port: " << endpoint_.port() << "\n";
    //while (true) {
        tcpSockets_.emplace_back(io_);
        acceptor_.async_accept(tcpSockets_.back());
        spawn(io_, [&](yield_context yield) {handleConnection(tcpSockets_.back(), yield); });
        io_.run();
    //}
}

int ChatServer::handleConnection(tcp::socket& sock, yield_context yield) {
   
    // TODO: now what are we going to do to with this open connection?
    // For a Chat-Server it will be in the listen mode
    return 0;
}


void ChatServer::sendHeartBeat(tcp::socket& sock, yield_context yield) {

    // TODO: We should also have a heartbeat mechanism to check if connection is alive or not [MAKE IT CONFIGURABLE]
    // should the client send the heartbeat? since we will be as server will be in listening mode
    // What about heartbeats b/w multiple Chat servers

}

ChatServer::~ChatServer() {
    std::cout << "Server is Shutting Down ...\n";
}