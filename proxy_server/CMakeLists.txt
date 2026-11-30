cmake_minimum_required(VERSION 3.25)
project(proxy_server LANGUAGES CXX)

file(GLOB_RECURSE Network_SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/network/*.cpp")

add_library(Network STATIC ${Network_SRC})

target_include_directories(Network PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_compile_features(Network PUBLIC cxx_std_20)

add_executable(run "${CMAKE_CURRENT_SOURCE_DIR}/app/main.cpp")
target_link_libraries(run PRIVATE Network)