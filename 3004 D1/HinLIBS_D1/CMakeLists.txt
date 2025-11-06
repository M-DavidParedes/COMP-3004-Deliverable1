cmake_minimum_required(VERSION 3.16)
project(hinlibs_d1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(hinlibs_d1
    src/main.cpp
    src/Library.h src/Library.cpp
    src/Models.h src/Models.cpp
    src/StartupDialog.h src/StartupDialog.cpp
    src/PatronWindow.h src/PatronWindow.cpp
)

target_link_libraries(hinlibs_d1 PRIVATE Qt6::Widgets)
