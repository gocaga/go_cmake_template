#ifndef PACKET_VALIDATOR__H
#define PACKET_VALIDATOR__H

#include <array>
#include <cstdint>
#include <iostream>
#include <cstring>
#include <string>

constexpr std::uint8_t SOF_HEADER_OFFSET  = 2; 
constexpr std::uint16_t MAX_PACKET_LENGTH = 640;
constexpr std::uint16_t MAX_DATA_LENGTH   = (MAX_PACKET_LENGTH - SOF_HEADER_OFFSET);

namespace ASCII
{ 
typedef enum
{
    VALID_PACKET,
    INCOMPLETE_PACKET,
    INVALID_TYPE,
    INVALID_SUBTYPE,
    INCORRECT_WRAPPER_CHECKSUM,
    INCORRECT_DATA_PORTION_CHECKSUM,
    INCORRECT_LAST_DATA_PORTION_CHECKSUM,
    ZERO_DATA,
    PACKET_LARGER_THAN_16_CHUNKS
}errorType_e;
typedef struct
{
    std::uint8_t type;
    std::uint8_t subType;
    std::array<uint8_t, MAX_DATA_LENGTH > data;
    std::array<uint8_t, SOF_HEADER_OFFSET > wrapperCheckSum;
}packet_Type;

class PacketValidator
{
public:
    //uint16_t size;
    PacketValidator(const std::string &packet) : m_data(packet)
    {
        m_size = packet.size();
        //Do we have invariants?

        //Check if packet is invalid
        
        //Check if packet is complete
        if(m_size < 4)
        {
            m_error = INCOMPLETE_PACKET;
            std::cout << "Incomplete Packet" << "\n";
        }

        m_packet.type    = (packet)[0];
        m_packet.subType = (packet)[1];
        
        m_packet.wrapperCheckSum[0] = packet[(m_size - 1)];
        m_packet.wrapperCheckSum[1] = packet[m_size];
        
        if(m_size > 4)
        {
            // Decode the data section
            for (std::uint16_t i = SOF_HEADER_OFFSET; i < (m_size-SOF_HEADER_OFFSET); i++ )
            {
                for(std::uint16_t j = 0; j < (m_size - 4) ; j++)
                {
                
                  m_packet.data[j] = packet[i]; 
                }
            } 
        }
       

    }

    virtual ~PacketValidator (){}
    errorType_e isValid();
    errorType_e getError();

private:
    packet_Type m_packet;
    errorType_e m_error;
    std::uint16_t m_size;
    std::string m_data;
};


}  //ASCII Namespace

#endif // PACKET_VALIDATOR__H