cmake_minimum_required(VERSION 3.20)

include(CMakeDependentOption)
project(VOIDCORE_ENGINE LANGUAGES C CXX)

add_library(ENGINE INTERFACE)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

#============================================================
option(VOID_NO_AUDIO "Disable audio subsystem" OFF)

option(VOID_HEADLESS "Headless mode (Server)" OFF)
option(VOID_BUILD_TESTS "Allow build Test applications" OFF)


if(VOID_HEADLESS)
    set(VOID_WINDOW_BACKEND "None")
    set(VOID_GRAPHICS_BACKEND "None")
    set(VOID_NO_AUDIO ON)
endif()
#============================================================
option(VOID_HEADLESS "Build engine in headless mode (no window, graphics, or audio)" OFF)
option(VOID_BUILD_TESTS "Build tests" OFF)

set(VOID_PHYSICS_ENGINE "Jolt" CACHE STRING "Physics Engine")
set_property(CACHE VOID_PHYSICS_ENGINE PROPERTY STRINGS "None" "Jolt")

if(NOT VOID_HEADLESS)
    set(VOID_WINDOW_BACKEND "SDL3" CACHE STRING "Window Backend")
    set_property(CACHE VOID_WINDOW_BACKEND PROPERTY STRINGS "None" "SDL3")

    option(VOID_NO_AUDIO "Disable audio subsystem" OFF)

    set(VOID_GRAPHICS_BACKEND "OpenGL" CACHE STRING "Graphics Backend")
    set(VALID_GFX_BACKENDS "None" "OpenGL" "GLES")
    set_property(CACHE VOID_GRAPHICS_BACKEND PROPERTY STRINGS ${VALID_GFX_BACKENDS})

    if(NOT VOID_GRAPHICS_BACKEND IN_LIST VALID_GFX_BACKENDS)
        message(FATAL_ERROR "Invalid graphics backend: '${VOID_GRAPHICS_BACKEND}'. Available: ${VALID_GFX_BACKENDS}")
    endif()

    if(VOID_GRAPHICS_BACKEND STREQUAL "GLES")
        set(_VALID_VERSIONS "3.0")
        set(_DEFAULT_VERSION "3.0")
        set(_DOC "GLES Version")
    elseif(VOID_GRAPHICS_BACKEND STREQUAL "OpenGL")
        set(_VALID_VERSIONS "4.5")
        set(_DEFAULT_VERSION "4.5")
        set(_DOC "OpenGL Version")
    endif()

    if(DEFINED _VALID_VERSIONS)
        if(DEFINED VOID_GRAPHICS_API_VERSION AND NOT VOID_GRAPHICS_API_VERSION IN_LIST _VALID_VERSIONS)
            unset(VOID_GRAPHICS_API_VERSION CACHE)
        endif()

        set(VOID_GRAPHICS_API_VERSION "${_DEFAULT_VERSION}" CACHE STRING "${_DOC}")
        set_property(CACHE VOID_GRAPHICS_API_VERSION PROPERTY STRINGS ${_VALID_VERSIONS})

        if(NOT VOID_GRAPHICS_API_VERSION IN_LIST _VALID_VERSIONS)
            message(FATAL_ERROR "Invalid ${VOID_GRAPHICS_BACKEND} version: '${VOID_GRAPHICS_API_VERSION}'. Available: ${_VALID_VERSIONS}")
        endif()
    else()
        unset(VOID_GRAPHICS_API_VERSION CACHE)
    endif()
else()
    unset(VOID_WINDOW_BACKEND CACHE)
    unset(VOID_GRAPHICS_BACKEND CACHE)
    unset(VOID_GRAPHICS_API_VERSION CACHE)
    unset(VOID_NO_AUDIO CACHE)
endif()

if(VOID_PHYSICS_ENGINE STREQUAL "Jolt")
    add_subdirectory(${CMAKE_SOURCE_DIR}/Modules/Physics/Jolt ${CMAKE_BINARY_DIR}/Modules/Jolt)
    target_sources(ENGINE INTERFACE $<TARGET_OBJECTS:VOID_CORE_JOLT>)
    target_link_libraries(ENGINE INTERFACE VOIDCORE::JOLT)
endif()

