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




target_link_libraries(VOIDCORE PUBLIC VPAK)
target_link_libraries(VOIDCORE PUBLIC VCMT)
target_link_libraries(VOIDCORE PUBLIC VCSP)

