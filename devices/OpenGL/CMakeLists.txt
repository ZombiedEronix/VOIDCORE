#=================GL=================
if(WIN32)
    target_link_libraries(VOIDCORE PRIVATE opengl32)
else()
    target_link_libraries(VOIDCORE PRIVATE GL pthread dl)
endif()
#=================GL=================

#=================VPAK=================#
add_library(VPAK STATIC
    "*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/glad"
)

target_include_directories(VPAK PUBLIC`
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(VPAK PUBLIC VOID_CORE)
#=================VPAK=================#