cmake_minimum_required(VERSION 3.20)

project(AxiomRenderer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# GLFW: window and input
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
	GIT_REPOSITORY https://github.com/glfw/glfw.git
	GIT_TAG 3.4)

# GLM: math library
FetchContent_Declare(glm
	GIT_REPOSITORY https://github.com/g-truc/glm.git
	GIT_TAG 1.0.3)

FetchContent_MakeAvailable(glfw glm)

# GLAD: OpenGL function loader
add_library(glad third_party/glad/src/glad.c)
target_include_directories(glad PUBLIC third_party/glad/include)

# stb: Image loader
add_library(stb third_party/stb/src/stb_image.cpp)
target_include_directories(stb PUBLIC third_party/stb/include)

# Our program
add_executable(AxiomRenderer
	src/main.cpp
	src/shader.cpp
)

add_custom_command(TARGET AxiomRenderer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:AxiomRenderer>/shaders
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/textures
        $<TARGET_FILE_DIR:AxiomRenderer>/textures
)

target_link_libraries(AxiomRenderer PRIVATE glfw glm glad stb)