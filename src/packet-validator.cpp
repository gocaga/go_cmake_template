#include "packet-validator.h"
#include "packets.h"

using namespace ASCII;

// errorType_e PacketValidator::isValid()
// {

//     // Add legacy code to validate packet

//     // Check for invalid type in the packet header
//     if ((!(m_packet.type >= 'A' && m_packet.type <= 'Z')))
//     {
//         m_error = INVALID_TYPE;
//         return m_error; 
//     }

//     // Check for invalid sub-typen in the packet header
//     if (!((m_packet.subType >= 'A' && m_packet.subType <= 'Z') || (m_packet.subType >= '0' && m_packet.subType <= '9')))
//     {
//         m_error = INVALID_SUBTYPE;
//         return m_error;
//     }

//     if(4 == m_size)
//     {
//         m_error = ZERO_DATA;
//     }  
//     return m_error;
// }

// errorType_e PacketValidator::getError()
// {
//     return m_error;
// }