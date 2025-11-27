cmake_minimum_required(VERSION 3.10)
project(cmake-build-debug/MineCraft)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_library(glad glad/src/glad.c
        src/world/core/headfile/ChunkMesh.h
        src/world/core/headfile/ChunkMesher.h
        src/world/graphics/sourcefile/ChunkRenderer.cpp
        src/world/graphics/headfile/ChunkRenderer.h)
target_include_directories(glad PUBLIC glad/include)

add_executable(MineCraft
        src/main.cpp
        src/engine/sourcefile/shader_load.cpp
        src/engine/sourcefile/texture_array.cpp
        src/engine/sourcefile/Camera.cpp
        src/world/core/sourcefile/Chunk.cpp
        src/world/sourcefile/world.cpp
        src/world/core/headfile/ChunkMesh.h
        src/world/core/sourcefile/ChunkMesher.cpp
        src/world/graphics/sourcefile/ChunkRenderer.cpp
        src/world/graphics/headfile/ChunkRenderer.h
        src/world/core/gen/headfile/WorldProfile.h
        src/world/core/gen/headfile/ChunkGenerationContext.h
        src/world/core/gen/headfile/IGenerationPass.h
        src/world/core/gen/headfile/WorldGenerator.h
        src/world/core/gen/sourcefile/WorldGenerator.cpp
        src/world/core/gen/headfile/BaseTerrainPass.h
        src/world/core/gen/sourcefile/BaseTerrainPass.cpp
        src/engine/core/headfile/ThreadPool.h
        src/world/core/gen/headfile/VegetationPass.h
        src/world/core/gen/sourcefile/VegetationPass.cpp
        src/world/core/gen/headfile/CaveCarverPass.h
        src/world/core/gen/sourcefile/CaveCarverPass.cpp
        src/engine/headfile/Cubemap.h
        src/world/graphics/headfile/SkyboxRenderer.h)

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