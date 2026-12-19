#=================LZ4=================#
add_library(lz4_static STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/lz4/lz4.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/lz4/lz4.h"
)
target_include_directories(lz4_static PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/lz4/lib"
)
#=================LZ4=================#

#=================VPAK=================#
add_library(VPAK STATIC
    src/VPAKReading.cpp
    src/VPAKWriter.cpp
)

target_include_directories(VPAK PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_link_libraries(VPAK PUBLIC lz4_static)
#=================VPAK=================#