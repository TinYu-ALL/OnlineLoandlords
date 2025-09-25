cmake_minimum_required(VERSION 3.28)
project(thread)

set(CMAKE_CXX_STANDARD 20)

aux_source_directory(./ SRC)
add_library(thread STATIC ${SRC})