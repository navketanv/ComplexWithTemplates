cmake_minimum_required(VERSION 3.16)

project(ComplexWithTemplates LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ComplexWithTemplates src/ComplexWithTemplatesMain.cpp
    src/Complex.h src/Complex.cpp
    src/Memory/NewHandlerGuard.h src/Memory/NewHandlerGuard.cpp
)

include(GNUInstallDirs)
install(TARGETS ComplexWithTemplates
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
