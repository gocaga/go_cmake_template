#ifndef PACKET_VALIDATOR__H
#define PACKET_VALIDATOR__H

#include <array>
#include <cstdint>

class PacketValidator
{
public:
    PacketValidator()
    {

    }

private:
    std::array<uint8_t, 640> m_packet;

};



#endif // PACKET_VALIDATOR__H