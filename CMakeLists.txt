cmake_minimum_required(VERSION 3.10)

project(BreathingApp)

set(CMAKE_CXX_STANDARD 11)

# Автоматическая обработка .ui, .qrc и .h файлов Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Укажи путь к твоей Qt
set(CMAKE_PREFIX_PATH
    "C:/Users/doxli/Downloads/Qt5.15.14-Windows-x86-VS2019-16.11.37-20240613/Qt5.15.14-Windows-x86-VS2019-16.11.37/lib/cmake/Qt5"
)

# Ищи нужные модули
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Charts Multimedia)

# Основной исполняемый файл
add_executable(BreathingApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
    resources.qrc
)

# Линковка с библиотеками Qt
target_link_libraries(BreathingApp
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Charts
    Qt5::Multimedia
)

