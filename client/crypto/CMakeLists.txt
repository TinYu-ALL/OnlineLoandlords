cmake_minimum_required(VERSION 3.16)

project(crypto)

aux_source_directory(./ SRC)
file(GLOB HEAD ./*.h)
find_package(Qt5 REQUIRED COMPONENTS Core)
find_package(Qt5 REQUIRED COMPONENTS Core)

add_library(crypto ${SRC} ${HEAD})

target_link_libraries(crypto PRIVATE Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Multimedia
    "D:\\OpenSSL\\OpenSSL-Win64\\lib\\VC\\x64\\MD\\libcrypto.lib"
)
target_link_libraries(crypto PRIVATE Qt5::Core)
target_link_libraries(crypto PRIVATE Qt5::Core)
