cmake_minimum_required(VERSION 3.16)
project(mangowcqml
    VERSION 0.1.0
    DESCRIPTION "Qt6/QML module for mangowc IPC access via mmsg"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Qml Network)
qt_policy(SET QTP0001 NEW)

include(GNUInstallDirs)

set(MANGOWCQML_SOURCES
    src/mangoconnection.cpp
    src/mangoconnection.hpp
    src/mangoevents.cpp
    src/mangoevents.hpp
    src/mangostate.cpp
    src/mangostate.hpp
    src/mangoactions.cpp
    src/mangoactions.hpp
    src/mangorequests.cpp
    src/mangorequests.hpp
    src/mangotypes.hpp
    src/mangopendingreply.cpp
    src/mangopendingreply.hpp
    src/mangowindowsmodel.cpp
    src/mangowindowsmodel.hpp
    src/mangomonitorsmodel.cpp
    src/mangomonitorsmodel.hpp
    src/mangotagsmodel.cpp
    src/mangotagsmodel.hpp
    src/mangojson.cpp
    src/mangojson.hpp
)

qt_add_qml_module(mangowcqml
    URI Mango
    VERSION 1.0
    OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/Mango
    SOURCES
        ${MANGOWCQML_SOURCES}
)

target_include_directories(mangowcqml PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(mangowcqml PRIVATE
    Qt6::Core Qt6::Qml Qt6::Network
)

install(TARGETS mangowcqml
    EXPORT mangowcqmlTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/Mango/
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/qt6/qml/Mango
)
