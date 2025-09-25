cmake_minimum_required(VERSION 3.16)

project(mcrypto)
set(CMAKE_CXX_STANDARD 20)

aux_source_directory(./ SRC)

add_library(mcrypto ${SRC})
target_link_libraries(mcrypto crypto)
