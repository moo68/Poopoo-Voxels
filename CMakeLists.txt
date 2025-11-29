cmake_minimum_required(VERSION 3.10)
project(PoopooVoxels)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
cmake_policy(SET CMP0072 NEW)
set(OpenGL_GL_PREFERENCE GLVND)

# Ensure debug symbols are included for Debug builds
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")

# Find required packages (modern way)
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED) 

# Add executable and sources
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/chunk.cpp
    src/chunk_manager.cpp
    src/noise.cpp
    src/texture_manager.cpp
    src/text_renderer.cpp
    src/camera.cpp
    src/window.cpp
    src/shader.cpp
    src/glad.c
    src/stb_image.cpp
)

# Include directories for GLAD
target_include_directories(${PROJECT_NAME} PRIVATE include)
include_directories(${PROJECT_NAME}/include/glm)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    OpenGL::GL      # Modern imported target for OpenGL
    glfw            # Imported GLFW target
)
