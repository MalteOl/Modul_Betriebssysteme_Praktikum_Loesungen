cmake_minimum_required(VERSION 3.16)

project(os-praktikum4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(os-praktikum4 main.cpp
    auftrag.h
    auftraggeber.h
    auftrag.cpp auftraggeber.cpp
    eilauftrag.h
    normalauftrag.h
    begrenztewarteschlange.hpp
    eilauftrag.cpp normalauftrag.cpp )

include(GNUInstallDirs)
install(TARGETS os-praktikum4
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
