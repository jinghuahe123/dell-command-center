cmake_minimum_required(VERSION 3.16)
project(dell-command-center LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(dcc-gui
        main.cpp
        cctkinterface.cpp cctkinterface.h
        mainwindow.cpp mainwindow.h
        resources.qrc
)

target_link_libraries(dcc-gui PRIVATE Qt6::Widgets)