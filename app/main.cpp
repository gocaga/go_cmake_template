#include "../src/packet-validator.h"
#include "../src/packets.h"


int main()
{
    ASCII::PacketValidator* packetValidator = new ASCII::BaseValidator;

    packetValidator
        ->setNext(new ASCII::PacketTooShortValidator)
        ->setNext(new ASCII::PacketTypeValidator)
        ->setNext(new ASCII::PacketSubTypeValidator)
        ->setNext(new ASCII::PacketZeroDataValidator);

    std::cout << "Hello World" << "\n";
    return 0;
}