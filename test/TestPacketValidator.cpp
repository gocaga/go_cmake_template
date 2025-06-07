//#include "../src/packets.h"
#include "../src/packet-validator.h"
#include "gtest/gtest.h"

class PacketValidatorTests : ::testing::Test
{
    public:

    protected:
        ASCII::PacketValidator packet;

};

TEST(PacketValidator, Check_Packet_isLessThan_four_CharactersLong)
{
    char sample_packet[] = "12P";
    ASCII::errorType_e error; 
    
    ASCII::PacketValidator packet(sample_packet);
    
    error = packet.getError();

    EXPECT_EQ(ASCII::INCOMPLETE_PACKET, error);
}

TEST(PacketValidator, Check_Packet_has_Data)
{
    char sample_packet[] = "WSAA";
    ASCII::errorType_e error; 
    
    ASCII::PacketValidator packet(sample_packet);
    // error = packet.getError();

    error = packet.isValid();
    EXPECT_EQ(ASCII::ZERO_DATA, error);
}

TEST(PacketValidator, Check_Packet_Type_isNot_anyUpperCaseLetter)
{
    char sample_packet[] = "12PW";
    ASCII::errorType_e error; 
    
    ASCII::PacketValidator packet(sample_packet);

    error = packet.isValid();
    EXPECT_EQ(ASCII::INVALID_TYPE, error) << error;
}

TEST(PacketValidator, Check_Packet_SubType_isNot_anyUpperCaseLetter_Or_Number)
{
    char sample_packet[] = "WsAA";
    ASCII::errorType_e error; 
    
    ASCII::PacketValidator packet(sample_packet);

    error = packet.isValid();
    EXPECT_EQ(ASCII::INVALID_SUBTYPE, error) << error;
}