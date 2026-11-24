cmake_minimum_required(VERSION 3.20)

# Added 'C' so CMake can compile raylib's C source files
project(PHYS40L-Final LANGUAGES C CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build options
option(BUILD_TESTING "Build tests" OFF)

# Raylib configuration
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5 # Changed from 6.0 (use 5.5 or master)
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

# Collect source files
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# 1. Define the executable FIRST
add_executable(PHYS40L-Final
    ${GAME_SOURCES}
)

# 2. Configure includes, libraries, and options AFTER target creation
target_include_directories(PHYS40L-Final PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(PHYS40L-Final PUBLIC
    raylib
)

if(MSVC)
    target_compile_options(PHYS40L-Final PRIVATE /W4)
else()
    target_compile_options(PHYS40L-Final PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# Copy assets next to executable (only if the assets folder exists)
if(EXISTS "${PROJECT_SOURCE_DIR}/assets")
    add_custom_command(TARGET PHYS40L-Final POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${PROJECT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:PHYS40L-Final>/assets"
        COMMENT "Copying game assets"
    )
endif()
