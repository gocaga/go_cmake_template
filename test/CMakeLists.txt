add_executable(Executable TestPacketValidator.cpp)
target_link_libraries(Executable PUBLIC gtest_main Library)

add_test(
    NAME    PacketValidatorProject
    COMMAND PacketValidatorProject
)