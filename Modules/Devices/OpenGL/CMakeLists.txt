
file(GLOB_RECURSE VOID_CORE_OPENGL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/GL45/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/GL45/*.hpp"
    )
    
    add_library(VOID_CORE_OPENGL OBJECT ${VOID_CORE_OPENGL_SOURCES})
    add_library(VOIDCORE::OpenGL ALIAS VOID_CORE_OPENGL)

    target_include_directories(VOID_CORE_OPENGL PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/
    )

    #=================GL=================
    if(WIN32)
        target_link_libraries(VOID_CORE_OPENGL PRIVATE opengl32 VOIDCORE::GRAPHICS)
    else()
        target_link_libraries(VOID_CORE_OPENGL PRIVATE GL pthread dl VOIDCORE::GRAPHICS)
    endif()
    #=================GL=================