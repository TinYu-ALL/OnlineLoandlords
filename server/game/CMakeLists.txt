cmake_minimum_required(VERSION 3.28)
project(game)

set(CMAKE_CXX_STANDARD 20)

aux_source_directory(./ SRC)
add_library(game STATIC ${SRC}
        Room.cpp
        Room.h
        RoomList.cpp
        RoomList.h)
target_link_libraries(game common hiredis redis++)