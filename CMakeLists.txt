cmake_minimum_required(VERSION 3.16...3.24)
project(EngineZ LANGUAGES C CXX)

find_package(OpenGL REQUIRED)

include(FetchContent)
set(FREEGLUT_BUILD_SHARED_LIBS OFF)
set(FREEGLUT_BUILD_STATIC_LIBS ON)
set(FREEGLUT_BUILD_DEMOS OFF)
set(GLM_BUILD_LIBRARY OFF CACHE BOOL "Build GLM as a compiled library")

FetchContent_Declare(freeglut
    URL https://codeload.github.com/freeglut/freeglut/tar.gz/refs/tags/v3.8.0
    URL_HASH SHA256=bc3d5ab1439769f53ce648657227d6f2f6de84d429cb1dbe0e98e0a2e61c4c49
)
FetchContent_Declare(glm
    URL https://codeload.github.com/g-truc/glm/tar.gz/refs/tags/1.0.1
    URL_HASH SHA256=9f3174561fd26904b23f0db5e560971cbf9b3cbda0b280f04d5c379d03bf234c
)
FetchContent_MakeAvailable(freeglut glm)
target_include_directories(freeglut_static SYSTEM INTERFACE
    "$<BUILD_INTERFACE:${freeglut_SOURCE_DIR}/include>"
)

add_executable(engine_z
    src/main.cpp
    src/Engine.cpp
    src/Geometry.cpp
    src/Lab8Scene.cpp
    src/Primitives.cpp
)
target_compile_features(engine_z PRIVATE cxx_std_17)
target_link_libraries(engine_z PRIVATE OpenGL::GL freeglut_static glm::glm)
if(MINGW)
    target_link_options(engine_z PRIVATE -static)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(geometry_test
        tests/GeometryTest.cpp
        src/Geometry.cpp
        src/Lab8Scene.cpp
    )
    target_compile_features(geometry_test PRIVATE cxx_std_17)
    target_include_directories(geometry_test PRIVATE src)
    target_link_libraries(geometry_test PRIVATE OpenGL::GL freeglut_static glm::glm)
    add_test(NAME geometria_lab8 COMMAND geometry_test)
endif()
