cmake_minimum_required(VERSION 3.28)
project(tcp)

set(CMAKE_CXX_STANDARD 20)

aux_source_directory(./ SRC)
add_library(tcp STATIC ${SRC})