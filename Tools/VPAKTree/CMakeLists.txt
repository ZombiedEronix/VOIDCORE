add_executable(VPAKTREE
    main.cpp
    PakArchive.cpp
    PakShell.cpp
    PathUtils.cpp
)

target_link_libraries(VPAKTREE PRIVATE VPAK)

target_include_directories(VPAKTREE PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)