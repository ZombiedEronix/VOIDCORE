#=================VOID_CORE=================#
file(GLOB_RECURSE VOID_CORE_SOURCES
    "*.cpp"
)

add_library(VOID_CORE OBJECT
    ${VOID_CORE_SOURCES}
)

target_link_libraries(VOID_CORE PUBLIC
    glm
    VOID_CORE_MATH
    TracyClient
)

target_link_libraries(VOIDCORE PUBLIC Tracy)

target_include_directories(VOID_CORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../libs/glm 
    ${CMAKE_CURRENT_SOURCE_DIR}/../libs/Tracy/public/


)
#=================VOID_CORE=================#
