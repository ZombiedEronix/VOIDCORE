
file(GLOB_RECURSE VOID_CORE_VK14_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
    )
    
    add_library(VOID_CORE_VK14 OBJECT ${VOID_CORE_VK14_SOURCES})
    add_library(VOIDCORE::VK14 ALIAS VOID_CORE_VK14)

    target_include_directories(VOID_CORE_VK14 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/
    )

    #=================GL=================
    if(WIN32)
        target_link_libraries(VOID_CORE_VK14 PRIVATE opengl32 VOIDCORE::GRAPHICS)
    else()
        target_link_libraries(VOID_CORE_VK14 PRIVATE GL pthread dl VOIDCORE::GRAPHICS)
    endif()
    #=================GL=================