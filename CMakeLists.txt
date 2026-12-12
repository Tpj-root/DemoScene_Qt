cmake_minimum_required(VERSION 3.5)
project(qt_opengl_learn LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt5 COMPONENTS Core Widgets OpenGL REQUIRED)

set(SOURCES
    main.cpp
    mainwindow.cpp
    glwidget.cpp
    shapes.cpp
    camera.cpp
)

set(HEADERS
    mainwindow.h
    glwidget.h
    shapes.h
    camera.h
)

add_executable(qt_opengl_learn ${SOURCES} ${HEADERS})
target_link_libraries(qt_opengl_learn
    Qt5::Core
    Qt5::Widgets
    Qt5::OpenGL
)