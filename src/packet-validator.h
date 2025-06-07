#ifndef PACKET_VALIDATOR__H
#define PACKET_VALIDATOR__H

#include <array>
#include <cstdint>
#include <iostream>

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
    std::uint8_t m_type;
    std::uint8_t m_subType;
    std::array<uint8_t, MAX_DATA_LENGTH > m_data;
    std::array<uint8_t, SOF_HEADER_OFFSET > m_wrapperCheckSum;
}packet_Type;

class Packet
{
public:
    uint16_t size;
    Packet(std::array<uint8_t, MAX_PACKET_LENGTH>& packet)
    {
        size = sizeof(packet);
        //Do we have invariants?

        //Check if packet is invalid
        
        //Check if packet is complete
        if(size < 4)
        {
            std::cout << "Incomplete Packet" << "\n";
        }

        m_packet->m_type    = (packet)[0];
        m_packet->m_subType = (packet)[1];

        if(4 == size)
        {
            std::cout<< "No Data" << "\n"; 
        }
        else
        {
            for (std::uint16_t i = SOF_HEADER_OFFSET; i < (size-SOF_HEADER_OFFSET); i++ )
            {
                for(std::uint16_t j = 0; j < (size - 4) ; j++)
                {
                
                  m_packet->m_data[j] = packet[i]; 
                }
            } 
        }
        m_packet->m_wrapperCheckSum[0] = packet[size];
        m_packet->m_wrapperCheckSum[1] = packet[(size - 1)];

    }

    ~Packet(){}
    errorType_e validate();

private:
    packet_Type* m_packet;
    errorType_e m_error;
};


}  //ASCII Namespace

#endif // PACKET_VALIDATOR__H