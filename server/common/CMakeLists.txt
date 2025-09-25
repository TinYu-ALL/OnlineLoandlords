cmake_minimum_required(VERSION 3.28)
project(common)

set(CMAKE_CXX_STANDARD 20)

#搜索源文件保存到SRC里面
aux_source_directory(./ SRC)
#静态库
add_library(common STATIC ${SRC})

target_link_libraries(common jsoncpp)

