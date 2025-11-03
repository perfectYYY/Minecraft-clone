cmake_minimum_required(VERSION 3.10)
project(cmake-build-debug/MineCraft)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_library(glad glad/src/glad.c)
target_include_directories(glad PUBLIC glad/include)

add_executable(MineCraft
        src/main.cpp
        src/engine/sourcefile/shader_load.cpp
        src/engine/sourcefile/texture_array.cpp
        src/engine/sourcefile/Camera.cpp
        src/world/sourcefile/Chunk.cpp
        src/world/sourcefile/world.cpp)

target_link_libraries(MineCraft PRIVATE
        glad
        glfw
        glm::glm
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
)

target_include_directories(MineCraft PRIVATE glad/include)