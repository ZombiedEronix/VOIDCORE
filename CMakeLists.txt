cmake_minimum_required(VERSION 3.20)

include(CMakeDependentOption)
project(VOIDCORE_ENGINE LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

option(VOID_NO_AUDIO "Disable audio subsystem" OFF)

#============================================================
set(VOID_GRAPHICS_BACKEND "OpenGL" CACHE STRING "Graphics Backend")
set_property(CACHE VOID_GRAPHICS_BACKEND PROPERTY STRINGS "OpenGL" "NONE")

set(VALID_GFX_BACKENDS "OpenGL" "NONE")
if(NOT VOID_GRAPHICS_BACKEND IN_LIST VALID_GFX_BACKENDS)
    message(FATAL_ERROR "Invalid graphics backend: '${VOID_GRAPHICS_BACKEND}'. Available: ${VALID_GFX_BACKENDS}")
endif()

if(VOID_GRAPHICS_BACKEND STREQUAL "DirectX 11" AND NOT WIN32)
    message(FATAL_ERROR "DirectX 11 is only supported on Windows (7 and high)!")
endif()
#============================================================

#============================================================
set(VOID_WINDOW_BACKEND "SDL3" CACHE STRING "Window Backend")
set_property(CACHE VOID_WINDOW_BACKEND PROPERTY STRINGS "SDL3" "GLFW" "NONE")

set(VALID_WINDOW_BACKENDS "SDL3" "NONE")
if(NOT VOID_WINDOW_BACKEND IN_LIST VALID_WINDOW_BACKENDS)
    message(FATAL_ERROR "Invalid window backend: '${VOID_WINDOW_BACKEND}'. Available: ${VALID_WINDOW_BACKENDS}")
endif()
#============================================================

#============================================================
option(VOID_HEADLESS "Headless mode (Server)" OFF)
if(VOID_HEADLESS)
    set(VOID_WINDOW_BACKEND "NONE")
    set(VOID_GRAPHICS_BACKEND "NONE")
    set(VOID_NO_AUDIO ON)
endif()
#============================================================

message(STATUS "=== VOIDCORE Configuration ===")
message(STATUS "  Headless mode : ${VOID_HEADLESS}")
message(STATUS "  Window        : ${VOID_WINDOW_BACKEND}")
message(STATUS "  Graphics      : ${VOID_GRAPHICS_BACKEND}")
message(STATUS "  No Audio      : ${VOID_NO_AUDIO}")
message(STATUS "==============================")


#=================VOIDCORE ENGINE=================
file(GLOB_RECURSE ENGINE_SOURCES
    "src/*.cpp"
    "src/*.c"
    "src/*.h"
    "libs/pugixml/pugixml.cpp"
)


add_library(ENGINE OBJECT ${ENGINE_SOURCES})

target_include_directories(ENGINE PUBLIC #!!
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Math
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/spirv-reflect
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/pugixml/src
)
#=================VOIDCORE ENGINE=================


if(VOID_WINDOW_BACKEND STREQUAL "SDL3")
    add_subdirectory(${CMAKE_SOURCE_DIR}/Platforms/SDL3 ${CMAKE_BINARY_DIR}/SDL3)
    target_sources(ENGINE PRIVATE $<TARGET_OBJECTS:VOID_CORE_SDL3>)
    target_link_libraries(ENGINE PRIVATE VOID_CORE_SDL3)
endif()


#=================MODULES=================#
add_subdirectory(Core)
add_subdirectory(Graphics)
add_subdirectory(Math)
#=================LINK=================#
target_link_libraries(ENGINE PUBLIC VOID_CORE)
target_link_libraries(ENGINE PUBLIC VOIDCORE::MATH)
#=================MODULES=================#

#=================VULKAN=================
if(WIN32)
    if(DEFINED ENV{VULKAN_SDK})
        find_library(SHADERC_LIB NAMES shaderc_shared HINTS "$ENV{VULKAN_SDK}/Lib" REQUIRED)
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
endif()


target_include_directories(VOID_CORE PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/spirv-reflect
)

target_link_libraries(VOID_CORE PRIVATE shaderc_target)
#=================VULKAN=================


#=================Jolt Physics=================#
file(GLOB_RECURSE JOLT_SOURCES 
"libs/Jolt/Jolt/*.cpp"
)

add_library(Jolt STATIC ${JOLT_SOURCES})

target_include_directories(Jolt PRIVATE 
"${CMAKE_CURRENT_SOURCE_DIR}/libs/Jolt"
)

target_link_libraries(ENGINE PRIVATE Jolt )
#=================Jolt Physics=================#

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

#=================LIBRARIES=================#
add_subdirectory(Formats/VPAK)
add_subdirectory(Formats/VCMT)
add_subdirectory(Formats/VCSP)
#=================LIBRARIES=================#

#=================Utils=================#
add_subdirectory(Tools/VoidPacker)
add_subdirectory(Tools/VEditor)
add_subdirectory(Tools/VPAKTree)
#=================Utils=================#


