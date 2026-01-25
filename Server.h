#pragma once
#include "User.h"


using namespace boost::asio;
using namespace boost::asio::ip;

class ChatServer {

public:
    ChatServer(uint16_t port);
    ~ChatServer();

private:

    void listenForConnections();
    int handleConnection(tcp::socket& sock, yield_context yield);
    void sendHeartBeat(tcp::socket& sock, yield_context yield);

    io_context io_;
    tcp::endpoint endpoint_; // port are finite but the chat server can have infinite users
    tcp::acceptor acceptor_;
    std::list<tcp::socket> tcpSockets_;
};