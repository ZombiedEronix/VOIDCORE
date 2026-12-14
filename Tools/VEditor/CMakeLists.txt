file(GLOB_RECURSE VEDITOR_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

add_executable(VEditor ${VEDITOR_SOURCES})

target_include_directories(VEditor PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/libs/include"
)

target_link_libraries(VEditor PRIVATE VOIDCORE)

voidcore_build_assets(VEditor "${CMAKE_CURRENT_SOURCE_DIR}/Assets")
