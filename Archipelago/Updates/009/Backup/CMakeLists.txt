cmake_minimum_required(VERSION 3.25)

project(
    Archipelago
    VERSION 0.0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenGL REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(GLEW REQUIRED)

add_executable(Archipelago
    Game/Main.cpp
    Engine/Renderer/Shader.cpp
    Engine/Resources/Texture.cpp
    Game/World/Terrain.cpp
)

target_include_directories(
    Archipelago
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(
    Archipelago
    PRIVATE
    SDL3::SDL3
    glm::glm
    GLEW::GLEW
    OpenGL::GL
)

if(MINGW)
    target_compile_options(
        Archipelago
        PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

set_target_properties(
    Archipelago
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

add_custom_target(CopyAssets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Assets"
        "${CMAKE_BINARY_DIR}/bin/Assets"
)

add_dependencies(Archipelago CopyAssets)
