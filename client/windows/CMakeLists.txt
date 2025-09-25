cmake_minimum_required(VERSION 3.16)

project(windows)

aux_source_directory(./ SRC)

#搜索头文件和ui文件（为了在左侧列表里面显示文件）
file(GLOB HEADS ${PROJECT_SOURCE_DIR}/*.h)
file(GLOB UIS ${PROJECT_SOURCE_DIR}/*.ui)
add_library(windows ${SRC} ${HEADS} ${UIS}) #SRC后面的可以省略，只是为了左侧显示

target_link_libraries(windows PRIVATE Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Multimedia
)
