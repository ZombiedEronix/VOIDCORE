if(NOT VOID_HEADLESS AND NOT VOID_GRAPHICS_BACKEND STREQUAL "None")
    add_subdirectory(Graphics)
    target_link_libraries(VOIDCORE PRIVATE VOIDCORE::GRAPHICS)
endif()

#=================VOIDCORE=================#
file(GLOB_RECURSE VOIDCORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(VOIDCORE STATIC
    ${VOIDCORE_SOURCES}
)

target_link_libraries(VOIDCORE PUBLIC
    glm
    VOIDCORE::MATH
)


target_include_directories(VOIDCORE PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../libs/glm 
    ${CMAKE_CURRENT_SOURCE_DIR}/../libs/Tracy/public/
)


target_include_directories(VOIDCORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
#=================VOIDCORE=================#

#=================STB=================
target_include_directories(VOIDCORE PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/libs/stb/)
target_compile_definitions(VOIDCORE PRIVATE STB_IMAGE_IMPLEMENTATION)
#=================STB=================


target_link_libraries(VOIDCORE PUBLIC VPAK)
target_link_libraries(VOIDCORE PUBLIC VCMT)
target_link_libraries(VOIDCORE PUBLIC VCSP)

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


target_include_directories(VOIDCORE PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/spirv-reflect
)

target_link_libraries(VOIDCORE PRIVATE shaderc_target)
#=================VULKAN=================