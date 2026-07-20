cmake_minimum_required(VERSION 3.20)
project(MetaForge VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
elseif(MSVC)
    add_compile_options(/W4)
endif()

# Find or fetch dependencies
find_package(OpenGL REQUIRED)

# GLFW
if(NOT TARGET glfw)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    add_subdirectory(external/glfw)
endif()

# GLM
if(NOT TARGET glm)
    add_subdirectory(external/glm)
endif()

# GLAD (OpenGL loader)
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

# Dear ImGui
set(IMGUI_DIR external/imgui)
file(GLOB IMGUI_SOURCES 
    ${IMGUI_DIR}/*.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)
add_library(imgui STATIC ${IMGUI_SOURCES})
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

# MetaForge Engine Sources
set(METAFORGE_SOURCES
    src/Core/Engine.cpp
    src/Core/Window.cpp
    src/Core/Input.cpp
    src/Core/Time.cpp
    src/ECS/ECS.cpp
    src/Renderer/GBuffer.cpp
    src/Renderer/Shader.cpp
    src/Renderer/Mesh.cpp
    src/Renderer/Camera.cpp
    src/Renderer/Renderer.cpp
    src/UI/Editor.cpp
    src/Utils/Logger.cpp
)

set(METAFORGE_HEADERS
    include/Core/Engine.hpp
    include/Core/Window.hpp
    include/Core/Input.hpp
    include/Core/Time.hpp
    include/Core/Types.hpp
    include/ECS/ECS.hpp
    include/ECS/Components.hpp
    include/Renderer/GBuffer.hpp
    include/Renderer/Shader.hpp
    include/Renderer/Mesh.hpp
    include/Renderer/Camera.hpp
    include/Renderer/Renderer.hpp
    include/UI/Editor.hpp
    include/Utils/Logger.hpp
    include/Utils/Debug.hpp
)

# Main engine library
add_library(MetaForge STATIC ${METAFORGE_SOURCES} ${METAFORGE_HEADERS})
target_include_directories(MetaForge PUBLIC include)
target_link_libraries(MetaForge PUBLIC 
    glad 
    glfw 
    OpenGL::GL 
    glm::glm 
    imgui
)

# Main executable
add_executable(MetaForgeApp src/main.cpp)
target_link_libraries(MetaForgeApp PRIVATE MetaForge)

# Copy shaders to build directory
add_custom_command(TARGET MetaForgeApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/shaders
    $<TARGET_FILE_DIR:MetaForgeApp>/shaders
)

# Install target
install(TARGETS MetaForgeApp DESTINATION bin)
install(DIRECTORY shaders DESTINATION share/metforge)

message(STATUS "MetaForge Engine configured for ${CMAKE_BUILD_TYPE} build")
