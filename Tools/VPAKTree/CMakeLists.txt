add_executable(VPAKTREE main.cpp)

target_link_libraries(VPAKTREE PRIVATE VPAK)

target_include_directories(VPAKTREE PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../../src"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../include"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../libs"
)