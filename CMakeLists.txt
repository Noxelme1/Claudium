cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
project(Claudium VERSION 1.0.0)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp src/Editor.cpp src/Song.cpp src/Claude.cpp src/ImageFile.cpp src/core/Deco.cpp src/core/Presets.cpp src/core/Beat.cpp src/core/Shapes.cpp src/core/Caps.cpp src/core/Scenery.cpp src/core/Machinery.cpp src/core/Vistas.cpp src/core/Vistas2.cpp src/core/Famous.cpp src/core/Works.cpp src/core/Replica.cpp src/core/Camera.cpp src/core/Fixtures.cpp src/core/Spikes.cpp src/core/Craft.cpp src/core/Stage.cpp src/core/Structure.cpp src/core/Picture.cpp)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "GEODE_SDK is not set")
endif()
add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)
setup_geode_mod(${PROJECT_NAME})
