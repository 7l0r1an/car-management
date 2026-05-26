cmake_minimum_required(VERSION 3.16)
project(lab_8_9)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/6.11.0/mingw_64")
set(Qt6_DIR "C:/Qt/6.11.0/mingw_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

include_directories(.)

add_executable(lab_8_9
        ActiuneUndo.h
        Domain.cpp
        Domain.h
        DynamicVector.h
        Exceptions.h
        FileRepository.h
        Repository.cpp
        Repository.h
        Service.cpp
        Service.h
        tests.h
        UI.cpp
        UI.h
        MainWindow.cpp
        MainWindow.h
        FiltrareSortareWindow.cpp
        FiltrareSortareWindow.h
        main_gui.cpp
        ListaLucruwindow.cpp
        ListaLucruwindow.h
)

target_link_libraries(lab_8_9 Qt6::Core Qt6::Widgets)