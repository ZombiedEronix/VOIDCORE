add_executable(VoidPacker main.cpp)

target_link_libraries(VoidPacker PRIVATE
    VOIDCORE
    shaderc_target
)

target_include_directories(VoidPacker PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../../src"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../include"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../libs"
)

if(WIN32)
    target_include_directories(VoidPacker PRIVATE "$ENV{VULKAN_SDK}/Include/spirv/unified1")
else()
    target_include_directories(VoidPacker PRIVATE "/usr/include/spirv/unified1")
endif()
