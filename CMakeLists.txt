cmake_minimum_required(VERSION 3.20)
project(Dungeon LANGUAGES C CXX)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
if(EMSCRIPTEN)
    set(PLATFORM Web CACHE STRING "" FORCE)
endif()
FetchContent_Declare(raylib
    URL https://codeload.github.com/raysan5/raylib/tar.gz/refs/tags/5.5
    URL_HASH SHA256=aea98ecf5bc5c5e0b789a76de0083a21a70457050ea4cc2aec7566935f5e258e
)
FetchContent_MakeAvailable(raylib)

add_executable(dungeon src/main.cpp)
target_compile_features(dungeon PRIVATE cxx_std_17)
target_link_libraries(dungeon PRIVATE raylib)
if(EMSCRIPTEN)
    set_target_properties(dungeon PROPERTIES SUFFIX ".html")
    target_link_options(dungeon PRIVATE "-sUSE_GLFW=3")
else()
    enable_testing()
    add_executable(grid_tests tests/GridTests.cpp)
    target_compile_features(grid_tests PRIVATE cxx_std_17)
    target_include_directories(grid_tests PRIVATE src)
    add_test(NAME grid COMMAND grid_tests)
endif()
