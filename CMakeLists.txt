# 0) Create code and CMake File
# 1) mkdir build
# 2) cd build
# 3) cmake .. #configure cmake
# 4) cmake --build .
# 5) ./Executable 

cmake_minimum_required(VERSION 3.16)

project(PacketValidatorProject VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD          17)
set(CMAKE_C_STANDARD            99)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

 option(COMPILE_EXECUTABLE "Whether to compile the executable" OFF )


add_subdirectory(src)
if(COMPILE_EXECUTABLE)
    add_subdirectory(app)
else()
    message("add test subdirectory")
    add_subdirectory(googletest)
    add_subdirectory(test)
endif()




