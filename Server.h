#pragma once
#include "User.h"
#include "Message.h"

using namespace boost::asio;
using namespace boost::asio::ip;

class ChatServer {

public:
    ChatServer(uint16_t port);
    ~ChatServer();

private:

    void listenForConnections();
    awaitable<int> handleConnection(tcp::socket& sock);
    awaitable<bool> sendHeartBeat(tcp::socket&, Message&);
    awaitable<bool> sendMessage(tcp::socket&, Message&);

    io_context io_;
    tcp::endpoint endpoint_; // port are finite but the chat server can have infinite users
    tcp::acceptor acceptor_;
    std::list<tcp::socket> tcpSockets_;
    uint32_t nconnections;
};