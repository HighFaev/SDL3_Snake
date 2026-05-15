cmake_minimum_required(VERSION 3.10)
project(SDL3_Project CXX)

set(CMAKE_CXX_STANDARD 17)

# Локальные SDL3/SDL3_image (layout как в официальных *-devel zip: prefix/lib/cmake/...)
list(APPEND CMAKE_PREFIX_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3_image"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/SDL3_ttf")

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

set(SOURCES 
    ${PROJECT_SOURCE_DIR}/src/Main.cpp
    ${PROJECT_SOURCE_DIR}/src/Board.cpp
    ${PROJECT_SOURCE_DIR}/src/Game.cpp
    ${PROJECT_SOURCE_DIR}/src/SnakeHead.cpp
    ${PROJECT_SOURCE_DIR}/src/SnakeBody.cpp
    ${PROJECT_SOURCE_DIR}/src/Tile.cpp
    ${PROJECT_SOURCE_DIR}/src/App.cpp)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 SDL3_image::SDL3_image SDL3_ttf::SDL3_ttf)
