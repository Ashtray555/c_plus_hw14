cmake_minimum_required(VERSION 3.16)
project(Calculator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick)

qt_add_executable(Calculator
    src/main.cpp
    src/logger/logger.h
    src/logger/logger.cpp
    src/calculator/calculatorbackend.h
    src/calculator/calculatorbackend.cpp
    resources/app.qrc
)

target_link_libraries(Calculator PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
)

target_include_directories(Calculator PRIVATE
    src
)
