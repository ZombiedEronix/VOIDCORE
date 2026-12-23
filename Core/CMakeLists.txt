#=================VOID_CORE=================#
file(GLOB_RECURSE VOID_CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(VOID_CORE STATIC
    ${VOID_CORE_SOURCES}
)

target_link_libraries(VOID_CORE PUBLIC
    glm
    VOID_CORE_MATH
)


target_include_directories(VOID_CORE PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../libs/glm 
    ${CMAKE_CURRENT_SOURCE_DIR}/../libs/Tracy/public/
)


target_include_directories(VOID_CORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
#=================VOID_CORE=================#

#=================STB=================
target_include_directories(VOID_CORE PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/stb/
)


target_compile_definitions(VOID_CORE PRIVATE STB_IMAGE_IMPLEMENTATION )
#=================STB=================


target_link_libraries(VOID_CORE PUBLIC VPAK)
target_link_libraries(VOID_CORE PUBLIC VCMT)
target_link_libraries(VOID_CORE PUBLIC VCSP)

#!!
target_link_libraries(VOID_CORE PUBLIC VOIDCORE::GRAPHICS)

