cmake_minimum_required(VERSION 3.16)

project(serialize)

aux_source_directory(./ SRC)
file(GLOB HEAD ./*.h)
add_library(serialize ${SRC} ${HEAD})

target_link_libraries(serialize PRIVATE Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Multimedia
    protobufd
)
