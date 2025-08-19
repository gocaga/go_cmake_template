add_executable(gTests src1.cpp)
target_link_libraries(gTests PUBLIC Library gtest_main )

add_test(
    NAME    gTests 
    COMMAND gTests  
)