#include "packet-validator.h"
#include "packets.h"

ASCII::errorType_e ASCII::Packet::validate()
{
    return VALID_PACKET;
}