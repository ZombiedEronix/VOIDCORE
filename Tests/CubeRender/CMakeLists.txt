file(GLOB_RECURSE CUBE_RENDER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

add_executable(CubeRender ${CUBE_RENDER_SOURCES})

target_include_directories(CubeRender PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(CubeRender PRIVATE ENGINE)

voidcore_build_assets(CubeRender "${CMAKE_CURRENT_SOURCE_DIR}/Assets")
