//#include "../src/packets.h"
#include "../src/packet-validator.h"
#include "gtest/gtest.h"

class PacketValidatorTests: public ::testing::Test
{
    public:

    protected:
        ASCII::PacketValidator* packetValidator = new ASCII::BaseValidator;

};

TEST_F(PacketValidatorTests, Check_Packet_isLessThan_four_CharactersLong)
{
    char sample_packet[] = "12P";
    ASCII::errorType_e error; 
    
    packetValidator->setNext(new ASCII::PacketTooShortValidator);
    error = packetValidator->isValid(sample_packet);
    EXPECT_EQ(ASCII::INCOMPLETE_PACKET, error);
}

TEST_F(PacketValidatorTests, Check_Packet_has_Data)
{
    char sample_packet[] = "WSAA";
    ASCII::errorType_e error; 
    
   packetValidator
        ->setNext(new ASCII::PacketTooShortValidator)
        ->setNext(new ASCII::PacketTypeValidator)
        ->setNext(new ASCII::PacketSubTypeValidator)
        ->setNext(new ASCII::PacketZeroDataValidator);
    
    error = packetValidator->isValid(sample_packet);
    EXPECT_EQ(ASCII::ZERO_DATA, error);
}
TEST_F(PacketValidatorTests, Check_Packet_Type_isNot_anyUpperCaseLetter)
{
    char sample_packet[] = "12PW";
    ASCII::errorType_e error; 
    
   packetValidator
        ->setNext(new ASCII::PacketTooShortValidator)
        ->setNext(new ASCII::PacketTypeValidator)
        ->setNext(new ASCII::PacketSubTypeValidator)
        ->setNext(new ASCII::PacketZeroDataValidator);
    
    error = packetValidator->isValid(sample_packet);
    EXPECT_EQ(ASCII::INVALID_TYPE, error);
}

TEST_F(PacketValidatorTests, Check_Packet_SubType_isNot_anyUpperCaseLetter_Or_Number)
{
    char sample_packet[] = "WsAA";
    ASCII::errorType_e error; 
    
   packetValidator
        ->setNext(new ASCII::PacketTooShortValidator)
        ->setNext(new ASCII::PacketTypeValidator)
        ->setNext(new ASCII::PacketSubTypeValidator)
        ->setNext(new ASCII::PacketZeroDataValidator);
    
    error = packetValidator->isValid(sample_packet);
    EXPECT_EQ(ASCII::INVALID_SUBTYPE, error);
}
