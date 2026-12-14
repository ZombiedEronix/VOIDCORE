cmake_minimum_required(VERSION 3.20)
project(VoidCore LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

#=================VOIDCORE ENGINE=================
file(GLOB_RECURSE ENGINE_SOURCES
    "src/*.cpp"
    "src/*.c"
    "src/*.h"
    "libs/pugixml/pugixml.cpp"
    "libs/glad/*.h"
)


add_library(VOIDCORE OBJECT ${ENGINE_SOURCES})

target_include_directories(VOIDCORE PUBLIC #!!
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/include
    ${CMAKE_CURRENT_SOURCE_DIR}/libs
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/pugixml/src
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/glm 
)
#=================VOIDCORE ENGINE=================

#=================GIT=================
find_package(Git QUIET)
if(GIT_FOUND AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/.git")
    execute_process( COMMAND ${GIT_EXECUTABLE} submodule update --init --recursive --depth 1 WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} RESULT_VARIABLE GIT_SUBMOD_RESULT )
    if(NOT GIT_SUBMOD_RESULT EQUAL "0")
        message(FATAL_ERROR "git submodule update --init --recursive failed with ${GIT_SUBMOD_RESULT}")
    endif()
endif()
#=================GIT=================



#=================VULKAN=================
if(WIN32)
    if(DEFINED ENV{VULKAN_SDK})
        find_library(SHADERC_LIB NAMES shaderc_combined HINTS "$ENV{VULKAN_SDK}/Lib" REQUIRED)
        add_library(shaderc_target UNKNOWN IMPORTED)
        set_target_properties(shaderc_target PROPERTIES
            IMPORTED_LOCATION "${SHADERC_LIB}"
            INTERFACE_INCLUDE_DIRECTORIES "$ENV{VULKAN_SDK}/Include"
        )
    else()
        message(FATAL_ERROR "VULKAN SDK IS NOT INSTALLED!")
    endif()
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SHADERC REQUIRED IMPORTED_TARGET shaderc)
    add_library(shaderc_target ALIAS PkgConfig::SHADERC)


    target_link_libraries(VOIDCORE PRIVATE
        shaderc_target
)
endif()
#=================VULKAN=================

#=================YAML-CPP=================#
target_include_directories(VOIDCORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/yaml-cpp/include
)
target_link_libraries(VOIDCORE PRIVATE
    yaml-cpp
)

set(YAML_CPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(YAML_CPP_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(YAML_CPP_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(libs/yaml-cpp)
#=================YAML-CPP=================#

#=================LZ4=================#
target_include_directories(VOIDCORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/lz4/lib
)

add_library(lz4_static STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/lz4/lib/lz4.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/lz4/lib/lz4hc.c"
)
#=================LZ4=================#

#=================Jolt Physics=================#
file(GLOB_RECURSE JOLT_SOURCES 
"libs/Jolt/Jolt/*.cpp"
)

add_library(Jolt STATIC ${JOLT_SOURCES})

target_include_directories(Jolt PUBLIC 
"${CMAKE_CURRENT_SOURCE_DIR}/libs/Jolt"
)

target_link_libraries(VOIDCORE PRIVATE Jolt )

# if(MSVC)
#     target_compile_options(Jolt PRIVATE /arch:AVX2) #/arch:AVX2
# else()
    #target_compile_options(Jolt PRIVATE -march=native)
# endif()
#=================Jolt Physics=================#


#=================TRACY=================
option(TRACY_ENABLE "Enable Tracy profiler" OFF)

add_library(Tracy OBJECT
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/Tracy/public/TracyClient.cpp
)

target_include_directories(Tracy PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/Tracy/public
)

if(TRACY_ENABLE)
    target_compile_definitions(Tracy PUBLIC TRACY_ENABLE)
endif()

if(WIN32)
    target_link_libraries(Tracy PUBLIC secur32 ws2_32 dbghelp)
endif()

target_link_libraries(VOIDCORE PUBLIC Tracy)
#=================TRACY=================

#=================SDL3=================
target_include_directories(VOIDCORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3/include
)
add_subdirectory(libs/SDL3)

target_link_libraries(VOIDCORE PRIVATE
    SDL3::SDL3
)
#=================SDL3=================

#=================GL=================
if(WIN32)
    target_link_libraries(VOIDCORE PRIVATE opengl32 lz4_static)
else()
    target_link_libraries(VOIDCORE PRIVATE GL pthread dl lz4_static)
endif()
#=================GL=================

#=================STB=================
target_include_directories(VOIDCORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/stb/
)
target_compile_definitions(VOIDCORE PRIVATE STB_IMAGE_IMPLEMENTATION )
#=================STB=================

#=================BUILD ASSETS=================#
function(voidcore_build_assets TARGET_NAME GAME_ASSETS_DIR)
    set(ENGINE_ASSETS_DIR "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/Assets")
    set(PAK_OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/gamedata.vpak")

    file(GLOB_RECURSE ENGINE_ASSET_FILES CONFIGURE_DEPENDS LIST_DIRECTORIES false "${ENGINE_ASSETS_DIR}/*")
    file(GLOB_RECURSE GAME_ASSET_FILES CONFIGURE_DEPENDS LIST_DIRECTORIES false "${GAME_ASSETS_DIR}/*")

    add_custom_command(
        OUTPUT "${PAK_OUTPUT}"
        COMMAND $<TARGET_FILE:VoidPacker>
            --engine-assets "${ENGINE_ASSETS_DIR}"
            --game-assets   "${GAME_ASSETS_DIR}"
            --output        "${PAK_OUTPUT}"
        DEPENDS VoidPacker ${ENGINE_ASSET_FILES} ${GAME_ASSET_FILES}
        COMMENT "Packing assets into gamedata.vpak for ${TARGET_NAME}..."
    )

    add_custom_target(${TARGET_NAME}_Assets ALL DEPENDS "${PAK_OUTPUT}")
    add_dependencies(${TARGET_NAME} ${TARGET_NAME}_Assets)
endfunction()
#=================BUILD ASSETS=================#

add_subdirectory(Tools/VoidPacker)
add_subdirectory(Tools/VEditor)