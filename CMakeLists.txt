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

# Extract the free Undead tileset here to enable the optional art.
set(terrain "${CMAKE_CURRENT_SOURCE_DIR}/assets/tilesets/undead/PNG/Ground_rocks.png")
if(EXISTS "${terrain}")
    target_compile_definitions(dungeon PRIVATE HAS_TERRAIN)
    if(EMSCRIPTEN)
        target_link_options(dungeon PRIVATE "--preload-file" "${terrain}@/terrain.png")
        set_property(TARGET dungeon APPEND PROPERTY LINK_DEPENDS "${terrain}")
    else()
        add_custom_command(TARGET dungeon POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${terrain}"
                "$<TARGET_FILE_DIR:dungeon>/terrain.png" VERBATIM)
    endif()
endif()

if(EMSCRIPTEN)
    set_target_properties(dungeon PROPERTIES SUFFIX ".html")
    set(shell "${CMAKE_CURRENT_SOURCE_DIR}/src/web.html")
    target_link_options(dungeon PRIVATE "-sUSE_GLFW=3" "--shell-file" "${shell}")
    set_property(TARGET dungeon APPEND PROPERTY LINK_DEPENDS "${shell}")
else()
    enable_testing()
    add_executable(grid_tests tests/GridTests.cpp)
    target_compile_features(grid_tests PRIVATE cxx_std_17)
    target_include_directories(grid_tests PRIVATE src)
    add_test(NAME grid COMMAND grid_tests)
endif()
