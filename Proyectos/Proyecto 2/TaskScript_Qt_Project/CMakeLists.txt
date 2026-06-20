cmake_minimum_required(VERSION 3.16)

project(TaskScriptAnalyzer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(TaskScriptAnalyzer
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/Token.cpp
    src/Token.h
    src/ErrorManager.cpp
    src/ErrorManager.h
    src/LexicalAnalyzer.cpp
    src/LexicalAnalyzer.h
    src/SyntaxAnalyzer.cpp
    src/SyntaxAnalyzer.h
    src/ReportGenerator.cpp
    src/ReportGenerator.h
    src/DerivationNode.h
    src/TaskModel.h
)

target_include_directories(TaskScriptAnalyzer PRIVATE src)
target_link_libraries(TaskScriptAnalyzer PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
