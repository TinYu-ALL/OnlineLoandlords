cmake_minimum_required(VERSION 3.16)
project(serialize)
set(CMAKE_CXX_STANDARD 20)

aux_source_directory(./ SRC)
add_library(serialize ${SRC})
