cmake_minimum_required(VERSION 3.16)

project(JapaneseDictionary VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Widgets: giao dien | Sql: SQLite | Network: goi API | Svg + SvgWidgets: ve thu tu net Kanji
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Network Svg SvgWidgets)

add_executable(JapaneseDictionary
    main.cpp
    databasemanager.h
    databasemanager.cpp
    mainwindow.h
    mainwindow.cpp
    dictionarymodel.h
    worddialog.h
    worddialog.cpp
    worddetaildialog.h
    worddetaildialog.cpp
    duplicateimportdialog.h
    duplicateimportdialog.cpp
    tatoebaclient.h
    tatoebaclient.cpp
    exampledialog.h
    exampledialog.cpp
)

target_link_libraries(JapaneseDictionary PRIVATE
    Qt6::Widgets
    Qt6::Sql
    Qt6::Network
    Qt6::Svg
    Qt6::SvgWidgets
)
