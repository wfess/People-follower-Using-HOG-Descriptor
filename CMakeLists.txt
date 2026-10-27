cmake_minimum_required(VERSION 3.16)

project(HOG LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(HOG main.cpp
    HOG.h
    HOG.cpp
    HOG.cpp)

target_include_directories(HOG PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(HOG PRIVATE ${OpenCV_LIBS})

include(GNUInstallDirs)
install(TARGETS HOG
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
