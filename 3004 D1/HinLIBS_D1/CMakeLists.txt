cmake_minimum_required(VERSION 3.16)
project(HinLIBS_D1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
target_link_libraries(team_73_D1 PRIVATE Qt5::Widgets)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

include_directories(${CMAKE_SOURCE_DIR}/headers)

add_executable(HinLIBS_D1
    sources/main.cpp
    sources/InMemoryStorage.cpp
    sources/Catalog.cpp
    sources/Account.cpp
    sources/PatronService.cpp
    sources/StartDialog.cpp
    sources/PatronWindow.cpp
    headers/Types.h
    headers/IStorage.h
    headers/InMemoryStorage.h
    headers/Catalog.h
    headers/Account.h
    headers/PatronService.h
    headers/StartDialog.h
    headers/PatronWindow.h
)

target_link_libraries(HinLIBS_D1 PRIVATE Qt6::Widgets)
