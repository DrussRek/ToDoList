cmake_minimum_required(VERSION 3.16)
project(ToDoList)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Inclure les dossiers sources
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/models
    ${CMAKE_CURRENT_SOURCE_DIR}/views
    ${CMAKE_CURRENT_SOURCE_DIR}/controllers
)

# Fichiers sources
set(SOURCES
    main.cpp
    controllers/mainwindow.cpp
    models/Tache.cpp
    models/ListeTaches.cpp
    views/TacheWidget.cpp  # Notez la casse
)

# Fichiers d'en-tête
set(HEADERS
    controllers/mainwindow.h
    models/Tache.h
    models/ListeTaches.h
    views/TacheWidget.h  # Notez la casse
)

# Ressources
qt_add_resources(QRC_SOURCES styles.qrc)

add_executable(ToDoList ${SOURCES} ${HEADERS} ${QRC_SOURCES})

target_link_libraries(ToDoList PRIVATE Qt6::Widgets)