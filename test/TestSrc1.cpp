//#include "../src/packets.h"
#include "../src/header1.h"
#include "gtest/gtest.h"

class PacketValidatorTests: public ::testing::Test
{
    public:

    protected:

};

TEST_F(PacketValidatorTests, Check_Packet_isLessThan_four_CharactersLong)
{
    // EXPECT_EQ(ASCII::INCOMPLETE_PACKET, error);
}

TEST_F(PacketValidatorTests, Check_Packet_has_Data)
{
    // EXPECT_EQ(ASCII::ZERO_DATA, error);
}
TEST_F(PacketValidatorTests, Check_Packet_Type_isNot_anyUpperCaseLetter)
{
    // EXPECT_EQ(ASCII::INVALID_TYPE, error);
}

TEST_F(PacketValidatorTests, Check_Packet_SubType_isNot_anyUpperCaseLetter_Or_Number)
{
    // EXPECT_EQ(ASCII::INVALID_SUBTYPE, error);
}
