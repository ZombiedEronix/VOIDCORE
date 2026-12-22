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
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/pugixml/src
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

target_link_libraries(VOIDCORE PUBLIC shaderc_target)
#=================VULKAN=================

#=================VPAK=================#
target_link_libraries(VOIDCORE PUBLIC VPAK)
#=================VPAK=================#
#=================VMAT=================#
target_link_libraries(VOIDCORE PUBLIC VCMT)
#=================VMAT=================#

#=================VMAT=================#
target_link_libraries(VOIDCORE PUBLIC VCSP)
#=================VMAT=================#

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

#=================GL=================
if(WIN32)
    target_link_libraries(VOIDCORE PRIVATE opengl32)
else()
    target_link_libraries(VOIDCORE PRIVATE GL pthread dl)
endif()
#=================GL=================

#=================STB=================
target_include_directories(VOIDCORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/stb/
)
target_compile_definitions(VOIDCORE PRIVATE STB_IMAGE_IMPLEMENTATION )
#=================STB=================

#=================MODULES=================#
# function(void_add_module MODULE_NAME DEFAULT_STATE)
#     set(OPT_NAME "VOID_MODULE_${MODULE_NAME}")
#     option(${OPT_NAME} "Enable ${MODULE_NAME} module" ${DEFAULT_STATE})

#     if(${OPT_NAME})
#         add_library(Void_${MODULE_NAME} OBJECT ${ARGN})

#         target_link_libraries(Void_${MODULE_NAME} PRIVATE VoidCore)

#         set_property(GLOBAL APPEND PROPERTY VOID_ACTIVE_MODULES $<TARGET_OBJECTS:Void_${MODULE_NAME}>)
#         message(STATUS "[VoidCore] Module ENABLED:  ${MODULE_NAME}")
#     else()
#         message(STATUS "[VoidCore] Module DISABLED: ${MODULE_NAME}")
#     endif()
# endfunction()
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

#=================MODULES=================#
add_subdirectory(Core)
add_subdirectory(Math)
#=================MODULES=================#

target_link_libraries(VOIDCORE PUBLIC VOID_CORE)
target_link_libraries(VOIDCORE PUBLIC VOID_CORE_MATH)


#=================LIBRARIES=================#
add_subdirectory(formats/VPAK)
add_subdirectory(formats/VCMT)
add_subdirectory(formats/VCSP)
#=================LIBRARIES=================#

#=================Utils=================#
add_subdirectory(Tools/VoidPacker)
# add_subdirectory(Tools/VEditor)
add_subdirectory(Tools/VPAKTree)
#=================Utils=================#