if(NOT VOID_HEADLESS)

    #============================================================
    set(VOID_WINDOW_BACKEND "SDL3" CACHE STRING "Window Backend")
    set_property(CACHE VOID_WINDOW_BACKEND PROPERTY STRINGS "SDL3" "GLFW" "None")

    set(VALID_WINDOW_BACKENDS "SDL3" "None")
    if(NOT VOID_WINDOW_BACKEND IN_LIST VALID_WINDOW_BACKENDS)
        message(FATAL_ERROR "Invalid window backend: '${VOID_WINDOW_BACKEND}'. Available: ${VALID_WINDOW_BACKENDS}")
    endif()
    target_link_libraries(ENGINE INTERFACE VOIDCORE::GRAPHICS)

    #============================================================

    if(VOID_WINDOW_BACKEND STREQUAL "SDL3")
        add_subdirectory(${CMAKE_SOURCE_DIR}/Modules/Platforms/SDL3 ${CMAKE_BINARY_DIR}/Modules/SDL3)
        target_sources(ENGINE INTERFACE $<TARGET_OBJECTS:VOID_CORE_SDL3>)
        target_link_libraries(ENGINE INTERFACE VOIDCORE::SDL3)
    endif()

    if(NOT VOID_GRAPHICS_BACKEND STREQUAL "None")
        add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/Graphics ${CMAKE_CURRENT_BINARY_DIR}/Graphics)
        target_sources(ENGINE INTERFACE $<TARGET_OBJECTS:VOID_CORE_GRAPHICS>)
        target_link_libraries(ENGINE INTERFACE VOIDCORE::GRAPHICS)

        if(VOID_GRAPHICS_BACKEND STREQUAL "OpenGL" AND VOID_GRAPHICS_API_VERSION STREQUAL "4.5")
            add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/Modules/Devices/OpenGL/GL45 ${CMAKE_CURRENT_BINARY_DIR}/Graphics/OpenGL/GL45)
            target_sources(ENGINE INTERFACE $<TARGET_OBJECTS:VOID_CORE_GL45>)
            target_link_libraries(ENGINE INTERFACE VOIDCORE::GL45)
        elseif(VOID_GRAPHICS_BACKEND STREQUAL "GLES" AND VOID_GRAPHICS_API_VERSION STREQUAL "3.0")
            add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/Modules/Devices/GLES/GLES30 ${CMAKE_CURRENT_BINARY_DIR}/Graphics/GLES/GLES30)
            target_sources(ENGINE INTERFACE $<TARGET_OBJECTS:VOID_CORE_GLES30>)
            target_link_libraries(ENGINE INTERFACE VOIDCORE::GLES30)
        endif()
    endif()
endif()



#============================================================
set(VOID_PHYSICS_ENGINE "Jolt" CACHE STRING "Physics Engine Backend")
set_property(CACHE VOID_PHYSICS_ENGINE PROPERTY STRINGS "Jolt" "None")

set(VALID_PHYSICS_ENGINES "Jolt" "None")
if(NOT VOID_PHYSICS_ENGINE IN_LIST VALID_PHYSICS_ENGINES)
    message(FATAL_ERROR "Invalid physics engine: '${VOID_PHYSICS_ENGINE}'. Available: ${VALID_PHYSICS_ENGINES}")
endif()
#============================================================

message(STATUS "=== VOIDCORE Configuration ===")
message(STATUS "  Headless mode : ${VOID_HEADLESS}")
if(NOT VOID_HEADLESS)
    message(STATUS "  Window        : ${VOID_WINDOW_BACKEND}")
    message(STATUS "  Graphics      : ${VOID_GRAPHICS_BACKEND} ${VOID_GRAPHICS_API_VERSION}")
    message(STATUS "  No Audio      : ${VOID_NO_AUDIO}")
endif()
message(STATUS "  Physics       : ${VOID_PHYSICS_ENGINE}")
message(STATUS "==============================")


#=================MODULES=================#
add_subdirectory(Core)
add_subdirectory(Math)
#=================LINK=================#
target_link_libraries(ENGINE INTERFACE VOIDCORE)
target_link_libraries(ENGINE INTERFACE VOIDCORE::MATH)
#=================MODULES=================#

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

#=================Tests=================#
if(VOID_BUILD_TESTS)
    add_subdirectory(Tests/CubeRender)
endif()
#=================Tests=================#


#=================Utils=================#
add_subdirectory(Tools/VoidPacker)
add_subdirectory(Tools/VPAKTree)
#=================Utils=================#


