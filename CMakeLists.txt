cmake_minimum_required(VERSION 3.16)

project(autoup LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Network)

qt_standard_project_setup(REQUIRES 6.8)

add_library(updater STATIC
  updater.h updater.cpp
)

target_link_libraries(updater Qt6::Core Qt6::Network)

add_executable(autoup
  main.cpp
  README.md
)
target_link_libraries(autoup Qt6::Core Qt6::Network)
target_link_libraries(autoup updater)

include(GNUInstallDirs)
install(TARGETS autoup
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
