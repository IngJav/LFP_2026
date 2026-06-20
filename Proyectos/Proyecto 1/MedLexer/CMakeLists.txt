cmake_minimum_required(VERSION 3.16)

project(appMedLexer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(appMedLexer
    src/Cita.cpp
    src/Diagnostico.cpp
    src/ErrorManager.cpp
    src/HospitalData.cpp
    src/LexicalAnalyzer.cpp
    src/MainWindow.cpp
    src/Medico.cpp
    src/Paciente.cpp
    src/ParserBasico.cpp
    src/ReporteGenerado.cpp
    src/Token.cpp
    src/main.cpp

    src/Cita.h
    src/Diagnostico.h
    src/ErrorManager.h
    src/HospitalData.h
    src/LexicalAnalyzer.h
    src/MainWindow.h
    src/Medico.h
    src/Paciente.h
    src/ParserBasico.h
    src/ReporteGenerado.h
    src/Token.h
)



target_include_directories(appMedLexer PRIVATE src)
target_link_libraries(appMedLexer PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

