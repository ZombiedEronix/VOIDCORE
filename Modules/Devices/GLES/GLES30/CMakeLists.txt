
file(GLOB_RECURSE VOID_CORE_OPENGL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
    )
    
    add_library(VOID_CORE_GLES30 OBJECT ${VOID_CORE_OPENGL_SOURCES})
    add_library(VOIDCORE::GLES30 ALIAS VOID_CORE_GLES30)

    target_include_directories(VOID_CORE_GLES30 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/libs
    )

    #=================GL=================
    if(WIN32)
        target_link_libraries(VOID_CORE_GLES30 PRIVATE opengl32 VOIDCORE::GRAPHICS)
    else()
        target_link_libraries(VOID_CORE_GLES30 PRIVATE GL pthread dl VOIDCORE::GRAPHICS)
    endif()
    #=================GL=================