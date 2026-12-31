#=================VCSP=================#
if(NOT TARGET shaderc_target)
    if(WIN32)
        if(DEFINED ENV{VULKAN_SDK})
            find_library(SHADERC_LIB NAMES shaderc_shared HINTS "$ENV{VULKAN_SDK}/Lib" REQUIRED)
            add_library(shaderc_target UNKNOWN IMPORTED GLOBAL)
            set_target_properties(shaderc_target PROPERTIES
                IMPORTED_LOCATION "${SHADERC_LIB}"
                INTERFACE_INCLUDE_DIRECTORIES "$ENV{VULKAN_SDK}/Include"
            )
        else()
            message(FATAL_ERROR "VULKAN SDK IS NOT INSTALLED!")
        endif()
    else()
        find_package(PkgConfig REQUIRED)
        pkg_check_modules(SHADERC REQUIRED QUIET IMPORTED_TARGET GLOBAL shaderc)
        add_library(shaderc_target ALIAS PkgConfig::SHADERC)
    endif()
endif()

file(GLOB_RECURSE VCSP_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/VCSP/*.cpp"
)

add_library(VCSP STATIC
    ${VCSP_SOURCES}
)

target_include_directories(VCSP PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(VCSP PRIVATE
    shaderc_target
)
#=================VCSP=================#
