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
    src/mangoquery.cpp
    src/mangoquery.hpp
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

include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 REQUIRED COMPONENTS Test)
    qt_add_executable(test_one_shot test/test_one_shot.cpp)
    target_link_libraries(test_one_shot PRIVATE Qt6::Qml Qt6::Network Qt6::Test)
    target_compile_definitions(test_one_shot PRIVATE MANGO_IMPORT_PATH="${CMAKE_CURRENT_BINARY_DIR}")
    add_dependencies(test_one_shot mangowcqml mangowcqmlplugin)
    add_test(NAME test_one_shot COMMAND test_one_shot)
endif()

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
