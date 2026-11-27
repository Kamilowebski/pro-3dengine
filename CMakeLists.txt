cmake_minimum_required(VERSION 3.16)
project(EngineZ LANGUAGES CXX)

find_package(OpenGL REQUIRED)
find_package(FreeGLUT CONFIG REQUIRED NAMES FreeGLUT freeglut)
find_package(glm CONFIG REQUIRED)

add_executable(engine_z
    src/main.cpp
    src/Engine.cpp
    src/Primitives.cpp
)
target_compile_features(engine_z PRIVATE cxx_std_17)
target_link_libraries(engine_z PRIVATE OpenGL::GL FreeGLUT::freeglut glm::glm)
