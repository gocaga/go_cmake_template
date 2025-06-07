#ifndef PACKET_VALIDATOR__H
#define PACKET_VALIDATOR__H

#include <array>
#include <cstdint>
#include <iostream>
#include <cstring>
#include <string>

constexpr std::uint8_t SOF_HEADER_OFFSET  = 2; 
constexpr std::uint16_t MAX_PACKET_LENGTH = 640;
constexpr std::uint16_t MIN_PACKET_LENGHT = 4;
constexpr std::uint16_t MAX_DATA_LENGTH   = (MAX_PACKET_LENGTH - SOF_HEADER_OFFSET);

constexpr std::uint16_t TYPE    = 0;
constexpr std::uint16_t SUB_TYPE = 1;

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
    virtual ~PacketValidator (){};
    virtual PacketValidator* setNext(PacketValidator* nextValidator) = 0;
    virtual errorType_e isValid(std::string) = 0;
};

class BaseValidator: public PacketValidator
{
protected:
    PacketValidator* next = nullptr;
public:
    virtual ~BaseValidator(){delete next;};
    PacketValidator* setNext(PacketValidator* nextValidator) override
    {
        next = nextValidator;
        return nextValidator;
    }

    virtual errorType_e isValid(std::string packet) override
    {
        if(this->next)
        {
            return this->next->isValid(packet);
        }

        return VALID_PACKET; //if we reach at the end of chain, that means that the packet is valid.
    }
};

//Concrete Handlers
class PacketTooShortValidator: public BaseValidator
{
public:
    PacketTooShortValidator() {};
    errorType_e isValid(std::string packet)
    {
        if(packet.size() < MIN_PACKET_LENGHT)
        {
            return INCOMPLETE_PACKET;            
        }

        return BaseValidator::isValid(packet);
    }
};
class PacketTypeValidator: public BaseValidator
{
public:
    PacketTypeValidator () {};
    errorType_e isValid(std::string packet)
    {
         // Check for invalid type in the packet header
        if ((!(packet[TYPE] >= 'A' && packet[TYPE] <= 'Z')))
        {
            return INVALID_TYPE;
        }

        return BaseValidator::isValid(packet);
    }
};

class PacketSubTypeValidator: public BaseValidator
{
public:
    PacketSubTypeValidator () {};
    errorType_e isValid(std::string packet)
    {
           // Check for invalid sub-typen in the packet header
        if (!((packet[SUB_TYPE] >= 'A' && packet[SUB_TYPE] <= 'Z') || (packet[SUB_TYPE] >= '0' && packet[SUB_TYPE] <= '9')))
        {
            return INVALID_SUBTYPE;
        }


        return BaseValidator::isValid(packet);
    }
};

class PacketZeroDataValidator: public BaseValidator
{
public:
    PacketZeroDataValidator () {};
    errorType_e isValid(std::string packet)
    {
        if(4 == packet.length())
        {
            return ZERO_DATA;
        } 

        return BaseValidator::isValid(packet);
    }
};

}  //ASCII Namespace

#endif // PACKET_VALIDATOR__H