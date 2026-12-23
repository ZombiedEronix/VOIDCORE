

#=================VOID_CORE::PLATFORM::SDL3=================#
add_library(VOID_CORE_SDL3 OBJECT
 SDL3/Window.cpp
)
set(MATH_VISIBILITY PUBLIC)

target_link_libraries(VOID_CORE_SDL3 ${MATH_VISIBILITY}
    VOIDCORE
    SDL3
)

target_include_directories(VOID_CORE_SDL3 ${MATH_VISIBILITY}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3/include
)
#=================VOID_CORE::PLATFORM::SDL3=================#


