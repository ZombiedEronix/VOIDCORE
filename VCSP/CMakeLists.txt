#=================VCSP=================#
add_library(VCSP INTERFACE
    VCSP/VCSP.hpp
)

target_include_directories(VCSP INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(VCSP INTERFACE
    shaderc_target
)
#=================VCSP=================#