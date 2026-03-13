#include "Message.h"
#include "boost/asio.hpp"
#include "boost/asio/io_context.hpp"
#include <boost/asio/ip/tcp.hpp>
using namespace boost::asio;
using namespace boost::asio::ip;

void Message::prepareMessage(uint8_t type, uint32_t sender, uint32_t target, std::string& message) {

	this->header.type = type;
	this->header.sender = sender;
	this->header.target = target;
	this->body.assign(message.begin(), message.end());
}


void Message::prepareHeartbeatAck(uint32_t target,const std::string& message) {

	this->header.type = MessageType::HEARTBEAT;
	this->header.sender = target;
	this->header.target = target;
	this->body.assign(message.begin(), message.end());
}

MessageHeader Message::getHeader() {
	return header;
}

std::vector<char> Message::getBody() {
	return body;
}

