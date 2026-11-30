cmake_minimum_required(VERSION 3.25)
project(proxy_server LANGUAGES CXX)

file(GLOB_RECURSE Proxy_SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(Proxy STATIC ${Proxy_SRC})

target_include_directories(Proxy PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_compile_features(Proxy PUBLIC cxx_std_20)

add_executable(run "${CMAKE_CURRENT_SOURCE_DIR}/app/main.cpp")
target_link_libraries(run PRIVATE Proxy)