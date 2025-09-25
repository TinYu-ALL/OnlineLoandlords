cmake_minimum_required(VERSION 3.28)
project(database)

set(CMAKE_CXX_STANDARD 20)

aux_source_directory(./ SRC)
add_library(database STATIC ${SRC})
target_link_libraries(database mysqlclient)