cmake_minimum_required(VERSION 3.25)
project(proxy_server LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE app_SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/app/*.cpp")
add_library(appwork STATIC ${app_SRC})
target_include_directories(appwork PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(run "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

target_link_libraries(run PRIVATE appwork)