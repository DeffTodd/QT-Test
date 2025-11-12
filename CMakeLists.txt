cmake_minimum_required(VERSION 3.5)

project(BreathingApp)

set(CMAKE_CXX_STANDARD 11)


set(CMAKE_PREFIX_PATH "c:/Users/divakha/Downloads/Qt5.15.14-Windows-x86-VS2019-16.11.37")

set(CMAKE_AUTOMOC ON)  # <<< обязательно
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Charts Multimedia)

add_executable(BreathingApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
    resources.qrc
)

target_link_libraries(BreathingApp Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Charts Qt5::Multimedia)