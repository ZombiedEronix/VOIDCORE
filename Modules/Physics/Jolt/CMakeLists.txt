#=================Jolt Physics=================#
file(GLOB_RECURSE JOLT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/Jolt/Jolt/*.cpp"
)
##!!
add_library(Jolt STATIC ${JOLT_SOURCES})

target_include_directories(Jolt PUBLIC #!!
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/Jolt"
)
#=================Jolt Physics=================#

#=================VOID_CORE::JOLT=================#
file(GLOB_RECURSE VOID_CORE_JOLT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

add_library(VOID_CORE_JOLT STATIC ${VOID_CORE_JOLT_SOURCES})
add_library(VOIDCORE::JOLT ALIAS VOID_CORE_JOLT)

target_include_directories(VOID_CORE_JOLT PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(VOID_CORE_JOLT PRIVATE
    VOIDCORE
    VOIDCORE::MATH
    Jolt
)
#=================VOID_CORE::JOLT=================#
