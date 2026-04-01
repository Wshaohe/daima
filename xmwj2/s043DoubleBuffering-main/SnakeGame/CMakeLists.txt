cmake_minimum_required(VERSION 3.28)
project(SnakeGame LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(SnakeGame
    main.cpp
    Game.cpp
    Snake.cpp
    Food.cpp
    Renderer.cpp
    Input.cpp
    SaveSystem.cpp
)

target_compile_features(SnakeGame PRIVATE cxx_std_17)

# Windows static runtime flags for GNU-like toolchains
if(WIN32 AND (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang"))
    target_link_libraries(SnakeGame PRIVATE -static-libgcc -static-libstdc++)
endif()

# Testing
enable_testing()
add_test(NAME SnakeGameTest COMMAND SnakeGame WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
set_tests_properties(SnakeGameTest PROPERTIES TIMEOUT 15)

# Packaging
set(CPACK_PACKAGE_NAME "SnakeGame")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_VENDOR "YourName")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Snake Game with Double Buffering")
set(CPACK_PACKAGE_CONTACT "contact@example.com")
if(NOT CPack_CMake_INCLUDED)
    include(CPack)
endif()