#=================VOID_CORE::MATH=================#
if(VOID_CORE_MATH_SOURCES)
    add_library(VOID_CORE_MATH OBJECT ${VOID_CORE_MATH_SOURCES})
    set(MATH_VISIBILITY PUBLIC)
else()
    add_library(VOID_CORE_MATH INTERFACE)
    set(MATH_VISIBILITY INTERFACE)
endif()

add_library(VOID_CORE::MATH ALIAS VOID_CORE_MATH)

target_compile_definitions(VOID_CORE_MATH ${MATH_VISIBILITY}
    GLM_ENABLE_EXPERIMENTAL
)

target_link_libraries(VOID_CORE_MATH ${MATH_VISIBILITY}
    glm
)

target_include_directories(VOID_CORE_MATH ${MATH_VISIBILITY}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/libs/glm
)
#=================VOID_CORE::MATH=================#
