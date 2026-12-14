cmake_minimum_required(VERSION 3.20)
project(VoidCore LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(Git QUIET)
if(GIT_FOUND AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/.git")
    execute_process( COMMAND ${GIT_EXECUTABLE} submodule update --init --recursive --depth 1 WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} RESULT_VARIABLE GIT_SUBMOD_RESULT )
    if(NOT GIT_SUBMOD_RESULT EQUAL "0")
        message(FATAL_ERROR "git submodule update --init --recursive failed with ${GIT_SUBMOD_RESULT}")
    endif()
endif()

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
endif()

add_subdirectory(libs/SDL3)

#=================YAML-CPP=================#
set(YAML_CPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(YAML_CPP_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(YAML_CPP_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(libs/yaml-cpp)
#=================YAML-CPP=================#

#=================Jolt Physics=================#
file(GLOB_RECURSE JOLT_SOURCES 
    "libs/Jolt/Jolt/*.cpp"
)
add_library(Jolt STATIC ${JOLT_SOURCES})
target_include_directories(Jolt PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}/libs"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/Jolt"
)

# if(MSVC)
#     target_compile_options(Jolt PRIVATE /arch:AVX2) #/arch:AVX2
# else()
    #target_compile_options(Jolt PRIVATE -march=native)
# endif()
#=================Jolt Physics=================#

#=================================================================================
file(GLOB_RECURSE ENGINE_SOURCES "src/*.cpp" "src/*.c" "src/*.h" "libs/include/pugixml/pugixml.cpp")

add_library(VOIDCORE OBJECT
    ${ENGINE_SOURCES}
    ${SHADER_FILES}
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/Tracy/public/TracyClient.cpp
)

target_include_directories(VOIDCORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/pugixml/src
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/Jolt
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/Tracy/public
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/glm
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/yaml-cpp/include
)

target_link_libraries(VOIDCORE PRIVATE
    SDL3::SDL3
    Jolt
    yaml-cpp
    shaderc_target
)

if(WIN32)
    target_link_libraries(VOIDCORE PRIVATE opengl32)
else()
    target_link_libraries(VOIDCORE PRIVATE GL pthread dl lz4)
endif()
target_compile_definitions(VOIDCORE PRIVATE STB_IMAGE_IMPLEMENTATION )
#=================================================================================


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