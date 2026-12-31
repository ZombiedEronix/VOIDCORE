file(GLOB_RECURSE VOID_CORE_GRAPHICS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)

add_library(VOID_CORE_GRAPHICS OBJECT ${VOID_CORE_GRAPHICS_SOURCES})
add_library(VOIDCORE::GRAPHICS ALIAS VOID_CORE_GRAPHICS)

target_include_directories(VOID_CORE_GRAPHICS PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(VOID_CORE_GRAPHICS PUBLIC VOIDCORE)

target_link_libraries(VOID_CORE_GRAPHICS PUBLIC VOIDCORE::MATH)

#=================STB=================
target_include_directories(VOID_CORE_GRAPHICS PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/libs/stb/)
target_compile_definitions(VOID_CORE_GRAPHICS PRIVATE STB_IMAGE_IMPLEMENTATION)
#=================STB=================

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
    pkg_check_modules(SHADERC REQUIRED QUIET IMPORTED_TARGET shaderc)
    add_library(shaderc_target ALIAS PkgConfig::SHADERC)
endif()


target_include_directories(VOIDCORE::GRAPHICS PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/spirv-reflect
)

target_link_libraries(VOIDCORE::GRAPHICS PRIVATE shaderc_target)
#=================VULKAN=================