cmake_minimum_required(VERSION 3.16)

project(ListDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 QUIET COMPONENTS Widgets)
if (Qt6_FOUND)
    set(QT_WIDGETS_LIB Qt6::Widgets)
    qt_add_executable(ListDemo
        src/main.cpp
        src/listmodel.h
        src/listmodel.cpp
        src/mainwindow.h
        src/mainwindow.cpp
    )
else()
    find_package(Qt5 REQUIRED COMPONENTS Widgets)
    set(QT_WIDGETS_LIB Qt5::Widgets)
    add_executable(ListDemo
        src/main.cpp
        src/listmodel.h
        src/listmodel.cpp
        src/mainwindow.h
        src/mainwindow.cpp
    )
endif()

target_link_libraries(ListDemo PRIVATE ${QT_WIDGETS_LIB})
