#include <boost/asio/ip/tcp.hpp>
#include "boost/asio/io_context.hpp"
#include "boost/asio.hpp"
#include "boost/asio/spawn.hpp"
#include "Server.h"
#include "Message.h"

ChatServer::ChatServer(uint16_t port): endpoint_(tcp::v4(), port), acceptor_{ io_, endpoint_ }, nconnections(0) {
    listenForConnections();
    
}

void ChatServer::listenForConnections() {
    std::cout << "listening for connections on port: " << acceptor_.local_endpoint().port() << "\n";
    while (true) {
        tcpSockets_.emplace_back(io_);
        acceptor_.accept(tcpSockets_.back());
        co_spawn(io_, handleConnection(tcpSockets_.back()), detached);
        io_.run();
    }
}

awaitable<int> ChatServer::handleConnection(tcp::socket& sock) {
   
    std::cout << "Connection id: " << nconnections++ << " Established \n";
    // send session id to the
    Message msg;
    std::string connID;
    connID.append(reinterpret_cast<const char*>(&nconnections), sizeof(nconnections));
    msg.prepareMessage(MessageType::SENDCONNID, 0, nconnections, connID); // Sender = 0 means Server here
    co_await sendMessage(sock, msg);
    co_return 0;
}


awaitable<bool> ChatServer::sendHeartBeat(tcp::socket& sock, Message& msg) {

    MessageHeader msgHeader= msg.getHeader();
    std::vector<char> msgBody = msg.getBody();
    std::vector<char> vec(sizeof(msgHeader) + msgBody.size());
    std::memcpy(vec.data(), &msgHeader, sizeof(msgHeader));
    std::memcpy(vec.data() + sizeof(msgHeader), msgBody.data(), msgBody.size());
    co_await sock.async_write_some(buffer(vec), use_awaitable);
    co_return true;
}

awaitable<bool> ChatServer::sendMessage(tcp::socket& sock, Message& msg) {

    MessageHeader msgHeader = msg.getHeader();
    std::vector<char> msgBody = msg.getBody();
    std::vector<char> vec(sizeof(msgHeader) + msgBody.size());
    std::memcpy(vec.data(), &msgHeader, sizeof(msgHeader));
    std::memcpy(vec.data() + sizeof(msgHeader), msgBody.data(), msgBody.size());
    co_await async_write(sock, buffer(vec.data(), vec.size()), use_awaitable);
    std::cout << "Sent Message: " << vec.data() << " Sizeof(MsgHeader): " << sizeof(MessageHeader) << " bytes Sizeof(MsgBody): " << msgBody.size() - sizeof(MessageHeader) << " bytes\n"; // only need to get the data, skip to it

    co_return true;
}


ChatServer::~ChatServer() {
    std::cout << "Server is Shutting Down ...\n";
}