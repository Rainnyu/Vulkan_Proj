# Ultra engine library
file(GLOB_RECURSE SOURCE_LIST src/engine/*.cpp)
add_library(melody_engine STATIC ${SOURCE_LIST})
target_include_directories(melody_engine PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(melody_engine PUBLIC glfw Vulkan::Vulkan)

# Demo application
file(GLOB_RECURSE DEMO_SOURCES src/demo/*.cpp)
add_executable(demo ${DEMO_SOURCES})
target_link_libraries(demo PRIVATE melody_engine)
