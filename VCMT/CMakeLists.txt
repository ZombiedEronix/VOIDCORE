#=================VMAT=================#
add_library(VCMT STATIC
    VCMT/VCMT.hpp
    VCMT/Compiler.cpp
)

target_include_directories(VCMT PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/
)
#=================VMAT=================#


#=================YAML-CPP=================#
find_package(yaml-cpp REQUIRED)

target_link_libraries(VCMT PRIVATE
    yaml-cpp::yaml-cpp
)
#=================YAML-CPP=================#
