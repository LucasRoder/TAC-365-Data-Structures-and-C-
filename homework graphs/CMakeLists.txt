cmake_minimum_required(VERSION 3.20)
project(h8graphs)

set(CMAKE_CXX_STANDARD 20)

find_library(OPENGL_LIBRARY OpenGL)
find_library(GLUT_LIBRARY GLUT)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(h8graphs main.cpp
        Graph.cpp
        Graph.h
        GraphView.cpp
        GraphView.h
        Nummy.cpp
        Nummy.h)

target_compile_definitions(h8graphs PRIVATE GL_SILENCE_DEPRECATION)

target_link_libraries(h8graphs
        ${OPENGL_LIBRARY}
        ${GLUT_LIBRARY}
        SFML::Graphics
        SFML::Window
        SFML::System
)

file(COPY d300s.txt d400s.txt d500s.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
