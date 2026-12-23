

#=================VOID_CORE::PLATFORM::SDL3=================#
add_library(VOID_CORE_SDL3 OBJECT
 src/Window.cpp
)
set(MATH_VISIBILITY PUBLIC)

target_link_libraries(VOID_CORE_SDL3 ${MATH_VISIBILITY}
    VOID_CORE
    SDL3
)

target_include_directories(VOID_CORE_SDL3 ${MATH_VISIBILITY}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3/include
)
#=================VOID_CORE::PLATFORM::SDL3=================#


