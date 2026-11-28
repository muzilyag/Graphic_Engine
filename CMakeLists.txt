cmake_minimum_required(VERSION 3.10)
project(GraphicEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CMakePackageConfigHelpers)

find_package(EngineMath REQUIRED)
find_package(EngineLogger REQUIRED)

add_library(GraphicEngine STATIC
    "src/gl/GLLoader.cpp"
    "src/renderer/Framebuffer.cpp"
    "src/renderer/Mesh.cpp"
    "src/renderer/Primitives.cpp"
    "src/renderer/Renderer.cpp"
    "src/renderer/Shader.cpp"
    "src/renderer/Texture.cpp"
    "src/resources/ImageLoader.cpp"
    "src/resources/ObjLoader.cpp"
    "src/resources/ResourceManager.cpp"
    "src/scene/Camera.cpp"
    "src/scene/Entity.cpp"
    "src/scene/Scene.cpp"
    "src/scene/Transform.cpp"
)

target_include_directories(GraphicEngine
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(GraphicEngine
    PUBLIC
        EngineMath::EngineMath
        EngineLogger::EngineLogger
)

if(WIN32)
    target_compile_definitions(GraphicEngine PRIVATE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
    target_link_libraries(GraphicEngine PRIVATE
        opengl32
    )
endif()

set(GRAPHIC_ENGINE_INSTALL_SHADERS_DIR "share/graphic_engine/shaders")

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/GraphicEngineConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/GraphicEngineConfig.cmake"
    INSTALL_DESTINATION lib/cmake/GraphicEngine
    PATH_VARS GRAPHIC_ENGINE_INSTALL_SHADERS_DIR
)

install(TARGETS GraphicEngine
    EXPORT GraphicEngineTargets
    ARCHIVE DESTINATION lib
)

install(DIRECTORY include/
    DESTINATION include
)

install(DIRECTORY assets/shaders/
    DESTINATION "${GRAPHIC_ENGINE_INSTALL_SHADERS_DIR}"
)

install(EXPORT GraphicEngineTargets
    FILE GraphicEngineTargets.cmake
    NAMESPACE GraphicEngine::
    DESTINATION lib/cmake/GraphicEngine
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/GraphicEngineConfig.cmake"
    DESTINATION lib/cmake/GraphicEngine
)