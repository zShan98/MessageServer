#pragma once
#include <iostream>
#include <chrono>

//  Message Format
//   ________________________________________________________________________________
//  | Message Type (1 byte) | Sender (4 bytes) | Target (4 bytes) | Timestamp 8bytes |
//   --------------------------------------------------------------------------------
//  |                       Message body                                             |
//  |                                                                                |
//  |                                                                                |
//   --------------------------------------------------------------------------------
// 
// Type:
//  normal message: 0010x0
//  heartbeat:      0020x0
//  connection id:  0030x0
//  End Connection: 0040x0  
//
//



enum MessageType: uint8_t {

    NORMALMSG = 0x0010,
    HEARTBEAT = 0x0020,
    SENDCONNID = 0x0030,
    CONNENDREQ = 0x0040,
    CONNENDRES = 0x0050
};

struct MessageHeader {
    uint8_t type;
    uint32_t sender;
    uint32_t target;
    uint64_t timestamp;
};


class Message {

public:

    void prepareMessage(uint8_t, uint32_t, uint32_t, std::string&);
    void prepareHeartbeatAck(uint32_t, const std::string& msg= "PONG");
    //awaitable<bool> sendMessage(tcp::socket& sock, io_context& io);
    MessageHeader getHeader();
    std::vector<char> getBody();
    bool seralizeMessage();
    bool deseralieMessage();

private:

    MessageHeader header;
    std::vector<char> body;
};
